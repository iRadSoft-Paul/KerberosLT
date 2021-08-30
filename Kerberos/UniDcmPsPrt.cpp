#include "stdafx.h"
#include "UniDcmPsPrt.h"


CUniDcmPsPrt::CUniDcmPsPrt()
{
}


CUniDcmPsPrt::~CUniDcmPsPrt()
{
}


int CUniDcmPsPrt::addOverlay(const char *filename,
	unsigned long xpos,
	unsigned long ypos,
	Uint16 *pixel,
	unsigned long width,
	unsigned long height,
	unsigned int gray)
{
	if ((filename != NULL) && (pixel != NULL))
	{
#ifdef HAVE_IOS_NOCREATE
		STD_NAMESPACE ifstream input(filename, STD_NAMESPACE ios::in | STD_NAMESPACE ios::nocreate);
#else
		STD_NAMESPACE ifstream input(filename);
#endif
		if (input)
		{
			char c;
			unsigned int xsize, ysize;
			if (input.get(c) && (c == 'P') && input.get(c) && (c == '1'))
			{
				/* still need to add code for skipping comments in PBM file */
				input >> xsize;
				input >> ysize;
				if ((xpos + xsize <= width) && (ypos + ysize <= height))
				{
					unsigned int value;
					Uint16 *p = pixel + (ypos * width) + xpos;
					for (unsigned long ys = 0; ys < ysize; ys++)
					{
						for (unsigned long xs = 0; xs < xsize; xs++)
						{
							while (input.get(c) && !isdigit(OFstatic_cast(unsigned char, c)));  // skip non-numeric chars
							input.putback(c);
							input >> value;
							if (value)
								*p = gray;
							p++;
						}
						p += (width - xsize);
					}
					return 1;
				}
				else
					;// OFLOG_ERROR(dcmpsprtLogger, "invalid position for overlay PBM file '" << filename);
			}
			else
				;// OFLOG_ERROR(dcmpsprtLogger, "overlay PBM file '" << filename << "' has no magic number P1");
		}
		else
			;// OFLOG_ERROR(dcmpsprtLogger, "can't open overlay PBM file '" << filename << "'");
	}
	return 0;
}

