#include "stdafx.h"
#include "UniDcmHeader.h"
#include <stdlib.h>
#include "DisplayRecord.h"
#include "LangCode.h"
#include "UniDataBox.h"
#include "UserProfile.h"

using namespace std;

// CDcmElement
CDcmElement::CDcmElement()
{
	uGTag = 0;
	uETag = 0;
	uVM = 0;
	uLength = 0;
	uElementType = ElementType::NE;
}
CDcmElement::~CDcmElement()
{
}
// CDcmElement member functions
CString CDcmElement::GenStrTag()
{
	strGTag.Format(_T("%04x"), uGTag);
	strETag.Format(_T("%04x"), uETag);
	strTag = _T("(") + strGTag + _T(", ") + strETag + _T(")");
	strTag.MakeUpper();
	strVM.Format(_T("%d"), uVM);
	strLength.Format(_T("%d"), uLength);
	return strTag;
}

void CDcmElement::Clear()
{
	uGTag = 0;
	uETag = 0;
	uVM = 0;
	uLength = 0;
	uElementType = ElementType::NE;
	strGTag.Empty();
	strETag.Empty();
	strTag.Empty();
	strValue.Empty();
	strTagName.Empty();
	strVM.Empty();
	strVR.Empty();
	strLength.Empty();
}
// CUniDcmHeader
CUniDcmHeader::CUniDcmHeader()
{
}


CUniDcmHeader::~CUniDcmHeader()
{
}

BOOL CUniDcmHeader::GetAllHeaderInfoFromFile(CString strFileRead, CObList* pElementList)
{
	CStringA str, str1, str2;
	OFString value;
	//DeleteAllRow();
	//m_editFile.GetWindowTextW(strFileRead);
	str = strFileRead;
	const char * filename;
	filename = str;
	DcmList* listDataSet = NULL, *listMetainfo = NULL, *listSeq = NULL;
	DcmFileFormat fileformat;
	OFCondition l_error = EC_Normal;

	CDcmElement* pDcmElement = NULL;

	DcmDataset *dataset = fileformat.getDataset();
	DcmMetaInfo* metaInfo = fileformat.getMetaInfo();

	listDataSet = dataset->GetElementList();
	listMetainfo = metaInfo->GetElementList();

	// Delete all pre assigned data
	POSITION pos = NULL;
	pos = pElementList->GetHeadPosition();
	while (pos != NULL)
	{
		CObject* obTemp = pElementList->GetNext(pos);
		if (obTemp != NULL) delete obTemp;
	}
	pElementList->RemoveAll();
	// Delete End

	if (fileformat.loadFile(filename).good())
	{
		DcmObject* pDcmObject = NULL;
		DcmElement* pElement = NULL;

		// read meta information
		listMetainfo->seek(ELP_first);
		do {
			pDcmElement = NULL;
			pDcmElement = new CDcmElement;

			pDcmObject = listMetainfo->get();

			pDcmElement->uGTag = pDcmObject->getGTag();
			pDcmElement->uETag = pDcmObject->getETag();

			DcmTag tag = pDcmObject->getTag();
			str = tag.getTagName();
			pDcmElement->strTagName = str;

			DcmVR VR(pDcmObject->getVR());
			str = VR.getValidVRName();
			pDcmElement->strVR = str;

			pDcmElement->uVM = pDcmObject->getVM();
			pDcmElement->uLength = pDcmObject->getLengthField();

			pDcmElement->GenStrTag(); // for tag, vr, vm
			pDcmElement->uElementType = CDcmElement::ElementType::NE;
			if (((DcmElement*)(pDcmObject))->getOFStringArray(value).good())
			{
				str = value.c_str();
				pDcmElement->strValue = str;
			}
			if (pDcmElement != NULL)
			{
				pElementList->AddTail(pDcmElement);
			}
		} while (listMetainfo->seek(ELP_next));

		// read data-set information
		listDataSet->seek(ELP_first);
		do {
			pDcmElement = NULL;
			pDcmElement = new CDcmElement;

			pDcmObject = listDataSet->get();

			pDcmElement->uGTag = pDcmObject->getGTag();
			pDcmElement->uETag = pDcmObject->getETag();

			DcmTag tag = pDcmObject->getTag();
			str = tag.getTagName();
			pDcmElement->strTagName = str;

			DcmVR VR(pDcmObject->getVR());
			str = VR.getValidVRName();
			pDcmElement->strVR = str;

			pDcmElement->uVM = pDcmObject->getVM();
			pDcmElement->uLength = pDcmObject->getLengthField();

			pDcmElement->GenStrTag(); // for tag, vr, vm

									  // If Sequence,
			if (pDcmElement->strVR == _T("SQ"))		pDcmElement->uElementType = CDcmElement::ElementType::SE;
			else									pDcmElement->uElementType = CDcmElement::ElementType::NE;

			if (((DcmElement*)(pDcmObject))->getOFStringArray(value).good())
			{
				str = value.c_str();
				pDcmElement->strValue = str;
			}
			if (pDcmElement != NULL)
			{
				pElementList->AddTail(pDcmElement);
			}
			if (pDcmElement->strVR == _T("SQ"))
			{
				DcmSequenceOfItems* pDcmSeq = NULL;
				pDcmSeq = (DcmSequenceOfItems*)pDcmObject; // if sequence, DcmObject pointer is DcmSequenceOfItem pointer
				int nCount = pDcmSeq->card(); // get number of item.

				DcmItem* pDcmItem = NULL;
				pDcmElement = NULL;

				//item
				for (int i = 0; i < nCount; i++)
				{
					pDcmItem = pDcmSeq->getItem(i);
					if (pDcmItem != NULL) // write item
					{
						pDcmElement = NULL;
						pDcmElement = new CDcmElement;
						// Write Item Information
						pDcmElement->uGTag = pDcmItem->getGTag();
						pDcmElement->uETag = pDcmItem->getETag();

						DcmTag tag = pDcmItem->getTag();
						str = tag.getTagName();
						pDcmElement->strTagName = str;

						DcmVR VR(pDcmItem->getVR());
						str = VR.getValidVRName();
						pDcmElement->strVR = str;

						pDcmElement->uVM = pDcmItem->getVM();
						pDcmElement->uLength = pDcmItem->getLengthField();

						pDcmElement->GenStrTag(); // for tag, vr, vm

						pDcmElement->strValue = _T("");
						pDcmElement->uElementType = CDcmElement::ElementType::IT;
						if (pDcmElement != NULL)
						{
							pElementList->AddTail(pDcmElement);
						}
						// end writing item info

						// Sequence Element List of each Item
						listSeq = pDcmItem->GetElementList(); // get list of elements of sequence of each item
						listSeq->seek(ELP_first);
						do {
							pDcmElement = NULL;
							pDcmElement = new CDcmElement;

							pDcmObject = listSeq->get();
							if (pDcmObject != NULL)
							{
								pDcmElement->uGTag = pDcmObject->getGTag();
								pDcmElement->uETag = pDcmObject->getETag();

								DcmTag tag = pDcmObject->getTag();
								str = tag.getTagName();
								pDcmElement->strTagName = str;

								DcmVR VR(pDcmObject->getVR());
								str = VR.getValidVRName();
								pDcmElement->strVR = str;

								pDcmElement->uVM = pDcmObject->getVM();
								pDcmElement->uLength = pDcmObject->getLengthField();

								pDcmElement->GenStrTag(); // for tag, vr, vm
								pDcmElement->uElementType = CDcmElement::ElementType::IE;
								if (((DcmElement*)(pDcmObject))->getOFStringArray(value).good())
								{
									str = value.c_str();
									pDcmElement->strValue = str;
								}
								if (pDcmElement != NULL)
								{
									pElementList->AddTail(pDcmElement);
								}
							}
						} while (listSeq->seek(ELP_next));
					}
				}
			}
		} while (listDataSet->seek(ELP_next));
	}

	return TRUE;
}

BOOL CUniDcmHeader::GetGeneralHeaderInfo(CString strFileRead /* Full Path*/, CGeneralDcmInfo* pGeneralDcmInfo /* In and Out */, BOOL bNew)
{
	OFString value;
	CStringA str;
	str = strFileRead; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
	const char * filename;
	filename = str;
	//DcmList* listDataSet = NULL;
	DcmFileFormat fileformat;
	//OFCondition l_error = EC_Normal;

	if (fileformat.loadFile(filename).good())
	{
		pGeneralDcmInfo->m_strFileFullPath = strFileRead;
		if (bNew == FALSE)
		{
			GetGeneralHeaderInfo(&fileformat, pGeneralDcmInfo);
		}
		else
		{
			GetGeneralHeaderInfoN(&fileformat, pGeneralDcmInfo);
		}
		//	fileformat.saveFile(filename);
	}

	return TRUE;
}

