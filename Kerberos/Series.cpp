#include "stdafx.h"
#include "Series.h"

#include "ImageObject.h"
#include "Study.h"
#include "Procedure.h"
#include "Imageprocessing.h"
#include "UniDataBox.h"
#include "UserProfile.h"
#include "IEnhanceFilter.h"

extern CString g_strImageSpool;
extern CString g_strTempImage;
extern CString g_strErrorDirectory;
extern BOOL ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive);
extern BOOL AccessFile(CString strPath);
extern UINT WINAPI ProcessImageSpool(void* pArgument);
extern CString GetFileName(CString strFullPath);;
BOOL CompareDesc(CImageObject* prev, CImageObject* next);
BOOL CompareAsc(CImageObject* prev, CImageObject* next);

// CSeries

CSeries::CSeries()
{
	m_pImageObjectList = NULL;
	m_bLoadComplete = TRUE;
	m_bOnExamList = TRUE;
	m_nLoadCount = 0;
	m_bNetwork = FALSE;
	m_bImageTaken = FALSE;
	m_bCurImageReceive = FALSE;
	m_pProc = NULL;
	m_bInitialImageProcessing = FALSE;
	m_bDeleted = FALSE;
	m_bCopied = FALSE;
	m_bStitching = FALSE;
}

CSeries::~CSeries()
{
}


// CSeries member functions

void CSeries::Initialize()
{
	m_pImageObjectList = NULL;
	m_pImageObjectList = new CObList;
	m_pProc = new CProcedure;
}

void CSeries::Clean()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	if (pBox->DelEnAlias(m_strEnAlias))
	{
		if (pBox->CheckEnAliasExist(m_strEnAlias) == FALSE) // Don't exist
		{
			if(pBox->m_pUserProfile->m_ID.m_nBoostFilterCreation < 1)
				CleanEnhanceDataSet(m_strEnAlias);
		}
	}
	if (m_pProc != NULL)
	{
		m_pProc->Clean();
		delete m_pProc;
		m_pProc = NULL;
	}
	DeleteAllImageObject();
	if (m_pImageObjectList != NULL)
	{
		m_pImageObjectList->RemoveAll();
		delete m_pImageObjectList;
		m_pImageObjectList = NULL;
	}
}

BOOL CSeries::CleanEnhanceDataSet(CString strEnAlias)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size();
	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];
		if (en != NULL)
		{
			if (en->strAlias == strEnAlias)
			{
				if (en->ef != NULL)
				{
					if (en->ef->m_matEnFilter.empty() == FALSE)
					{
						en->ef->m_matEnFilter.release();
						return TRUE;
					}
				}
			}
		}
	}
	return FALSE;
}
 
CSeries& CSeries::operator = (CSeries& se)
{
	if (this == &se) return *this;

	m_SeriesContent = se.m_SeriesContent;
	m_strQueryResult = se.m_strQueryResult;

	// added when implement copy series.
	m_bLoadComplete = se.m_bLoadComplete;
	m_bOnExamList = se.m_bOnExamList;
	m_nLoadCount = se.m_nLoadCount;
	m_bNetwork = se.m_bNetwork;
	m_bImageTaken = se.m_bImageTaken;
	m_bCurImageReceive = se.m_bCurImageReceive;
	m_bInitialImageProcessing = se.m_bInitialImageProcessing;
	m_bDeleted = se.m_bDeleted; // added to mark deleted.
	m_bCopied = se.m_bCopied;
	m_strEnAlias = se.m_strEnAlias;
	//////////////////////////////////////////////

	DeleteAllImageObject();

	POSITION pos = NULL;
	if (se.m_pImageObjectList != NULL)
	{
		pos = se.m_pImageObjectList->GetHeadPosition();
		CImageObject* pIO = NULL, *newIO = NULL;
		while (pos)
		{
			pIO = (CImageObject*)se.m_pImageObjectList->GetNext(pos);
			if (pIO != NULL)
			{
				newIO = new CImageObject;
				(*newIO) = (*pIO);
				//m_pImageObjectList->AddTail((CObject*)newIO);
				AddImageObject(newIO);
			}
		}
	}

	*m_pProc = *(se.m_pProc);

	return *this;
}

