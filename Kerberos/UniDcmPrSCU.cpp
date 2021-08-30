#include "stdafx.h"
#include "UniDcmPrSCU.h"


CUniDcmPrSCU::CUniDcmPrSCU()
{
	opt_spoolMode = OFFalse;             /* default: file print mode */
	opt_noPrint = OFFalse;
	opt_sessionPrint = OFFalse;             /* Basic Film Session N-ACTION? */
	opt_Monochrome1 = OFFalse;             /* send images in MONOCHROME 1? */
	opt_cfgName = NULL;                /* config file name */
	opt_printer = NULL;                /* printer name */

	opt_mediumtype = NULL;
	opt_destination = NULL;
	opt_sessionlabel = NULL;
	opt_priority = NULL;
	opt_ownerID = NULL;
	opt_spoolPrefix = NULL;
	opt_sleep = (OFCmdUnsignedInt)1;
	opt_copies = (OFCmdUnsignedInt)0;

	/* print target data, taken from configuration file */
	targetHostname = NULL;
	targetDescription = NULL;
	targetAETitle = NULL;
	targetPort = 104;
	targetMaxPDU = ASC_DEFAULTMAXPDU;
	targetImplicitOnly = OFFalse;
	targetDisableNewVRs = OFFalse;
	targetSupportsPLUT = OFTrue;
	targetSupportsAnnotation = OFTrue;
	targetSupports12bit = OFTrue;
	targetPLUTinFilmSession = OFFalse;
	targetRequiresMatchingLUT = OFTrue;
	targetPreferSCPLUTRendering = OFFalse;
	deletePrintJobs = OFFalse;
	deleteTerminateJobs = OFFalse;
	useTLS = OFFalse;
}


CUniDcmPrSCU::~CUniDcmPrSCU()
{
}

//#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

//#include "dcmtk/dcmnet/dcompat.h"     /* compatibility code, needs to be included before dirent.h */

//#define INCLUDE_CCTYPE
//#include "dcmtk/ofstd/ofstdinc.h"



#include "dcmtk/dcmpstat/dvpsdef.h"    /* for constants */
#include "dcmtk/dcmpstat/dviface.h"    /* for DVInterface */
#include "dcmtk/ofstd/ofbmanip.h"   /* for OFBitmanipTemplate */
#include "dcmtk/dcmpstat/dvpspr.h"
#include "dcmtk/dcmpstat/dvpssp.h"
#include "dcmtk/dcmpstat/dvpshlp.h"     /* for class DVPSHelper */

#define OFFIS_CONSOLE_APPLICATION "dcmprscu"

static OFLogger dcmprscuLogger = OFLog::getLogger("dcmtk.apps." OFFIS_CONSOLE_APPLICATION);

static char rcsid[] = "$dcmtk: " OFFIS_CONSOLE_APPLICATION " v"
OFFIS_DCMTK_VERSION " " OFFIS_DCMTK_RELEASEDATE " $";

/* command line options */


/* helper class printJob */
printJob::printJob()
	: studyUID()
	, seriesUID()
	, instanceUID()
	, storedPrintFilename()
	, mediumType()
	, filmDestination()
	, filmSessionLabel()
	, printPriority()
	, ownerID()
#ifdef ALLOW_ILLUMINATION_OVERRIDE
	, illumination((unsigned long)-1)
	, reflectedAmbientLight((unsigned long)-1)
#endif
	, numberOfCopies(0)
{
}

printJob::printJob(const printJob& copy)
	: studyUID(copy.studyUID)
	, seriesUID(copy.seriesUID)
	, instanceUID(copy.instanceUID)
	, storedPrintFilename(copy.storedPrintFilename)
	, mediumType(copy.mediumType)
	, filmDestination(copy.filmDestination)
	, filmSessionLabel(copy.filmSessionLabel)
	, printPriority(copy.printPriority)
	, ownerID(copy.ownerID)
#ifdef ALLOW_ILLUMINATION_OVERRIDE
	, illumination(copy.illumination)
	, reflectedAmbientLight(copy.reflectedAmbientLight)
#endif
	, numberOfCopies(copy.numberOfCopies)
{
}

/* static helper functions */

