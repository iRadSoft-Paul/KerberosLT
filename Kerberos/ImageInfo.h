#pragma once

using namespace cv;
using namespace std;

#define MAX_IMAGE_INFO 65
enum DICOMFILE{
	CharacterSet = 0,
	// Equipment
	// General Equipment C.7.5.1 M
	Manufacturer = 1,
	InstitutionName = 2,
	StationName = 3,
	ManufacturerModelName = 4,

	// Patient C.7.1.1
	PatientName = 5,
	PatientId = 6,
	PatientBirthDate = 7,
	PatientSex = 8,
	PatientAge = 9,

	// Study
	// General Study C.7.2.1
	StudyInstanceUID = 10,
	StudyDate = 11,
	StudyTime = 12,
	ReferringPhysicianName = 13,
	StudyID = 14,
	AccessionNumber = 15,
	StudyDescription = 16,

	// Series
	// General Series C.7.3.1
	Modality = 17,
	SeriesInstanceUID = 18,
	SeriesNumber = 19,
	Laterality = 20,
	SeriesDate = 21,
	SeriesTime = 22,
	PerformingPhysicianName = 23,
	ProtocolName = 24,
	SeriesDescription = 25,
	OperatorsName = 26,
	BodyPartExamined = 27,
	PatientPosition = 28,

	// Image
	// General Image C.7.6.1 M
	SOPClassUID = 29,
	SOPInstanceUID = 30,
	InstanceNumber = 31,
	PatientOrientation = 32,
	ContentDate = 33,
	ContentTime = 34,
	ImageType = 35,
	AcquisitionNumber = 36,
	AcquisitionDate = 37,
	AcquisitionTime = 38,
	ImagesInAcquisition = 39,
	ImageComments = 40,
	LossyImageCompression = 41,
	SamplesPerPixel = 42,
	PhotometricInterpretation = 43,
	Rows = 44,
	Columns = 45,
	BitsAllocated = 46,
	// Image Pixel C.7.6.3 M
	BitsStored = 47,
	HighBit = 48,
	PixelRepresentation = 49,
	//PixelData = ,
	PixelAspectRatio = 50,
	ImageLaterlity = 51,
	//ImageType = ,
	WindowCenter = 52,
	WindowWidth = 53,
	ImagerPixelSpacing = 54,
	PixelSpacing = 55,
	// Detector Info.
	DetectorType = 56,
	DetectorID = 57,
	DetectorMode = 58,
	DateOfLastCalibration = 59,
	TimeOfLastCalibration = 60,
	ExposuresOnDetectorSinceLastCalibration = 61,
	ExposuresOnDetectorSinceManufactured = 62,
	DetectorManufacturerName = 63,
	DetectorManufacturerModelName = 64
};

class CImageInfo
{
public:
	CImageInfo() {
		m_strInfoArray.SetSize(MAX_IMAGE_INFO);
	};
	~CImageInfo() {
		m_strInfoArray.RemoveAll();
	};
	CImageInfo& operator= (CImageInfo& im);

	CStringArray m_strInfoArray;

	CStringA GetA(int nInfo);