int	CSeries::GetImageNum()
{
	if (m_pImageObjectList != NULL)
	{
		return m_pImageObjectList->GetCount();
	}
}

CImageObject* CSeries::GetImageObject(int nIndex)
{
	POSITION pos = NULL;
	CImageObject* pImageObject = NULL;
	int nSeriesIndex = 0;
	if (m_pImageObjectList != NULL)
	{
		pos = m_pImageObjectList->GetHeadPosition();
		while (pos != NULL)
		{
			pImageObject = (CImageObject*)m_pImageObjectList->GetNext(pos);
			if (nIndex == nSeriesIndex++)
			{
				return pImageObject;
			}
		}
	}
	return NULL;
}

CImageObject* CSeries::GetImageObject(__int64 nImageObjectKey)
{
	POSITION pos = NULL;
	CImageObject* pImageObject = NULL;
	if (m_pImageObjectList != NULL)
	{
		pos = m_pImageObjectList->GetHeadPosition();
		while (pos != NULL)
		{
			pImageObject = (CImageObject*)m_pImageObjectList->GetNext(pos);
			if (pImageObject != NULL)
			{
				if (nImageObjectKey == pImageObject->GetImageObjectKey())
				{
					return pImageObject;
				}
			}
		}
	}
	return NULL;
}

CImageObject* CSeries::GetImageObject(CString strStudyInstanceUID)
{
	POSITION pos = NULL;
	CImageObject* pImageObject = NULL;
	if (m_pImageObjectList != NULL)
	{
		pos = m_pImageObjectList->GetHeadPosition();
		while (pos != NULL)
		{
			pImageObject = (CImageObject*)m_pImageObjectList->GetNext(pos);
			if (pImageObject != NULL)
			{
				if (strStudyInstanceUID == pImageObject->GetSOPInstanceUID())
				{
					return pImageObject;
				}
			}
		}
	}
	return NULL;
}

BOOL CSeries::AddImageObject(CImageObject* pImageObject)
{
	if (m_pImageObjectList != NULL && pImageObject != NULL)
	{
		m_pImageObjectList->AddTail((CObject*)pImageObject);
		return TRUE;
	}
	else
		return FALSE;
}

BOOL CSeries::DeleteImageObject(int nIndex)
{
	POSITION pos = NULL, old_pos = NULL;
	CImageObject* pImageObject = NULL;
	int nStudyIndex = 0;
	//if (m_bOnExamList == FALSE)
	{
		if (m_pImageObjectList != NULL)
		{
			pos = m_pImageObjectList->GetHeadPosition();
			while (pos != NULL)
			{
				old_pos = pos;
				pImageObject = (CImageObject*)m_pImageObjectList->GetNext(pos);
				if (pImageObject != NULL)
				{
					if (nIndex == nStudyIndex++)
					{
						pImageObject->Clean();
						delete pImageObject;
						m_pImageObjectList->RemoveAt(old_pos);
						return TRUE;
					}
				}
			}
		}
	}
	return FALSE;
}

BOOL CSeries::DeleteImageObject(__int64 nImageObjectKey)
{
	POSITION pos = NULL, old_pos = NULL;
	CImageObject* pImageObject = NULL;
	//if (m_bOnExamList == FALSE)
	{
		if (m_pImageObjectList != NULL)
		{
			pos = m_pImageObjectList->GetHeadPosition();
			while (pos != NULL)
			{
				old_pos = pos;
				pImageObject = (CImageObject*)m_pImageObjectList->GetNext(pos);
				if (pImageObject != NULL)
				{
					if (nImageObjectKey == pImageObject->GetImageObjectKey())
					{
						pImageObject->Clean();
						delete pImageObject;
						m_pImageObjectList->RemoveAt(old_pos);
						return TRUE;
					}
				}
			}
		}
	}
	return FALSE;
}

