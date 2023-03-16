#include "stdafx.h"
#include "ImageInfo.h"


CImageInfo& CImageInfo::operator= (CImageInfo& im)
{
	if (this == &im) return *this;

	for (int i = 0; i < MAX_IMAGE_INFO; i++)
	{
		m_strInfoArray[i] = im.m_strInfoArray[i];
	}

	return *this;
}
/*
// Attribute
m_strCharacterSet = im.m_strCharacterSet;
// Patient C.7.1.1
m_strPatientName = im.m_strPatientName;
m_strPatientId = im.m_strPatientId;
m_strPatientBirthDate = im.m_strPatientBirthDate;
m_strPatientSex = im.m_strPatientSex;
m_strPatientAge = im.m_strPatientAge;

// Study
// General Study C.7.2.1
m_strStudyInstanceUID = im.m_strStudyInstanceUID;
m_strStudyDate = im.m_strStudyDate;
m_strStudyTime = im.m_strStudyTime;
m_strReferringPhysicianName = im.m_strReferringPhysicianName;
m_strStudyID = im.m_strStudyID;
m_strAccessionNumber = im.m_strAccessionNumber;
m_strStudyDescription = im.m_strStudyDescription;

// Series
// General Series C.7.3.1
m_strModality = im.m_strModality;
m_strSeriesInstanceUID = im.m_strSeriesInstanceUID;
m_strSeriesNumber = im.m_strSeriesNumber;
m_strLaterality = im.m_strLaterality;
m_strSeriesDate = im.m_strSeriesDate;
m_strSeriesTime = im.m_strSeriesTime;
m_strPerformingPhysicianName = im.m_strPerformingPhysicianName;
m_strProtocolName = im.m_strProtocolName;
m_strSeriesDescription = im.m_strSeriesDescription;
m_strOperatorsName = im.m_strOperatorsName;
m_strBodyPartExamined = im.m_strBodyPartExamined;
m_strPatientPosition = im.m_strPatientPosition;

// DX Series C.8.11.1 - Modality
// Frame of Reference
// Frame of reference C.7.4.1 U

// Equipment
// General Equipment C.7.5.1 M
m_strManufacturer = im.m_strManufacturer;
m_strInstitutionName = im.m_strInstitutionName;
m_strStationName = im.m_strStationName;
m_strManufacturerModelName = im.m_strDetectorManufacturerModelName;

// Image
// General Image C.7.6.1 M
m_strSOPClassUID = im.m_strSOPClassUID;
m_strSOPInstanceUID = im.m_strSOPInstanceUID;
m_strInstanceNumber = im.m_strInstanceNumber;
m_strPatientOrientation = im.m_strPatientOrientation;
m_strContentDate = im.m_strContentDate;
m_strContentTime = im.m_strContentTime;
m_strImageType = im.m_strImageType;
m_strAcquisitionNumber = im.m_strAcquisitionNumber;
m_strAcquisitionTime = im.m_strAcquisitionTime;
m_strImagesInAcquisition = im.m_strImagesInAcquisition;
m_strImageComments = im.m_strImageComments;
m_strLossyImageCompression = im.m_strLossyImageCompression;
m_strSamplesPerPixel = im.m_strSamplesPerPixel;
m_strPhotometricInterpretation = im.m_strPhotometricInterpretation;
m_strRows = im.m_strRows;
m_strColumns = im.m_strColumns;
m_strBitsAllocated = im.m_strBitsAllocated;
// Image Pixel C.7.6.3 M
m_strBitsStored = im.m_strBitsStored;
m_strHighBit = im.m_strHighBit;
m_strPixelRepresentation = im.m_strPixelRepresentation;
//m_strPixelData;
m_strPixelAspectRatio = im.m_strPixelAspectRatio;
m_strImageLaterlity = im.m_strImageLaterlity;
m_strImageType = im.m_strImageType;
m_strWindowCenter = im.m_strWindowCenter;
m_strWindowWidth = im.m_strWindowWidth;
m_strImagerPixelSpacing = im.m_strImagerPixelSpacing;
m_strDetectorType = im.m_strDetectorType;
m_strDetectorID = im.m_strDetectorID;
m_strDetectorMode = im.m_strDetectorMode;
m_strDateOfLastCalibration = im.m_strDateOfLastCalibration;
m_strTimeOfLastCalibration = im.m_strTimeOfLastCalibration;
m_strExposuresOnDetectorSinceLastCalibration = im.m_strExposuresOnDetectorSinceLastCalibration;
m_strExposuresOnDetectorSinceManufactured = im.m_strExposuresOnDetectorSinceManufactured;
m_strDetectorManufacturerName = im.m_strDetectorManufacturerName;
m_strDetectorManufacturerModelName = im.m_strDetectorManufacturerModelName;
*/
void CImageInfo::SetGeneralInfo(
	CString strCharacterSet,
	CString strManufacturer,
	CString strInstitutionName,
	CString strStationName,
	CString strManufacturerModelName
)
{
	m_strInfoArray[CharacterSet] = strCharacterSet;
	m_strInfoArray[Manufacturer] = strManufacturer;
	m_strInfoArray[InstitutionName] = strInstitutionName;
	m_strInfoArray[StationName] = strStationName;
	m_strInfoArray[ManufacturerModelName] = strManufacturerModelName;
}
void CImageInfo::SetPatientInfo(
	CString strPatientName,
	CString strPatientId,
	CString strPatientBirthDate,
	CString strPatientSex,
	CString strPatientAge
)
{
	m_strInfoArray[PatientName] = strPatientName;
	m_strInfoArray[PatientId] = strPatientId;
	m_strInfoArray[PatientBirthDate] = strPatientBirthDate;
	m_strInfoArray[PatientSex] = strPatientSex;
	//CString strTemp = strPatientAge.Right(1);
	if (strPatientAge.Find('Y', 0) > -1)
	{
			m_strInfoArray[PatientAge] = strPatientAge;
	}
	else
	{
		if (strPatientAge.Find('M', 0) < 0)
		{
			CString strTemp;
			//strTemp = strPatientAge;
			//strTemp = strTemp + L"Y";
			strTemp.Format(L"%sY", strPatientAge);
			m_strInfoArray[PatientAge] = strTemp;
		}
		else
			m_strInfoArray[PatientAge] = strPatientAge;
	}
	//if (strTemp != L"Y" && strTemp != L"M");
	//{
	//	strPatientAge += L"Y";
	//}
	//if (strPatientAge.GetLength() > 4)
	//{
	//	strPatientAge = strPatientAge.Right(4);
	//}
	//m_strInfoArray[PatientAge] = strPatientAge;
}
void CImageInfo::SetStudyInfo(
	CString strStudyInstanceUID,
	CString strStudyDate,
	CString strStudyTime,
	CString strReferringPhysicianName,
	CString strStudyID,
	CString strAccessionNumber,
	CString strStudyDescription
)
{
	m_strInfoArray[StudyInstanceUID] = strStudyInstanceUID;
	m_strInfoArray[StudyDate] = strStudyDate;
	m_strInfoArray[StudyTime] = strStudyTime;
	m_strInfoArray[ReferringPhysicianName] = strReferringPhysicianName;
	m_strInfoArray[StudyID] = strStudyID;
	m_strInfoArray[AccessionNumber] = strAccessionNumber;
	m_strInfoArray[StudyDescription] = strStudyDescription;
}

