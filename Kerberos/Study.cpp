#include "stdafx.h"
#include "Study.h"
#include "kerberos.h"
#include "Series.h"
#include "SeriesContent.h"
#include "ImageObject.h"
#include "ObjectContent.h"
#include "UniDataBox.h"
#include "StudyManager.h"
#include "MainFrm.h"
#include "MasterWnd.h"
#include "UniImage.h"
#include "UniDcmHeader.h"
#include "StitchingManager.h"
// CStudy
BOOL CompareDesc(CSeries* prev, CSeries* next);
BOOL CompareAsc(CSeries* prev, CSeries* next);

CStudy::CStudy()
{
	m_pSeriesList = NULL;
	m_nCurSeriesNo = 0;
	m_nStudyType = DEFAULT_STUDY;
	m_bDummyStudy = FALSE;
	m_nCopySeriesIndex = 1;
	m_nCopyObjectIndex = 1;
	m_bDidStitching = FALSE;
}

CStudy::~CStudy()
{

}
CStudy::CStudy(int nStudyType = 0)
{
	m_pSeriesList = NULL;
	m_nCurSeriesNo = 0;
	m_nStudyType = COMPARE_STUDY;
	m_bDummyStudy = FALSE;
}

// CStudy member functions
void CStudy::Initialize()
{
	m_pSeriesList = NULL;
	m_pSeriesList = new CObList;
	m_bDummyStudy = FALSE;
}

void CStudy::Clean()
{
	if (m_nStudyType == DEFAULT_STUDY)
	{
		if (m_bDidStitching)
		{
			CUniDataBox* pBox = CUniDataBox::GetInstance();
			CStitchingManager* pStMan = pBox->GetStMan();
			if (pStMan)
			{
				pStMan->CancelStitching(this);
			}
		}
		DeleteAllSeries();
		if (m_pSeriesList != NULL)
		{
			m_pSeriesList->RemoveAll();
			delete m_pSeriesList;
			m_pSeriesList = NULL;
		}
	}
}

CStudy& CStudy::operator = (CStudy& st)
{
	if (this == &st) return *this;

	m_StudyContent = st.m_StudyContent;
	m_strQueryResult = st.m_strQueryResult;

	DeleteAllSeries();

	POSITION pos = NULL;
	CSeries* pSeries = NULL, *pNewSeries = NULL;
	if (st.m_pSeriesList != NULL)
	{
		pos = st.m_pSeriesList->GetHeadPosition();
	}
	while (pos)
	{
		pSeries = (CSeries*)st.m_pSeriesList->GetNext(pos);
		if (pSeries != NULL)
		{
			pNewSeries = new CSeries;
			pNewSeries->Initialize();
			(*pNewSeries) = (*pSeries);

			pNewSeries->m_bLoadComplete = FALSE; // basically TRUE becasue study on worklist have to be deleted. but when delete real study, it has to be false before loading complete to prevent crashing

			AddSeries(pNewSeries);
		}
	}
	return *this;
}

int	CStudy::GetSeriesNum()
{
	if (m_pSeriesList != NULL)
	{
		return m_pSeriesList->GetCount();
	}
	else
		return 0;
}

CSeries* CStudy::GetSeries(int nIndex)
{
	POSITION pos = NULL;
	CSeries* pSeries = NULL;
	int nSeriesIndex = 0;
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (nIndex == nSeriesIndex++)
			{
				return pSeries;
			}
		}
	}
	return NULL;
}

CSeries* CStudy::GetSeries(__int64 nSeriesKey)
{
	POSITION pos = NULL;
	CSeries* pSeries = NULL;
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				if (nSeriesKey == pSeries->GetSeriesKey())
				{
					return pSeries;
				}
			}
		}
	}
	return NULL;
}

CSeries* CStudy::GetSeries(CString strStudyInstanceUID)
{
	POSITION pos = NULL;
	CSeries* pSeries = NULL;
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				if (strStudyInstanceUID == pSeries->GetSeriesInstanceUID())
				{
					return pSeries;
				}
			}
		}
	}
	return NULL;
}

BOOL CStudy::AddSeries(CSeries* pSeries)
{
	if (m_pSeriesList != NULL && pSeries != NULL)
	{
		m_pSeriesList->AddTail((CObject*)pSeries);
		return TRUE;
	}
	else
		return FALSE;
}