BOOL CSeries::DeleteImageObject(CString strSOPInstanceUID)
{
	POSITION pos = NULL, old_pos = NULL;
	CImageObject* pImageObject = NULL;
	if (m_bOnExamList == FALSE)
	{
		//	if (m_pImageObjectList != NULL)
		{
			pos = m_pImageObjectList->GetHeadPosition();
			while (pos != NULL)
			{
				old_pos = pos;
				pImageObject = (CImageObject*)m_pImageObjectList->GetNext(pos);
				if (pImageObject != NULL)
				{
					if (strSOPInstanceUID == pImageObject->GetSOPInstanceUID())
					{
						pImageObject->Clean();
						delete pImageObject;
						m_pImageObjectList->RemoveAt(old_pos);
						return TRUE;
					}
				}
			}
		}
	}
	return FALSE;
}

BOOL CSeries::DeleteAllImageObject()
{
	POSITION pos = NULL;
	CImageObject* pImageObject = NULL;
	int nIndex = 0;
	//if (m_bOnExamList == FALSE)
	{
		if (m_pImageObjectList != NULL)
		{
			pos = m_pImageObjectList->GetHeadPosition();
			while (pos != NULL)
			{
				pImageObject = (CImageObject*)m_pImageObjectList->GetNext(pos);
				if (pImageObject != NULL)
				{
					//TRACE(L"Delete Object: %d\n", nIndex++);
					pImageObject->Clean();
					delete pImageObject;
					pImageObject = NULL;
				}
			}
			m_pImageObjectList->RemoveAll();
		}
	}
	return TRUE;
}

BOOL CSeries::Reset()
{
	POSITION pos = m_pImageObjectList->GetHeadPosition();
	while (pos)
	{
		CImageObject* pImageObject = (CImageObject*)m_pImageObjectList->GetNext(pos);
		pImageObject->Reset();
	}
	return TRUE;
}
BOOL CSeries::ResetLight()
{
	POSITION pos = m_pImageObjectList->GetHeadPosition();
	while (pos)
	{
		CImageObject* pImageObject = (CImageObject*)m_pImageObjectList->GetNext(pos);
		pImageObject->ResetLight();
	}
	return TRUE;
}
BOOL CSeries::SetPixelSpacing(float fPixelSpacingX, float fPixelSpacingY)
{
	POSITION pos = NULL;
	CImageObject* pImageObject = NULL;
	if (m_pImageObjectList != NULL)
	{
		pos = m_pImageObjectList->GetHeadPosition();
		while (pos != NULL)
		{
			pImageObject = (CImageObject*)m_pImageObjectList->GetNext(pos);
			if (pImageObject != NULL)
			{
				pImageObject->SetPixelSpacing(fPixelSpacingX, fPixelSpacingY);
			}
		}
	}
	return TRUE;
}