int CUniDcmPsPrt::CreateStoredPrint(CStringA strFolderPath, CStringA strCfgFilePath, CProgressCtrl* pProg, CStatic* pSt)
{
	const char *              opt_printerID = NULL;             /* printer ID */
	const char *              opt_cfgName = NULL;               /* config read file name */
	DVPSFilmOrientation       opt_filmorientation	= DVPSF_default;
	DVPSTrimMode              opt_trim				= DVPSH_default;
	DVPSDecimateCropBehaviour opt_decimate			= DVPSI_default;
	OFCmdUnsignedInt          opt_columns = 1;
	OFCmdUnsignedInt          opt_rows = 1;
	OFCmdUnsignedInt          opt_copies = 0;
	OFCmdUnsignedInt          opt_ovl_graylevel = 4095;
	const char *              opt_filmsize = NULL;
	const char *              opt_magnification = NULL;
	const char *              opt_smoothing = NULL;
	const char *              opt_configuration = NULL;
	const char *              opt_img_polarity = NULL;
	const char *              opt_img_request_size = NULL;
	const char *              opt_img_magnification = NULL;
	const char *              opt_img_smoothing = NULL;
	const char *              opt_img_configuration = NULL;
	const char *              opt_resolution = NULL;
	const char *              opt_border = NULL;
	const char *              opt_emptyimage = NULL;
	const char *              opt_maxdensity = NULL;
	const char *              opt_mindensity = NULL;
	const char *              opt_plutname = NULL;
	OFList<const char *>      opt_filenames;
	int                       opt_LUTshape = 0; // 0=use SCP default, 1=IDENTITY, 2=LIN OD.
	OFBool                    opt_inverse_plut = OFFalse;
	OFBool                    opt_spool = OFFalse;
	const char *              opt_mediumtype = NULL;
	const char *              opt_destination = NULL;
	const char *              opt_sessionlabel = NULL;
	const char *              opt_priority = NULL;
	const char *              opt_ownerID = NULL;

	OFBool                    opt_annotation = OFFalse;
	OFBool                    opt_annotationDatetime = OFTrue;
	OFBool                    opt_annotationPrinter = OFTrue;
	OFBool                    opt_annotationIllumination = OFTrue;
	const char *              opt_annotationString = NULL;

	OFCmdUnsignedInt          opt_illumination = (OFCmdUnsignedInt)-1;
	OFCmdUnsignedInt          opt_reflection = (OFCmdUnsignedInt)-1;

	OFList<OFString> inputFiles;
	if (pSt != NULL)
		pSt->SetWindowTextW(L"Setting options");

	if (m_strFilmOrientation == L"PORTRAIT")
	{
		opt_filmorientation = DVPSF_portrait;
	}
	else if (m_strFilmOrientation == L"LANDSCAPE")
	{
		opt_filmorientation = DVPSF_landscape;
	}
	else
		opt_filmorientation = DVPSF_default;

	if (m_strTrimMode == L"T")
	{
		opt_trim = DVPSH_trim_on;
	}
	else if (m_strTrimMode == L"F")
	{
		opt_trim = DVPSH_trim_off;
	}
	else
		opt_trim = DVPSH_default;

	if (m_strDecimate == L"T")
	{
		opt_decimate = DVPSI_decimate;
	}
	if (m_strCrop == L"T")
	{
		opt_decimate == DVPSI_crop;
	}
	if (m_strResqFail == L"T")
	{
		opt_decimate = DVPSI_fail;
	}
	if (m_strDefaultRequest == L"T")
	{
		opt_decimate = DVPSI_default;
	}

	opt_LUTshape = 0;
	opt_inverse_plut		= OFFalse;
	opt_spool				= OFFalse;
	opt_annotation			= OFFalse;
	opt_annotationDatetime	= OFFalse;

	opt_ovl_graylevel = 4095;
	opt_annotationDatetime	= OFFalse;
	opt_annotationPrinter	= OFFalse;
	opt_annotationIllumination = OFFalse;

	opt_filmsize			= m_strFilmsize;
	opt_magnification		= m_strMagnification;
	opt_smoothing			= m_strSmoothing;
	opt_configuration		= m_strConfiguration;
	opt_resolution			= m_strResolution;
	opt_border				= m_strBorder;
	opt_emptyimage			= m_strEmptyImage;
	opt_maxdensity			= m_strMaxDensity;
	opt_mindensity			= m_strMinDensity;
	opt_cfgName				= strCfgFilePath;
	opt_printerID			= m_strPrinterID;
	opt_img_polarity		= m_strImgPolarity;
	opt_img_request_size	= m_strImgRequestSize;
	opt_img_magnification	= m_strImgMagnification;
	opt_img_smoothing		= m_strImgSmoothing;
	opt_img_configuration	= m_strImgConfiguration;

	/* film session options */
	opt_mediumtype			= m_strMediumType;
	opt_illumination; // not set
	opt_reflection;	
	opt_destination;

	opt_priority	= m_strPriority;
	opt_copies		= m_nCopies;
	opt_columns		= m_nCol;
	opt_rows		= m_nRow;

	OFString paramString;
	paramString = strFolderPath;
	// search directory recursively (if required)
	if (OFStandard::dirExists(paramString))
	{
		OFStandard::searchDirectoryRecursively(paramString, inputFiles, "*.dcm", "" , false);
	}

	OFListIterator(OFString) iter = inputFiles.begin();
	OFListIterator(OFString) iter_last = inputFiles.end();
	while (iter != iter_last)
	{
		//OFString str = (*iter).c_str();
		const char* str = (*iter).c_str();
		opt_filenames.push_back(str);
		opt_filenames.push_back(NULL);
		++iter;
	}
	opt_cfgName = strCfgFilePath;
	/* print resource identifier */
	if (opt_cfgName)
	{
		FILE *cfgfile = fopen(opt_cfgName, "rb");
		if (cfgfile) fclose(cfgfile); else
		{
			//OFLOG_FATAL(dcmpsprtLogger, "can't open configuration file '" << opt_cfgName << "'");
			return 10;
		}
	}
	DVInterface dvi(opt_cfgName);

	if (opt_printerID && (EC_Normal != dvi.setCurrentPrinter(opt_printerID)))
		;//	OFLOG_WARN(dcmpsprtLogger, "unable to select printer '" << opt_printerID << "', ignoring.");

	/* dump printer characteristics if requested */
	const char *currentPrinter = dvi.getCurrentPrinter();

	if ((opt_img_request_size) && (!dvi.getTargetPrinterSupportsRequestedImageSize(opt_printerID)))
		;// OFLOG_WARN(dcmpsprtLogger, "printer does not support requested image size");

	if (EC_Normal != dvi.getPrintHandler().setImageDisplayFormat(opt_columns, opt_rows))
		;
	if ((opt_filmsize) && (EC_Normal != dvi.getPrintHandler().setFilmSizeID(opt_filmsize)))
		;
	if ((opt_magnification) && (EC_Normal != dvi.getPrintHandler().setMagnificationType(opt_magnification)))
		;
	if ((opt_smoothing) && (EC_Normal != dvi.getPrintHandler().setSmoothingType(opt_smoothing)))
		;
	if ((opt_configuration) && (EC_Normal != dvi.getPrintHandler().setConfigurationInformation(opt_configuration)))
		;
	if ((opt_resolution) && (EC_Normal != dvi.getPrintHandler().setResolutionID(opt_resolution)))
		;
	if ((opt_border) && (EC_Normal != dvi.getPrintHandler().setBorderDensity(opt_border)))
		;
	if ((opt_emptyimage) && (EC_Normal != dvi.getPrintHandler().setEmtpyImageDensity(opt_emptyimage)))
		;
	if ((opt_maxdensity) && (EC_Normal != dvi.getPrintHandler().setMaxDensity(opt_maxdensity)))
		;
	if ((opt_mindensity) && (EC_Normal != dvi.getPrintHandler().setMinDensity(opt_mindensity)))
		;
	if (EC_Normal != dvi.getPrintHandler().setFilmOrientation(opt_filmorientation))
		;
	if (EC_Normal != dvi.getPrintHandler().setTrim(opt_trim))
		;
	if (EC_Normal != dvi.getPrintHandler().setRequestedDecimateCropBehaviour(opt_decimate))
		;
	if ((opt_illumination != (OFCmdUnsignedInt)-1) && (EC_Normal != dvi.getPrintHandler().setPrintIllumination((Uint16)opt_illumination)))
		;
	if ((opt_reflection != (OFCmdUnsignedInt)-1) && (EC_Normal != dvi.getPrintHandler().setPrintReflectedAmbientLight((Uint16)opt_reflection)))
		;

	if ((opt_copies > 0) && (EC_Normal != dvi.setPrinterNumberOfCopies(opt_copies)))
		;
	if ((opt_mediumtype) && (EC_Normal != dvi.setPrinterMediumType(opt_mediumtype)))
		;
	if ((opt_destination) && (EC_Normal != dvi.setPrinterFilmDestination(opt_destination)))
		;
	if ((opt_sessionlabel) && (EC_Normal != dvi.setPrinterFilmSessionLabel(opt_sessionlabel)))
		;
	if ((opt_priority) && (EC_Normal != dvi.setPrinterPriority(opt_priority)))
		;
	if ((opt_ownerID) && (EC_Normal != dvi.setPrinterOwnerID(opt_ownerID)))
		;
	if ((opt_spool) && (EC_Normal != dvi.startPrintSpooler()))
		;

	OFListIterator(const char *) first = opt_filenames.begin();
	OFListIterator(const char *) last = opt_filenames.end();
	const char *currentImage = NULL;
	const char *currentPState = NULL;
	OFCondition status = EC_Normal;
	void *pixelData = NULL;
	unsigned long width = 0;
	unsigned long height = 0;
	unsigned long bitmapSize = 0;
	double pixelAspectRatio;
	
	if (pSt != NULL)
		pSt->SetWindowTextW(L"Load and create grayscale image");
	
	while ((EC_Normal == status) && (first != last))
	{
		currentImage = *first;
		//currentImage = (*first).c_str();
		++first;
		if (first != last)
		{
			currentPState = *first;
			++first;
			if (currentPState)
			{
				//OFLOG_INFO(dcmpsprtLogger, "loading image file '" << currentImage << "' with presentation state '" << currentPState << "'");
				status = dvi.loadPState(currentPState, currentImage);
				if (EC_Normal != status)
				{
					//OFLOG_FATAL(dcmpsprtLogger, "loading image file '" << currentImage << "' with presentation state '" << currentPState << "' failed.");
					return 10;
				}
			}
			else
			{
				//OFLOG_INFO(dcmpsprtLogger, "loading image file '" << currentImage << "'");
				status = dvi.loadImage(currentImage);
				if (EC_Normal != status)
				{
					//OFLOG_FATAL(dcmpsprtLogger, "loading image file '" << currentImage << "' failed.");
					return 10;
				}
			}

			if (opt_plutname)
			{
				if (EC_Normal != dvi.selectDisplayPresentationLUT(opt_plutname))
					;	//OFLOG_WARN(dcmpsprtLogger, "cannot set requested presentation LUT '" << opt_plutname << "', ignoring.");
			}
			else {
				// in the case of a Presentation LUT Shape, we set the shape inside
				// the GSPS object to default (corresponding to IDENTITY for MONOCHROME2
				// and INVERSE for MONOCHROME1). This will leave our image data unaltered.
				// The LIN OD shape is only activated in the print handler, not the GSPS.
				if ((opt_LUTshape == 1) || (opt_LUTshape == 2))
				{
					if (dvi.getCurrentPState().setDefaultPresentationLUTShape().bad())
						;	//OFLOG_WARN(dcmpsprtLogger, "cannot set presentation LUT shape, ignoring.");

					if (opt_LUTshape == 2)
					{
						if (dvi.getPrintHandler().setPresentationLUTShape(DVPSP_lin_od).bad())
							;//	OFLOG_WARN(dcmpsprtLogger, "cannot set LIN OD presentation LUT shape, ignoring.");
					}
				}
			}

			// save grayscale hardcopy image.
			bitmapSize = dvi.getCurrentPState().getPrintBitmapSize();
			pixelData = new char[bitmapSize];
			if (pixelData)
			{
				if (EC_Normal != dvi.getCurrentPState().getPrintBitmapWidthHeight(width, height))
				{
					//OFLOG_FATAL(dcmpsprtLogger, "can't determine bitmap size");
					return 10;
				}
				if (EC_Normal != dvi.getCurrentPState().getPrintBitmap(pixelData, bitmapSize, opt_inverse_plut))
				{
					//OFLOG_FATAL(dcmpsprtLogger, "can't create print bitmap");
					return 10;
				}
				pixelAspectRatio = dvi.getCurrentPState().getPrintBitmapPixelAspectRatio();

				//OFLOG_INFO(dcmpsprtLogger, "writing DICOM grayscale hardcopy image to database.");
				if (EC_Normal != dvi.saveHardcopyGrayscaleImage(pixelData, width, height, pixelAspectRatio))
				{
					//OFLOG_FATAL(dcmpsprtLogger, "error during creation of DICOM grayscale hardcopy image file");
					return 10;
				}

				delete[] OFstatic_cast(char *, pixelData);
			}
			else {
				//OFLOG_FATAL(dcmpsprtLogger, "out of memory error: cannot allocate print bitmap");
				return 10;
			}
		}
		else {
			//OFLOG_FATAL(dcmpsprtLogger, "internal error - odd number of filenames");
			return 10;
		}
	}
	if (pSt != NULL)
		pSt->SetWindowTextW(L"Create stored print file");
	// set annotations
	if (status == EC_Normal)
	{
		if (opt_annotation)
		{
			if (dvi.getTargetPrinterSupportsAnnotation(currentPrinter))
			{
				dvi.setActiveAnnotation(OFTrue);
				dvi.setPrependDateTime(opt_annotationDatetime);
				dvi.setPrependPrinterName(opt_annotationPrinter);
				dvi.setPrependLighting(opt_annotationIllumination);
				dvi.setAnnotationText(opt_annotationString);
			}
			else {
				//OFLOG_WARN(dcmpsprtLogger, "printer '" << currentPrinter << "' does not support annotations, ignoring.");
				dvi.setActiveAnnotation(OFFalse);
			}
		}
		else {
			dvi.setActiveAnnotation(OFFalse);
		}
	}

	if (status == EC_Normal)
	{
		size_t numImages = dvi.getPrintHandler().getNumberOfImages();
		for (size_t i = 0; i<numImages; i++)
		{
			if ((opt_img_polarity) && (EC_Normal != dvi.getPrintHandler().setImagePolarity(i, opt_img_polarity)));
				//OFLOG_WARN(dcmpsprtLogger, "cannot set polarity for image #" << i + 1 << " (of " << numImages << ") to '" << opt_img_polarity << "', ignoring.");
			if ((opt_img_request_size) && (EC_Normal != dvi.getPrintHandler().setImageRequestedSize(i, opt_img_request_size)));
					//OFLOG_WARN(dcmpsprtLogger, "cannot set requested size for image #" << i + 1 << " (of " << numImages << ") to '" << opt_img_request_size << "', ignoring.");
			if ((opt_img_magnification) && (EC_Normal != dvi.getPrintHandler().setImageMagnificationType(i, opt_img_magnification)));
						//OFLOG_WARN(dcmpsprtLogger, "cannot set magnification type for image #" << i + 1 << " (of " << numImages << ") to '" << opt_img_magnification << "', ignoring.");
			if ((opt_img_smoothing) && (EC_Normal != dvi.getPrintHandler().setImageSmoothingType(i, opt_img_smoothing)));
							//OFLOG_WARN(dcmpsprtLogger, "cannot set smoothing type for image #" << i + 1 << " (of " << numImages << ") to '" << opt_img_smoothing << "', ignoring.");
			if ((opt_img_configuration) && (EC_Normal != dvi.getPrintHandler().setImageConfigurationInformation(i, opt_img_configuration)));
			//	OFLOG_WARN(dcmpsprtLogger, "cannot set configuration information for image #" << i + 1 << " (of " << numImages << ") to '" << opt_img_configuration << "', ignoring.");
		}
		if ((numImages > 0) && (!opt_spool))
		{
			// no need to do this manually if we are spooling - spoolPrintJob() will do this anyway.
			//OFLOG_WARN(dcmpsprtLogger, "writing DICOM stored print object to database.");
			if (EC_Normal != dvi.saveStoredPrint(dvi.getTargetPrinterSupportsRequestedImageSize(opt_printerID)))
			{
			//	OFLOG_ERROR(dcmpsprtLogger, "error during creation of DICOM stored print object");
			}
		}
	}
	
	// DICOM Print Request Routine //////////////////////////////////////////////////////////////////////////////////
	CString strPath;
	strPath = strFolderPath + "\\StoredPrint";
	strPath = GetStoredPrintPath(strPath);
	if (strPath.GetLength() > 0)
	{
		CStringA strPathA;
		strPathA = strPath;
		ProcessStoredPrint(strPathA, strCfgFilePath, pProg, pSt);
	}

	// DICOM Print Request Routine //////////////////////////////////////////////////////////////////////////////////

#ifdef DEBUG
	//dcmDataDict.clear();  /* useful for debugging with dmalloc */
#endif
	return (status != EC_Normal);
}