BOOL CStudy::DeleteSeries(int nIndex)
{
	POSITION pos = NULL, old_pos = NULL;
	CSeries* pSeries = NULL;
	int nStudyIndex = 0;
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			old_pos = pos;
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				if (nIndex == nStudyIndex++)
				{
					pSeries->Clean();
					delete pSeries;
					m_pSeriesList->RemoveAt(old_pos);
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

BOOL CStudy::DeleteSeries(__int64 nSeriesKey)
{
	POSITION pos = NULL, old_pos = NULL;
	CSeries* pSeries = NULL;
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			old_pos = pos;
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				if (nSeriesKey == pSeries->GetSeriesKey())
				{
					pSeries->Clean();
					delete pSeries;
					m_pSeriesList->RemoveAt(old_pos);
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

BOOL CStudy::DeleteSeries(CString strSeriesInstanceUID)
{
	POSITION pos = NULL, old_pos = NULL;
	CSeries* pSeries = NULL;
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			old_pos = pos;
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				if (strSeriesInstanceUID == pSeries->GetSeriesInstanceUID())
				{
					pSeries->Clean();
					delete pSeries;
					m_pSeriesList->RemoveAt(old_pos);
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

BOOL CStudy::DeleteAllSeries()
{
	POSITION pos = NULL;
	CSeries* pSeries = NULL;
	if (m_nStudyType == DEFAULT_STUDY)
	{
		if (m_pSeriesList != NULL)
		{
			pos = m_pSeriesList->GetHeadPosition();
			while (pos != NULL)
			{
				pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
				if (pSeries != NULL)
				{
					pSeries->Clean();
					delete pSeries;
					pSeries = NULL;
				}
			}
			m_pSeriesList->RemoveAll();
		}
	}

	return TRUE;
}

CString CStudy::GetStudyContent(int nID)
{
	return m_StudyContent.GetStudyContent(nID);
}


BOOL CStudy::CreateSeries(CSeriesContent* pSeriesContent)
{
	CSeries* pSeries = NULL;
	pSeries = new CSeries;
	pSeries->m_SeriesContent = *pSeriesContent;

	if (m_pSeriesList == NULL)
	{
		m_pSeriesList = new CObList;
	}

	AddSeries(pSeries);

	return TRUE;
}

BOOL CStudy::SetPixelSpacing(float fPixelSpacingX, float fPixelSpacingY)
{

	POSITION pos = NULL;
	CSeries* pSeries = NULL;
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				pSeries->SetPixelSpacing(fPixelSpacingX, fPixelSpacingY);
			}
		}
	}
	return TRUE;
}

BOOL CStudy::CheckLoadComplete()
{
	POSITION pos = NULL;
	CSeries* pSeries = NULL;
	BOOL bLoadComplete = TRUE;

	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				if (pSeries->CheckLoadComplete() == FALSE)
				{
					bLoadComplete = FALSE;
					break;
				}
			}
		}
	}
	return bLoadComplete;
}

BOOL CStudy::ResetToLoad()
{
	POSITION pos = NULL;
	CSeries* pSeries = NULL;
	// Series sort
	SortSeriesAsc();
	// Image sort for each series
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				pSeries->SortImageObjectAsc();
				pSeries->m_bLoadComplete = FALSE;
				pSeries->m_bOnExamList = FALSE;
				pSeries->m_SeriesContent.m_bLoadedFromDCM = TRUE;
			}
		}
		return TRUE;
	}
	return FALSE;
}
BOOL CStudy::ResetToLoadPrepare()
{
	POSITION pos = NULL;
	CSeries* pSeries = NULL;
	// Series sort
	SortSeriesAsc();
	// Image sort for each series
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				pSeries->SortImageObjectAsc();
				pSeries->m_bLoadComplete = FALSE;
				pSeries->m_bOnExamList = FALSE;
				pSeries->m_SeriesContent.m_bLoadedFromDCM = FALSE;
			}
		}
		return TRUE;
	}
	return FALSE;
}
int  CStudy::GetStudyLevel()
{
	return m_StudyContent.GetStudyLevel();
}


BOOL CStudy::SortSeriesAsc()
{
	POSITION pos = NULL;
	CSeries* pSeries = NULL;
	CSeries* pSeries2 = NULL;
	vector<CSeries*> vSeries;
	if (m_pSeriesList != NULL)
	{

		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			CSeries* pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				vSeries.push_back(pSeries);
			}
		}
		sort(vSeries.begin(), vSeries.end(), CompareAsc);
		m_pSeriesList->RemoveAll();

		int nCount = vSeries.size();
		for (int i = 0; i < nCount; i++)
		{
			m_pSeriesList->AddTail((CObject*)vSeries.at(i));
		}
		return TRUE;
	}
	return FALSE;
}