OFCondition CUniDcmPrSCU::spoolStoredPrintFile(
	const char *filename,
	DVInterface &dvi,
	DcmTransportLayer *tlayer)
{
	DcmFileFormat *ffile = NULL;
	DcmDataset *dset = NULL;

	if (opt_spoolMode)
	{
		OFLOG_WARN(dcmprscuLogger, OFDateTime::getCurrentDateTime() << OFendl << "processing " << filename);
	}

	if (filename == NULL) return EC_IllegalCall;
	OFCondition result = DVPSHelper::loadFileFormat(filename, ffile);
	if (EC_Normal != result)
	{
		OFLOG_ERROR(dcmprscuLogger, "spooler: unable to load file '" << filename << "'");
	}
	if (ffile) dset = ffile->getDataset();

	DVPSStoredPrint& stprint = dvi.getPrintHandler();

	if (EC_Normal == result)
	{
		if (dset) result = stprint.read(*dset); else result = EC_IllegalCall;
	}
	if (EC_Normal != result)
	{
		OFLOG_ERROR(dcmprscuLogger, "spooler: file '" << filename << "' is not a valid Stored Print object");
	}
	delete ffile;

	if (EC_Normal == result)
	{
		// we have successfully read the Stored Print, now open connection to printer
		DVPSPrintMessageHandler printHandler;

		result = printHandler.negotiateAssociation(
			tlayer, dvi.getNetworkAETitle(),
			targetAETitle, targetHostname, targetPort, targetMaxPDU,
			targetSupportsPLUT, targetSupportsAnnotation, targetImplicitOnly);

		if (result.bad())
		{
			OFString temp_str;
			OFLOG_ERROR(dcmprscuLogger, "spooler: connection setup with printer failed\n" << DimseCondition::dump(temp_str, result));
		}
		else {
			if (EC_Normal != (result = stprint.printSCUgetPrinterInstance(printHandler)))
			{
				OFLOG_ERROR(dcmprscuLogger, "spooler: printer communication failed, unable to request printer settings");
			}
			if (EC_Normal == result) if (EC_Normal != (result = stprint.printSCUpreparePresentationLUT(
				printHandler, targetRequiresMatchingLUT, targetPreferSCPLUTRendering, targetSupports12bit)))
			{
				OFLOG_ERROR(dcmprscuLogger, "spooler: printer communication failed, unable to create presentation LUT");
			}
			if (EC_Normal == result) if (EC_Normal != (result = dvi.printSCUcreateBasicFilmSession(printHandler, targetPLUTinFilmSession)))
			{
				OFLOG_ERROR(dcmprscuLogger, "spooler: printer communication failed, unable to create basic film session");
			}
			if (EC_Normal == result) if (EC_Normal != (result = stprint.printSCUcreateBasicFilmBox(printHandler, targetPLUTinFilmSession)))
			{
				OFLOG_ERROR(dcmprscuLogger, "spooler: printer communication failed, unable to create basic film box");
			}
			// Process images
			size_t numberOfImages = stprint.getNumberOfImages();
			const char *studyUID = NULL;
			const char *seriesUID = NULL;
			const char *instanceUID = NULL;
			const char *imagefile = NULL;
			OFString theFilename;
			DicomImage *dcmimage = NULL;
			for (size_t currentImage = 0; currentImage<numberOfImages; currentImage++)
			{
				if (EC_Normal == result) result = stprint.getImageReference(currentImage, studyUID, seriesUID, instanceUID);
				if ((EC_Normal == result) && studyUID && seriesUID && instanceUID)
				{
					imagefile = dvi.getFilename(studyUID, seriesUID, instanceUID);
					if (imagefile) theFilename = imagefile; else theFilename.clear();
					dvi.releaseDatabase(); // destroys the string imagefile points to
					if (theFilename.size() > 0)
					{
						dcmimage = new DicomImage(theFilename.c_str());
						if (dcmimage && (EIS_Normal == dcmimage->getStatus()))
						{
							// N-SET basic image box
							if (EC_Normal != (result = stprint.printSCUsetBasicImageBox(printHandler, currentImage, *dcmimage, opt_Monochrome1)))
							{
								OFLOG_ERROR(dcmprscuLogger, "spooler: printer communication failed, unable to transmit basic grayscale image box");
							}
						}
						else {
							result = EC_IllegalCall;
							OFLOG_ERROR(dcmprscuLogger, "spooler: unable to load image file '" << theFilename.c_str() << "'");
						}
						delete dcmimage;
					}
					else {
						result = EC_IllegalCall;
						OFLOG_ERROR(dcmprscuLogger, "spooler: unable to locate image file in database");
					}
				}
				else result = EC_IllegalCall;
			}

			size_t numberOfAnnotations = stprint.getNumberOfAnnotations();
			for (size_t currentAnnotation = 0; currentAnnotation<numberOfAnnotations; currentAnnotation++)
			{
				// N-SET basic annotation box
				if (EC_Normal == result)
				{
					if (EC_Normal != (result = stprint.printSCUsetBasicAnnotationBox(printHandler, currentAnnotation)))
					{
						OFLOG_ERROR(dcmprscuLogger, "spooler: printer communication failed, unable to transmit basic annotation box");
					}
				}
			}

			if (!opt_noPrint)
			{
				if (opt_sessionPrint)
				{
					if (EC_Normal == result) if (EC_Normal != (result = stprint.printSCUprintBasicFilmSession(printHandler)))
					{
						OFLOG_ERROR(dcmprscuLogger, "spooler: printer communication failed, unable to print (at film session level)");
					}
				}
				else {
					if (EC_Normal == result) if (EC_Normal != (result = stprint.printSCUprintBasicFilmBox(printHandler)))
					{
						OFLOG_ERROR(dcmprscuLogger, "spooler: printer communication failed, unable to print");
					}
				}
			}
			if (EC_Normal == result) if (EC_Normal != (result = stprint.printSCUdelete(printHandler)))
			{
				OFLOG_ERROR(dcmprscuLogger, "spooler: printer communication failed, unable to delete print objects");
			}

			result = printHandler.releaseAssociation();
			if (result.bad())
			{
				OFString temp_str;
				OFLOG_ERROR(dcmprscuLogger, "spooler: release of connection to printer failed\n" << DimseCondition::dump(temp_str, result));
				if (EC_Normal == result) result = EC_IllegalCall;
			}
		}
	}
	return result;
}

