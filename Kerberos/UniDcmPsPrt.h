#pragma once
#include "UniDcmPrSCU.h"

class CUniDcmPsPrt
{
public:
	CStringA m_strPrinterID;
	//const char *              opt_cfgName = NULL;               /* config read file name */
	CStringA m_strcfgName;
	//DVPSFilmOrientation       opt_filmorientation = DVPSF_default;
	CStringA m_strFilmOrientation;
	//DVPSTrimMode              opt_trim = DVPSH_default;
	CStringA m_strTrimMode;
	//DVPSDecimateCropBehaviour opt_decimate = DVPSI_default;
	CStringA m_strDecimate, m_strCrop, m_strResqFail, m_strDefaultRequest;
	//OFCmdUnsignedInt          opt_columns = 1;
	int m_nCol;
	//OFCmdUnsignedInt          opt_rows = 1;
	int m_nRow;
	//OFCmdUnsignedInt          opt_copies = 0;
	int m_nCopies;
	//OFCmdUnsignedInt          opt_ovl_graylevel = 4095;
	int m_nOvlGrayLevel;
	//const char *              opt_filmsize = NULL;
	CStringA m_strFilmsize;
	//const char *              opt_magnification = NULL;
	CStringA m_strMagnification;
	//const char *              opt_smoothing = NULL;
	CStringA m_strSmoothing;
	//const char *              opt_configuration = NULL;
	CStringA m_strConfiguration;
	//const char *              opt_img_polarity = NULL;
	CStringA m_strImgPolarity;
	//const char *              opt_img_request_size = NULL;
	CStringA m_strImgRequestSize;
	//const char *              opt_img_magnification = NULL;
	CStringA m_strImgMagnification;
	//const char *              opt_img_smoothing = NULL;
	CStringA m_strImgSmoothing;
	//const char *              opt_img_configuration = NULL;
	CStringA m_strImgConfiguration;
	//const char *              opt_resolution = NULL;
	CStringA m_strResolution;
	//const char *              opt_border = NULL;
	CStringA m_strBorder;
	//const char *              opt_emptyimage = NULL;
	CStringA m_strEmptyImage;
	//const char *              opt_maxdensity = NULL;
	CStringA m_strMaxDensity;
	//const char *              opt_mindensity = NULL;
	CStringA m_strMinDensity;
	//const char *              opt_plutname = NULL;
	CStringA m_strPlutname;
	//OFList<const char *>      opt_filenames;
	CStringA m_strFolderPath;
	//int                       opt_LUTshape = 0; // 0=use SCP default, 1=IDENTITY, 2=LIN OD.
	int m_nLUTshape;
	//OFBool                    opt_inverse_plut = OFFalse;
	BOOL m_bInversePlut;
	//OFBool                    opt_spool = OFFalse;
	BOOL m_bSpool;
	//const char *              opt_mediumtype = NULL;
	CStringA m_strMediumType;
	//const char *              opt_destination = NULL;
	CStringA m_strDestination;
	//const char *              opt_sessionlabel = NULL;
	CStringA m_strSessionLabel;
	//const char *              opt_priority = NULL;
	CStringA m_strPriority;
	//const char *              opt_ownerID = NULL;
	CStringA m_strOwnerID;

	//OFBool                    opt_annotation = OFFalse;
	BOOL m_bAnnot;
	//OFBool                    opt_annotationDatetime = OFTrue;
	BOOL m_bAnnotDateTime;
	//OFBool                    opt_annotationPrinter = OFTrue;
	BOOL m_bAnnotPrinter;
	//OFBool                    opt_annotationIllumination = OFTrue;
	BOOL m_bAnnotIllumination;
	//const char *              opt_annotationString = NULL;
	CStringA m_strAnnotString;

	CStringArray m_arrPrintFolderPath;
public:
	CUniDcmPsPrt();
	~CUniDcmPsPrt();

	void Initialize();
	void Clean();

	CUniDcmPrSCU m_UniDcmPrSCU;
	
	int addOverlay(const char *filename, unsigned long xpos, unsigned long ypos, 
		Uint16 *pixel, unsigned long width, unsigned long height, unsigned int gray);

	int CreateStoredPrint(CStringA strFolderPath, CStringA strCfgFilePath, CProgressCtrl* pProg, CStatic* pST);
	int ProcessStoredPrint(CStringA strStoredPrintPath, CStringA strCfgFilePath, CProgressCtrl* pProg, CStatic* pSt);
	CString GetStoredPrintPath(CString strFolder);
};