BOOL CompareDesc(CSeries* prev, CSeries* next)
{
	BOOL bResult = FALSE;

	if (prev->m_SeriesContent.m_nSeriesNo < next->m_SeriesContent.m_nSeriesNo)
	{
		bResult = FALSE;
	}
	else if (prev->m_SeriesContent.m_nSeriesNo > next->m_SeriesContent.m_nSeriesNo)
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

BOOL CompareAsc(CSeries* prev, CSeries* next)
{
	BOOL bResult = FALSE;


	if (prev->m_SeriesContent.m_nSeriesNo > next->m_SeriesContent.m_nSeriesNo)
	{
		bResult = FALSE;
	}
	else if (prev->m_SeriesContent.m_nSeriesNo < next->m_SeriesContent.m_nSeriesNo)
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

BOOL CStudy::AddStudies(CStudy* pStudy)
{
	BOOL bAdd = TRUE;
	if (pStudy != NULL)
	{
		int nSize = m_vStudyP.size();
		for (int i = 0; i < nSize; i++)
		{
			if (m_vStudyP[i]->m_StudyContent.m_nStudyKey == pStudy->m_StudyContent.m_nStudyKey)
			{
				bAdd = FALSE;
			}
		}
		if (bAdd == TRUE)
		{
			m_vStudyP.push_back(pStudy); // set only sub studies pointer.
			int nCount = pStudy->GetSeriesNum();
			for (int i = 0; i < nCount; i++)
			{
				CSeries* pSeries = pStudy->GetSeries(i);
				AddSeries(pSeries);
			}
			return TRUE;
		}
	}
	return FALSE;
}

BOOL CStudy::SeriesUp(int nIndex)
{
	POSITION pos = NULL, cur_pos = NULL;
	CSeries* pSeries = NULL, *pSeriesBefore = NULL;
	int nStudyIndex = m_pSeriesList->GetCount();
	CUniDcmHeader dHeader;
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetTailPosition();
		while (pos != NULL)
		{
			cur_pos = pos;
			pSeries = (CSeries*)m_pSeriesList->GetPrev(pos);
			if (pSeries != NULL)
			{
				if (nIndex == --nStudyIndex)
				{
					// up
					m_pSeriesList->InsertBefore(pos, pSeries);
					pSeriesBefore = (CSeries*)m_pSeriesList->GetAt(pos);
					// exchange series no
					int nSeriesNo = pSeries->m_SeriesContent.m_nSeriesNo;
					pSeries->m_SeriesContent.m_nSeriesNo = pSeriesBefore->m_SeriesContent.m_nSeriesNo;
					pSeriesBefore->m_SeriesContent.m_nSeriesNo = nSeriesNo;

					CImageObject* pIO = pSeries->GetImageObject(0);
					if (pIO != NULL && pIO->m_pUniImage != NULL)
					{

						//if (pIO->m_pUniImage->m_pImageDes != NULL) // Image opened. Update dataset for save
						//{
						//	CString strSeriesNo;
						//	strSeriesNo.Format(L"%d", pSeries->m_SeriesContent.m_nSeriesNo);
						//	// Update to dataset in memory
						//	pIO->m_pUniImage->ReplaceTagData(NULL, DCM_SeriesNumber, strSeriesNo);
						//	pIO->m_pUniImage->ReplaceDemographicEle(L"00200011", pSeries->m_SeriesContent.m_nSeriesNo);
						//	/////////////////////////////////////////////////////////////////////////////////////////////
						//	// Update in case having file on local.


						//	/////////////////////////////////////////////////////////////////////////////////////////////
						//}
						//else // update when image is not opened on worklist or NEW(will not be executed)
						{
							CStringA strPathA;
							CString strPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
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
										//pEle = pDSet->remove(DcmTagKey(0x0010, 0x0010));
										pEle = pDSet->remove(DCM_SeriesNumber);
										if (pEle != NULL) delete pEle; pEle = NULL;

										CString strSeriesNo;
										strSeriesNo.Format(L"%d", pSeries->m_SeriesContent.m_nSeriesNo);
										dHeader.SetTagData(pDSet, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), strSeriesNo);
										fileformat.saveFile(strPathA.GetBuffer(), EXS_LittleEndianExplicit);
										fileformat.clear();
									}
								}
							}
						}
					}
					
					pIO = pSeriesBefore->GetImageObject(0);
					if (pIO != NULL && pIO->m_pUniImage != NULL)
					{
						//if (pIO->m_pUniImage->m_pImageDes != NULL) // Image opened Update dataset for save
						//{
						//	CString strSeriesNo;
						//	strSeriesNo.Format(L"%d", pSeriesBefore->m_SeriesContent.m_nSeriesNo);
						//	pIO->m_pUniImage->ReplaceTagData(NULL, DCM_SeriesNumber, strSeriesNo);
						//	pIO->m_pUniImage->ReplaceDemographicEle(L"00200011", pSeriesBefore->m_SeriesContent.m_nSeriesNo);

						//	/////////////////////////////////////////////////////////////////////////////////////////////


						//	/////////////////////////////////////////////////////////////////////////////////////////////
						//}
						//else // update when image is not opened on worklist or NEW(will not be executed)
						{
							CStringA strPathA;
							CString strPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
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
										//pEle = pDSet->remove(DcmTagKey(0x0010, 0x0010));
										pEle = pDSet->remove(DCM_SeriesNumber);
										if (pEle != NULL) delete pEle; pEle = NULL;
										CString strSeriesNo;
										strSeriesNo.Format(L"%d", pSeriesBefore->m_SeriesContent.m_nSeriesNo);
										dHeader.SetTagData(pDSet, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), strSeriesNo);
										fileformat.saveFile(strPathA.GetBuffer(), EXS_LittleEndianExplicit);
										fileformat.clear();
									}
								}
							}
						}
					}
					// delete current
					m_pSeriesList->RemoveAt(cur_pos);
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}

