#include "stdafx.h"
#include "ImageObject.h"
#include "ImageObject.h"
#include "UniImage.h"
#include "LangCode.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "UniDcmHeader.h"
// CImageObject

CImageObject::CImageObject()
{
	m_pUniImage = NULL;
	m_pUniThumb = NULL;
	m_pUniImage = new CUniImage;
	m_pUniThumb = new CUniImage;
	m_pFontDemographic = NULL;
	m_pFontRuler = NULL;
	m_pFontImagePos = NULL;
	m_bDeleted = FALSE;
	m_bDCMLoadFail = FALSE;
	m_bSelectedToSend = FALSE;
}

CImageObject::~CImageObject()
{
	Clean();
}


// CImageObject member functions
void CImageObject::Clean()
{
	if (m_pUniImage != NULL)
	{
		m_pUniImage->DeleteImage();
		delete m_pUniImage;
		m_pUniImage = NULL;
	}
	if (m_pUniThumb != NULL)
	{
		m_pUniThumb->DeleteImage();
		delete m_pUniThumb;
		m_pUniThumb = NULL;
	}
	if (m_pFontDemographic != NULL)
	{
		m_pFontDemographic->DeleteObject();
		delete m_pFontDemographic;
	}
	if (m_pFontRuler != NULL)
	{
		m_pFontRuler->DeleteObject();
		delete m_pFontRuler;
	}
	if (m_pFontImagePos != NULL)
	{
		m_pFontImagePos->DeleteObject();
		delete m_pFontImagePos;
	}
}

void CImageObject::Reset()
{
	if (m_pUniImage != NULL)
	{
		m_pUniImage->Reset();
	//	m_pUniImage->SetUserControl(1);
	}
	if (m_pUniThumb != NULL)
	{
		;
		//m_pUniThumb->Reset();
	//	m_pUniThumb->SetUserControl(1);
	}
}

void CImageObject::ResetLight()
{
	if (m_pUniImage != NULL)
	{
		m_pUniImage->ResetLight();
	}
	if (m_pUniThumb != NULL)
	{
		m_pUniThumb->ResetLight();
	}
}

CImageObject& CImageObject::operator = (CImageObject& io)
{
	if (this == &io) return *this;

	m_ObjectContent = io.m_ObjectContent;
	m_CoordinateMsg = io.m_CoordinateMsg;

	m_bDeleted = io.m_bDeleted;
	m_bDCMLoadFail = io.m_bDCMLoadFail;

	Clean();
	if (io.m_pUniImage != NULL)
	{
		m_pUniImage = new CUniImage;

		(*m_pUniImage) = *(io.m_pUniImage);
	}
	if (io.m_pUniThumb != NULL)
	{
		m_pUniThumb = new CUniImage;
		(*m_pUniThumb) = *(io.m_pUniThumb);
	}

	return *this;
}

BOOL CImageObject::SetPixelSpacing(float fPixelSpacingX, float fPixelSpacingY)
{

	if (fPixelSpacingX != 0 && fPixelSpacingY != 0) // set both
	{
		m_ObjectContent.m_fPixelSpacingX = fPixelSpacingX;
		m_ObjectContent.m_fPixelSpacingY = fPixelSpacingY;

		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_fPixelSpacingX = fPixelSpacingX;
			m_pUniImage->m_fPixelSpacingY = fPixelSpacingY;
		}
	}
	else if (fPixelSpacingY == 0) // set only x
	{
		m_ObjectContent.m_fPixelSpacingX = fPixelSpacingX;
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_fPixelSpacingX = fPixelSpacingX;
		}
	}
	else if (fPixelSpacingX == 0) // set only y
	{
		m_ObjectContent.m_fPixelSpacingY = fPixelSpacingY;

		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_fPixelSpacingY = fPixelSpacingY;
		}
	}
	return TRUE;
}