int CUniDcmPsPrt::ProcessStoredPrint(CStringA strStoredPrintPath, CStringA strCfgFilePath, CProgressCtrl* pProg, CStatic* pSt)
{
	//m_UniDcmPrSCU.opt_spoolMode = OFFalse;             /* default: file print mode */
	//m_UniDcmPrSCU.opt_noPrint = OFFalse;
	//m_UniDcmPrSCU.opt_sessionPrint = OFFalse;             /* Basic Film Session N-ACTION? */
	m_UniDcmPrSCU.opt_Monochrome1 = OFFalse;             /* send images in MONOCHROME 1? */
	//m_UniDcmPrSCU.opt_cfgName = NULL;                /* config file name */
	//m_UniDcmPrSCU.opt_printer = NULL;                /* printer name */

	m_UniDcmPrSCU.opt_mediumtype = NULL;
	//m_UniDcmPrSCU.opt_destination = NULL;
	//m_UniDcmPrSCU.opt_sessionlabel = NULL;
	m_UniDcmPrSCU.opt_priority = NULL;
	if (m_strPriority.GetLength() > 0)
		m_UniDcmPrSCU.opt_priority = m_strPriority.GetBuffer();
	//m_UniDcmPrSCU.opt_ownerID = NULL;
	//m_UniDcmPrSCU.opt_spoolPrefix = NULL;
	m_UniDcmPrSCU.opt_sleep = (OFCmdUnsignedInt)1;
	//m_UniDcmPrSCU.opt_copies = (OFCmdUnsignedInt)1;
	m_UniDcmPrSCU.opt_copies = (OFCmdUnsignedInt)m_nCopies;
	m_UniDcmPrSCU.opt_printer = m_strPrinterID;
	m_UniDcmPrSCU.DcmPrint(strCfgFilePath, strStoredPrintPath, pProg, pSt);

	return 0;
}