BOOL CStudy::SeriesDown(int nIndex)
{
	POSITION pos = NULL, cur_pos = NULL;
	CSeries* pSeries = NULL, *pSeriesAfter = NULL;
	int nStudyIndex = 0;
	CUniDcmHeader dHeader;
	CString strSeriesNo;
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			cur_pos = pos;
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				if (nIndex == nStudyIndex++)
				{
					// down
					m_pSeriesList->InsertAfter(pos, pSeries);
					pSeriesAfter = (CSeries*)m_pSeriesList->GetAt(pos);
					// exchange
					int nSeriesNo = pSeries->m_SeriesContent.m_nSeriesNo;
					pSeries->m_SeriesContent.m_nSeriesNo = pSeriesAfter->m_SeriesContent.m_nSeriesNo;
					pSeriesAfter->m_SeriesContent.m_nSeriesNo = nSeriesNo;

					CImageObject* pIO = pSeries->GetImageObject(0);
					if(pIO != NULL && pIO->m_pUniImage != NULL)
					{
						//if (pIO->m_pUniImage->m_pImageDes != NULL)
						//{

						//	strSeriesNo.Format(L"%d", pSeries->m_SeriesContent.m_nSeriesNo);
						//	pIO->m_pUniImage->ReplaceTagData(NULL, DCM_SeriesNumber, strSeriesNo);
						//	//pIO->m_pUniImage->ReplaceTagData(NULL, DCM_SeriesNumber, pSeries->m_SeriesContent.m_nSeriesNo);
						//	pIO->m_pUniImage->ReplaceDemographicEle(L"00200011", pSeries->m_SeriesContent.m_nSeriesNo);
						//}
						//else
						{
							CStringA strPathA;
							CString strPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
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
										//pEle = pDSet->remove(DcmTagKey(0x0010, 0x0010));
										pEle = pDSet->remove(DCM_SeriesNumber);
										if (pEle != NULL) delete pEle; pEle = NULL;

										CString strSeriesNo;
										strSeriesNo.Format(L"%d", pSeries->m_SeriesContent.m_nSeriesNo);
										dHeader.SetTagData(pDSet, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), strSeriesNo);
										fileformat.saveFile(strPathA.GetBuffer(), EXS_LittleEndianExplicit);
										fileformat.clear();
									}
								}
							}
						}
					}

					
					pIO = pSeriesAfter->GetImageObject(0);
					if (pIO != NULL && pIO->m_pUniImage != NULL)
					{
						//if (pIO->m_pUniImage->m_pImageDes != NULL)
						//{
						//	strSeriesNo.Format(L"%d", pSeriesAfter->m_SeriesContent.m_nSeriesNo);
						//	pIO->m_pUniImage->ReplaceTagData(NULL, DCM_SeriesNumber, strSeriesNo);
						//	//pIO->m_pUniImage->ReplaceTagData(NULL, DCM_SeriesNumber, pSeriesAfter->m_SeriesContent.m_nSeriesNo);
						//	pIO->m_pUniImage->ReplaceDemographicEle(L"00200011", pSeriesAfter->m_SeriesContent.m_nSeriesNo);
						//}
						//else
						{
							CStringA strPathA;
							CString strPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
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
										//pEle = pDSet->remove(DcmTagKey(0x0010, 0x0010));
										pEle = pDSet->remove(DCM_SeriesNumber);
										if (pEle != NULL) delete pEle; pEle = NULL;
										CString strSeriesNo;
										strSeriesNo.Format(L"%d", pSeriesAfter->m_SeriesContent.m_nSeriesNo);
										dHeader.SetTagData(pDSet, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), strSeriesNo);
										fileformat.saveFile(strPathA.GetBuffer(), EXS_LittleEndianExplicit);
										fileformat.clear();
									}
								}
							}
						}
					}
					// delete current
					m_pSeriesList->RemoveAt(cur_pos);
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}
BOOL CStudy::SeriesUpView(int nIndex)
{
	POSITION pos = NULL, cur_pos = NULL;
	CSeries* pSeries = NULL, *pSeriesBefore = NULL;
	int nStudyIndex = m_pSeriesList->GetCount();
	CUniDcmHeader dHeader;
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetTailPosition();
		while (pos != NULL)
		{
			cur_pos = pos;
			pSeries = (CSeries*)m_pSeriesList->GetPrev(pos);
			if (pSeries != NULL)
			{
				if (nIndex == --nStudyIndex)
				{
					// up
					m_pSeriesList->InsertBefore(pos, pSeries);
					pSeriesBefore = (CSeries*)m_pSeriesList->GetAt(pos);
					// exchange series no
					int nSeriesNo = pSeries->m_SeriesContent.m_nSeriesNo;
					pSeries->m_SeriesContent.m_nSeriesNo = pSeriesBefore->m_SeriesContent.m_nSeriesNo;
					pSeriesBefore->m_SeriesContent.m_nSeriesNo = nSeriesNo;

					CImageObject* pIO = pSeries->GetImageObject(0);
					if (pIO != NULL && pIO->m_pUniImage != NULL)
					{

						if (pIO->m_pUniImage->m_pImageDes != NULL) // Image opened. Update dataset for save
						{
							CString strSeriesNo;
							strSeriesNo.Format(L"%d", pSeries->m_SeriesContent.m_nSeriesNo);
							// Update to dataset in memory
							pIO->m_pUniImage->ReplaceTagData(NULL, DCM_SeriesNumber, strSeriesNo);
							pIO->m_pUniImage->ReplaceDemographicEle(L"00200011", pSeries->m_SeriesContent.m_nSeriesNo);
							/////////////////////////////////////////////////////////////////////////////////////////////
							// Update in case having file on local.


							/////////////////////////////////////////////////////////////////////////////////////////////
						}
						//else // update when image is not opened on worklist or NEW(will not be executed)
						{
							CStringA strPathA;
							CString strPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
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
										//pEle = pDSet->remove(DcmTagKey(0x0010, 0x0010));
										pEle = pDSet->remove(DCM_SeriesNumber);
										if (pEle != NULL) delete pEle; pEle = NULL;

										CString strSeriesNo;
										strSeriesNo.Format(L"%d", pSeries->m_SeriesContent.m_nSeriesNo);
										dHeader.SetTagData(pDSet, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), strSeriesNo);
										fileformat.saveFile(strPathA.GetBuffer(), EXS_LittleEndianExplicit);
										fileformat.clear();
									}
								}
							}
						}
					}

					pIO = pSeriesBefore->GetImageObject(0);
					if (pIO != NULL && pIO->m_pUniImage != NULL)
					{
						if (pIO->m_pUniImage->m_pImageDes != NULL) // Image opened Update dataset for save
						{
							CString strSeriesNo;
							strSeriesNo.Format(L"%d", pSeriesBefore->m_SeriesContent.m_nSeriesNo);
							pIO->m_pUniImage->ReplaceTagData(NULL, DCM_SeriesNumber, strSeriesNo);
							pIO->m_pUniImage->ReplaceDemographicEle(L"00200011", pSeriesBefore->m_SeriesContent.m_nSeriesNo);

							/////////////////////////////////////////////////////////////////////////////////////////////


							/////////////////////////////////////////////////////////////////////////////////////////////
						}
						//else // update when image is not opened on worklist or NEW(will not be executed)
						{
							CStringA strPathA;
							CString strPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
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
										//pEle = pDSet->remove(DcmTagKey(0x0010, 0x0010));
										pEle = pDSet->remove(DCM_SeriesNumber);
										if (pEle != NULL) delete pEle; pEle = NULL;
										CString strSeriesNo;
										strSeriesNo.Format(L"%d", pSeriesBefore->m_SeriesContent.m_nSeriesNo);
										dHeader.SetTagData(pDSet, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), strSeriesNo);
										fileformat.saveFile(strPathA.GetBuffer(), EXS_LittleEndianExplicit);
										fileformat.clear();
									}
								}
							}
						}
					}
					// delete current
					m_pSeriesList->RemoveAt(cur_pos);
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}
BOOL CStudy::SeriesDownView(int nIndex)
{
	POSITION pos = NULL, cur_pos = NULL;
	CSeries* pSeries = NULL, *pSeriesAfter = NULL;
	int nStudyIndex = 0;
	CUniDcmHeader dHeader;
	CString strSeriesNo;
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			cur_pos = pos;
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				if (nIndex == nStudyIndex++)
				{
					// down
					m_pSeriesList->InsertAfter(pos, pSeries);
					pSeriesAfter = (CSeries*)m_pSeriesList->GetAt(pos);
					// exchange
					int nSeriesNo = pSeries->m_SeriesContent.m_nSeriesNo;
					pSeries->m_SeriesContent.m_nSeriesNo = pSeriesAfter->m_SeriesContent.m_nSeriesNo;
					pSeriesAfter->m_SeriesContent.m_nSeriesNo = nSeriesNo;

					CImageObject* pIO = pSeries->GetImageObject(0);
					if (pIO != NULL && pIO->m_pUniImage != NULL)
					{
						if (pIO->m_pUniImage->m_pImageDes != NULL)
						{

							strSeriesNo.Format(L"%d", pSeries->m_SeriesContent.m_nSeriesNo);
							pIO->m_pUniImage->ReplaceTagData(NULL, DCM_SeriesNumber, strSeriesNo);
							//pIO->m_pUniImage->ReplaceTagData(NULL, DCM_SeriesNumber, pSeries->m_SeriesContent.m_nSeriesNo);
							pIO->m_pUniImage->ReplaceDemographicEle(L"00200011", pSeries->m_SeriesContent.m_nSeriesNo);
						}
						//else
						{
							CStringA strPathA;
							CString strPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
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
										//pEle = pDSet->remove(DcmTagKey(0x0010, 0x0010));
										pEle = pDSet->remove(DCM_SeriesNumber);
										if (pEle != NULL) delete pEle; pEle = NULL;

										CString strSeriesNo;
										strSeriesNo.Format(L"%d", pSeries->m_SeriesContent.m_nSeriesNo);
										dHeader.SetTagData(pDSet, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), strSeriesNo);
										fileformat.saveFile(strPathA.GetBuffer(), EXS_LittleEndianExplicit);
										fileformat.clear();
									}
								}
							}
						}
					}


					pIO = pSeriesAfter->GetImageObject(0);
					if (pIO != NULL && pIO->m_pUniImage != NULL)
					{
						if (pIO->m_pUniImage->m_pImageDes != NULL)
						{
							strSeriesNo.Format(L"%d", pSeriesAfter->m_SeriesContent.m_nSeriesNo);
							pIO->m_pUniImage->ReplaceTagData(NULL, DCM_SeriesNumber, strSeriesNo);
							//pIO->m_pUniImage->ReplaceTagData(NULL, DCM_SeriesNumber, pSeriesAfter->m_SeriesContent.m_nSeriesNo);
							pIO->m_pUniImage->ReplaceDemographicEle(L"00200011", pSeriesAfter->m_SeriesContent.m_nSeriesNo);
						}
						//else
						{
							CStringA strPathA;
							CString strPath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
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
										//pEle = pDSet->remove(DcmTagKey(0x0010, 0x0010));
										pEle = pDSet->remove(DCM_SeriesNumber);
										if (pEle != NULL) delete pEle; pEle = NULL;
										CString strSeriesNo;
										strSeriesNo.Format(L"%d", pSeriesAfter->m_SeriesContent.m_nSeriesNo);
										dHeader.SetTagData(pDSet, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), strSeriesNo);
										fileformat.saveFile(strPathA.GetBuffer(), EXS_LittleEndianExplicit);
										fileformat.clear();
									}
								}
							}
						}
					}
					// delete current
					m_pSeriesList->RemoveAt(cur_pos);
					return TRUE;
				}
			}
		}
	}
	return FALSE;
}
int CStudy::GetSeriesIndex(CSeries* pSeries)
{
	if (pSeries != NULL)
	{
		POSITION pos = NULL;
		CSeries* pSeriesT = NULL;
		int nSeriesIndex = 0;
		if (m_pSeriesList != NULL)
		{
			pos = m_pSeriesList->GetHeadPosition();
			while (pos != NULL)
			{
				pSeriesT = (CSeries*)m_pSeriesList->GetNext(pos);
				if (pSeriesT == pSeries)
				{
					return nSeriesIndex;
				}
				nSeriesIndex++;
			}
		}
	}
}