BOOL CUniDcmHeader::GetGeneralHeaderInfo(DcmFileFormat* pDcmFileFormat, CGeneralDcmInfo* pGeneralDcmInfo /* In and Out */)
{
	if (pDcmFileFormat == NULL || pGeneralDcmInfo == NULL) return FALSE;
	if (pDcmFileFormat->isEmpty() == TRUE) return FALSE;

	CDcmElement dcmElement;

	// meta elements

	GetHeaderInfo(pDcmFileFormat, DCM_MediaStorageSOPClassUID, &dcmElement);
	pGeneralDcmInfo->m_strMediaStorageSOPClassUID = dcmElement.strValue;		// 0002,0002

	GetHeaderInfo(pDcmFileFormat, DCM_MediaStorageSOPInstanceUID, &dcmElement);
	pGeneralDcmInfo->m_strMediaStorageSOPInstanceUID = dcmElement.strValue;		// 0002,0003

	GetHeaderInfo(pDcmFileFormat, DCM_TransferSyntaxUID, &dcmElement);
	pGeneralDcmInfo->m_strTransferSyntaxUID = dcmElement.strValue;				// 0002,0010

	GetHeaderInfo(pDcmFileFormat, DCM_ImplementationClassUID, &dcmElement);
	pGeneralDcmInfo->m_strImplementationClassUID = dcmElement.strValue;			// 0002,0012

	GetHeaderInfo(pDcmFileFormat, DCM_ImplementationVersionName, &dcmElement);
	pGeneralDcmInfo->m_strImplementationVersionName = dcmElement.strValue;		// 0002,0013

	GetHeaderInfo(pDcmFileFormat, DCM_SourceApplicationEntityTitle, &dcmElement);
	pGeneralDcmInfo->m_strSourceAETitle = dcmElement.strValue;					// 0002,0016

	GetHeaderInfo(pDcmFileFormat, DCM_SendingApplicationEntityTitle, &dcmElement);
	pGeneralDcmInfo->m_strSendingAETitle = dcmElement.strValue;					// 0002,0017

	GetHeaderInfo(pDcmFileFormat, DCM_ReceivingApplicationEntityTitle, &dcmElement);
	pGeneralDcmInfo->m_strReceivingAETitle = dcmElement.strValue;				// 0002,0018

	GetHeaderInfo(pDcmFileFormat, DCM_PrivateInformationCreatorUID, &dcmElement);
	pGeneralDcmInfo->m_strPrivateInformationCreatorUID = dcmElement.strValue;	// 0002,0100

	GetHeaderInfo(pDcmFileFormat, DCM_PrivateInformation, &dcmElement);
	pGeneralDcmInfo->m_strPrivateInformation = dcmElement.strValue;				// 0002,0102


																				// data elements


																				// Patient Module
	GetHeaderInfo(pDcmFileFormat, DCM_PatientName, &dcmElement);
	pGeneralDcmInfo->m_strPatientName = dcmElement.strValue;			// UNI_DCM_PATIENTS_NAME   replace '^' to ' ' and makeUpper()

	GetHeaderInfo(pDcmFileFormat, DCM_PatientID, &dcmElement);
	pGeneralDcmInfo->m_strPatientID = dcmElement.strValue;				// UNI_DCM_PATIENT_ID

	
	GetHeaderInfo(pDcmFileFormat, DCM_PatientBirthDate, &dcmElement);
	//pGeneralDcmInfo->m_strPatientBirthDate = dcmElement.strValue;		// UNI_DCM_PATIENTS_BIRTH_DATE
	if (dcmElement.strValue.GetLength())
		pGeneralDcmInfo->m_strPatientBirthDate.Format(_T("%s-%s-%s"), dcmElement.strValue.Left(4), dcmElement.strValue.Mid(4, 2), dcmElement.strValue.Right(2));

	GetHeaderInfo(pDcmFileFormat, DCM_PatientSex, &dcmElement);
	pGeneralDcmInfo->m_strSex = dcmElement.strValue;					// UNI_DCM_PATIENTS_SEX

	GetHeaderInfo(pDcmFileFormat, DCM_PatientAge, &dcmElement);
	pGeneralDcmInfo->m_strAge = dcmElement.strValue;					// UNI_DCM_PATIENTS_AGE

	// Study Image Module
	GetHeaderInfo(pDcmFileFormat, DCM_SpecificCharacterSet, &dcmElement);
	pGeneralDcmInfo->m_strSpecificCharacterSet = dcmElement.strValue;	//	UNI_DCM_SPECIFIC_CHARACTER_SET

	GetHeaderInfo(pDcmFileFormat, DCM_SOPClassUID, &dcmElement);
	pGeneralDcmInfo->m_strSopClassUID = dcmElement.strValue;				// UNI_DCM_SOP_CLASS_UID

	GetHeaderInfo(pDcmFileFormat, DCM_StudyDate, &dcmElement);
	pGeneralDcmInfo->m_strStudyDate = dcmElement.strValue;				// UNI_DCM_STUDY_DATE, Format("%s-%s-%s",strStudyDate.Left(4),strStudyDate.Mid(4,2),strStudyDate.Right(2));
	if (dcmElement.strValue.GetLength())
		pGeneralDcmInfo->m_strStudyDate.Format(_T("%s-%s-%s"), dcmElement.strValue.Left(4), dcmElement.strValue.Mid(4, 2), dcmElement.strValue.Right(2));

	GetHeaderInfo(pDcmFileFormat, DCM_StudyTime, &dcmElement);
	pGeneralDcmInfo->m_strStudyTime = dcmElement.strValue;		// UNI_DCM_STUDY_TIME, m_strStudyTime.Format("%s00", strStudyTime);
	if (dcmElement.strValue.GetLength())
		pGeneralDcmInfo->m_strStudyTime.Format(_T("%s:%s:%s"), dcmElement.strValue.Left(2), dcmElement.strValue.Mid(2, 2), dcmElement.strValue.Mid(4, 2));

	GetHeaderInfo(pDcmFileFormat, DCM_AccessionNumber, &dcmElement);
	pGeneralDcmInfo->m_strAccessionNo = dcmElement.strValue;			// UNI_DCM_ACCESSION_NUMBER

	GetHeaderInfo(pDcmFileFormat, DCM_Modality, &dcmElement);
	pGeneralDcmInfo->m_strModality = dcmElement.strValue;				// UNI_DCM_MODALITY

	GetHeaderInfo(pDcmFileFormat, DCM_StudyDescription, &dcmElement);
	pGeneralDcmInfo->m_strStudyDescription = dcmElement.strValue;		// UNI_DCM_STUDY_DESCRIPTION

	GetHeaderInfo(pDcmFileFormat, DCM_StudyInstanceUID, &dcmElement);
	pGeneralDcmInfo->m_strStudyInstanceUID = dcmElement.strValue;		// UNI_DCM_STUDY_INSTANCE_UID

	GetHeaderInfo(pDcmFileFormat, DCM_StudyID, &dcmElement);
	pGeneralDcmInfo->m_strStudyID = dcmElement.strValue;				// UNI_DCM_STUDY_ID

	GetHeaderInfo(pDcmFileFormat, DCM_RETIRED_StudyComments, &dcmElement);
	pGeneralDcmInfo->m_strStudyComment = dcmElement.strValue;	// UNI_DCM_STUDY_COMMENTS

	GetHeaderInfo(pDcmFileFormat, DCM_InstitutionName, &dcmElement);
	pGeneralDcmInfo->m_strInstitutionName = dcmElement.strValue;	// UNI_DCM_INSTITUTION_NAME

	GetHeaderInfo(pDcmFileFormat, DCM_BodyPartExamined, &dcmElement);
	pGeneralDcmInfo->m_strBodypartExamined = dcmElement.strValue;

	// Series Module
	GetHeaderInfo(pDcmFileFormat, DCM_SeriesInstanceUID, &dcmElement);
	pGeneralDcmInfo->m_strSeriesInstanceUID = dcmElement.strValue;		// UNI_DCM_SERIES_INSTANCE_UID

	GetHeaderInfo(pDcmFileFormat, DCM_FrameOfReferenceUID, &dcmElement);
	pGeneralDcmInfo->m_strFrameOfReferenceUID = dcmElement.strValue;	// UNI_DCM_FRAME_OF_REFERENCE_UID

	GetHeaderInfo(pDcmFileFormat, DCM_SeriesNumber, &dcmElement);
	pGeneralDcmInfo->m_uSeriesNumber = _tstoi(dcmElement.strValue);		// UNI_DCM_SERIES_NUMBER

	GetHeaderInfo(pDcmFileFormat, DCM_SeriesDate, &dcmElement);
	//pGeneralDcmInfo->m_strSeriesDate = dcmElement.strValue;		// UNI_DCM_SERIES_DATE
	if (dcmElement.strValue.GetLength())
		pGeneralDcmInfo->m_strSeriesDate.Format(_T("%s-%s-%s"), dcmElement.strValue.Left(4), dcmElement.strValue.Mid(4, 2), dcmElement.strValue.Right(2));

	GetHeaderInfo(pDcmFileFormat, DCM_SeriesTime, &dcmElement);
	//pGeneralDcmInfo->m_strSeriesTime = dcmElement.strValue;		// UNI_DCM_SERIES_TIME
	if (dcmElement.strValue.GetLength())
		pGeneralDcmInfo->m_strSeriesTime.Format(_T("%s:%s:%s"), dcmElement.strValue.Left(2), dcmElement.strValue.Mid(2, 2), dcmElement.strValue.Mid(4, 2));

	GetHeaderInfo(pDcmFileFormat, DCM_SeriesDescription, &dcmElement);
	pGeneralDcmInfo->m_strSeriesDescription = dcmElement.strValue;		// UNI_DCM_SERIES_DESCRIPTION

	// Image Module
	GetHeaderInfo(pDcmFileFormat, DCM_ImageType, &dcmElement);
	pGeneralDcmInfo->m_strImageType = dcmElement.strValue;				// UNI_DCM_IMAGE_TYPE

	GetHeaderInfo(pDcmFileFormat, DCM_SOPInstanceUID, &dcmElement);
	pGeneralDcmInfo->m_strSOPInstanceUID = dcmElement.strValue;		// UNI_DCM_SOP_INSTANCE_UID

	GetHeaderInfo(pDcmFileFormat, DCM_SamplesPerPixel, &dcmElement);
	pGeneralDcmInfo->m_nBytesPerPixel = _tstoi(dcmElement.strValue);		// UNI_DCM_SAMPLES_PER_PIXEL

	GetHeaderInfo(pDcmFileFormat, DCM_SamplesPerPixel, &dcmElement);
	pGeneralDcmInfo->m_nSamplePerPixel = _tstoi(dcmElement.strValue);

	GetHeaderInfo(pDcmFileFormat, DCM_PhotometricInterpretation, &dcmElement);
	pGeneralDcmInfo->m_strPhotoInterp = dcmElement.strValue;
	//pGeneralDcmInfo->m_nPhotoInterp = _tstoi(dcmElement.strValue);			// UNI_DCM_PHOTOMETRIC_INTERPRETATION


	GetHeaderInfo(pDcmFileFormat, DCM_BitsAllocated, &dcmElement);
	pGeneralDcmInfo->m_nBitsAllocated = _tstoi(dcmElement.strValue);		// UNI_DCM_BITS_ALLOCATED

	GetHeaderInfo(pDcmFileFormat, DCM_BitsStored, &dcmElement);
	pGeneralDcmInfo->m_nBitsStored = _tstoi(dcmElement.strValue);			// UNI_DCM_BITS_STORED

	GetHeaderInfo(pDcmFileFormat, DCM_PixelRepresentation, &dcmElement);
	pGeneralDcmInfo->m_nPixelRep = _tstoi(dcmElement.strValue);			// UNI_DCM_PIXEL_REPRESENTATION

	GetHeaderInfo(pDcmFileFormat, DCM_SmallestImagePixelValue, &dcmElement);
	pGeneralDcmInfo->m_nMinPixel = _tstoi(dcmElement.strValue);			// UNI_DCM_SMALLEST_IMAGE_PIXEL_VALUE

	GetHeaderInfo(pDcmFileFormat, DCM_LargestImagePixelValue, &dcmElement);
	pGeneralDcmInfo->m_nMaxPixel = _tstoi(dcmElement.strValue);			// UNI_DCM_LARGEST_IMAGE_PIXEL_VALUE

	GetHeaderInfo(pDcmFileFormat, DCM_Columns, &dcmElement);
	pGeneralDcmInfo->m_nImageWidth = _tstoi(dcmElement.strValue);			// UNI_DCM_COLUMNS

	GetHeaderInfo(pDcmFileFormat, DCM_Rows, &dcmElement);
	pGeneralDcmInfo->m_nImageHeight = _tstoi(dcmElement.strValue);			// UNI_DCM_ROWS

	GetHeaderInfo(pDcmFileFormat, DCM_PixelPaddingValue, &dcmElement);
	pGeneralDcmInfo->m_bPixelPadingVaule;	// UNI_DCM_PIXEL_PADDING_VALUE

	GetHeaderInfo(pDcmFileFormat, DCM_PlanarConfiguration, &dcmElement);
	pGeneralDcmInfo->m_nPlanarConfiguration = _tstoi(dcmElement.strValue);	// UNI_DCM_PLANAR_CONFIGURATION

	GetHeaderInfo(pDcmFileFormat, DCM_RescaleSlope, &dcmElement);
	pGeneralDcmInfo->m_fRescaleSlop = _tstof(dcmElement.strValue);		// UNI_DCM_RESCALE_SLOPE

	GetHeaderInfo(pDcmFileFormat, DCM_RescaleIntercept, &dcmElement);
	pGeneralDcmInfo->m_nRescaleIntercept = _tstoi(dcmElement.strValue);	// UNI_DCM_RESCALE_INTERCEPT

	GetHeaderInfo(pDcmFileFormat, DCM_WindowCenter, &dcmElement);
	pGeneralDcmInfo->m_nWindowCenter = _tstoi(dcmElement.strValue);		// UNI_DCM_WINDOW_CENTER

	GetHeaderInfo(pDcmFileFormat, DCM_WindowWidth, &dcmElement);
	pGeneralDcmInfo->m_nWindowWidth = _tstoi(dcmElement.strValue);			// UNI_DCM_WINDOW_WIDTH

	GetHeaderInfo(pDcmFileFormat, DCM_HighBit, &dcmElement);
	pGeneralDcmInfo->m_nHighBit = _tstoi(dcmElement.strValue);			// UNI_DCM_HIGH_BIT
																		// lookup table, presentation state

	GetHeaderInfo(pDcmFileFormat, DCM_AcquisitionNumber, &dcmElement);
	pGeneralDcmInfo->m_uAcquisitionNumber = _tstoi(dcmElement.strValue);	// UNI_DCM_ACQUISITION_NUMBER

	GetHeaderInfo(pDcmFileFormat, DCM_InstanceNumber, &dcmElement);
	pGeneralDcmInfo->m_uImageNo = _tstoi(dcmElement.strValue);				// UNI_DCM_INSTANCE_NUMBER

	GetHeaderInfo(pDcmFileFormat, DCM_NumberOfFrames, &dcmElement);	// Total Number
	pGeneralDcmInfo->m_uNoOfMultiFrame = _tstoi(dcmElement.strValue);		// UNI_DCM_NUMBER_OF_FRAMES

	// Masking Module

	GetHeaderInfo(pDcmFileFormat, DCM_PatientOrientation, &dcmElement);
	pGeneralDcmInfo->m_strPatientOrientation = dcmElement.strValue; // UNI_DCM_PATIENT_ORIENTATION, 0x00200020 need to split into 3 float values, char m_cRight, m_cBottom; // Patient Orientation

	GetHeaderInfo(pDcmFileFormat, DCM_ImagePositionPatient, &dcmElement);
	pGeneralDcmInfo->m_strImagePositionPatient = dcmElement.strValue;// UNI_DCM_IMAGE_POSITION_PATIENT,  0x00200032, image position need to split into 3 float values, ex) m_fImagePosition[3]
	int nFirst = dcmElement.strValue.Find(_T('\\'));
	if (nFirst > 0)
	{
		CString str0, str1, str2, strTemp;
		str0 = dcmElement.strValue.Left(nFirst);
		strTemp = dcmElement.strValue.Right(dcmElement.strValue.GetLength() - (nFirst + 1));
		str1 = strTemp.Left(strTemp.Find(_T('\\')));
		str2 = strTemp.Right(strTemp.GetLength() - (strTemp.Find(_T('\\')) + 1));

		pGeneralDcmInfo->m_fImagePosition[0] = _tstof(str0);
		pGeneralDcmInfo->m_fImagePosition[1] = _tstof(str1);
		pGeneralDcmInfo->m_fImagePosition[2] = _tstof(str2);
	}
	GetHeaderInfo(pDcmFileFormat, DCM_ImageOrientationPatient, &dcmElement);
	pGeneralDcmInfo->m_strImageOrientationPatient = dcmElement.strValue;	//UNI_DCM_IMAGE_ORIENTATION_PATIENT, 0x00200037, image orientation need to split into 3 float values, ex) m_fImageOrientation[3]
	nFirst = dcmElement.strValue.Find(_T('\\'));
	if (nFirst > 0)
	{
		CString str0, str1, str2, strTemp;
		str0 = dcmElement.strValue.Left(nFirst);

		strTemp = dcmElement.strValue.Right(dcmElement.strValue.GetLength() - (nFirst + 1));
		nFirst = strTemp.Find(_T('\\'));
		str1 = strTemp.Left(nFirst);

		strTemp = strTemp.Right(strTemp.GetLength() - (nFirst + 1));
		nFirst = strTemp.Find(_T('\\'));
		str2 = strTemp.Left(nFirst);
		pGeneralDcmInfo->m_fImageOrientationRow[0] = _tstof(str1);
		pGeneralDcmInfo->m_fImageOrientationRow[1] = _tstof(str2);
		pGeneralDcmInfo->m_fImageOrientationRow[2] = _tstof(str2);

		strTemp = strTemp.Right(strTemp.GetLength() - (nFirst + 1));
		nFirst = strTemp.Find(_T('\\'));
		str0 = strTemp.Left(nFirst);

		strTemp = strTemp.Right(strTemp.GetLength() - (nFirst + 1));
		nFirst = strTemp.Find(_T('\\'));
		str1 = strTemp.Left(nFirst);

		strTemp = strTemp.Right(strTemp.GetLength() - (nFirst + 1));
		//nFirst = strTemp.Find(_T('\\'));
		str2 = strTemp;

		pGeneralDcmInfo->m_fImageOrientationColumn[0] = _tstof(str1);
		pGeneralDcmInfo->m_fImageOrientationColumn[1] = _tstof(str2);
		pGeneralDcmInfo->m_fImageOrientationColumn[2] = _tstof(str2);
	}
	//str2 = strTemp.Right(strTemp.GetLength() - (strTemp.Find(_T('\\')) + 1));
	/*
	if (pImage->m_cRight == 0 && pImage->m_cBottom == 0 && pImage->m_bCanScout)
	{
	pImage->m_cRight = GetOrientation(g_pMainWnd->m_Scout.GetRightOrient(acos(pImage->m_fImageOrientation[0])*(180/PI),acos(pImage->m_fImageOrientation[1])*(180/PI),acos(pImage->m_fImageOrientation[2])*(180/PI),
	acos(pImage->m_fImageOrientation[3])*(180/PI),acos(pImage->m_fImageOrientation[4])*(180/PI),acos(pImage->m_fImageOrientation[5])*(180/PI)));

	pImage->m_cBottom = GetOrientation(g_pMainWnd->m_Scout.GetBottomOrient(acos(pImage->m_fImageOrientation[0])*(180/PI),acos(pImage->m_fImageOrientation[1])*(180/PI),acos(pImage->m_fImageOrientation[2])*(180/PI),
	acos(pImage->m_fImageOrientation[3])*(180/PI),acos(pImage->m_fImageOrientation[4])*(180/PI),acos(pImage->m_fImageOrientation[5])*(180/PI)));
	}
	*/
	_tstoi(dcmElement.strValue);
	_tstof(dcmElement.strValue);

	GetHeaderInfo(pDcmFileFormat, DCM_SliceThickness, &dcmElement);
	pGeneralDcmInfo->m_fSliceThickness = _tstof(dcmElement.strValue);; //UNI_DCM_SLICE_THICKNESS

	GetHeaderInfo(pDcmFileFormat, DCM_SpacingBetweenSlices, &dcmElement);
	pGeneralDcmInfo->m_fSpacingBetweenSlices = _tstof(dcmElement.strValue); // UNI_DCM_SPACING_BETWEEN_SLICES

	GetHeaderInfo(pDcmFileFormat, DCM_InversionTime, &dcmElement);
	pGeneralDcmInfo->m_fInversionTime = _tstof(dcmElement.strValue);// UNI_DCM_INVERSION_TIME

	GetHeaderInfo(pDcmFileFormat, DCM_RepetitionTime, &dcmElement);
	pGeneralDcmInfo->m_fRepetitionTime = _tstof(dcmElement.strValue);// UNI_DCM_REPETITION_TIME

	GetHeaderInfo(pDcmFileFormat, DCM_EchoTime, &dcmElement);
	pGeneralDcmInfo->m_fEchoTime = _tstof(dcmElement.strValue); // UNI_DCM_ECHO_TIME

	GetHeaderInfo(pDcmFileFormat, DCM_KVP, &dcmElement);
	pGeneralDcmInfo->m_fKVP = _tstof(dcmElement.strValue);// UNI_DCM_KVP

	GetHeaderInfo(pDcmFileFormat, DCM_ContentTime, &dcmElement);
	pGeneralDcmInfo->m_strImageTime = dcmElement.strValue; // 1.UNI_DCM_CONTENT_TIME or 2.UNI_DCM_ACQUISITION_TIME
	if (pGeneralDcmInfo->m_strImageTime.IsEmpty())
	{
		GetHeaderInfo(pDcmFileFormat, DCM_AcquisitionTime, &dcmElement);
		pGeneralDcmInfo->m_strImageTime = dcmElement.strValue;
	}
	if (dcmElement.strValue.GetLength())
		pGeneralDcmInfo->m_strImageTime.Format(_T("%s:%s:%s"), dcmElement.strValue.Left(2), dcmElement.strValue.Mid(2, 2), dcmElement.strValue.Mid(4, 2));

	GetHeaderInfo(pDcmFileFormat, DCM_ContentDate, &dcmElement);
	pGeneralDcmInfo->m_strImageDate = dcmElement.strValue; // 1.UNI_DCM_CONTENT_DATE or 2.UNI_DCM_ACQUISITION_DATE
	if (pGeneralDcmInfo->m_strImageDate.IsEmpty())
	{
		GetHeaderInfo(pDcmFileFormat, DCM_AcquisitionDate, &dcmElement);
		pGeneralDcmInfo->m_strImageDate = dcmElement.strValue;
	}
	if (dcmElement.strValue.GetLength())
		pGeneralDcmInfo->m_strImageDate.Format(_T("%s-%s-%s"), dcmElement.strValue.Left(4), dcmElement.strValue.Mid(4, 2), dcmElement.strValue.Right(2));

	GetHeaderInfo(pDcmFileFormat, DCM_ScanningSequence, &dcmElement);
	pGeneralDcmInfo->m_strScanningSequence = dcmElement.strValue; // UNI_DCM_SCANNING_SEQUENCE

	GetHeaderInfo(pDcmFileFormat, DCM_SequenceName, &dcmElement);
	pGeneralDcmInfo->m_strSequenceName = dcmElement.strValue;	// UNI_DCM_SEQUENCE_NAME

	GetHeaderInfo(pDcmFileFormat, DCM_ReceiveCoilName, &dcmElement);
	pGeneralDcmInfo->m_strReceivingCoil = dcmElement.strValue; // UNI_DCM_RECEIVE_COIL_NAME

															   //GetHeaderInfo(pDcmFileFormat, UNI_DCM_ACQUISITION_MATRIX, &dcmElement);
															   //pGeneralDcmInfo->m_nAcquisitionMatrix[3];//UNI_DCM_ACQUISITION_MATRIX

	GetHeaderInfo(pDcmFileFormat, DCM_PercentPhaseFieldOfView, &dcmElement);
	pGeneralDcmInfo->m_nDiameter; // UNI_DCM_PERCENT_PHASE_FIELD_OF_VIEW

	GetHeaderInfo(pDcmFileFormat, DCM_ReconstructionDiameter, &dcmElement);
	pGeneralDcmInfo->m_nPhaseFov; // UNI_DCM_RECONSTRUCTION_DIAMETER

	pGeneralDcmInfo->m_nFOV; //  = nDiameter * 10000 + nPhaseFov;

	GetHeaderInfo(pDcmFileFormat, DCM_XRayTubeCurrent, &dcmElement);
	pGeneralDcmInfo->m_nMAS; // UNI_DCM_X_RAY_TUBE_CURRENT

							 // UNI_DCM_PIXEL_SPACING, Check the pixel spacing is not different or something
	GetHeaderInfo(pDcmFileFormat, DCM_PixelSpacing, &dcmElement);
	int nCenter = dcmElement.strValue.Find(_T('\\'));
	if (nCenter > 0)
	{
		CString strPixelXSpacing = dcmElement.strValue.Left(nCenter);
		CString strPixelYSpacing = dcmElement.strValue.Right(dcmElement.strValue.GetLength() - (nCenter + 1));
		pGeneralDcmInfo->m_fRealPixelXSpacing = _tstof(strPixelXSpacing);
		pGeneralDcmInfo->m_fRealPixelYSpacing = _tstof(strPixelYSpacing);
	}
	else
	{
		pGeneralDcmInfo->m_fRealPixelXSpacing = 0;
		pGeneralDcmInfo->m_fRealPixelYSpacing = 0;
	}
	if (pGeneralDcmInfo->m_fRealPixelYSpacing <= 0.0 || pGeneralDcmInfo->m_fRealPixelXSpacing <= 0.0) {
		pGeneralDcmInfo->m_fRealPixelXSpacing = pGeneralDcmInfo->m_fRealPixelYSpacing = 0.0;
	}
	if (pGeneralDcmInfo->m_fRealPixelYSpacing == 0.0 && pGeneralDcmInfo->m_fRealPixelXSpacing != 0.0) {
		pGeneralDcmInfo->m_fRealPixelXSpacing = pGeneralDcmInfo->m_fRealPixelYSpacing = 0.0;
	}
	if (pGeneralDcmInfo->m_fRealPixelXSpacing == 0.0 && pGeneralDcmInfo->m_fRealPixelYSpacing != 0.0) {
		pGeneralDcmInfo->m_fRealPixelXSpacing = pGeneralDcmInfo->m_fRealPixelYSpacing = 0.0;
	}

	// UNI_DCM_IMAGER_PIXEL_SPACING, use if pixel spacing is zero.
	GetHeaderInfo(pDcmFileFormat, DCM_ImagerPixelSpacing, &dcmElement);
	nCenter = dcmElement.strValue.Find(_T('\\'));
	if (nCenter > 0)
	{
		CString strImagerPixelXSpacing = dcmElement.strValue.Left(nCenter);
		CString strImagerPixelYSpacing = dcmElement.strValue.Right(dcmElement.strValue.GetLength() - (nCenter + 1));
		pGeneralDcmInfo->m_fImagerPixelXSpacing = _tstof(strImagerPixelXSpacing);
		pGeneralDcmInfo->m_fImagerPixelYSpacing = _tstof(strImagerPixelYSpacing);
	}
	else
	{
		pGeneralDcmInfo->m_fImagerPixelXSpacing = 0;
		pGeneralDcmInfo->m_fImagerPixelYSpacing = 0;
	}
	if (pGeneralDcmInfo->m_fRealPixelXSpacing == 0.0 && pGeneralDcmInfo->m_fRealPixelYSpacing == 0.0)
	{
		pGeneralDcmInfo->m_fRealPixelXSpacing = pGeneralDcmInfo->m_fImagerPixelXSpacing;
		pGeneralDcmInfo->m_fRealPixelYSpacing = pGeneralDcmInfo->m_fImagerPixelYSpacing;
	}

	pGeneralDcmInfo->m_nPixelDataLength = pGeneralDcmInfo->m_nImageWidth * pGeneralDcmInfo->m_nImageHeight * pGeneralDcmInfo->m_nBytesPerPixel; // pImage->m_nImageWidth * pImage->m_nImageHeight * pImage->m_nBytesPerPixel;

																																				// Region
																																				// Curve
																																				// DICOM Overlay

	GetHeaderInfo(pDcmFileFormat, DCM_PixelAspectRatio, &dcmElement);
	nCenter = dcmElement.strValue.Find(_T('\\'));
	if (nCenter > 0)
	{
		CString strPixelAspectRatioHeight = dcmElement.strValue.Left(nCenter);
		CString strPixelAspectRatioWidth = dcmElement.strValue.Right(dcmElement.strValue.GetLength() - (nCenter + 1));
		pGeneralDcmInfo->m_nPixelAspectRatioHeight = _tstoi(strPixelAspectRatioHeight);
		pGeneralDcmInfo->m_nPixelAspectRatioWidth = _tstoi(strPixelAspectRatioWidth);
	}
	else
	{
		pGeneralDcmInfo->m_nPixelAspectRatioHeight = 0;
		pGeneralDcmInfo->m_nPixelAspectRatioWidth = 0;
	}

	GetHeaderInfo(pDcmFileFormat, DCM_FrameTime, &dcmElement);
	pGeneralDcmInfo->m_fFrameTime; // UNI_DCM_FRAME_TIME

	GetHeaderInfo(pDcmFileFormat, DCM_FrameDelay, &dcmElement);
	pGeneralDcmInfo->m_fFrameDelay; // UNI_DCM_FRAME_DELAY

	GetHeaderInfo(pDcmFileFormat, DCM_LossyImageCompression, &dcmElement);
	pGeneralDcmInfo->m_strLossyImageCompression = dcmElement.strValue; // UNI_DCM_LOSSY_IMAGE_COMPRESSION

	GetHeaderInfo(pDcmFileFormat, DCM_LossyImageCompressionRatio, &dcmElement);
	pGeneralDcmInfo->m_strLossyImageCompressionRatio = dcmElement.strValue; // UNI_DCM_LOSSY_IMAGE_COMPRESSION_RATIO

	GetHeaderInfo(pDcmFileFormat, DCM_Manufacturer, &dcmElement);
	pGeneralDcmInfo->m_strManufacturer = dcmElement.strValue; // 

	GetHeaderInfo(pDcmFileFormat, DCM_ManufacturerModelName, &dcmElement);
	pGeneralDcmInfo->m_strManufacturerModelName = dcmElement.strValue; // 
	

	return TRUE;
}