OFCondition CUniDcmPrSCU::spoolJobList(
	OFList<printJob *>&jobList,
	DVInterface &dvi,
	DcmTransportLayer *tlayer)
{
	OFCondition result = EC_Normal;
	OFCondition result2 = EC_Normal;
	OFListIterator(printJob *) first = jobList.begin();
	OFListIterator(printJob *) last = jobList.end();
	printJob *currentJob = NULL;
	while (first != last)
	{
		currentJob = *first;
		first = jobList.erase(first);
		if (currentJob->storedPrintFilename.size() == 0)
		{
			const char *spfile = dvi.getFilename(currentJob->studyUID.c_str(), currentJob->seriesUID.c_str(), currentJob->instanceUID.c_str());
			if (spfile) currentJob->storedPrintFilename = spfile;
			dvi.releaseDatabase(); // destroys the string spfile points to
		}
		if (currentJob->storedPrintFilename.size() > 0)
		{
			// initialize film session settings
			dvi.clearFilmSessionSettings();
			if (currentJob->mediumType.size() > 0) dvi.setPrinterMediumType(currentJob->mediumType.c_str());
			if (currentJob->filmDestination.size() > 0) dvi.setPrinterFilmDestination(currentJob->filmDestination.c_str());
			if (currentJob->filmSessionLabel.size() > 0) dvi.setPrinterFilmSessionLabel(currentJob->filmSessionLabel.c_str());
			if (currentJob->printPriority.size() > 0) dvi.setPrinterPriority(currentJob->printPriority.c_str());
			if (currentJob->ownerID.size() > 0) dvi.setPrinterOwnerID(currentJob->ownerID.c_str());
			if (currentJob->numberOfCopies > 0) dvi.setPrinterNumberOfCopies(currentJob->numberOfCopies);
#ifdef ALLOW_ILLUMINATION_OVERRIDE
			if (currentJob->illumination != (unsigned long)-1) dvi.setPrintIllumination((Uint16)(currentJob->illumination));
			if (currentJob->reflectedAmbientLight != (unsigned long)-1) dvi.setPrintReflectedAmbientLight((Uint16)(currentJob->reflectedAmbientLight));
#endif
			result2 = spoolStoredPrintFile(currentJob->storedPrintFilename.c_str(), dvi, tlayer);
			if (result2 != EC_Normal)
			{
				OFLOG_ERROR(dcmprscuLogger, "spooler: error occured during spooling of Stored Print object '" << currentJob->storedPrintFilename << "'");
			}
			if (result == EC_Normal) result = result2; // forward error codes, but do not erase
		}
		else {
			OFLOG_ERROR(dcmprscuLogger, "spooler: unable to find Stored Print object for print job in database");
			result = EC_IllegalCall;
		}
		delete currentJob;
	}
	return result;
}