int CStudy::GetLastSeriesNo()
{

		POSITION pos = NULL;
		CSeries* pSeriesT = NULL;
		int nSeriesNo = 100;
		if (m_pSeriesList != NULL)
		{
			pos = m_pSeriesList->GetHeadPosition();
			while (pos != NULL)
			{
				pSeriesT = (CSeries*)m_pSeriesList->GetNext(pos);
				nSeriesNo = pSeriesT->m_SeriesContent.m_nSeriesNo;
			}
		}
		return nSeriesNo;
}

BOOL CStudy::MergeSeriesInstanceUID()
{
	POSITION pos = NULL;
	CSeries* pSeries = NULL;
	
	int nSeriesIndex = 0;

	CString strFirstSeriesInstanceUID, strSeriesNo, strImageNo;

	SortSeriesAsc();
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				if (nSeriesIndex == 0)
				{
					//strFirstSeriesInstanceUID = pSeries->m_SeriesContent.m_strSeriesInstanceUID;
					strFirstSeriesInstanceUID = m_StudyContent.m_strStudyInstanceUID + L".80124.1";
					strSeriesNo.Format(L"1");
					CImageObject* pIO = pSeries->GetImageObject(0);
					if (pIO == NULL) return FALSE;
					
					CString strFilepath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
					OFString value;
					CStringA str;
					str = strFilepath; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
					const char * filename;
					filename = str;
					CUniDcmHeader uniDcm;
					CDcmElement dcmElement;
					DcmFileFormat fileformat;
					if (fileformat.loadFile(filename).good())
					{
						//uniDcm.GetHeaderInfo(&fileformat, DCM_SeriesNumber, &dcmElement);
						//strImageNo.Format(L"%s", dcmElement.strValue);
						strImageNo.Format(L"%d", nSeriesIndex + 1);
						DcmDataset *dataset = fileformat.getDataset();
						OFCondition cond = dataset->loadAllDataIntoMemory();
						if (cond.good())
						{
							dataset->remove(DCM_SeriesInstanceUID);
							dataset->remove(DCM_SeriesNumber);
							dataset->remove(DCM_InstanceNumber);
							uniDcm.SetTagData(dataset, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), strSeriesNo);
							uniDcm.SetTagData(dataset, EVR_IS, DCM_InstanceNumber.getGroup(), DCM_InstanceNumber.getElement(), strImageNo);
							uniDcm.SetTagData(dataset, EVR_UI, DCM_SeriesInstanceUID.getGroup(), DCM_SeriesInstanceUID.getElement(), strFirstSeriesInstanceUID);

							//uniDcm.ReplaceHeaderInfo(&fileformat, 0x0020000E, strFirstSeriesInstanceUID);
							fileformat.saveFile(filename);
							fileformat.clear();
						}
					}
				}
				else
				{
					CImageObject* pIO = pSeries->GetImageObject(0);
					if (pIO == NULL) return FALSE;

					CString strFilepath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;

					OFString value;
					CStringA str;
					str = strFilepath; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
					const char * filename;
					filename = str;
					CUniDcmHeader uniDcm;
					CDcmElement dcmElement;
					DcmFileFormat fileformat;
					if (fileformat.loadFile(filename).good())
					{
						//uniDcm.GetHeaderInfo(&fileformat, DCM_SeriesNumber, &dcmElement);
						//strImageNo.Format(L"%s", dcmElement.strValue);
						strImageNo.Format(L"%d", nSeriesIndex + 1);

						DcmDataset *dataset = fileformat.getDataset();
						OFCondition cond = dataset->loadAllDataIntoMemory();
						if (cond.good())
						{
							dataset->remove(DCM_SeriesInstanceUID);
							dataset->remove(DCM_SeriesNumber);
							dataset->remove(DCM_InstanceNumber);
							uniDcm.SetTagData(dataset, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), strSeriesNo);
							uniDcm.SetTagData(dataset, EVR_IS, DCM_InstanceNumber.getGroup(), DCM_InstanceNumber.getElement(), strImageNo);
							uniDcm.SetTagData(dataset, EVR_UI, DCM_SeriesInstanceUID.getGroup(), DCM_SeriesInstanceUID.getElement(), strFirstSeriesInstanceUID);

							//uniDcm.ReplaceHeaderInfo(&fileformat, 0x0020000E, strFirstSeriesInstanceUID);
							fileformat.saveFile(filename);
							fileformat.clear();
						}
					}
				}
				nSeriesIndex++;
			}
		}
	}
	return TRUE;
}