void CImageInfo::SetSeriesInfo(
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
)
{
	m_strInfoArray[Modality] = strModality;
	m_strInfoArray[SeriesInstanceUID] = strSeriesInstanceUID;
	m_strInfoArray[SeriesNumber] = strSeriesNumber;
	m_strInfoArray[Laterality] = strLaterality;
	m_strInfoArray[SeriesDate] = strSeriesDate;
	m_strInfoArray[SeriesTime] = strSeriesTime;
	m_strInfoArray[PerformingPhysicianName] = strPerformingPhysicianName;
	m_strInfoArray[ProtocolName] = strProtocolName;
	m_strInfoArray[SeriesDescription] = strSeriesDescription;
	m_strInfoArray[OperatorsName] = strOperatorsName;

	CString strBodyPartOnly;
	int nFind = strBodyPartExamined.Find(L' ');
	if (nFind > 0)
		strBodyPartOnly = strBodyPartExamined.Left(nFind);
	else
		strBodyPartOnly = strBodyPartExamined;

	strBodyPartOnly.Trim(L' ');

	m_strInfoArray[BodyPartExamined] = strBodyPartOnly.MakeUpper();
	m_strInfoArray[PatientPosition] = strPatientPosition;
}
void CImageInfo::SetImageInfo(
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
)
{
	m_strInfoArray[SOPClassUID] = strSOPClassUID;
	m_strInfoArray[SOPInstanceUID] = strSOPInstanceUID;
	m_strInfoArray[InstanceNumber] = strInstanceNumber;
	m_strInfoArray[PatientOrientation] = strPatientOrientation;
	m_strInfoArray[ContentDate] = strContentDate;
	m_strInfoArray[ContentTime] = strContentTime;
	m_strInfoArray[ImageType] = strImageType;
	m_strInfoArray[AcquisitionNumber] = strAcquisitionNumber;
	m_strInfoArray[AcquisitionDate] = strAcquisitionDate;
	m_strInfoArray[AcquisitionTime] = strAcquisitionTime;
	m_strInfoArray[ImagesInAcquisition] = strImagesInAcquisition;
	m_strInfoArray[ImageComments] = strImageComments;
	m_strInfoArray[LossyImageCompression] = strLossyImageCompression;
	m_strInfoArray[SamplesPerPixel] = strSamplesPerPixel;
	m_strInfoArray[PhotometricInterpretation] = strPhotometricInterpretation;
	m_strInfoArray[Rows] = strRows;
	m_strInfoArray[Columns] = strColumns;
	m_strInfoArray[BitsAllocated] = strBitsAllocated;
	m_strInfoArray[BitsStored] = strBitsStored;
	m_strInfoArray[HighBit] = strHighBit;
	m_strInfoArray[PixelRepresentation] = strPixelRepresentation;
	m_strInfoArray[PixelAspectRatio] = strPixelAspectRatio;
	m_strInfoArray[ImageLaterlity] = strImageLaterlity;
	m_strInfoArray[WindowCenter] = strWindowCenter;
	m_strInfoArray[WindowWidth] = strWindowWidth;
	m_strInfoArray[ImagerPixelSpacing] = strImagerPixelSpacing;
	m_strInfoArray[PixelSpacing] = strPixelSpacing;
}
void CImageInfo::SetDetectorInfo(
	CString strDetectorType,
	CString strDetectorID,
	CString strDetectorMode,
	CString strDateOfLastCalibration,
	CString strTimeOfLastCalibration,
	CString strExposuresOnDetectorSinceLastCalibration,
	CString strExposuresOnDetectorSinceManufactured,
	CString strDetectorManufacturerName,
	CString strDetectorManufacturerModelName
)
{
	m_strInfoArray[DetectorType] = strDetectorType;
	m_strInfoArray[DetectorID] = strDetectorID;
	m_strInfoArray[DetectorMode] = strDetectorMode;
	m_strInfoArray[DateOfLastCalibration] = strDateOfLastCalibration;
	m_strInfoArray[TimeOfLastCalibration] = strTimeOfLastCalibration;
	m_strInfoArray[ExposuresOnDetectorSinceLastCalibration] = strExposuresOnDetectorSinceLastCalibration;
	m_strInfoArray[ExposuresOnDetectorSinceManufactured] = strExposuresOnDetectorSinceManufactured;
	m_strInfoArray[DetectorManufacturerName] = strDetectorManufacturerName;
	m_strInfoArray[DetectorManufacturerModelName] = strDetectorManufacturerModelName;
}

CStringA CImageInfo::GetA(int nInfo)
{
	CString strTemp;
	CStringA strTempA;

	if (nInfo > -1 && nInfo < 65)
	{
		strTemp = m_strInfoArray[nInfo];
		strTempA = strTemp;

		return strTempA;
	}
	return strTempA;
}