/* reads a single line of text from an open input file.
* the line must have the structure <whitespace> <keyword> <whitespace> <value>
* Trailing whitespace is not removed.
*/
OFBool CUniDcmPrSCU::readValuePair(FILE *infile, OFString& key, OFString& value)
{
	int c;
	int mode = 0;
	key.clear();
	value.clear();
	key.reserve(32);  // should be sufficient for most cases.
	value.reserve(256);
	OFBool finished = OFFalse;
	while (!finished)
	{
		c = fgetc(infile);
		if ((c == EOF) || (c == 13) || (c == 10)) finished = OFTrue;
		else if (isspace(c))
		{
			if (mode == 1) mode = 2;
			else if (mode == 3) value += (char)c;
		}
		else {
			if (mode < 2)
			{
				mode = 1;
				key += (char)c;
			}
			else
			{
				mode = 3;
				value += (char)c;
			}
		}
	}
	if (c == EOF) return OFTrue; else return OFFalse;
}

/* reads a complete "print job" file.
* The file must either contain a complete UID specification (study/series/instance)
* or it must contain the keyword "terminate" in which case everything else is ignored.
* depending on the "deletePrintJob" flag, the job file is renamed to "outfile"
* after reading or deleted. If renaming fails, the file is also deleted.
*/
OFCondition CUniDcmPrSCU::readJobFile(const char *infile, const char *outfile, printJob& job, OFBool& terminateFlag)
{
	if (infile == NULL) return EC_IllegalCall;
	FILE *inf = fopen(infile, "rb");
	if (inf == NULL) return EC_IllegalCall;
	OFString key, value;
	OFBool eofFound = OFFalse;
	OFBool thisIsTerminate = OFFalse;
	OFCondition result = EC_Normal;
	while (!eofFound)
	{
		thisIsTerminate = OFFalse;
		eofFound = readValuePair(inf, key, value);
		if ((key.size() == 0) || (key[0] == '#')) { /* ignore comments and empty lines */ }
		else if (key == "copies")
		{
			if (1 != sscanf(value.c_str(), "%lu", &job.numberOfCopies))
			{
				OFLOG_ERROR(dcmprscuLogger, "spooler: parse error for 'copies' in job file '" << infile << "'");
				result = EC_IllegalCall;
			}
		}
#ifdef ALLOW_ILLUMINATION_OVERRIDE
		else if (key == "illumination")
		{
			if (1 != sscanf(value.c_str(), "%lu", &job.illumination))
			{
				OFLOG_ERROR(dcmprscuLogger, "spooler: parse error for 'illumination' in job file '" << infile << "'");
				result = EC_IllegalCall;
			}
		}
		else if (key == "reflection")
		{
			if (1 != sscanf(value.c_str(), "%lu", &job.reflectedAmbientLight))
			{
				OFLOG_ERROR(dcmprscuLogger, "spooler: parse error for 'reflection' in job file '" << infile << "'");
				result = EC_IllegalCall;
			}
		}
#endif
		else if (key == "mediumtype") job.mediumType = value;
		else if (key == "destination") job.filmDestination = value;
		else if (key == "label") job.filmSessionLabel = value;
		else if (key == "priority") job.printPriority = value;
		else if (key == "owner_id") job.ownerID = value;
		else if (key == "study") job.studyUID = value;
		else if (key == "series") job.seriesUID = value;
		else if (key == "instance") job.instanceUID = value;
		else if (key == "terminate")
		{
			terminateFlag = OFTrue;
			thisIsTerminate = OFTrue;
		}
		else
		{
			OFLOG_ERROR(dcmprscuLogger, "spooler: unknown keyword '" << key.c_str() << "' in job file '" << infile << "'");
			result = EC_IllegalCall;
		}
	}
	fclose(inf);

	if (deletePrintJobs || (deleteTerminateJobs && thisIsTerminate))
	{
		if (0 != unlink(infile))
		{
			OFLOG_ERROR(dcmprscuLogger, "spooler: unable to delete job file '" << infile << "'");
			result = EC_IllegalCall;
		}
	}
	else {
		if ((outfile == NULL) || (0 != rename(infile, outfile)))
		{
			// if we can't rename, we delete to make sure we don't read the same file again next time.
			if (0 != unlink(infile))
			{
				OFLOG_ERROR(dcmprscuLogger, "spooler: unable to delete job file '" << infile << "'");
				result = EC_IllegalCall;
			}
		}
	}

	// make sure that either all mandatory parameters are set or "terminate" is defined.
	if ((EC_Normal == result) && (!terminateFlag) && ((job.studyUID.size() == 0) || (job.seriesUID.size() == 0) || (job.instanceUID.size() == 0)))
	{
		OFLOG_ERROR(dcmprscuLogger, "spooler: UIDs missing in job file '" << infile << "'");
		result = EC_IllegalCall;
	}
	return result;
}