BOOL CUniDcmHeader::GetGeneralHeaderInfoN(DcmFileFormat* pDcmFileFormat, CGeneralDcmInfo* pGeneralDcmInfo /* In and Out */)
{
	if (pDcmFileFormat == NULL || pGeneralDcmInfo == NULL) return FALSE;

	if (pDcmFileFormat->isEmpty() == TRUE) return FALSE;

	CDcmElement dcmElement;
	/*
	GetHeaderInfo(pDcmFileFormat, UNI_DCM_PATIENTS_NAME, &dcmElement);
	if (dcmElement.strValue.Find(L"IN") > -1)
	{
	ReplaceHeaderInfo(pDcmFileFormat, UNI_DCM_PATIENTS_NAME, L"WINEL_" + dcmElement.strValue.Right(2), TRUE);
	}
	GetHeaderInfo(pDcmFileFormat, UNI_DCM_PATIENT_ID, &dcmElement);
	if (dcmElement.strValue.Find(L"IN") > -1)
	{
	ReplaceHeaderInfo(pDcmFileFormat, UNI_DCM_PATIENT_ID, L"WINEL_" + dcmElement.strValue.Right(2), TRUE);
	}
	GetHeaderInfo(pDcmFileFormat, UNI_DCM_INSTITUTION_NAME, &dcmElement);
	if (dcmElement.strValue.Find(L"IN") > -1)
	{
	ReplaceHeaderInfo(pDcmFileFormat, UNI_DCM_INSTITUTION_NAeME, L"W_HOSPITAL", TRUE);
	}
	*/
	// meta elements

	GetHeaderInfo(pDcmFileFormat, DCM_MediaStorageSOPClassUID, &dcmElement);
	pGeneralDcmInfo->m_strMediaStorageSOPClassUID = dcmElement.strValue;		// 0002,0002

	GetHeaderInfo(pDcmFileFormat, DCM_MediaStorageSOPInstanceUID, &dcmElement);
	pGeneralDcmInfo->m_strMediaStorageSOPInstanceUID = dcmElement.strValue;		// 0002,0003

	GetHeaderInfo(pDcmFileFormat, DCM_TransferSyntaxUID, &dcmElement);
	pGeneralDcmInfo->m_strTransferSyntaxUID = dcmElement.strValue;				// 0002,0010

	GetHeaderInfo(pDcmFileFormat, DCM_ImplementationClassUID, &dcmElement);
	pGeneralDcmInfo->m_strImplementationClassUID = dcmElement.strValue;			// 0002,0012

	GetHeaderInfo(pDcmFileFormat, DCM_ImplementationVersionName, &dcmElement);
	pGeneralDcmInfo->m_strImplementationVersionName = dcmElement.strValue;		// 0002,0013

	GetHeaderInfo(pDcmFileFormat, DCM_SourceApplicationEntityTitle, &dcmElement);
	pGeneralDcmInfo->m_strSourceAETitle = dcmElement.strValue;					// 0002,0016

	GetHeaderInfo(pDcmFileFormat, DCM_SendingApplicationEntityTitle, &dcmElement);
	pGeneralDcmInfo->m_strSendingAETitle = dcmElement.strValue;					// 0002,0017

	GetHeaderInfo(pDcmFileFormat, DCM_ReceivingApplicationEntityTitle, &dcmElement);
	pGeneralDcmInfo->m_strReceivingAETitle = dcmElement.strValue;				// 0002,0018

	GetHeaderInfo(pDcmFileFormat, DCM_PrivateInformationCreatorUID, &dcmElement);
	pGeneralDcmInfo->m_strPrivateInformationCreatorUID = dcmElement.strValue;	// 0002,0100

	GetHeaderInfo(pDcmFileFormat, DCM_PrivateInformation, &dcmElement);
	pGeneralDcmInfo->m_strPrivateInformation = dcmElement.strValue;				// 0002,0102


																				// data elements
	// Patient Module
	GetHeaderInfo(pDcmFileFormat, DCM_PatientName, &dcmElement);
	pGeneralDcmInfo->m_strPatientName = dcmElement.strValue;			// UNI_DCM_PATIENTS_NAME   replace '^' to ' ' and makeUpper()

	GetHeaderInfo(pDcmFileFormat, DCM_PatientID, &dcmElement);
	pGeneralDcmInfo->m_strPatientID = dcmElement.strValue;				// UNI_DCM_PATIENT_ID

	GetHeaderInfo(pDcmFileFormat, DCM_PatientBirthDate, &dcmElement);
	//pGeneralDcmInfo->m_strPatientBirthDate = dcmElement.strValue;		// UNI_DCM_PATIENTS_BIRTH_DATE
	if (dcmElement.strValue.GetLength())
		pGeneralDcmInfo->m_strPatientBirthDate.Format(_T("%s-%s-%s"), dcmElement.strValue.Left(4), dcmElement.strValue.Mid(4, 2), dcmElement.strValue.Right(2));

	GetHeaderInfo(pDcmFileFormat, DCM_PatientSex, &dcmElement);
	pGeneralDcmInfo->m_strSex = dcmElement.strValue;					// UNI_DCM_PATIENTS_SEX

	GetHeaderInfo(pDcmFileFormat, DCM_PatientAge, &dcmElement);
	pGeneralDcmInfo->m_strAge = dcmElement.strValue;					// UNI_DCM_PATIENTS_AGE

	// Study Image Module
	GetHeaderInfo(pDcmFileFormat, DCM_SpecificCharacterSet, &dcmElement);
	pGeneralDcmInfo->m_strSpecificCharacterSet = dcmElement.strValue;	//	UNI_DCM_SPECIFIC_CHARACTER_SET

	GetHeaderInfo(pDcmFileFormat, DCM_SOPClassUID, &dcmElement);
	pGeneralDcmInfo->m_strSopClassUID = dcmElement.strValue;				// UNI_DCM_SOP_CLASS_UID

	GetHeaderInfo(pDcmFileFormat, DCM_StudyDate, &dcmElement);
	pGeneralDcmInfo->m_strStudyDate = dcmElement.strValue;				// UNI_DCM_STUDY_DATE, Format("%s-%s-%s",strStudyDate.Left(4),strStudyDate.Mid(4,2),strStudyDate.Right(2));
	if (dcmElement.strValue.GetLength())
		pGeneralDcmInfo->m_strStudyDate.Format(_T("%s-%s-%s"), dcmElement.strValue.Left(4), dcmElement.strValue.Mid(4, 2), dcmElement.strValue.Right(2));

	GetHeaderInfo(pDcmFileFormat, DCM_StudyTime, &dcmElement);
	pGeneralDcmInfo->m_strStudyTime = dcmElement.strValue;		// UNI_DCM_STUDY_TIME, m_strStudyTime.Format("%s00", strStudyTime);
	if (dcmElement.strValue.GetLength())
		pGeneralDcmInfo->m_strStudyTime.Format(_T("%s:%s:%s"), dcmElement.strValue.Left(2), dcmElement.strValue.Mid(2, 2), dcmElement.strValue.Mid(4, 2));

	GetHeaderInfo(pDcmFileFormat, DCM_AccessionNumber, &dcmElement);
	pGeneralDcmInfo->m_strAccessionNo = dcmElement.strValue;			// UNI_DCM_ACCESSION_NUMBER

	GetHeaderInfo(pDcmFileFormat, DCM_Modality, &dcmElement);
	pGeneralDcmInfo->m_strModality = dcmElement.strValue;				// UNI_DCM_MODALITY

	GetHeaderInfo(pDcmFileFormat, DCM_StudyDescription, &dcmElement);
	pGeneralDcmInfo->m_strStudyDescription = dcmElement.strValue;		// UNI_DCM_STUDY_DESCRIPTION

	GetHeaderInfo(pDcmFileFormat, DCM_StudyInstanceUID, &dcmElement);
	pGeneralDcmInfo->m_strStudyInstanceUID = dcmElement.strValue;		// UNI_DCM_STUDY_INSTANCE_UID

	GetHeaderInfo(pDcmFileFormat, DCM_StudyID, &dcmElement);
	pGeneralDcmInfo->m_strStudyID = dcmElement.strValue;				// UNI_DCM_STUDY_ID

	GetHeaderInfo(pDcmFileFormat, DCM_RETIRED_StudyComments, &dcmElement);
	pGeneralDcmInfo->m_strStudyComment = dcmElement.strValue;	// UNI_DCM_STUDY_COMMENTS

	GetHeaderInfo(pDcmFileFormat, DCM_InstitutionName, &dcmElement);
	pGeneralDcmInfo->m_strInstitutionName = dcmElement.strValue;	// UNI_DCM_INSTITUTION_NAME

	GetHeaderInfo(pDcmFileFormat, DCM_BodyPartExamined, &dcmElement);
	pGeneralDcmInfo->m_strBodypartExamined = dcmElement.strValue;

	// Series Module
	GetHeaderInfo(pDcmFileFormat, DCM_SeriesInstanceUID, &dcmElement);
	pGeneralDcmInfo->m_strSeriesInstanceUID = dcmElement.strValue;		// UNI_DCM_SERIES_INSTANCE_UID

	GetHeaderInfo(pDcmFileFormat, DCM_FrameOfReferenceUID, &dcmElement);
	pGeneralDcmInfo->m_strFrameOfReferenceUID = dcmElement.strValue;	// UNI_DCM_FRAME_OF_REFERENCE_UID

	GetHeaderInfo(pDcmFileFormat, DCM_SeriesNumber, &dcmElement);
	pGeneralDcmInfo->m_uSeriesNumber = _tstoi(dcmElement.strValue);		// UNI_DCM_SERIES_NUMBER

	GetHeaderInfo(pDcmFileFormat, DCM_SeriesDate, &dcmElement);
	//pGeneralDcmInfo->m_strSeriesDate = dcmElement.strValue;		// UNI_DCM_SERIES_DATE
	if (dcmElement.strValue.GetLength())
		pGeneralDcmInfo->m_strSeriesDate.Format(_T("%s-%s-%s"), dcmElement.strValue.Left(4), dcmElement.strValue.Mid(4, 2), dcmElement.strValue.Right(2));

	GetHeaderInfo(pDcmFileFormat, DCM_SeriesTime, &dcmElement);
	//pGeneralDcmInfo->m_strSeriesTime = dcmElement.strValue;		// UNI_DCM_SERIES_TIME
	if (dcmElement.strValue.GetLength())
		pGeneralDcmInfo->m_strSeriesTime.Format(_T("%s:%s:%s"), dcmElement.strValue.Left(2), dcmElement.strValue.Mid(2, 2), dcmElement.strValue.Mid(4, 2));

	GetHeaderInfo(pDcmFileFormat, DCM_SeriesDescription, &dcmElement);
	pGeneralDcmInfo->m_strSeriesDescription = dcmElement.strValue;		// UNI_DCM_SERIES_DESCRIPTION

																		// Image Module
	GetHeaderInfo(pDcmFileFormat, DCM_ImageType, &dcmElement);
	pGeneralDcmInfo->m_strImageType = dcmElement.strValue;				// UNI_DCM_IMAGE_TYPE

	GetHeaderInfo(pDcmFileFormat, DCM_SOPInstanceUID, &dcmElement);
	pGeneralDcmInfo->m_strSOPInstanceUID = dcmElement.strValue;		// UNI_DCM_SOP_INSTANCE_UID

	GetHeaderInfo(pDcmFileFormat, DCM_SamplesPerPixel, &dcmElement);
	pGeneralDcmInfo->m_nBytesPerPixel = _tstoi(dcmElement.strValue);		// UNI_DCM_SAMPLES_PER_PIXEL

	GetHeaderInfo(pDcmFileFormat, DCM_SamplesPerPixel, &dcmElement);
	pGeneralDcmInfo->m_nSamplePerPixel = _tstoi(dcmElement.strValue);

	GetHeaderInfo(pDcmFileFormat, DCM_PhotometricInterpretation, &dcmElement);
	pGeneralDcmInfo->m_strPhotoInterp = dcmElement.strValue;
	//pGeneralDcmInfo->m_nPhotoInterp = _tstoi(dcmElement.strValue);			// UNI_DCM_PHOTOMETRIC_INTERPRETATION

	GetHeaderInfo(pDcmFileFormat, DCM_BitsAllocated, &dcmElement);
	pGeneralDcmInfo->m_nBitsAllocated = _tstoi(dcmElement.strValue);		// UNI_DCM_BITS_ALLOCATED

	GetHeaderInfo(pDcmFileFormat, DCM_BitsStored, &dcmElement);
	pGeneralDcmInfo->m_nBitsStored = _tstoi(dcmElement.strValue);			// UNI_DCM_BITS_STORED

	GetHeaderInfo(pDcmFileFormat, DCM_PixelRepresentation, &dcmElement);
	pGeneralDcmInfo->m_nPixelRep = _tstoi(dcmElement.strValue);			// UNI_DCM_PIXEL_REPRESENTATION

	GetHeaderInfo(pDcmFileFormat, DCM_SmallestImagePixelValue, &dcmElement);
	pGeneralDcmInfo->m_nMinPixel = _tstoi(dcmElement.strValue);			// UNI_DCM_SMALLEST_IMAGE_PIXEL_VALUE

	GetHeaderInfo(pDcmFileFormat, DCM_LargestImagePixelValue, &dcmElement);
	pGeneralDcmInfo->m_nMaxPixel = _tstoi(dcmElement.strValue);			// UNI_DCM_LARGEST_IMAGE_PIXEL_VALUE

	GetHeaderInfo(pDcmFileFormat, DCM_Columns, &dcmElement);
	pGeneralDcmInfo->m_nImageWidth = _tstoi(dcmElement.strValue);			// UNI_DCM_COLUMNS

	GetHeaderInfo(pDcmFileFormat, DCM_Rows, &dcmElement);
	pGeneralDcmInfo->m_nImageHeight = _tstoi(dcmElement.strValue);			// UNI_DCM_ROWS

	GetHeaderInfo(pDcmFileFormat, DCM_PixelPaddingValue, &dcmElement);
	pGeneralDcmInfo->m_bPixelPadingVaule;	// UNI_DCM_PIXEL_PADDING_VALUE

	GetHeaderInfo(pDcmFileFormat, DCM_PlanarConfiguration, &dcmElement);
	pGeneralDcmInfo->m_nPlanarConfiguration = _tstoi(dcmElement.strValue);	// UNI_DCM_PLANAR_CONFIGURATION

	GetHeaderInfo(pDcmFileFormat, DCM_RescaleSlope, &dcmElement);
	pGeneralDcmInfo->m_fRescaleSlop = _tstof(dcmElement.strValue);		// UNI_DCM_RESCALE_SLOPE

	GetHeaderInfo(pDcmFileFormat, DCM_RescaleIntercept, &dcmElement);
	pGeneralDcmInfo->m_nRescaleIntercept = _tstoi(dcmElement.strValue);	// UNI_DCM_RESCALE_INTERCEPT

	GetHeaderInfo(pDcmFileFormat, DCM_WindowCenter, &dcmElement);
	pGeneralDcmInfo->m_nWindowCenter = _tstoi(dcmElement.strValue);		// UNI_DCM_WINDOW_CENTER

	GetHeaderInfo(pDcmFileFormat, DCM_WindowWidth, &dcmElement);
	pGeneralDcmInfo->m_nWindowWidth = _tstoi(dcmElement.strValue);			// UNI_DCM_WINDOW_WIDTH

	GetHeaderInfo(pDcmFileFormat, DCM_HighBit, &dcmElement);
	pGeneralDcmInfo->m_nHighBit = _tstoi(dcmElement.strValue);			// UNI_DCM_HIGH_BIT

																		// lookup table, presentation state


	GetHeaderInfo(pDcmFileFormat, DCM_AcquisitionNumber, &dcmElement);
	pGeneralDcmInfo->m_uAcquisitionNumber = _tstoi(dcmElement.strValue);	// UNI_DCM_ACQUISITION_NUMBER

	GetHeaderInfo(pDcmFileFormat, DCM_InstanceNumber, &dcmElement);
	pGeneralDcmInfo->m_uImageNo = _tstoi(dcmElement.strValue);				// UNI_DCM_INSTANCE_NUMBER

	GetHeaderInfo(pDcmFileFormat, DCM_NumberOfFrames, &dcmElement);	// Total Number
	pGeneralDcmInfo->m_uNoOfMultiFrame = _tstoi(dcmElement.strValue);		// UNI_DCM_NUMBER_OF_FRAMES

	// Masking Module

	GetHeaderInfo(pDcmFileFormat, DCM_PatientOrientation, &dcmElement);
	pGeneralDcmInfo->m_strPatientOrientation = dcmElement.strValue; // UNI_DCM_PATIENT_ORIENTATION, 0x00200020 need to split into 3 float values, char m_cRight, m_cBottom; // Patient Orientation

	GetHeaderInfo(pDcmFileFormat, DCM_ImagePositionPatient, &dcmElement);
	pGeneralDcmInfo->m_strImagePositionPatient = dcmElement.strValue;// UNI_DCM_IMAGE_POSITION_PATIENT,  0x00200032, image position need to split into 3 float values, ex) m_fImagePosition[3]
	int nFirst = dcmElement.strValue.Find(_T('\\'));
	if (nFirst > 0)
	{
		CString str0, str1, str2, strTemp;
		str0 = dcmElement.strValue.Left(nFirst);
		strTemp = dcmElement.strValue.Right(dcmElement.strValue.GetLength() - (nFirst + 1));
		str1 = strTemp.Left(strTemp.Find(_T('\\')));
		str2 = strTemp.Right(strTemp.GetLength() - (strTemp.Find(_T('\\')) + 1));

		pGeneralDcmInfo->m_fImagePosition[0] = _tstof(str0);
		pGeneralDcmInfo->m_fImagePosition[1] = _tstof(str1);
		pGeneralDcmInfo->m_fImagePosition[2] = _tstof(str2);
	}
	GetHeaderInfo(pDcmFileFormat, DCM_ImageOrientationPatient, &dcmElement);
	pGeneralDcmInfo->m_strImageOrientationPatient = dcmElement.strValue;	//UNI_DCM_IMAGE_ORIENTATION_PATIENT, 0x00200037, image orientation need to split into 3 float values, ex) m_fImageOrientation[3]
	nFirst = dcmElement.strValue.Find(_T('\\'));
	if (nFirst > 0)
	{
		CString str0, str1, str2, strTemp;
		str0 = dcmElement.strValue.Left(nFirst);

		strTemp = dcmElement.strValue.Right(dcmElement.strValue.GetLength() - (nFirst + 1));
		nFirst = strTemp.Find(_T('\\'));
		str1 = strTemp.Left(nFirst);

		strTemp = strTemp.Right(strTemp.GetLength() - (nFirst + 1));
		nFirst = strTemp.Find(_T('\\'));
		str2 = strTemp.Left(nFirst);
		pGeneralDcmInfo->m_fImageOrientationRow[0] = _tstof(str1);
		pGeneralDcmInfo->m_fImageOrientationRow[1] = _tstof(str2);
		pGeneralDcmInfo->m_fImageOrientationRow[2] = _tstof(str2);

		strTemp = strTemp.Right(strTemp.GetLength() - (nFirst + 1));
		nFirst = strTemp.Find(_T('\\'));
		str0 = strTemp.Left(nFirst);

		strTemp = strTemp.Right(strTemp.GetLength() - (nFirst + 1));
		nFirst = strTemp.Find(_T('\\'));
		str1 = strTemp.Left(nFirst);

		strTemp = strTemp.Right(strTemp.GetLength() - (nFirst + 1));
		//nFirst = strTemp.Find(_T('\\'));
		str2 = strTemp;

		pGeneralDcmInfo->m_fImageOrientationColumn[0] = _tstof(str1);
		pGeneralDcmInfo->m_fImageOrientationColumn[1] = _tstof(str2);
		pGeneralDcmInfo->m_fImageOrientationColumn[2] = _tstof(str2);
	}
	//str2 = strTemp.Right(strTemp.GetLength() - (strTemp.Find(_T('\\')) + 1));
	/*
	if (pImage->m_cRight == 0 && pImage->m_cBottom == 0 && pImage->m_bCanScout)
	{
	pImage->m_cRight = GetOrientation(g_pMainWnd->m_Scout.GetRightOrient(acos(pImage->m_fImageOrientation[0])*(180/PI),acos(pImage->m_fImageOrientation[1])*(180/PI),acos(pImage->m_fImageOrientation[2])*(180/PI),
	acos(pImage->m_fImageOrientation[3])*(180/PI),acos(pImage->m_fImageOrientation[4])*(180/PI),acos(pImage->m_fImageOrientation[5])*(180/PI)));

	pImage->m_cBottom = GetOrientation(g_pMainWnd->m_Scout.GetBottomOrient(acos(pImage->m_fImageOrientation[0])*(180/PI),acos(pImage->m_fImageOrientation[1])*(180/PI),acos(pImage->m_fImageOrientation[2])*(180/PI),
	acos(pImage->m_fImageOrientation[3])*(180/PI),acos(pImage->m_fImageOrientation[4])*(180/PI),acos(pImage->m_fImageOrientation[5])*(180/PI)));
	}
	*/
	_tstoi(dcmElement.strValue);
	_tstof(dcmElement.strValue);

	GetHeaderInfo(pDcmFileFormat, DCM_SliceThickness, &dcmElement);
	pGeneralDcmInfo->m_fSliceThickness = _tstof(dcmElement.strValue);; //UNI_DCM_SLICE_THICKNESS

	GetHeaderInfo(pDcmFileFormat, DCM_SpacingBetweenSlices, &dcmElement);
	pGeneralDcmInfo->m_fSpacingBetweenSlices = _tstof(dcmElement.strValue); // UNI_DCM_SPACING_BETWEEN_SLICES

	GetHeaderInfo(pDcmFileFormat, DCM_InversionTime, &dcmElement);
	pGeneralDcmInfo->m_fInversionTime = _tstof(dcmElement.strValue);// UNI_DCM_INVERSION_TIME

	GetHeaderInfo(pDcmFileFormat, DCM_RepetitionTime, &dcmElement);
	pGeneralDcmInfo->m_fRepetitionTime = _tstof(dcmElement.strValue);// UNI_DCM_REPETITION_TIME

	GetHeaderInfo(pDcmFileFormat, DCM_EchoTime, &dcmElement);
	pGeneralDcmInfo->m_fEchoTime = _tstof(dcmElement.strValue); // UNI_DCM_ECHO_TIME

	GetHeaderInfo(pDcmFileFormat, DCM_KVP, &dcmElement);
	pGeneralDcmInfo->m_fKVP = _tstof(dcmElement.strValue);// UNI_DCM_KVP

	GetHeaderInfo(pDcmFileFormat, DCM_ContentTime, &dcmElement);
	pGeneralDcmInfo->m_strImageTime = dcmElement.strValue; // 1.UNI_DCM_CONTENT_TIME or 2.UNI_DCM_ACQUISITION_TIME
	if (pGeneralDcmInfo->m_strImageTime.IsEmpty())
	{
		GetHeaderInfo(pDcmFileFormat, DCM_AcquisitionTime, &dcmElement);
		pGeneralDcmInfo->m_strImageTime = dcmElement.strValue;
	}
	if (dcmElement.strValue.GetLength())
		pGeneralDcmInfo->m_strImageTime.Format(_T("%s:%s:%s"), dcmElement.strValue.Left(2), dcmElement.strValue.Mid(2, 2), dcmElement.strValue.Mid(4, 2));

	GetHeaderInfo(pDcmFileFormat, DCM_ContentDate, &dcmElement);
	pGeneralDcmInfo->m_strImageDate = dcmElement.strValue; // 1.UNI_DCM_CONTENT_DATE or 2.UNI_DCM_ACQUISITION_DATE
	if (pGeneralDcmInfo->m_strImageDate.IsEmpty())
	{
		GetHeaderInfo(pDcmFileFormat, DCM_AcquisitionDate, &dcmElement);
		pGeneralDcmInfo->m_strImageDate = dcmElement.strValue;
	}
	if (dcmElement.strValue.GetLength())
		pGeneralDcmInfo->m_strImageDate.Format(_T("%s-%s-%s"), dcmElement.strValue.Left(4), dcmElement.strValue.Mid(4, 2), dcmElement.strValue.Right(2));

	GetHeaderInfo(pDcmFileFormat, DCM_ScanningSequence, &dcmElement);
	pGeneralDcmInfo->m_strScanningSequence = dcmElement.strValue; // UNI_DCM_SCANNING_SEQUENCE

	GetHeaderInfo(pDcmFileFormat, DCM_SequenceName, &dcmElement);
	pGeneralDcmInfo->m_strSequenceName = dcmElement.strValue;	// UNI_DCM_SEQUENCE_NAME

	GetHeaderInfo(pDcmFileFormat, DCM_ReceiveCoilName, &dcmElement);
	pGeneralDcmInfo->m_strReceivingCoil = dcmElement.strValue; // UNI_DCM_RECEIVE_COIL_NAME

															   //GetHeaderInfo(pDcmFileFormat, UNI_DCM_ACQUISITION_MATRIX, &dcmElement);
															   //pGeneralDcmInfo->m_nAcquisitionMatrix[3];//UNI_DCM_ACQUISITION_MATRIX

	GetHeaderInfo(pDcmFileFormat, DCM_PercentPhaseFieldOfView, &dcmElement);
	pGeneralDcmInfo->m_nDiameter; // UNI_DCM_PERCENT_PHASE_FIELD_OF_VIEW

	GetHeaderInfo(pDcmFileFormat, DCM_ReconstructionDiameter, &dcmElement);
	pGeneralDcmInfo->m_nPhaseFov; // UNI_DCM_RECONSTRUCTION_DIAMETER

	pGeneralDcmInfo->m_nFOV; //  = nDiameter * 10000 + nPhaseFov;

	GetHeaderInfo(pDcmFileFormat, DCM_XRayTubeCurrent, &dcmElement);
	pGeneralDcmInfo->m_nMAS; // UNI_DCM_X_RAY_TUBE_CURRENT

							 // UNI_DCM_PIXEL_SPACING, Check the pixel spacing is not different or something
	GetHeaderInfo(pDcmFileFormat, DCM_PixelSpacing, &dcmElement);
	int nCenter = dcmElement.strValue.Find(_T('\\'));
	if (nCenter > 0)
	{
		CString strPixelXSpacing = dcmElement.strValue.Left(nCenter);
		CString strPixelYSpacing = dcmElement.strValue.Right(dcmElement.strValue.GetLength() - (nCenter + 1));
		pGeneralDcmInfo->m_fRealPixelXSpacing = _tstof(strPixelXSpacing);
		pGeneralDcmInfo->m_fRealPixelYSpacing = _tstof(strPixelYSpacing);
	}
	else
	{
		pGeneralDcmInfo->m_fRealPixelXSpacing = 0;
		pGeneralDcmInfo->m_fRealPixelYSpacing = 0;
	}
	if (pGeneralDcmInfo->m_fRealPixelYSpacing <= 0.0 || pGeneralDcmInfo->m_fRealPixelXSpacing <= 0.0) {
		pGeneralDcmInfo->m_fRealPixelXSpacing = pGeneralDcmInfo->m_fRealPixelYSpacing = 0.0;
	}
	if (pGeneralDcmInfo->m_fRealPixelYSpacing == 0.0 && pGeneralDcmInfo->m_fRealPixelXSpacing != 0.0) {
		pGeneralDcmInfo->m_fRealPixelXSpacing = pGeneralDcmInfo->m_fRealPixelYSpacing = 0.0;
	}
	if (pGeneralDcmInfo->m_fRealPixelXSpacing == 0.0 && pGeneralDcmInfo->m_fRealPixelYSpacing != 0.0) {
		pGeneralDcmInfo->m_fRealPixelXSpacing = pGeneralDcmInfo->m_fRealPixelYSpacing = 0.0;
	}

	// UNI_DCM_IMAGER_PIXEL_SPACING, use if pixel spacing is zero.
	GetHeaderInfo(pDcmFileFormat, DCM_ImagerPixelSpacing, &dcmElement);
	nCenter = dcmElement.strValue.Find(_T('\\'));
	if (nCenter > 0)
	{
		CString strImagerPixelXSpacing = dcmElement.strValue.Left(nCenter);
		CString strImagerPixelYSpacing = dcmElement.strValue.Right(dcmElement.strValue.GetLength() - (nCenter + 1));
		pGeneralDcmInfo->m_fImagerPixelXSpacing = _tstof(strImagerPixelXSpacing);
		pGeneralDcmInfo->m_fImagerPixelYSpacing = _tstof(strImagerPixelYSpacing);
	}
	else
	{
		pGeneralDcmInfo->m_fImagerPixelXSpacing = 0;
		pGeneralDcmInfo->m_fImagerPixelYSpacing = 0;
	}
	if (pGeneralDcmInfo->m_fRealPixelXSpacing == 0.0 && pGeneralDcmInfo->m_fRealPixelYSpacing == 0.0)
	{
		pGeneralDcmInfo->m_fRealPixelXSpacing = pGeneralDcmInfo->m_fImagerPixelXSpacing;
		pGeneralDcmInfo->m_fRealPixelYSpacing = pGeneralDcmInfo->m_fImagerPixelYSpacing;
	}

	pGeneralDcmInfo->m_nPixelDataLength = pGeneralDcmInfo->m_nImageWidth * pGeneralDcmInfo->m_nImageHeight * pGeneralDcmInfo->m_nBytesPerPixel; // pImage->m_nImageWidth * pImage->m_nImageHeight * pImage->m_nBytesPerPixel;

																																				// Region
																																				// Curve
																																				// DICOM Overlay

	GetHeaderInfo(pDcmFileFormat, DCM_PixelAspectRatio, &dcmElement);
	nCenter = dcmElement.strValue.Find(_T('\\'));
	if (nCenter > 0)
	{
		CString strPixelAspectRatioHeight = dcmElement.strValue.Left(nCenter);
		CString strPixelAspectRatioWidth = dcmElement.strValue.Right(dcmElement.strValue.GetLength() - (nCenter + 1));
		pGeneralDcmInfo->m_nPixelAspectRatioHeight = _tstoi(strPixelAspectRatioHeight);
		pGeneralDcmInfo->m_nPixelAspectRatioWidth = _tstoi(strPixelAspectRatioWidth);
	}
	else
	{
		pGeneralDcmInfo->m_nPixelAspectRatioHeight = 0;
		pGeneralDcmInfo->m_nPixelAspectRatioWidth = 0;
	}

	GetHeaderInfo(pDcmFileFormat, DCM_FrameTime, &dcmElement);
	pGeneralDcmInfo->m_fFrameTime; // UNI_DCM_FRAME_TIME

	GetHeaderInfo(pDcmFileFormat, DCM_FrameDelay, &dcmElement);
	pGeneralDcmInfo->m_fFrameDelay; // UNI_DCM_FRAME_DELAY

	GetHeaderInfo(pDcmFileFormat, DCM_LossyImageCompression, &dcmElement);
	pGeneralDcmInfo->m_strLossyImageCompression = dcmElement.strValue; // UNI_DCM_LOSSY_IMAGE_COMPRESSION

	GetHeaderInfo(pDcmFileFormat, DCM_LossyImageCompressionRatio, &dcmElement);
	pGeneralDcmInfo->m_strLossyImageCompressionRatio = dcmElement.strValue; // UNI_DCM_LOSSY_IMAGE_COMPRESSION_RATIO

	GetHeaderInfo(pDcmFileFormat, DCM_Manufacturer, &dcmElement);
	pGeneralDcmInfo->m_strManufacturer = dcmElement.strValue; // 

	GetHeaderInfo(pDcmFileFormat, DCM_ManufacturerModelName, &dcmElement);
	pGeneralDcmInfo->m_strManufacturerModelName = dcmElement.strValue; // 

	return TRUE;
}