CString CUniDcmPsPrt::GetStoredPrintPath(CString strFolder)
{
	HANDLE hFindFile/*,hFindFile2*/;
	WIN32_FIND_DATA stFindFileBuf/*,stFindFileBuf2*/;
	CString strWildCardDirName = _T("\\*.*"), strStoredPrint;

	hFindFile = FindFirstFile(strFolder + strWildCardDirName, &stFindFileBuf);

	if (hFindFile != INVALID_HANDLE_VALUE)
	{
		do{
			CString strFileName = stFindFileBuf.cFileName;
			if (!(strFileName.Compare(_T(".")) == 0) && !(strFileName.Compare(_T("..")) == 0))
			{
				if (!(stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY))
				{
					CString strTemp, strTemp1;
					strTemp = stFindFileBuf.cFileName;
					strTemp.MakeUpper();
					if (strTemp.Find(L"SP") > -1)
					{
						strStoredPrint = strFolder + _T("\\") + stFindFileBuf.cFileName;
						return strStoredPrint;
					}
				}
			}
		} while (FindNextFile(hFindFile, &stFindFileBuf));
		FindClose(hFindFile);
	}
	return strStoredPrint;	
}

void CUniDcmPsPrt::Initialize()
{
	m_bAnnot = FALSE;
	m_bAnnotDateTime = FALSE;
	m_bAnnotPrinter = FALSE;
	m_bAnnotIllumination = FALSE;
	m_bInversePlut = FALSE;
	m_bSpool = FALSE;

	m_nCol = 1;
	m_nRow = 1;
	m_nCopies = 1;
	m_nOvlGrayLevel = 4095;
	m_nLUTshape = 0;

	m_strPrinterID.Empty();
	m_strcfgName.Empty();
	m_strFilmOrientation.Empty();
	m_strTrimMode.Empty();
	m_strDecimate.Empty(), m_strCrop.Empty(), m_strResqFail.Empty(), m_strDefaultRequest.Empty();

	m_strFilmsize.Empty();
	m_strMagnification.Empty();
	m_strSmoothing.Empty();
	m_strConfiguration.Empty();
	m_strImgPolarity.Empty();
	m_strImgRequestSize.Empty();
	m_strImgMagnification.Empty();
	m_strImgSmoothing.Empty();
	m_strImgConfiguration.Empty();
	m_strResolution.Empty();
	m_strBorder.Empty();
	m_strEmptyImage.Empty();
	m_strMaxDensity.Empty();
	m_strMinDensity.Empty();
	m_strPlutname.Empty();
	m_strFolderPath.Empty();
	m_strMediumType.Empty();
	m_strDestination.Empty();
	m_strSessionLabel.Empty();
	m_strPriority.Empty();
	m_strOwnerID.Empty();

	m_strAnnotString.Empty();
	m_arrPrintFolderPath.RemoveAll();
}