BOOL CSeries::SortImageObjectAsc()
{
	POSITION pos = NULL;
	CImageObject* pImageObject = NULL;
	CImageObject* pImageObject2 = NULL;
	vector<CImageObject*> vIO;
	if (m_pImageObjectList != NULL)
	{

		pos = m_pImageObjectList->GetHeadPosition();
		while (pos != NULL)
		{
			pImageObject = (CImageObject*)m_pImageObjectList->GetNext(pos);
			if (pImageObject != NULL)
			{
				vIO.push_back(pImageObject);
			}
		}
		sort(vIO.begin(), vIO.end(), CompareAsc);
		m_pImageObjectList->RemoveAll();

		int nCount = vIO.size();
		for (int i = 0; i < nCount; i++)
		{
			m_pImageObjectList->AddTail((CObject*)vIO.at(i));
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CompareDesc(CImageObject* prev, CImageObject* next)
{
	BOOL bResult = FALSE;

	if (prev->m_ObjectContent.m_nImageNo < next->m_ObjectContent.m_nImageNo)
	{
		bResult = FALSE;
	}
	else if (prev->m_ObjectContent.m_nImageNo > next->m_ObjectContent.m_nImageNo)
	{
		bResult = TRUE;
	}
	else // same
	{
		bResult = FALSE;
		/*
		if (nPrev < nNext)
		{
		bResult = FALSE;
		}
		else if (nPrev > nNext)
		{
		bResult = TRUE;
		}
		else // predict no case
		{
		bResult = FALSE;
		}
		*/
	}
	return bResult;

}

BOOL CompareAsc(CImageObject* prev, CImageObject* next)
{
	BOOL bResult = FALSE;


	if (prev->m_ObjectContent.m_nImageNo > next->m_ObjectContent.m_nImageNo)
	{
		bResult = FALSE;
	}
	else if (prev->m_ObjectContent.m_nImageNo < next->m_ObjectContent.m_nImageNo)
	{
		bResult = TRUE;
	}
	else // same
	{
		bResult = FALSE;
		/*
		int nPrev = prev.GetRow(), nNext = next.GetRow();
		if (nPrev > nNext)
		{
		bResult = FALSE;
		}
		else if (nPrev < nNext)
		{
		bResult = TRUE;
		}

		else // predict no case
		{
		bResult = FALSE;
		}
		*/
	}
	return bResult;
}

CString CSeries::GetSeriesContent(int nID)
{
	return m_SeriesContent.GetSeriesContent(nID);
}

BOOL CSeries::RunImageProcessing(CUniImage* pImage)
{
	if (pImage != NULL)
	{
		m_SeriesContent.m_bLoadedFromDCM = FALSE;
		pImage->m_bLoadFromDCM = FALSE;
		pImage->ApplyImagemanipulationToBackup();
		pImage->m_matRawBackup.copyTo(pImage->m_matRaw);
		m_pProc->RunImageProcessing(pImage);
		pImage->m_matRawTemp.release();
		if (pImage->m_matRawTemp.rows == 0 && pImage->m_matRawTemp.cols == 0)
		{
			pImage->m_matRawTemp = pImage->m_matRaw.clone();
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CSeries::RunFirstImageProcessing(CUniImage* pImage)
{
	if (pImage != NULL)
	{
		CIPMsg msg;
		msg.m_nType = IP_PIXEL_TUNE;
		msg.m_bUse = TRUE;
		msg.m_strProc = m_pProc->m_strProcName;

		m_pProc->SetIPMsg(IP_PIXEL_TUNE, msg);
		m_pProc->RunFirstImageProcessing(pImage);

		return TRUE;
	}
	return FALSE;
}

void CSeries::SetIPMsg(int nType, CIPMsg msg)
{
	m_pProc->SetIPMsg(nType, msg);
}

CImageProcessing* CSeries::GetIP(int nType)
{
	CImageProcessing* ip=m_pProc->GetIP(nType);
	if (ip != NULL)
	{
		return ip;
	}
	else
		return NULL;
}
CEnhanceDataSet* CSeries::GetEnhanceDataSet()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strProc = m_pProc->m_strProcName;
	int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size();
	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];
		if (en != NULL)
		{
			if (en->IsProcExist(strProc))
			{
				return en;
			}
		}
	}
	return NULL;
}
BOOL CSeries::SetImageProcessingParameters(BOOL bBuildFilter)
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strProc = m_pProc->m_strProcName;

	int nSize = pBox->m_pUserProfile->m_ID.m_vIEnhance.size();
	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];
		if (en != NULL)
		{
			if (en->IsProcExist(strProc))
			{
				CIPMsg msg;
				CImageProcessing* ip = NULL;
				//ip = GetIP(IP_MEDIAN_BLUR);
				//msg = BuildMsg(IP_MEDIAN_BLUR, en);
				//ip->SetVariable(msg);
				ip = GetIP(IP_PIXEL_TUNE);
				msg = BuildMsg(IP_PIXEL_TUNE, en);
				ip->SetVariable(msg);

				ip = GetIP(IP_RESCALE);
				msg = BuildMsg(IP_RESCALE, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_GRID_REMOVE);
				msg = BuildMsg(IP_GRID_REMOVE, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_AVERAGE);
				msg = BuildMsg(IP_AVERAGE, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_MULTISCALE);
				msg = BuildMsg(IP_MULTISCALE, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_ENHANCE_DRC);
				msg = BuildMsg(IP_ENHANCE_DRC, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_FFT);
				msg = BuildMsg(IP_FFT, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_CONTRAST);
				msg = BuildMsg(IP_CONTRAST, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_CLAHE_DEFAULT);
				msg = BuildMsg(IP_CLAHE_DEFAULT, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_SHARPEN);
				msg = BuildMsg(IP_SHARPEN, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_GAMMA);
				msg = BuildMsg(IP_GAMMA, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_LOOKUP_TABLE);
				msg = BuildMsg(IP_LOOKUP_TABLE, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_BRIGHTNESS);
				msg = BuildMsg(IP_BRIGHTNESS, en);
				ip->SetVariable(msg);

				if (pBox->m_pUserProfile->m_ID.m_nBoostFilterCreation > 0 && bBuildFilter == TRUE)
				{
					en->ef->BuildRegisteredFilter();
				}
				m_strEnAlias = en->strAlias;
				if(m_strEnAlias.GetLength() > 0)
					pBox->AddEnAlias(m_strEnAlias);

				return TRUE;
			}
		}
	}
	for (int i = 0; i < nSize; i++)
	{
		CEnhanceDataSet* en = pBox->m_pUserProfile->m_ID.m_vIEnhance[i];
		if (en != NULL)
		{
			if (en->strAlias.MakeUpper() == L"DEFAULT")
			{
				CIPMsg msg;
				CImageProcessing* ip = NULL;
				//ip = GetIP(IP_MEDIAN_BLUR);
				//msg = BuildMsg(IP_MEDIAN_BLUR, en);
				//ip->SetVariable(msg);
				ip = GetIP(IP_RESCALE);
				msg = BuildMsg(IP_RESCALE, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_GRID_REMOVE);
				msg = BuildMsg(IP_GRID_REMOVE, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_AVERAGE);
				msg = BuildMsg(IP_AVERAGE, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_ENHANCE_DRC);
				msg = BuildMsg(IP_ENHANCE_DRC, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_FFT);
				msg = BuildMsg(IP_FFT, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_CONTRAST);
				msg = BuildMsg(IP_CONTRAST, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_CLAHE_DEFAULT);
				msg = BuildMsg(IP_CLAHE_DEFAULT, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_SHARPEN);
				msg = BuildMsg(IP_SHARPEN, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_GAMMA);
				msg = BuildMsg(IP_GAMMA, en);
				ip->SetVariable(msg);
				ip = GetIP(IP_LOOKUP_TABLE);
				msg = BuildMsg(IP_LOOKUP_TABLE, en);
				ip->SetVariable(msg);

				if (pBox->m_pUserProfile->m_ID.m_nBoostFilterCreation > 0 && bBuildFilter == TRUE)
				{
					en->ef->BuildRegisteredFilter();
				}
				return FALSE;
			}
		}
	}
	return FALSE;
}