BOOL CUniDcmHeader::GetHeaderInfo(DcmFileFormat* pDcmFileFormat, UINT uTag, CDcmElement* pDcmElement)
{
	if (!(pDcmFileFormat != NULL && pDcmElement != NULL))
	{
		if (pDcmElement != NULL) pDcmElement->Clear();
		return FALSE;
	}
	if (pDcmFileFormat->isEmpty() == TRUE)
	{
		if (pDcmElement != NULL) pDcmElement->Clear();
		return FALSE;
	}

	DcmDataset *dataset = pDcmFileFormat->getDataset();
	DcmMetaInfo* metaInfo = pDcmFileFormat->getMetaInfo();
	DcmElement* pResultElement = NULL;
	DcmTagKey dcmTagKey;
	OFCondition cond;
	OFString value;
	CStringA str;
	UINT uGroup = 0, uElement = 0;
	uGroup = (uTag & 0xFFFF0000) >> 16;
	uElement = uTag & 0x0000FFFF;
	dcmTagKey.setGroup(uGroup);
	dcmTagKey.setElement(uElement);

	pDcmElement->Clear();
	//if (uTag < UNI_DCM_PRIVATE_INFORMATION) // end of meta information in DICOM Standard.
	if (uGroup <= DCM_PrivateInformation.getGroup() && uElement <= DCM_PrivateInformation.getElement()) // end of meta information in DICOM Standard.
	{
		cond = metaInfo->findAndGetElement(dcmTagKey, pResultElement, FALSE, FALSE);
		if (cond.bad()) return FALSE;

		// Write Item Information
		pDcmElement->uGTag = pResultElement->getGTag();
		pDcmElement->uETag = pResultElement->getETag();

		DcmTag tag = pResultElement->getTag();
		str = tag.getTagName();
		pDcmElement->strTagName = str;

		DcmVR VR(pResultElement->getVR());
		str = VR.getValidVRName();
		pDcmElement->strVR = str;

		pDcmElement->uVM = pResultElement->getVM();
		pDcmElement->uLength = pResultElement->getLengthField();

		pDcmElement->GenStrTag(); // for tag, vr, vm

		pDcmElement->strValue = _T("");
		pDcmElement->uElementType = CDcmElement::ElementType::NE;
		if (((DcmElement*)(pResultElement))->getOFStringArray(value).good())
		{
			str = value.c_str();
			pDcmElement->strValue = str;
		}
	}
	else // data set
	{
		cond = dataset->findAndGetElement(dcmTagKey, pResultElement, FALSE, FALSE);
		if (cond.bad()) return FALSE;

		// Write Item Information
		pDcmElement->uGTag = pResultElement->getGTag();
		pDcmElement->uETag = pResultElement->getETag();

		DcmTag tag = pResultElement->getTag();
		str = tag.getTagName();
		pDcmElement->strTagName = str;

		DcmVR VR(pResultElement->getVR());
		str = VR.getValidVRName();
		pDcmElement->strVR = str;

		pDcmElement->uVM = pResultElement->getVM();
		pDcmElement->uLength = pResultElement->getLengthField();

		pDcmElement->GenStrTag(); // for tag, vr, vm

		pDcmElement->strValue = _T("");
		pDcmElement->uElementType = CDcmElement::ElementType::NE;
		if (((DcmElement*)(pResultElement))->getOFStringArray(value).good())
		{
			str = value.c_str();
			pDcmElement->strValue = str;
		}
	}

	return TRUE;
}