BOOL CStudy::ReArrangeSeriesNo()
{
	POSITION pos = NULL;
	CSeries* pSeries = NULL;

	int nSeriesIndex = 1;

	CString strFirstSeriesInstanceUID, strSeriesNo, strImageNo;

	SortSeriesAsc();
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				//strFirstSeriesInstanceUID = m_StudyContent.m_strStudyInstanceUID + L".80124.1";
				strSeriesNo.Format(L"%d", nSeriesIndex);
				CImageObject* pIO = pSeries->GetImageObject(0);
				if (pIO == NULL) return FALSE;

				CString strFilepath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
				OFString value;
				CStringA str;
				str = strFilepath; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
				const char * filename;
				filename = str;
				CUniDcmHeader uniDcm;
				CDcmElement dcmElement;
				DcmFileFormat fileformat;
				if (fileformat.loadFile(filename).good())
				{
					CString strSeriesTime;
					strSeriesTime.Format(L"%s%s%02d", pSeries->m_SeriesContent.m_strSeriesDttm.Mid(11, 2), pSeries->m_SeriesContent.m_strSeriesDttm.Mid(14, 2), nSeriesIndex);
					DcmDataset *dataset = fileformat.getDataset();
					OFCondition cond = dataset->loadAllDataIntoMemory();
					if (cond.good())
					{
						//dataset->remove(DCM_SeriesInstanceUID);
						dataset->remove(DCM_SeriesTime);
						dataset->remove(DCM_SeriesNumber);
						//dataset->remove(DCM_InstanceNumber);
						uniDcm.SetTagData(dataset, EVR_TM, DCM_SeriesTime.getGroup(), DCM_SeriesTime.getElement(), strSeriesTime); // 3
						uniDcm.SetTagData(dataset, EVR_TM, DCM_AcquisitionTime.getGroup(), DCM_AcquisitionTime.getElement(), strSeriesTime); // 3
						uniDcm.SetTagData(dataset, EVR_TM, DCM_ContentTime.getGroup(), DCM_ContentTime.getElement(), strSeriesTime); // 3
						uniDcm.SetTagData(dataset, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), strSeriesNo);
						//uniDcm.SetTagData(dataset, EVR_IS, DCM_InstanceNumber.getGroup(), DCM_InstanceNumber.getElement(), strImageNo);
						//uniDcm.SetTagData(dataset, EVR_UI, DCM_SeriesInstanceUID.getGroup(), DCM_SeriesInstanceUID.getElement(), strFirstSeriesInstanceUID);

						//uniDcm.ReplaceHeaderInfo(&fileformat, 0x0020000E, strFirstSeriesInstanceUID);
						fileformat.saveFile(filename);
						fileformat.clear();
					}
				}
				nSeriesIndex++;
			}
		}
	}
	return TRUE;
}
BOOL CStudy::RollbackSeriesInstanceUID()
{
	POSITION pos = NULL;
	CSeries* pSeries = NULL;

	int nSeriesIndex = 0;

	CString strFirstSeriesInstanceUID, strPrefix, strPostfix, strSeriesNo, strImageNo;
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				if (nSeriesIndex == 0)
				{
					strFirstSeriesInstanceUID = pSeries->m_SeriesContent.m_strSeriesInstanceUID;
					strPrefix = strFirstSeriesInstanceUID.Left(strFirstSeriesInstanceUID.ReverseFind(L'.') + 1);
					strPostfix = strFirstSeriesInstanceUID.Right(strFirstSeriesInstanceUID.GetLength() - (strFirstSeriesInstanceUID.ReverseFind(L'.') + 1));
					
				}
				else
				{
					CImageObject* pIO = pSeries->GetImageObject(0);
					CString strFilepath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;

					OFString value;
					CStringA str;
					str = strFilepath; // DcmTK is multibyte mostly even if it was complied with UNICODE option.
					const char * filename;
					filename = str;
					CUniDcmHeader uniDcm;
					DcmFileFormat fileformat;
					if (fileformat.loadFile(filename).good())
					{
						strSeriesNo.Format(L"%d", pSeries->m_SeriesContent.m_nSeriesNo);
						strImageNo.Format(L"%d", 1);
						strFirstSeriesInstanceUID.Format(L"%s%d", strPrefix, nSeriesIndex+1);
						DcmDataset *dataset = fileformat.getDataset();
						OFCondition cond = dataset->loadAllDataIntoMemory();
						if (cond.good())
						{
							dataset->remove(DCM_SeriesInstanceUID);
							dataset->remove(DCM_SeriesNumber);
							dataset->remove(DCM_InstanceNumber);
							uniDcm.SetTagData(dataset, EVR_IS, DCM_SeriesNumber.getGroup(), DCM_SeriesNumber.getElement(), strSeriesNo);
							uniDcm.SetTagData(dataset, EVR_IS, DCM_InstanceNumber.getGroup(), DCM_InstanceNumber.getElement(), strImageNo);
							uniDcm.SetTagData(dataset, EVR_UI, DCM_SeriesInstanceUID.getGroup(), DCM_SeriesInstanceUID.getElement(), strFirstSeriesInstanceUID);
							//uniDcm.ReplaceHeaderInfo(&fileformat, 0x0020000E, strFirstSeriesInstanceUID);
							fileformat.saveFile(filename);
							fileformat.clear();
						}
					}
				}
				nSeriesIndex++;
			}
		}
	}
	return TRUE;
}

