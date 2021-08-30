#pragma once
using namespace std;

class CDcmElement : public CObject
{
public:
	CDcmElement();
	virtual ~CDcmElement();
	UINT uGTag;
	UINT uETag;
	UINT uVM;
	UINT uLength;
	UINT uElementType;
	CString strGTag;
	CString strETag;
	CString strTag;
	CString strVR;
	CString strValue;
	CString strTagName;
	CString strVM;
	CString strLength;
	enum ElementType {
		NE = 0, // normal element
		SE = 1, // sequence elemennt
		IT = 2, // item of sequence
		IE = 3, // elemennt of item
	};
	CString GenStrTag();
	void Clear();
};

class CGeneralDcmInfo
{
public:
	CGeneralDcmInfo() {
		m_nBitsAllocated = 0;
		m_nBytesPerPixel = 0;
		m_nBitsStored = 0;

		m_bPixelPadingVaule = 0;
		m_nPixelRep = 0;
		m_nMinPixel = 0;
		m_nMaxPixel = 0;
		m_nImageWidth = 0;
		m_nImageHeight = 0;
		m_nPlanarConfiguration = 0;
		m_nSamplePerPixel = 0;

		m_fRescaleSlop = 0;
		m_nRescaleIntercept = 0;

		m_nWindowCenter = 0;
		m_nWindowWidth = 0;
		m_nHighBit = 0;

		m_uSeriesNumber = 0;
		m_uAcquisitionNumber = 0;
		m_uImageNo = 0;
		m_uNoOfMultiFrame = 0;

		m_fImagePosition[3];			ZeroMemory(m_fImagePosition, sizeof(m_fImagePosition));
		m_fImageOrientationRow[3];		ZeroMemory(m_fImageOrientationRow, sizeof(m_fImageOrientationRow));
		m_fImageOrientationColumn[3];	ZeroMemory(m_fImageOrientationColumn, sizeof(m_fImageOrientationColumn));
		m_fSliceThickness = 0;
		m_fSpacingBetweenSlices = 0;
		m_fInversionTime = 0;
		m_fRepetitionTime = 0;
		m_fEchoTime = 0;
		m_fKVP = 0;
		m_nAcquisitionMatrix[3];		ZeroMemory(m_nAcquisitionMatrix, sizeof(m_nAcquisitionMatrix));

		m_nDiameter = 0;
		m_nPhaseFov = 0;
		m_nFOV = 0;

		m_nMAS = 0;
		m_fRealPixelXSpacing = 0;
		m_fRealPixelYSpacing = 0;
		m_fImagerPixelXSpacing = 0;
		m_fImagerPixelYSpacing = 0;
		m_nPixelDataLength = 0;
		m_nPixelAspectRatioHeight;
		m_nPixelAspectRatioWidth;
		m_fFrameTime = 0;
		m_fFrameDelay = 0;
	};
	~CGeneralDcmInfo() {};
	CString m_strFileFullPath;
	// added
	CString	m_strSeriesDate;
	CString m_strSeriesTime;
	CString m_strSeriesDescription;

	// meta elements
	CString m_strMediaStorageSOPClassUID;		// 0002,0002
	CString m_strMediaStorageSOPInstanceUID;	// 0002,0003
	CString m_strTransferSyntaxUID;				// 0002,0010
	CString m_strImplementationClassUID;		// 0002,0012
	CString m_strImplementationVersionName;		// 0002,0013
	CString m_strSourceAETitle;					// 0002,0016
	CString m_strSendingAETitle;				// 0002,0017
	CString m_strReceivingAETitle;				// 0002,0018
	CString m_strPrivateInformationCreatorUID;	// 0002,0100
	CString m_strPrivateInformation;			// 0002,0102

												// data elements
	CString m_strPatientName;			// UNI_DCM_PATIENTS_NAME   replace '^' to ' ' and makeUpper()
	CString m_strPatientID;				// UNI_DCM_PATIENT_ID
	CString m_strStudyDate;				// UNI_DCM_STUDY_DATE, Format("%s-%s-%s",strStudyDate.Left(4),strStudyDate.Mid(4,2),strStudyDate.Right(2));
	CString m_strModality;				// UNI_DCM_MODALITY
	CString m_strStudyID;				// UNI_DCM_STUDY_ID
	CString m_strAccessionNo;			// UNI_DCM_ACCESSION_NUMBER
	CString m_strAge;					// UNI_DCM_PATIENTS_AGE
	CString m_strPatientBirthDate;		// UNI_DCM_PATIENTS_BIRTH_DATE
	CString m_strSex;					// UNI_DCM_PATIENTS_SEX
	CString m_strStudyDescription;		// UNI_DCM_STUDY_DESCRIPTION
	CString m_strBodypartExamined;		// UNI_DCM_BODY_PART_EXAMINED