BOOL CUniDcmHeader::GetHeaderInfo(CString strFileRead, DcmTagKey& dcmTag, CDcmElement* pElement)
{
	OFString value;
	CStringA str;
	DcmFileFormat fileformat;
	str = strFileRead; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
	const char * filename;
	filename = str;

	if (fileformat.loadFile(filename).good())
	{
		if (GetHeaderInfo(&fileformat, dcmTag, pElement) == FALSE)
		{
			return FALSE;
		}
	}
	return TRUE;
}

BOOL CUniDcmHeader::GetHeaderInfo(DcmFileFormat* pDcmFileFormat, DcmTagKey& dcmTag, CDcmElement* pDcmElement)
{
	if (!(pDcmFileFormat != NULL && pDcmElement != NULL))
	{
		if (pDcmElement != NULL) pDcmElement->Clear();
		return FALSE;
	}
	if (pDcmFileFormat->isEmpty() == TRUE)
	{
		if (pDcmElement != NULL) pDcmElement->Clear();
		return FALSE;
	}

	DcmDataset *dataset = pDcmFileFormat->getDataset();
	DcmMetaInfo* metaInfo = pDcmFileFormat->getMetaInfo();
	DcmElement* pResultElement = NULL;
	//DcmTagKey dcmTagKey;
	OFCondition cond;
	OFString value;
	CStringA str;
	//UINT uGroup = 0, uElement = 0;
	//uGroup = (uTag & 0xFFFF0000) >> 16;
	//uElement = uTag & 0x0000FFFF;
	//dcmTagKey.setGroup(uGroup);
	//dcmTagKey.setElement(uElement);

	pDcmElement->Clear();
	if (dcmTag.getGroup() <= DCM_PrivateInformation.getGroup()) // end of meta information in DICOM Standard.
	{
		cond = metaInfo->findAndGetElement(dcmTag, pResultElement, FALSE, FALSE);
		if (cond.bad()) return FALSE;

		// Write Item Information
		pDcmElement->uGTag = pResultElement->getGTag();
		pDcmElement->uETag = pResultElement->getETag();

		DcmTag tag = pResultElement->getTag();
		str = tag.getTagName();
		pDcmElement->strTagName = str;

		DcmVR VR(pResultElement->getVR());
		str = VR.getValidVRName();
		pDcmElement->strVR = str;

		pDcmElement->uVM = pResultElement->getVM();
		pDcmElement->uLength = pResultElement->getLengthField();

		pDcmElement->GenStrTag(); // for tag, vr, vm

		pDcmElement->strValue = _T("");
		pDcmElement->uElementType = CDcmElement::ElementType::NE;
		if (((DcmElement*)(pResultElement))->getOFStringArray(value).good())
		{
			str = value.c_str();
			pDcmElement->strValue = str;
		}
	}
	else // data set
	{
		cond = dataset->findAndGetElement(dcmTag, pResultElement, FALSE, FALSE);
		if (cond.bad()) return FALSE;

		// Write Item Information
		pDcmElement->uGTag = pResultElement->getGTag();
		pDcmElement->uETag = pResultElement->getETag();

		DcmTag tag = pResultElement->getTag();
		str = tag.getTagName();
		pDcmElement->strTagName = str;

		DcmVR VR(pResultElement->getVR());
		str = VR.getValidVRName();
		pDcmElement->strVR = str;

		pDcmElement->uVM = pResultElement->getVM();
		pDcmElement->uLength = pResultElement->getLengthField();

		pDcmElement->GenStrTag(); // for tag, vr, vm

		pDcmElement->strValue = _T("");
		pDcmElement->uElementType = CDcmElement::ElementType::NE;
		if (((DcmElement*)(pResultElement))->getOFStringArray(value).good())
		{
			str = value.c_str();
			pDcmElement->strValue = str;
		}
	}
	return TRUE;
}