BOOL CStudy::CreateBackup()
{
	POSITION pos = NULL;
	CSeries* pSeries = NULL;

	CString strFirstSeriesInstanceUID, strPrefix, strPostfix, strSeriesNo, strImageNo;
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				CImageObject* pIO = pSeries->GetImageObject(0);
				if (pIO != NULL)
				{
					CString strFilepath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
					CString strFilepathBak = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename + L".bak";
					CopyFile(strFilepath, strFilepathBak, FALSE);
				}
				else
					return FALSE;
			}
		}
	}
	return TRUE;
}
BOOL CStudy::Recover()
{
	POSITION pos = NULL;
	CSeries* pSeries = NULL;

	CString strFirstSeriesInstanceUID, strPrefix, strPostfix, strSeriesNo, strImageNo;
	if (m_pSeriesList != NULL)
	{
		pos = m_pSeriesList->GetHeadPosition();
		while (pos != NULL)
		{
			pSeries = (CSeries*)m_pSeriesList->GetNext(pos);
			if (pSeries != NULL)
			{
				CImageObject* pIO = pSeries->GetImageObject(0);
				if (pIO != NULL)
				{
					CString strFilepath = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename;
					CString strFilepathBak = pIO->m_ObjectContent.m_strFullPath + pIO->m_ObjectContent.m_strFilename + L".bak";
					CString strLog;
					if (MoveFileEx(strFilepathBak, strFilepath, MOVEFILE_COPY_ALLOWED | MOVEFILE_REPLACE_EXISTING) == 0)
					{
						DWORD dwError = GetLastError();
						strLog.Format(L"[Recover] Backup image moving to original image fail(ECODE-%d): src-'%s' dest-'%s'\n", dwError, strFilepathBak, strFilepath);
						UniTrace(strLog);
					}
					else
					{
						strLog.Format(L"[Recover] Backup image moved to original image: src-'%s' dest-'%s'\n", strFilepathBak, strFilepath);
						UniTrace(strLog);
					}
				}
			}
		}
	}
	return TRUE;
}