	void SetGeneralInfo(
		CString strCharacterSet,
		CString strManufacturer,
		CString strInstitutionName,
		CString strStationName,
		CString strManufacturerModelName
	);
	void SetPatientInfo(
		CString strPatientName,
		CString strPatientId,
		CString strPatientBirthDate,
		CString strPatientSex,
		CString strPatientAge
	);
	void SetStudyInfo(
		CString strStudyInstanceUID,
		CString strStudyDate,
		CString strStudyTime,
		CString strReferringPhysicianName,
		CString strStudyID,
		CString strAccessionNumber,
		CString strStudyDescription
	);
	void SetSeriesInfo(
		CString strModality,
		CString strSeriesInstanceUID,
		CString strSeriesNumber,
		CString strLaterality,
		CString strSeriesDate,
		CString strSeriesTime,
		CString strPerformingPhysicianName,
		CString strProtocolName,
		CString strSeriesDescription,
		CString strOperatorsName,
		CString strBodyPartExamined,
		CString strPatientPosition
	);
	void SetImageInfo(
		CString strSOPClassUID,
		CString strSOPInstanceUID,
		CString strInstanceNumber,
		CString strPatientOrientation,
		CString strContentDate,
		CString strContentTime,
		CString strImageType,
		CString strAcquisitionNumber,
		CString strAcquisitionDate,
		CString strAcquisitionTime,
		CString strImagesInAcquisition,
		CString strImageComments,
		CString strLossyImageCompression,
		CString strSamplesPerPixel,
		CString strPhotometricInterpretation,
		CString strRows,
		CString strColumns,
		CString strBitsAllocated,
		// Image Pixel C.7.6.3 M
		CString strBitsStored,
		CString strHighBit,
		CString strPixelRepresentation,
		//CString strPixelData,
		CString strPixelAspectRatio,
		CString strImageLaterlity,
		//CString strImageType,
		CString strWindowCenter,
		CString strWindowWidth,
		CString strImagerPixelSpacing,
		CString strPixelSpacing
	);
	void SetDetectorInfo(
		CString strDetectorType,
		CString strDetectorID,
		CString strDetectorMode,
		CString strDateOfLastCalibration,
		CString strTimeOfLastCalibration,
		CString strExposuresOnDetectorSinceLastCalibration,
		CString strExposuresOnDetectorSinceManufactured,
		CString strDetectorManufacturerName,
		CString strDetectorManufacturerModelName
	);

	// Attribute
	CString m_strCharacterSet;

	// Patient C.7.1.1
	CString m_strPatientName;
	CString m_strPatientId;
	CString m_strPatientBirthDate;
	CString m_strPatientSex;
	CString m_strPatientAge;

	// Study
	// General Study C.7.2.1
	CString m_strStudyInstanceUID;
	CString m_strStudyDate;
	CString m_strStudyTime;
	CString m_strReferringPhysicianName;
	CString m_strStudyID;
	CString m_strAccessionNumber;
	CString m_strStudyDescription;

	// Series
	// General Series C.7.3.1
	CString m_strModality;
	CString m_strSeriesInstanceUID;
	CString m_strSeriesNumber;
	CString m_strLaterality;
	CString m_strSeriesDate;
	CString m_strSeriesTime;
	CString m_strPerformingPhysicianName;
	CString m_strProtocolName;
	CString m_strSeriesDescription;
	CString m_strOperatorsName;
	CString m_strBodyPartExamined;
	CString m_strPatientPosition;

	// DX Series C.8.11.1 - Modality
	// Frame of Reference
	// Frame of reference C.7.4.1 U


	// Equipment
	// General Equipment C.7.5.1 M
	CString m_strManufacturer;
	CString m_strInstitutionName;
	CString m_strStationName;
	CString m_strManufacturerModelName;

	// Image
	// General Image C.7.6.1 M
	CString m_strSOPClassUID;
	CString m_strSOPInstanceUID;
	CString m_strInstanceNumber;
	CString m_strPatientOrientation;
	CString m_strContentDate;
	CString m_strContentTime;
	CString m_strImageType;
	CString m_strAcquisitionNumber;
	CString m_strAcquisitionDate;
	CString m_strAcquisitionTime;
	CString m_strImagesInAcquisition;
	CString m_strImageComments;
	CString m_strLossyImageCompression;
	CString m_strSamplesPerPixel;
	CString m_strPhotometricInterpretation;
	CString m_strRows;
	CString m_strColumns;
	CString m_strBitsAllocated;
	// Image Pixel C.7.6.3 M
	CString m_strBitsStored;
	CString m_strHighBit;
	CString m_strPixelRepresentation;
	//CString m_strPixelData;
	CString m_strPixelAspectRatio;
	CString m_strImageLaterlity;
	//CString m_strImageType;
	CString m_strWindowCenter;
	CString m_strWindowWidth;
	CString m_strImagerPixelSpacing;
	CString m_strPixelSpacing;

	// Detector Info.
	CString m_strDetectorType;
	CString m_strDetectorID;
	CString m_strDetectorMode;
	CString m_strDateOfLastCalibration;
	CString m_strTimeOfLastCalibration;
	CString m_strExposuresOnDetectorSinceLastCalibration;
	CString m_strExposuresOnDetectorSinceManufactured;
	CString m_strDetectorManufacturerName;
	CString m_strDetectorManufacturerModelName;
};