BOOL CUniDcmHeader::GetHeaderInfo(CString strFileRead, UINT uTag, CDcmElement* pElement)
{
	OFString value;
	CStringA str;
	DcmFileFormat fileformat;
	str = strFileRead; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
	const char * filename;
	filename = str;

	if (fileformat.loadFile(filename).good())
	{
		if (GetHeaderInfo(&fileformat, uTag, pElement) == FALSE)
		{
			return FALSE;
		}
	}
	return TRUE;
}

BOOL CUniDcmHeader::GetSeqInfo(DcmFileFormat* pDcmFileFormat, UINT uTag, CObList* pElementList)
{
	if (!(pDcmFileFormat != NULL && pElementList != NULL))
	{
		if (pElementList != NULL) pElementList->RemoveAll();
		return FALSE;
	}
	if (pDcmFileFormat->isEmpty() == TRUE)
	{
		if (pElementList != NULL) pElementList->RemoveAll();
		return FALSE;
	}

	DcmDataset *dataset = pDcmFileFormat->getDataset();
	DcmMetaInfo* metaInfo = pDcmFileFormat->getMetaInfo();
	DcmList* listSeq = NULL;
	DcmObject* pDcmObject = NULL;
	CDcmElement* pDcmElement = NULL;
	DcmElement* pResultElement = NULL;
	DcmTagKey dcmTagKey;
	OFCondition cond;
	OFString value;
	CStringA str;
	UINT uGroup = 0, uElement = 0;
	uGroup = (uTag & 0xFFFF0000) >> 16;
	uElement = uTag & 0x0000FFFF;
	dcmTagKey.setGroup(uGroup);
	dcmTagKey.setElement(uElement);

	pDcmElement = new CDcmElement;
	pDcmElement->Clear();
	//if (uTag < UNI_DCM_PRIVATE_INFORMATION) // end of meta information in DICOM Standard.
	if (uGroup <= DCM_PrivateInformation.getGroup() && uElement <= DCM_PrivateInformation.getElement()) // end of meta information in DICOM Standard.
	{
		cond = metaInfo->findAndGetElement(dcmTagKey, pResultElement, FALSE, FALSE);
		if (cond.bad()) return FALSE;

		// Write Item Information
		pDcmElement->uGTag = pResultElement->getGTag();
		pDcmElement->uETag = pResultElement->getETag();

		DcmTag tag = pResultElement->getTag();
		str = tag.getTagName();
		pDcmElement->strTagName = str;

		DcmVR VR(pResultElement->getVR());
		str = VR.getValidVRName();
		pDcmElement->strVR = str;

		pDcmElement->uVM = pResultElement->getVM();
		pDcmElement->uLength = pResultElement->getLengthField();

		pDcmElement->GenStrTag(); // for tag, vr, vm

		pDcmElement->strValue = _T("");
		if (((DcmElement*)(pResultElement))->getOFStringArray(value).good())
		{
			str = value.c_str();
			pDcmElement->strValue = str;
		}
		if (pDcmElement->strVR.MakeUpper() == _T("SQ"))
		{
			pDcmElement->uElementType = CDcmElement::ElementType::SE;

			DcmSequenceOfItems* pDcmSeq = NULL;
			pDcmSeq = (DcmSequenceOfItems*)pResultElement; // if sequence, DcmObject pointer is DcmSequenceOfItem pointer
			int nCount = pDcmSeq->card(); // get number of item.

			DcmItem* pDcmItem = NULL;
			pDcmElement = NULL;

			//item
			for (int i = 0; i < nCount; i++)
			{
				pDcmItem = pDcmSeq->getItem(i);
				if (pDcmItem != NULL) // write item
				{
					pDcmElement = NULL;
					pDcmElement = new CDcmElement;
					// Write Item Information
					pDcmElement->uGTag = pDcmItem->getGTag();
					pDcmElement->uETag = pDcmItem->getETag();

					DcmTag tag = pDcmItem->getTag();
					str = tag.getTagName();
					pDcmElement->strTagName = str;

					DcmVR VR(pDcmItem->getVR());
					str = VR.getValidVRName();
					pDcmElement->strVR = str;

					pDcmElement->uVM = pDcmItem->getVM();
					pDcmElement->uLength = pDcmItem->getLengthField();

					pDcmElement->GenStrTag(); // for tag, vr, vm

					pDcmElement->strValue = _T("");
					pDcmElement->uElementType = CDcmElement::ElementType::IT;
					if (pDcmElement != NULL)
					{
						pElementList->AddTail(pDcmElement);
					}
					// end writing item info

					// Sequence Element List of each Item
					listSeq = pDcmItem->GetElementList(); // get list of elements of sequence of each item
					listSeq->seek(ELP_first);
					do {
						pDcmElement = NULL;
						pDcmElement = new CDcmElement;

						pDcmObject = listSeq->get();
						if (pDcmObject != NULL)
						{
							pDcmElement->uGTag = pDcmObject->getGTag();
							pDcmElement->uETag = pDcmObject->getETag();

							DcmTag tag = pDcmObject->getTag();
							str = tag.getTagName();
							pDcmElement->strTagName = str;

							DcmVR VR(pDcmObject->getVR());
							str = VR.getValidVRName();
							pDcmElement->strVR = str;

							pDcmElement->uVM = pDcmObject->getVM();
							pDcmElement->uLength = pDcmObject->getLengthField();

							pDcmElement->GenStrTag(); // for tag, vr, vm
							pDcmElement->uElementType = CDcmElement::ElementType::IE;
							if (((DcmElement*)(pDcmObject))->getOFStringArray(value).good())
							{
								str = value.c_str();
								pDcmElement->strValue = str;
							}
							if (pDcmElement != NULL)
							{
								pElementList->AddTail(pDcmElement);
							}
						}
					} while (listSeq->seek(ELP_next));
				}
			}
		}
	}
	else // data set
	{
		cond = dataset->findAndGetElement(dcmTagKey, pResultElement, FALSE, FALSE);
		if (cond.bad()) return FALSE;

		// Write Item Information
		pDcmElement->uGTag = pResultElement->getGTag();
		pDcmElement->uETag = pResultElement->getETag();

		DcmTag tag = pResultElement->getTag();
		str = tag.getTagName();
		pDcmElement->strTagName = str;

		DcmVR VR(pResultElement->getVR());
		str = VR.getValidVRName();
		pDcmElement->strVR = str;

		pDcmElement->uVM = pResultElement->getVM();
		pDcmElement->uLength = pResultElement->getLengthField();

		pDcmElement->GenStrTag(); // for tag, vr, vm

		pDcmElement->strValue = _T("");
		pDcmElement->uElementType = CDcmElement::ElementType::NE;
		if (((DcmElement*)(pResultElement))->getOFStringArray(value).good())
		{
			str = value.c_str();
			pDcmElement->strValue = str;
		}
		if (pDcmElement->strVR.MakeUpper() == _T("SQ"))
		{
			pDcmElement->uElementType = CDcmElement::ElementType::SE;

			DcmSequenceOfItems* pDcmSeq = NULL;
			pDcmSeq = (DcmSequenceOfItems*)pResultElement; // if sequence, DcmObject pointer is DcmSequenceOfItem pointer
			int nCount = pDcmSeq->card(); // get number of item.

			DcmItem* pDcmItem = NULL;
			pDcmElement = NULL;

			//item
			for (int i = 0; i < nCount; i++)
			{
				pDcmItem = pDcmSeq->getItem(i);
				if (pDcmItem != NULL) // write item
				{
					pDcmElement = NULL;
					pDcmElement = new CDcmElement;
					// Write Item Information
					pDcmElement->uGTag = pDcmItem->getGTag();
					pDcmElement->uETag = pDcmItem->getETag();

					DcmTag tag = pDcmItem->getTag();
					str = tag.getTagName();
					pDcmElement->strTagName = str;

					DcmVR VR(pDcmItem->getVR());
					str = VR.getValidVRName();
					pDcmElement->strVR = str;

					pDcmElement->uVM = pDcmItem->getVM();
					pDcmElement->uLength = pDcmItem->getLengthField();

					pDcmElement->GenStrTag(); // for tag, vr, vm

					pDcmElement->strValue = _T("");
					pDcmElement->uElementType = CDcmElement::ElementType::IT;
					if (pDcmElement != NULL)
					{
						pElementList->AddTail(pDcmElement);
					}
					// end writing item info

					// Sequence Element List of each Item
					listSeq = pDcmItem->GetElementList(); // get list of elements of sequence of each item
					listSeq->seek(ELP_first);
					do {
						pDcmElement = NULL;
						pDcmElement = new CDcmElement;

						pDcmObject = listSeq->get();
						if (pDcmObject != NULL)
						{
							pDcmElement->uGTag = pDcmObject->getGTag();
							pDcmElement->uETag = pDcmObject->getETag();

							DcmTag tag = pDcmObject->getTag();
							str = tag.getTagName();
							pDcmElement->strTagName = str;

							DcmVR VR(pDcmObject->getVR());
							str = VR.getValidVRName();
							pDcmElement->strVR = str;

							pDcmElement->uVM = pDcmObject->getVM();
							pDcmElement->uLength = pDcmObject->getLengthField();

							pDcmElement->GenStrTag(); // for tag, vr, vm
							pDcmElement->uElementType = CDcmElement::ElementType::IE;
							if (((DcmElement*)(pDcmObject))->getOFStringArray(value).good())
							{
								str = value.c_str();
								pDcmElement->strValue = str;
							}
							if (pDcmElement != NULL)
							{
								pElementList->AddTail(pDcmElement);
							}
						}
					} while (listSeq->seek(ELP_next));
				}
			}
		}
	}

	return TRUE;
}


