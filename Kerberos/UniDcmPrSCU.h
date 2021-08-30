#pragma once


class printJob
{
public:
	printJob();
	printJob(const printJob& copy);
	~printJob() { }

	OFString studyUID;
	OFString seriesUID;
	OFString instanceUID;
	OFString storedPrintFilename;
	OFString mediumType;
	OFString filmDestination;
	OFString filmSessionLabel;
	OFString printPriority;
	OFString ownerID;

#ifdef ALLOW_ILLUMINATION_OVERRIDE
	unsigned long illumination;
	unsigned long reflectedAmbientLight;
#endif

	unsigned long numberOfCopies;
private:
	/* undefined */ printJob& operator=(const printJob& copy);
};

class CUniDcmPrSCU
{
public:
	CUniDcmPrSCU();
	~CUniDcmPrSCU();
	OFBool           opt_spoolMode;             /* default: file print mode */
	OFBool           opt_noPrint;
	OFBool           opt_sessionPrint;         /* Basic Film Session N-ACTION? */
	OFBool           opt_Monochrome1;             /* send images in MONOCHROME 1? */
	const char *     opt_cfgName;                /* config file name */
	const char *     opt_printer;                /* printer name */

	const char *     opt_mediumtype;
	const char *     opt_destination;
	const char *     opt_sessionlabel;
	const char *     opt_priority;
	const char *     opt_ownerID;
	const char *     opt_spoolPrefix;
	OFCmdUnsignedInt opt_sleep = (OFCmdUnsignedInt)1;
	OFCmdUnsignedInt opt_copies = (OFCmdUnsignedInt)0;

	/* print target data, taken from configuration file */
	const char *   targetHostname;
	const char *   targetDescription;
	const char *   targetAETitle;
	unsigned short targetPort;
	unsigned long  targetMaxPDU;
	OFBool         targetImplicitOnly;
	OFBool         targetDisableNewVRs;
	OFBool         targetSupportsPLUT;
	OFBool         targetSupportsAnnotation;
	OFBool         targetSupports12bit;
	OFBool         targetPLUTinFilmSession;
	OFBool         targetRequiresMatchingLUT;
	OFBool         targetPreferSCPLUTRendering;
	OFBool         deletePrintJobs;
	OFBool         deleteTerminateJobs;
	OFBool         useTLS;
	int DcmPrint(CStringA strPrintCfgPath, CStringA strStoredPrintPath, CProgressCtrl* pProg, CStatic* pSt);
	OFCondition updateJobList(OFList<printJob *>&jobList, DVInterface &dvi, OFBool& terminateFlag, const char *filenamePrefix);
	OFCondition spoolStoredPrintFile(const char *filename, DVInterface &dvi, DcmTransportLayer *tlayer);
	OFCondition spoolJobList(OFList<printJob *>&jobList, DVInterface &dvi, DcmTransportLayer *tlayer);
	OFCondition readJobFile(const char *infile, const char *outfile, printJob& job, OFBool& terminateFlag);
	OFBool readValuePair(FILE *infile, OFString& key, OFString& value);
	
};