	CString m_strSpecificCharacterSet;	//	
	CString m_strImageType;				// 

	CString m_strSopClassUID;				// UNI_DCM_SOP_CLASS_UID
	CString m_strStudyInstanceUID;		// UNI_DCM_STUDY_INSTANCE_UID
	CString m_strSeriesInstanceUID;		// UNI_DCM_SERIES_INSTANCE_UID
	CString m_strSOPInstanceUID;		// UNI_DCM_SOP_INSTANCE_UID
	CString m_strFrameOfReferenceUID;	// UNI_DCM_FRAME_OF_REFERENCE_UID

	CString m_strStudyTime;		// UNI_DCM_STUDY_TIME, m_strStudyTime.Format("%s00", strStudyTime);
	CString m_strStudyComment;	// UNI_DCM_STUDY_COMMENTS
								//INT m_nPhotoInterp;			// UNI_DCM_PHOTOMETRIC_INTERPRETATION
	CString m_strPhotoInterp;
	INT m_nBitsAllocated;		// UNI_DCM_BITS_ALLOCATED
	INT m_nBytesPerPixel;		// UNI_DCM_SAMPLES_PER_PIXEL
	INT m_nBitsStored;			// UNI_DCM_BITS_STORED

	BOOL m_bPixelPadingVaule;	// UNI_DCM_PIXEL_PADDING_VALUE
	INT m_nPixelRep;			// UNI_DCM_PIXEL_REPRESENTATION
	INT m_nMinPixel;			// UNI_DCM_SMALLEST_IMAGE_PIXEL_VALUE
	INT m_nMaxPixel;			// UNI_DCM_LARGEST_IMAGE_PIXEL_VALUE
	INT m_nImageWidth;			// UNI_DCM_COLUMNS
	INT m_nImageHeight;			// UNI_DCM_ROWS
	INT m_nPlanarConfiguration;	// UNI_DCM_PLANAR_CONFIGURATION
	INT m_nSamplePerPixel;

	FLOAT m_fRescaleSlop;		// UNI_DCM_RESCALE_SLOPE
	INT m_nRescaleIntercept;	// UNI_DCM_RESCALE_INTERCEPT

	INT m_nWindowCenter;		// UNI_DCM_WINDOW_CENTER
	INT m_nWindowWidth;			// UNI_DCM_WINDOW_WIDTH
	INT m_nHighBit;				// UNI_DCM_HIGH_BIT
								// lookup table, presentation state

	CString m_strInstitutionName;	// UNI_DCM_INSTITUTION_NAME
	UINT	m_uSeriesNumber;		// UNI_DCM_SERIES_NUMBER
	UINT	m_uAcquisitionNumber;	// UNI_DCM_ACQUISITION_NUMBER
	UINT	m_uImageNo;				// UNI_DCM_IMAGE_NUMBER
	UINT	m_uNoOfMultiFrame;		// UNI_DCM_NUMBER_OF_FRAMES

									// Masking Module

	CString m_strPatientOrientation; // UNI_DCM_PATIENT_ORIENTATION, 0x00200020 need to split into 3 float values, char m_cRight, m_cBottom; // Patient Orientation


	CString m_strImagePositionPatient;// UNI_DCM_IMAGE_POSITION_PATIENT,  0x00200032, image position need to split into 3 float values, ex) m_fImagePosition[3]
	CString m_strImageOrientationPatient;	//UNI_DCM_IMAGE_ORIENTATION_PATIENT, 0x00200037, image orientation need to split into 3 float values, ex) m_fImageOrientation[3]
	float m_fImagePosition[3];
	float m_fImageOrientationRow[3];
	float m_fImageOrientationColumn[3];

	FLOAT m_fSliceThickness; //UNI_DCM_SLICE_THICKNESS
	FLOAT m_fSpacingBetweenSlices; // UNI_DCM_SPACING_BETWEEN_SLICES
	FLOAT m_fInversionTime;// UNI_DCM_INVERSION_TIME
	FLOAT m_fRepetitionTime;// UNI_DCM_REPETITION_TIME
	FLOAT m_fEchoTime; // UNI_DCM_ECHO_TIME
	FLOAT m_fKVP;// UNI_DCM_KVP