BOOL CUniDcmHeader::ReplaceHeaderInfo(DcmFileFormat* pDcmFileFormat, UINT uTag, CString strValue, bool bReplace)
{
	if (!(pDcmFileFormat != NULL))
	{
		return FALSE;
	}
	if (pDcmFileFormat->isEmpty() == TRUE)
	{
		return FALSE;
	}
	DcmDataset *dataset = pDcmFileFormat->getDataset();
	DcmMetaInfo* metaInfo = pDcmFileFormat->getMetaInfo();
	DcmElement* pResultElement = NULL;
	DcmTagKey dcmTagKey;
	OFCondition cond;
	OFString value;
	CStringA str;
	UINT uGroup = 0, uElement = 0;
	uGroup = (uTag & 0xFFFF0000) >> 16;
	uElement = uTag & 0x0000FFFF;
	dcmTagKey.setGroup(uGroup);
	dcmTagKey.setElement(uElement);
	str = strValue;
	const char* cValue = str.GetBuffer(0);

	//if (uTag <= DCM_PrivateInformation.getGroup()) // end of meta information in DICOM Standard.
	if (uGroup <= DCM_PrivateInformation.getGroup() && uElement <= DCM_PrivateInformation.getElement()) // end of meta information in DICOM Standard.
	{
		cond = metaInfo->findAndGetElement(dcmTagKey, pResultElement, FALSE, FALSE);
		if (cond.good())
		{
			const DcmTag tag = pResultElement->getTag();

			cond = metaInfo->putAndInsertString(tag, cValue, bReplace);

			if (cond.bad()) return FALSE;
		}
	}
	else // data set
	{
		cond = dataset->findAndGetElement(dcmTagKey, pResultElement, FALSE, FALSE);
		if (cond.good())
		{
			const DcmTag tag = pResultElement->getTag();

			cond = dataset->putAndInsertString(tag, cValue, bReplace);

			if (cond.bad()) return FALSE;
		}
	}
	return TRUE;
}