void CUniDcmPsPrt::Clean()
{
	m_bAnnot = FALSE;
	m_bAnnotDateTime = FALSE;
	m_bAnnotPrinter = FALSE;
	m_bAnnotIllumination = FALSE;
	m_bInversePlut = FALSE;
	m_bSpool = FALSE;

	m_nCol = 1;
	m_nRow = 1;
	m_nCopies = 1;
	m_nOvlGrayLevel = 4095;
	m_nLUTshape = 0;

	m_strPrinterID.Empty();
	m_strcfgName.Empty();
	m_strFilmOrientation.Empty();
	m_strTrimMode.Empty();
	m_strDecimate.Empty(), m_strCrop.Empty(), m_strResqFail.Empty(), m_strDefaultRequest.Empty();

	m_strFilmsize.Empty();
	m_strMagnification.Empty();
	m_strSmoothing.Empty();
	m_strConfiguration.Empty();
	m_strImgPolarity.Empty();
	m_strImgRequestSize.Empty();
	m_strImgMagnification.Empty();
	m_strImgSmoothing.Empty();
	m_strImgConfiguration.Empty();
	m_strResolution.Empty();
	m_strBorder.Empty();
	m_strEmptyImage.Empty();
	m_strMaxDensity.Empty();
	m_strMinDensity.Empty();
	m_strPlutname.Empty();
	m_strFolderPath.Empty();
	m_strMediumType.Empty();
	m_strDestination.Empty();
	m_strSessionLabel.Empty();
	m_strPriority.Empty();
	m_strOwnerID.Empty();

	m_strAnnotString.Empty();
	m_arrPrintFolderPath.RemoveAll();
}