/* browses the spool directory for new print job files and reads/renames all of them.
* The results are stored in the jobList but not processed (spooled). This avoids
* the possibility of life-lock situations.
*
* Uses opendir() on Unix, FindFirstFile()/FindNextFile() on Win32 platforms
*/
OFCondition CUniDcmPrSCU::updateJobList(OFList<printJob *>&jobList, DVInterface &dvi, OFBool& terminateFlag, const char *filenamePrefix)
{
	if (filenamePrefix == NULL) return EC_IllegalCall;
	OFString prefix = filenamePrefix;
	OFString postfix = PRINTJOB_SUFFIX;
	size_t prefixSize = prefix.size();
	size_t postfixSize = postfix.size();
	OFString currentName;
	OFString jobName;
	OFString renameName;
	printJob *currentJob = NULL;
	OFBool currentTerminate = OFFalse;
	OFCondition result = EC_Normal;
	const char *spoolFolder = dvi.getSpoolFolder();

#ifdef HAVE_WINDOWS_H
	WIN32_FIND_DATAA stWin32FindData;
	OFString currentdir = spoolFolder;
	currentdir += "\\*";

	HANDLE hFile = FindFirstFileA(currentdir.c_str(), &stWin32FindData);
	int ret = (hFile != INVALID_HANDLE_VALUE);
	while (ret)
	{
		currentName = stWin32FindData.cFileName;
#else
	DIR *dirp = NULL;
	struct dirent *dp = NULL;
	if ((dirp = opendir(spoolFolder)) != NULL)
	{
		for (dp = readdir(dirp); ((result == EC_Normal) && (dp != NULL)); dp = readdir(dirp))
		{
			currentName = dp->d_name;
#endif
			if
				(
				currentName.size() > (prefixSize + postfixSize) &&
				prefix == currentName.substr(0, prefixSize) &&
				postfix == currentName.substr(currentName.size() - postfixSize) &&
				currentName.find_first_not_of("1234567890", prefixSize) == (currentName.size() - postfixSize)
				)
			{
				// name matches pattern
				jobName = spoolFolder;
				jobName += PATH_SEPARATOR;
				jobName += currentName;
				renameName = jobName;
				renameName += PRINTJOB_DONE_SUFFIX;
				currentJob = new printJob();
				if (currentJob)
				{
					currentTerminate = OFFalse;
					result = readJobFile(jobName.c_str(), renameName.c_str(), *currentJob, currentTerminate);
					if (currentTerminate) terminateFlag = OFTrue;
					if (EC_Normal == result)
					{
						// don't schedule "terminate" job
						if (!currentTerminate) jobList.push_back(currentJob); else delete currentJob;
					}
					else
					{
						delete currentJob;
						OFLOG_ERROR(dcmprscuLogger, "spooler: parsing of job file '" << jobName.c_str() << "' failed");
					}
				}
				else result = EC_MemoryExhausted;
			}

#ifdef HAVE_WINDOWS_H
			ret = FindNextFileA(hFile, &stWin32FindData);
	} /* while */
		if (hFile != INVALID_HANDLE_VALUE)
		{
			FindClose(hFile);
#else
		} /* for */
		closedir(dirp);
#endif
		}
	else {
		OFLOG_ERROR(dcmprscuLogger, "unable to read spool directory '" << spoolFolder << "'");
		result = EC_IllegalCall;
	}
	return result;
}

#define SHORTCOL 3
#define LONGCOL 15
// -v -c E:\DCM_PRINT\printscp.cfg -p PRINTSCP E:\DCM_PRINT\SP_5a35af404e7977be.dcm
int CUniDcmPrSCU::DcmPrint(CStringA strPrintCfgPath, CStringA strStoredPrintPath, CProgressCtrl* pProg, CStatic* pSt)
{
	OFStandard::initializeNetwork();
	/* evaluate command line */
	opt_cfgName = strPrintCfgPath;
	//opt_printer;
	//opt_copies = 1;
	////opt_priority;
	//opt_mediumtype;
	//opt_destination;
	//opt_Monochrome1 = OFTrue;
	/* print resource identifier */
	if (opt_cfgName)
	{
		FILE *cfgfile = fopen(opt_cfgName, "rb");
		if (cfgfile) fclose(cfgfile); else
		{
			return 10;
		}
	}
	else {
		return 10;
	}
	DVInterface dvi(opt_cfgName);
	if (opt_printer)
	{
		if (EC_Normal != dvi.setCurrentPrinter(opt_printer))
		{
			return 10;
		}
	}
	else {
		opt_printer = dvi.getCurrentPrinter(); // use default printer
		if (opt_printer == NULL)
		{
			return 10;
		}
	}

	/* get print target from configuration file */
	targetHostname = dvi.getTargetHostname(opt_printer);
	targetDescription = dvi.getTargetDescription(opt_printer);
	targetAETitle = dvi.getTargetAETitle(opt_printer);
	targetPort = dvi.getTargetPort(opt_printer);
	targetMaxPDU = dvi.getTargetMaxPDU(opt_printer);
	targetImplicitOnly = dvi.getTargetImplicitOnly(opt_printer);
	targetDisableNewVRs = dvi.getTargetDisableNewVRs(opt_printer);
	targetSupportsPLUT = dvi.getTargetPrinterSupportsPresentationLUT(opt_printer);
	targetSupportsAnnotation = dvi.getTargetPrinterSupportsAnnotationBoxSOPClass(opt_printer);
	targetSupports12bit = dvi.getTargetPrinterSupports12BitTransmission(opt_printer);
	targetPLUTinFilmSession = dvi.getTargetPrinterPresentationLUTinFilmSession(opt_printer);
	//targetRequiresMatchingLUT = dvi.getTargetPrinterPresentationLUTMatchRequired(opt_printer);
	targetRequiresMatchingLUT = false;
	targetPreferSCPLUTRendering = dvi.getTargetPrinterPresentationLUTPreferSCPRendering(opt_printer);
	deletePrintJobs = dvi.getSpoolerDeletePrintJobs();
	deleteTerminateJobs = dvi.getSpoolerAlwaysDeleteTerminateJobs();
	useTLS = dvi.getTargetUseTLS(opt_printer);

	Sint32 timeout = dvi.getTargetTimeout(opt_printer);
	if (timeout > 0) dcmConnectionTimeout.set(timeout);

//#else
	DcmTransportLayer *tLayer = NULL;
	if (useTLS)
	{
		return 10;
	}
//#endif

	if (targetHostname == NULL)
	{
		return 10;
	}
	if (targetAETitle == NULL)
	{
		return 10;
	}
	if (targetPort == 0)
	{
		return 10;
	}
	if (targetMaxPDU == 0) targetMaxPDU = DEFAULT_MAXPDU;
	else if (targetMaxPDU > ASC_MAXIMUMPDUSIZE)
	{
		targetMaxPDU = DEFAULT_MAXPDU;
	}
	if (targetDisableNewVRs)
	{
		dcmDisableGenerationOfNewVRs();
	}

	dvi.clearFilmSessionSettings();
	if (opt_mediumtype) dvi.setPrinterMediumType(opt_mediumtype);
	if (opt_destination) dvi.setPrinterFilmDestination(opt_destination);
	if (opt_sessionlabel) dvi.setPrinterFilmSessionLabel(opt_sessionlabel);
	if (opt_priority) dvi.setPrinterPriority(opt_priority);
	if (opt_ownerID) dvi.setPrinterOwnerID(opt_ownerID);
	if (opt_copies > 0) dvi.setPrinterNumberOfCopies(opt_copies);

	if (pSt != NULL)
		pSt->SetWindowTextW(L"Progressing Print");

	if (strStoredPrintPath.GetLength() > 0)
	{
		if (EC_Normal != spoolStoredPrintFile(strStoredPrintPath, dvi, tLayer))
		{
			if (pSt != NULL)
				pSt->SetWindowTextW(L"Fail to print");
		}
	}
	else {
		;// OFLOG_ERROR(dcmprscuLogger, "empty file name");
		if (pSt != NULL)
			pSt->SetWindowTextW(L"Fail to print. Empty Filename");
	}
	OFStandard::shutdownNetwork();

#ifdef DEBUG
	//dcmDataDict.clear();  /* useful for debugging with dmalloc */
#endif
	return 0;
}