BOOL CUniDcmHeader::GetHeaderInfo(DcmDataset* pDcmData, DcmTagKey& dcmTag, CDcmElement* pDcmElement)
{
	DcmDataset *dataset = NULL;
	dataset = pDcmData;
	DcmElement* pResultElement = NULL;
	DcmTagKey dcmTagKey;
	OFCondition cond;
	OFString value;
	CStringA str;
	dcmTagKey = dcmTag;
	pDcmElement->Clear();

	if (dataset != NULL)
	{
		cond = dataset->findAndGetElement(dcmTagKey, pResultElement, FALSE, FALSE);
		if (cond.bad()) return FALSE;

		// Write Item Information
		pDcmElement->uGTag = pResultElement->getGTag();
		pDcmElement->uETag = pResultElement->getETag();

		DcmTag tag = pResultElement->getTag();
		str = tag.getTagName();
		pDcmElement->strTagName = str;

		DcmVR VR(pResultElement->getVR());
		str = VR.getValidVRName();
		pDcmElement->strVR = str;

		pDcmElement->uVM = pResultElement->getVM();
		pDcmElement->uLength = pResultElement->getLengthField();

		pDcmElement->GenStrTag(); // for tag, vr, vm

		pDcmElement->strValue = _T("");
		pDcmElement->uElementType = CDcmElement::ElementType::NE;
		if (((DcmElement*)(pResultElement))->getOFStringArray(value).good())
		{
			str = value.c_str();
			pDcmElement->strValue = str;
		}
	}
	return TRUE;
}

BOOL CUniDcmHeader::GetHeaderInfo(DcmDataset* pDcmData, UINT uTag, CDcmElement* pDcmElement)
{
	DcmDataset *dataset = NULL;
	dataset = pDcmData;
	DcmElement* pResultElement = NULL;
	DcmTagKey dcmTagKey;
	OFCondition cond;
	OFString value;
	CStringA str;
	UINT uGroup = 0, uElement = 0;
	uGroup = (uTag & 0xFFFF0000) >> 16;
	uElement = uTag & 0x0000FFFF;
	dcmTagKey.setGroup(uGroup);
	dcmTagKey.setElement(uElement);

	pDcmElement->Clear();
	if (dataset != NULL)
	{
		cond = dataset->findAndGetElement(dcmTagKey, pResultElement, FALSE, FALSE);
		if (cond.bad()) return FALSE;

		// Write Item Information
		pDcmElement->uGTag = pResultElement->getGTag();
		pDcmElement->uETag = pResultElement->getETag();

		DcmTag tag = pResultElement->getTag();
		str = tag.getTagName();
		pDcmElement->strTagName = str;

		DcmVR VR(pResultElement->getVR());
		str = VR.getValidVRName();
		pDcmElement->strVR = str;

		pDcmElement->uVM = pResultElement->getVM();
		pDcmElement->uLength = pResultElement->getLengthField();

		pDcmElement->GenStrTag(); // for tag, vr, vm

		pDcmElement->strValue = _T("");
		pDcmElement->uElementType = CDcmElement::ElementType::NE;
		if (((DcmElement*)(pResultElement))->getOFStringArray(value).good())
		{
			str = value.c_str();
			pDcmElement->strValue = str;
		}
	}

	return TRUE;
}


void CUniDcmHeader::SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, CString strValue)
{
	DcmTag dTag;
	DcmVR  dVR;
	CStringA strValueA;
	CLangCode lang;
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	dVR.setVR(EVR);
	dTag.setVR(dVR);
	dTag.setGroup(uGroup);
	dTag.setElement(uElement);
	strValueA = strValue;
	if (EVR == EVR_SH || EVR == EVR_LO || EVR == EVR_UC || EVR == EVR_ST || EVR == EVR_LT || EVR == EVR_PN || EVR == EVR_UT)
	{
		// Adjust charactor encoding
		char* pEncodeStr = lang.EncodeFromUTF16(pBox->m_pUserProfile->m_BD.m_nDICOMLanEncode, strValue);
		strValueA = pEncodeStr;
		delete[] pEncodeStr;
	}
	OFCondition cond = dSet->putAndInsertString(dTag, strValueA);
	if (cond.bad())
		UniTrace(L"[CUniDcmHeader::SetTagData] Fail to insert Tag Data [%x:%x] %s\n", uGroup, uElement, strValue);
}

void CUniDcmHeader::SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, int nValue)
{
	DcmTag dTag;
	DcmVR  dVR;
	dVR.setVR(EVR);
	dTag.setVR(dVR);
	dTag.setGroup(uGroup);
	dTag.setElement(uElement);
	OFCondition cond = dSet->putAndInsertSint32(dTag, nValue);
	if (cond.bad())
		UniTrace(L"[CUniDcmHeader::SetTagData] Fail to insert Tag Data [%x:%x] %d\n", uGroup, uElement, nValue);
}


BOOL CUniDcmHeader::EditPatientInformation(CString strFilename, int nSeriesNo, CString strPName, CString strPID, CString strACN, CString strBDate, CString strAge, CString strSex, CString strBodyPart, CString strStudyDesc, CString strStudyInstanceUID, CString strSeriesInstanceUID, CString strSOPInstanceUID)
{
	CStringA strPathA;
	CString strPath = strFilename;
	CUniDcmHeader dHeader;
	DcmFileFormat fileformat;
	DcmDataset* pDSet = NULL;
	strPathA = strPath;
	OFCondition cond = fileformat.loadFile(strPathA.GetBuffer(), EXS_LittleEndianExplicit);
	if (cond.good())
	{
		pDSet = fileformat.getDataset();
		if (pDSet != NULL)
		{
			cond = pDSet->loadAllDataIntoMemory();
			if (cond.good())
			{
				DcmElement* pEle = NULL;
				if (!strPName.IsEmpty())
				{
					pEle = pDSet->remove(DcmTagKey(0x0010, 0x0010));
					if (pEle != NULL) delete pEle; pEle = NULL;
					dHeader.SetTagData(pDSet, EVR_PN, DcmTagKey(0x0010, 0x0010).getGroup(), DcmTagKey(0x0010, 0x0010).getElement(), strPName);
				}
				if (nSeriesNo > 0)
				{
					pEle = pDSet->remove(DcmTagKey(0x0020, 0x0011));
					if (pEle != NULL) delete pEle; pEle = NULL;
					CString strSeriesNo;
					strSeriesNo.Format(L"%d", nSeriesNo);
					dHeader.SetTagData(pDSet, EVR_PN, DcmTagKey(0x0020, 0x0011).getGroup(), DcmTagKey(0x0020, 0x0011).getElement(), strSeriesNo);
				}
				if (!strPID.IsEmpty())
				{
					pEle = pDSet->remove(DcmTagKey(0x0010, 0x0020));
					if (pEle != NULL) delete pEle; pEle = NULL;
					dHeader.SetTagData(pDSet, EVR_LO, DcmTagKey(0x0010, 0x0020).getGroup(), DcmTagKey(0x0010, 0x0020).getElement(), strPID);
				}
				if (!strACN.IsEmpty())
				{
					pEle = pDSet->remove(DcmTagKey(0x0008, 0x0050));
					if (pEle != NULL) delete pEle; pEle = NULL;
					dHeader.SetTagData(pDSet, EVR_SH, DcmTagKey(0x0008, 0x0050).getGroup(), DcmTagKey(0x0008, 0x0050).getElement(), strACN);

				}
				if (!strBDate.IsEmpty())
				{
					pEle = pDSet->remove(DcmTagKey(0x0010, 0x0030));
					if (pEle != NULL) delete pEle; pEle = NULL;
					dHeader.SetTagData(pDSet, EVR_DA, DcmTagKey(0x0010, 0x0030).getGroup(), DcmTagKey(0x0010, 0x0030).getElement(), strBDate);
				}
				if (!strAge.IsEmpty())
				{
					CString strTemp = strAge.Right(1);
					if (strTemp != L"Y")
					{
						strAge += L"Y";
					}
					if (strAge.GetLength() > 4)
					{
						strAge = strAge.Right(4);
					}
					pEle = pDSet->remove(DcmTagKey(0x0010, 0x1010));
					if (pEle != NULL) delete pEle; pEle = NULL;
					dHeader.SetTagData(pDSet, EVR_AS, DcmTagKey(0x0010, 0x1010).getGroup(), DcmTagKey(0x0010, 0x1010).getElement(), strAge);
				}
				if (!strSex.IsEmpty())
				{
					pEle = pDSet->remove(DcmTagKey(0x0010, 0x0040));
					if (pEle != NULL) delete pEle; pEle = NULL;
					dHeader.SetTagData(pDSet, EVR_CS, DcmTagKey(0x0010, 0x0040).getGroup(), DcmTagKey(0x0010, 0x0040).getElement(), strSex);
				}
				if (!strBodyPart.IsEmpty())
				{
					pEle = pDSet->remove(DcmTagKey(0x0018, 0x0015));
					if (pEle != NULL) delete pEle; pEle = NULL;
					dHeader.SetTagData(pDSet, EVR_CS, DcmTagKey(0x0018, 0x0015).getGroup(), DcmTagKey(0x0018, 0x0015).getElement(), strBodyPart);
				}
				if (!strStudyDesc.IsEmpty())
				{
					pEle = pDSet->remove(DcmTagKey(0x0008, 0x1030));
					if (pEle != NULL) delete pEle; pEle = NULL;
					dHeader.SetTagData(pDSet, EVR_LO, DcmTagKey(0x0008, 0x1030).getGroup(), DcmTagKey(0x0008, 0x1030).getElement(), strStudyDesc);
				}
				// Gen StudyInstanceUID, SeriesInstanceUID, SopInstanceUID, 
				if (!strStudyInstanceUID.IsEmpty())
				{
					pEle = pDSet->remove(DcmTagKey(0x0020, 0x000D));
					if (pEle != NULL) delete pEle; pEle = NULL;
					dHeader.SetTagData(pDSet, EVR_UI, DcmTagKey(0x0020, 0x000D).getGroup(), DcmTagKey(0x0020, 0x000D).getElement(), strStudyInstanceUID.GetBufferSetLength(64));
				}
				if (!strSeriesInstanceUID.IsEmpty())
				{
					pEle = pDSet->remove(DcmTagKey(0x0020, 0x000E));
					if (pEle != NULL) delete pEle; pEle = NULL;
					dHeader.SetTagData(pDSet, EVR_UI, DcmTagKey(0x0020, 0x000E).getGroup(), DcmTagKey(0x0020, 0x000E).getElement(), strSeriesInstanceUID.GetBufferSetLength(64));
				}
				if (!strSOPInstanceUID.IsEmpty())
				{
					pEle = pDSet->remove(DcmTagKey(0x0008, 0x0018));
					if (pEle != NULL) delete pEle; pEle = NULL;
					dHeader.SetTagData(pDSet, EVR_UI, DcmTagKey(0x0008, 0x0018).getGroup(), DcmTagKey(0x0008, 0x0018).getElement(), strSOPInstanceUID.GetBufferSetLength(64));
				}

				pDSet->chooseRepresentation(EXS_LittleEndianExplicit, NULL);
				if (pDSet->canWriteXfer(EXS_LittleEndianExplicit))
				{

					OFCondition ofCond = fileformat.saveFile(strPathA.GetBuffer(0), EXS_LittleEndianExplicit);
					if (ofCond.bad())
					{
						UniTrace(L"[CImageObject::EditPatientInformation] Fail to save file.\n");
						return FALSE;
					}
				}
			}
			else
				UniTrace(L"[CImageObject::EditPatientInformation] Fail to loading all dataset into memory.\n");
		}
		else
		{
			UniTrace(L"[CImageObject::EditPatientInformation] Fail to retrieve Dataset.\n");
		}
	}
	else
	{
		UniTrace(L"[CImageObject::EditPatientInformation] File load fail : %s\n", strPath);
	}
	fileformat.clear();
	return TRUE;
}