	CString m_strImageTime; // 1.UNI_DCM_IMAGE_TIME or 2.UNI_DCM_ACQUISITION_TIME
	CString m_strImageDate; // 1.UNI_DCM_IMAGE_DATE or 2.UNI_DCM_ACQUISITION_DATE
	CString m_strScanningSequence; // UNI_DCM_SCANNING_SEQUENCE
	CString m_strSequenceName;	// UNI_DCM_SEQUENCE_NAME
	CString m_strReceivingCoil; // UNI_DCM_RECEIVING_COIL
	INT m_nAcquisitionMatrix[3];//UNI_DCM_ACQUISITION_MATRIX

	int m_nDiameter; // UNI_DCM_PERCENT_PHASE_FIELD_OF_VIEW
	int m_nPhaseFov; // UNI_DCM_RECONSTRUCTION_DIAMETER
	int m_nFOV; //  = nDiameter * 10000 + nPhaseFov;

	int m_nMAS; // UNI_DCM_X_RAY_TUBE_CURRENT

				// UNI_DCM_PIXEL_SPACING, Check the pixel spacing is not different or something
	FLOAT m_fRealPixelXSpacing;
	FLOAT m_fRealPixelYSpacing;

	// UNI_DCM_IMAGER_PIXEL_SPACING, use if pixel spacing is zero.
	FLOAT m_fImagerPixelXSpacing;
	FLOAT m_fImagerPixelYSpacing;

	INT m_nPixelDataLength; // pImage->m_nImageWidth * pImage->m_nImageHeight * pImage->m_nBytesPerPixel;

							// Region
							// Curve
							// DICOM Overlay
							// 사용해야 할지 모르겠음..
	INT m_nPixelAspectRatioHeight;// UNI_DCM_PIXEL_ASPECT_RATIO
	INT m_nPixelAspectRatioWidth;// UNI_DCM_PIXEL_ASPECT_RATIO

	FLOAT m_fFrameTime; // UNI_DCM_FRAME_TIME
	FLOAT m_fFrameDelay; // UNI_DCM_FRAME_DELAY

	CString m_strLossyImageCompression; // UNI_DCM_LOSSY_IMAGE_COMPRESSION
	CString m_strLossyImageCompressionRatio; // UNI_DCM_LOSSY_IMAGE_COMPRESSION_RATIO

	CString m_strManufacturer;
	CString m_strManufacturerModelName;
};

class CUniDcmHeader
{
public:
	CUniDcmHeader();
	~CUniDcmHeader();

	BOOL GetAllHeaderInfoFromFile(CString strFileRead /*Full Path*/, CObList* pElementList /*must be CDcmElement*/);
	//BOOL GetGeneralHeaderInfo(CString strFileRead /* Full Path*/, CGeneralDcmInfo* pGeneralDcmInfo = NULL);
	BOOL GetGeneralHeaderInfo(CString strFileRead /* Full Path*/, CGeneralDcmInfo* pGeneralDcmInfo = NULL, BOOL bNew = FALSE);
	BOOL GetGeneralHeaderInfo(DcmFileFormat* pDcmFileFormat, CGeneralDcmInfo* pGeneralDcmInfo = NULL);
	BOOL GetGeneralHeaderInfoN(DcmFileFormat* pDcmFileFormat, CGeneralDcmInfo* pGeneralDcmInfo = NULL);

	BOOL GetHeaderInfo(CString strFileRead, UINT uTag, CDcmElement* pElement = NULL);
	BOOL GetHeaderInfo(DcmFileFormat* pDcmFileFormat, UINT uTag, CDcmElement* pDcmElement = NULL);

	BOOL GetHeaderInfo(CString strFileRead, DcmTagKey& dcmTag, CDcmElement* pElement = NULL);
	BOOL GetHeaderInfo(DcmFileFormat* pDcmFileFormat, DcmTagKey& dcmTag, CDcmElement* pDcmElement = NULL);

	BOOL GetHeaderInfo(DcmDataset* pDcmData, DcmTagKey& dcmTag, CDcmElement* pDcmElement = NULL);
	BOOL GetHeaderInfo(DcmDataset* pDcmData, UINT uTag, CDcmElement* pDcmElement = NULL);

	BOOL GetSeqInfo(DcmFileFormat* pDcmFileFormat, UINT uTag, CObList* pElementList = NULL);

	BOOL ReplaceHeaderInfo(DcmFileFormat* pDcmFileFormat, UINT uTag, CString strValue, bool bReplace = TRUE);

	void SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, CString strValue);
	void SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, int nValue);

	BOOL EditPatientInformation(CString strFilename, int nSeriesNo, CString strPName, CString strPID, CString strACN, CString strBDate, CString strAge, CString strSex, CString strBodyPart, CString strStudyDesc, CString strStudyInstanceUID, CString strSeriesInstanceUID, CString strSOPInstanceUID);
};