void CImageObject::ResetImage()
{
	if (m_pUniImage != NULL)
	{
		m_pUniImage->DeleteImage();
		delete m_pUniImage;

		m_pUniImage = new CUniImage;
	}
	if (m_pUniThumb)
	{
		m_pUniThumb->DeleteImage();
		delete m_pUniThumb;

		m_pUniThumb = new CUniImage;;
	}	
}

BOOL CImageObject::EditPatientInformation(CString strPName, CString strPID, CString strACN, CString strBDate, CString strAge, CString strSex, CString strBodyPart, CString strStudyDesc)
{
	CStringA strPathA;
	CString strPath = m_ObjectContent.m_strFullPath + m_ObjectContent.m_strFilename;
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
					CString strTemp;

					if (strBDate.GetLength() == 10)
						strTemp.Format(L"%s%s%s", strBDate.Left(4), strBDate.Mid(5, 2), strBDate.Right(2));
					else if (strBDate.GetLength() == 8)
						strTemp = strBDate;

					pEle = pDSet->remove(DcmTagKey(0x0010, 0x0030));

					if (pEle != NULL) delete pEle; pEle = NULL;
					dHeader.SetTagData(pDSet, EVR_DA, DcmTagKey(0x0010, 0x0030).getGroup(), DcmTagKey(0x0010, 0x0030).getElement(), strTemp);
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

BOOL CImageObject::EditPatientInformation(CString strPName, CString strPID, CString strACN, CString strBDate, CString strAge, CString strSex, CString strBodyPart, CString strStudyDesc, CString strStudyInstanceUID, CString strSeriesInstanceUID, CString strSOPInstanceUID)
{
	CStringA strPathA;
	CString strPath = m_ObjectContent.m_strFullPath + m_ObjectContent.m_strFilename;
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
void CImageObject::SetImageDeleted(BOOL bDeleted)
{ 
	m_bDeleted = bDeleted; 
	if (m_pUniImage != NULL)
	{
		m_pUniImage->m_bImageDeleted = bDeleted;
	}
	if (m_pUniThumb != NULL)
	{
		m_pUniThumb->m_bImageDeleted = bDeleted;
	}
}
//
//void CImageObject::SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, CString strValue)
//{
//	DcmTag dTag;
//	DcmVR  dVR;
//	CStringA strValueA;
//	CLangCode lang;
//	CUniDataBox* pBox = CUniDataBox::GetInstance();
//	dVR.setVR(EVR);
//	dTag.setVR(dVR);
//	dTag.setGroup(uGroup);
//	dTag.setElement(uElement);
//	strValueA = strValue;
//	if (EVR == EVR_SH || EVR == EVR_LO || EVR == EVR_UC || EVR == EVR_ST || EVR == EVR_LT || EVR == EVR_PN || EVR == EVR_UT)
//	{
//		// Adjust charactor encoding
//		char* pEncodeStr = lang.EncodeFromUTF16(pBox->m_pUserProfile->m_BD.m_nDICOMLanEncode, strValue);
//		strValueA = pEncodeStr;
//		delete[] pEncodeStr;
//	}
//	dSet->putAndInsertString(dTag, strValueA);
//}
//
//void CImageObject::SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, int nValue)
//{
//	DcmTag dTag;
//	DcmVR  dVR;
//	dVR.setVR(EVR);
//	dTag.setVR(dVR);
//	dTag.setGroup(uGroup);
//	dTag.setElement(uElement);
//	dSet->putAndInsertSint32(dTag, nValue);
//}

//
//m_pdset->remove(dcm_rows);
//settagdata(m_pdset, evr_us, dcm_rows.getgroup(), dcm_rows.getelement(), strheight); // 1
//
//m_pdset->remove(dcm_columns);
//settagdata(m_pdset, evr_us, dcm_columns.getgroup(), dcm_columns.getelement(), strwidth); // 1
//
//m_pdset->remove(dcm_pixeldata);
//ofcondition cond = m_pdset->putandinsertuint8array(dcm_pixeldata, ofreinterpret_cast(uint8*, pdata), nsize);