CIPMsg CSeries::BuildMsg(int nType, CEnhanceDataSet* en)
{
	CIPMsg msg;
	int nTemp = 0;
	
	if(m_pProc!= NULL)
		msg.m_strProc = m_pProc->m_strProcName;
	CString strTrace;
	
	switch (nType)
	{
	case IP_PIXEL_TUNE:
		msg.m_nType = nType;
		msg.m_strProc = en->strProc;
		break;
	case IP_CONTRAST:
		msg.m_nType = nType;
		//msg.m_bUse = en->bUseContrast;
		msg.m_bUse = en->bUse[CEnhanceDataSet::USE::CONTRAST];
		nTemp = _tstoi(en->strContrast);
		if ( nTemp > 50)
			msg.m_dContrast = 1.0 + (0.01*(nTemp - 50));
		else if (nTemp < 50)
			msg.m_dContrast = 1.0 - (0.01*(50 - nTemp));
		else
			msg.m_dContrast = 1.0;
		//strTrace.Format(L"CSeries::BuildMsg::CONTRAST::(Procedure:m_dContrast) : (%s:%f)\n", en->strProc, msg.m_dContrast);
		//UniTrace(strTrace);
		break;
	case IP_GAMMA:
		msg.m_nType = nType;
		//msg.m_bUse = en->bUseGamma;
		msg.m_bUse = en->bUse[CEnhanceDataSet::USE::GAMMA];
		nTemp = _tstoi(en->strGamma);
		msg.m_nGammaPoint = nTemp;
		//strTrace.Format(L"CSeries::BuildMsg::GAMMA::(Procedure:m_nGammaPoint) : (%s:%f)\n", en->strProc, msg.m_nGammaPoint);
		//UniTrace(strTrace);
		break;
	case IP_BRIGHTNESS:
		msg.m_nType = nType;
		//msg.m_bUse = en->bUseBrightness;
		msg.m_bUse = en->bUse[CEnhanceDataSet::USE::BRIGHTNESS];
		msg.m_dBrightness = _tstoi(en->strBrightness);
		//strTrace.Format(L"CSeries::BuildMsg::BRIGHTNESS::(Procedure:m_dBrightness) : (%s:%f)\n", en->strProc, msg.m_dBrightness);
		//UniTrace(strTrace);
		break;
	case IP_RESCALE:
		msg.m_nType = nType;
		//msg.m_bUse = en->bUseRescale;
		msg.m_bUse = en->bUse[CEnhanceDataSet::USE::RESCALE];
		msg.m_nRescalePoint = _tstoi(en->strRescale);
		msg.m_nMask = _tstoi(en->strMask);
		if (en->bUse[CEnhanceDataSet::USE::MASK] == FALSE)
			msg.m_nMask = 0;
		//strTrace.Format(L"CSeries::BuildMsg::IP_RESCALE::(Procedure:RescalePoint):(%s:%d) : %f\n", en->strProc, msg.m_nRescalePoint);
		break;
	case IP_GRID_REMOVE:
		msg.m_nType = nType;
		//msg.m_bUse = en->bUseGrid;
		msg.m_bUse = en->bUse[CEnhanceDataSet::USE::GRID];
		msg.m_bUseGrid = en->bUse[CEnhanceDataSet::USE::GRID]; // just for compatibility
		msg.m_strGridAlias = en->strGridAlias;
		break;
	case IP_ENHANCE_FREQ_START:
	case IP_ENHANCE_FREQ_END:
	case IP_ENHANCE_GRADIENT:
	case IP_FFT:
		msg.m_nType = IP_FFT;
//		msg.m_bUse = en->bUseFFT;
		msg.m_bUse = en->bUse[CEnhanceDataSet::USE::FFT];
		en->strGridAlias.GetLength() > 0 ? msg.m_bUseGrid = TRUE : msg.m_bUseGrid = FALSE;
		msg.m_strProc = m_pProc->m_strProcName;

		msg.m_strGridAlias = en->strGridAlias;
		msg.m_nFreqStart = _tstoi(en->strFreqStart);
		msg.m_nFreqEnd = _tstoi(en->strFreqEnd);
		msg.m_nGradientN = _tstoi(en->strGradient);
		msg.m_nBandPassReject = en->nBandPassReject;
		break;
	case IP_MULTISCALE:
		msg.m_nType = nType;
		//msg.m_bUse = en->bUseMSE;
		msg.m_bUse = en->bUse[CEnhanceDataSet::USE::MSE];
		msg.m_nMultiscalePoint = _tstoi(en->strMSE);
		msg.m_nMultiscaleDepth = _tstoi(en->strMSEDepth);
		//strTrace.Format(L"CSeries::BuildMsg::MSE::(Procedure:m_nMultiscalePoint) : (%s:%d)\n", en->strProc, msg.m_nMultiscalePoint);
		//UniTrace(strTrace);
		break;
	case IP_ENHANCE_DRC:
		msg.m_nType = nType;
		//msg.m_bUse = en->bUseDRC;
		msg.m_bUse = en->bUse[CEnhanceDataSet::USE::DRC];
		msg.m_nDRCBoxSize = _tstoi(en->strDRC);
		msg.m_nDRCStrength = _tstoi(en->strDRCStrength);
		break;
	case IP_AVERAGE:
	case IP_GAUSSIAN_BLUR:
		msg.m_nType = nType;
		//msg.m_bUse = en->bUseAverage;
		msg.m_bUse = en->bUse[CEnhanceDataSet::USE::AVE];
		msg.m_nBoxSize = _tstoi(en->strAverage);
		break;
	case IP_LOOKUP_TABLE:
		msg.m_nType = nType;
		//msg.m_bUse = en->bUseLookup;
		msg.m_bUse = en->bUse[CEnhanceDataSet::USE::LK];

		if (en->nLKType == 0) msg.m_nLookupType = 11;
		else if (en->nLKType == 1) msg.m_nLookupType = 22;

		msg.m_dGradient = _tstoi(en->strLatitude);
		msg.m_nShiftLK = _tstoi(en->strShiftLookup) - 50; // Lookup Table Get this information
		break;
	case IP_MEDIAN_BLUR:
		msg.m_nType = nType;
		//msg.m_bUse = en->bUseMedian;
		//msg.m_bUse = en->bUse[CEnhanceDataSet::USE::];
		if (_tstoi(en->strMedian) == 1)
		{
			msg.m_nKSize = 3;
		}
		else if (_tstoi(en->strMedian) == 2)
		{
			msg.m_nKSize = 5;
		}
		break;
	case IP_SHARPEN:
		msg.m_nType = nType;
		//msg.m_bUse = en->bUseSharpening;
		msg.m_bUse = en->bUse[CEnhanceDataSet::USE::SHARPENING];
		msg.m_nSharpening = _tstoi(en->strSharpening);
		msg.m_nSharpenStrength = _tstoi(en->strSharpenStrength);
		break;
	case IP_CLAHE_DEFAULT:
		msg.m_nType = nType;
		//msg.m_bUse = en->bUseClahe;
		msg.m_bUse = en->bUse[CEnhanceDataSet::USE::CLAHE];
		msg.m_nClahe = _tstoi(en->strCLAHE);
		break;
	defaut:
		break;
	}
	return msg;
}

BOOL  CSeries::CopySeriesTo(CSeries* pSeriesN)
{
	(*pSeriesN) = (*this);

	CImageObject* pIO = this->GetImageObject(0);
	
	CImageObject* pION = pSeriesN->GetImageObject(0);
	
	pIO->m_pUniImage->DeepCopyTo(pION->m_pUniImage);

	// Copy File : Original raw.

	// Change Dcm Info in m_pDSet : Series Instance UID, SOP Instance UID, Series No, Instance No.
	
	return TRUE;
}

BOOL CSeries::SaveSeries()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	CImageObject* pIO = GetImageObject(0); // 1 Series has 1 Image.
	if (pIO != NULL)
	{
		if (pIO->m_pUniImage != NULL)
		{
			//if (pIO->m_pUniImage->ApplyImageManipulation(TRUE) == TRUE)
			//{
			//	pIO->m_pUniImage->RefreshDataset(this);

			//	pIO->m_pUniImage->RefreshImage();

			//	pIO->m_pUniImage->RefreshImage();

			//	pIO->m_pUniImage->GetWinDIBfromDSet(pIO->m_pUniImage->m_pDSet, pIO->m_pUniImage->m_nOriWidth, pIO->m_pUniImage->m_nOriHeight, 0, 24);

			//	pIO->m_pUniImage->DeleteAnnotationType(IDT_MARKING);
			//}
			pIO->m_pUniImage->RefreshDataset(this);
			if (pIO->m_pUniImage->m_pDSet != NULL)
			{
				CString strFullPath = g_strTempImage + L"\\" + pIO->m_ObjectContent.m_strSOPInstanceUID + L".dcm";
				CStringA strFullPathA;
				const char * filename;

				pIO->m_pUniImage->ApplyCurWindowWidthLevel();

				strFullPathA = strFullPath; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
				filename = strFullPathA;

				// Below argument of 'FALSE' means that fileformat will not copy the data but only use.(pointer)
				//DcmFileFormat fileformat(pIO->m_pUniImage->m_pDSet, FALSE);
				DcmFileFormat fileformat(pIO->m_pUniImage->m_pDSet, TRUE);
				OFCondition cond;
				cond = fileformat.saveFile(filename, EXS_LittleEndianExplicit);

				if (cond.bad())
				{
					UniTrace(L"Save File Fail : %s \n", strFullPath);
				}

				// Do not use clear because only use pointer not copy of memory
				fileformat.clear();
			}
			FromTempToSpool();
			ProcessImageSpool(NULL);
		}
	}



	return TRUE;
}

BOOL CSeries::FromTempToSpool()
{
	BOOL bFail = FALSE;
	CString strSrc, strSrc2, strDest, strDest2;
	CStringArray csaList, csaListDestToMove, csaListDestDirectory;

	ScanDirectory(g_strTempImage, &csaList, _T("dcm"), TRUE);

	int nCount = csaList.GetCount();
	if (nCount > 0)
	{
		for (int i = 0; i < nCount; i++)
		{
			strSrc = csaList.GetAt(i);
			strDest = g_strImageSpool + GetFileName(strSrc);

			//strSrc2 = strSrc.Left(strSrc.GetLength() - 3) + L"raw";
			//strDest2 = g_strImageSpool + GetFileName(strSrc2);

			CopyFile(strSrc, strDest, FALSE);
			/*if (MoveToDest(strSrc, strDest) == FALSE)
			{
				bFail = TRUE;
				break;
			}*/
			//if (MoveToDest(strSrc2, strDest2) == FALSE)
			//{
			//	UniTrace(L"Failt to move Raw File to Spool Folder\n");
			//}
		}
	}
	return !bFail;
}

BOOL CSeries::MoveToDest(CString strSrc, CString strDest)
{
	CString strLog;
	if (MoveFileEx(strSrc, strDest, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
	{
		DWORD dwError = GetLastError();
		strLog.Format(L"Generated image moving fail(ECODE-%d): src-'%s' dest-'%s' \n", dwError, strSrc, strDest);
		UniTrace(strLog);
		if (!g_strErrorDirectory.IsEmpty())
		{
			CString strFilename = strSrc.Right(strSrc.GetLength() - (strSrc.ReverseFind('\\') + 1));
			if (MoveFileEx(strSrc, g_strErrorDirectory + strFilename, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
			{
				DWORD dwError = GetLastError();
				strLog.Format(L"Uncompressed image moving to Error Folder fail(ECODE-%d): src-'%s' dest-'%s' \n", dwError, strSrc, g_strErrorDirectory);
				UniTrace(strLog);
			}
			else
			{
				strLog.Format(L"Uncompressed image moved to Error Folder: src-'%s' dest-'%s' \n", strSrc, g_strErrorDirectory);
				UniTrace(strLog);
			}
		}
		return FALSE;
	}
	else
	{
		strLog.Format(L"Moving generated image is successful from %s to %s \n", strSrc, strDest);
		UniTrace(strLog);
		return TRUE;
	}
}
