#include "stdafx.h"
#include "IGridFilter.h"
#include "UniDataBox.h"

CIGridFilter::CIGridFilter()
{
}

CIGridFilter::~CIGridFilter()
{
}

CIGridFilter& CIGridFilter::operator=(const CIGridFilter& gf)
{
	this->strAlias = gf.strAlias;
	this->strPosX = gf.strPosX;
	this->strPosY = gf.strPosY;
	this->strRadius = gf.strRadius;
	return *this;
}

BOOL CIGridFilter::IsEmpty()
{
	if (strAlias.GetLength() > 0 && strPosX.GetLength() > 0 && strPosY.GetLength() > 0 && strRadius.GetLength() > 0)
		return FALSE;
	else
		return TRUE;
}

void CIGridFilter::Clean()
{
	strAlias.Empty();
	strPosX.Empty();
	strPosY.Empty();
	strRadius.Empty();
}

CIGridFilterManager::CIGridFilterManager()
{

}

CIGridFilterManager::~CIGridFilterManager()
{
	Clean();
}

CIGridFilter CIGridFilterManager::GetGridFilter(CString strAlias)
{
	CString strLog;
	if (strAlias.GetLength() > 0)
	{
		int nSize = m_vGridFilter.size();
		for (int i = 0; i < nSize; i++)
		{
			strLog.Format(L"[CIGridFilterManager] GetGridFilter - Filter : %s, From : %s\n", m_vGridFilter[i].strAlias.MakeUpper(), strAlias.MakeUpper());
			UniTrace(strLog);

			if (m_vGridFilter[i].strAlias.MakeUpper() == strAlias.MakeUpper())
			{
				return m_vGridFilter[i];
			}
		}
	}
	CIGridFilter gf;
	return gf;
}
int CIGridFilterManager::GetGridFilterIndex(CString strAlias)
{
	if (strAlias.GetLength() > 0)
	{
		int nSize = m_vGridFilter.size();
		for (int i = 0; i < nSize; i++)
		{
			if (m_vGridFilter[i].strAlias.MakeUpper() == strAlias.MakeUpper())
			{
				return i;
			}
		}
	}
	return -1;
}
CIGridFilter CIGridFilterManager::GetGridFilter(int nIndex)
{
	int nSize = m_vGridFilter.size();
	if (nIndex < nSize && nIndex > -1)
	{
		return m_vGridFilter[nIndex];
	}
	CIGridFilter empty;
	return empty;
}

int CIGridFilterManager::GetSize()
{
	return m_vGridFilter.size();
}

void CIGridFilterManager::AddFilter(CIGridFilter gf)
{
	m_vGridFilter.push_back(gf);
}

void CIGridFilterManager::DeleteFilter(CString strAlias)
{
	if (strAlias.GetLength() > 0)
	{
		int nSize = m_vGridFilter.size();
		for (int i = 0; i < nSize; i++)
		{
			if (m_vGridFilter[i].strAlias.MakeUpper() == strAlias.MakeUpper())
			{
				m_vGridFilter.erase(m_vGridFilter.begin() + i);
				break;
			}
		}
	}
}

void CIGridFilterManager::DeleteFilter(int nIndex)
{
	int nSize = m_vGridFilter.size();
	if (nIndex < nSize && nIndex > -1)
	{
		m_vGridFilter.erase(m_vGridFilter.begin() + nIndex);
	}
}

void CIGridFilterManager::Clean()
{
	m_vGridFilter.clear();
}

void CIGridFilterManager::Initialize()
{

}




CIGridUnit::CIGridUnit()
{
	m_nDist = 60;
	m_nWidth = 0;
	m_nHeight = 0;
	m_nGradient = 6;
}

CIGridUnit::~CIGridUnit()
{
	m_matGridUnit.release();
}

void CIGridUnit::Clean()
{
	m_matGridUnit.release();
}

CIGridUnitManager::CIGridUnitManager()
{
	m_nWidth = 0;
	m_nHeight = 0;
}

CIGridUnitManager::~CIGridUnitManager()
{

}

CIGridUnit* CIGridUnitManager::GetGridUnit(int nDist)
{
	int nSize = m_vGridUnitSet.size();
	for (int i = 0; i < nSize; i++)
	{
		CIGridUnit* pUnit = NULL;
		pUnit = m_vGridUnitSet[i];
		if (pUnit != NULL)
		{
			if (nDist == pUnit->m_nDist)
			{
				return pUnit;
			}
		}
	}
	return NULL;
}

int CIGridUnitManager::GetSize()
{
	int nSize = m_vGridUnitSet.size();
	return nSize;
}



void CIGridUnitManager::Clean()
{
	int nSize = m_vGridUnitSet.size();
	for (int i = 0; i < nSize; i++)
	{
		CIGridUnit* pUnit = NULL;
		pUnit = m_vGridUnitSet[i];
		if (pUnit != NULL)
		{
			pUnit->Clean();
			delete pUnit;
			m_vGridUnitSet[i] = NULL;
		}
	}
	m_vGridUnitSet.clear();
}

void CIGridUnitManager::Initialize(int nWidth, int nHeight)
{
	//CreateGridUnit(30, 2);
	//CreateGridUnit(70, 2);
	//CreateGridUnit(100, 4);
	m_nWidth = nWidth;
	m_nHeight = nHeight;
	CreateGridUnitReverse(850, 8);		// Default
	CreateGridUnitReverse(590, 8);		// 103 Line
	CreateGridUnitReverse(300, 8);		// 85 Line
	//CreateGridUnit(600, 4);
	//CreateGridUnitReverse(250, 2);
	//CreateGridUnitReverse(270, 2);
	//CreateGridUnitReverse(300, 4);
	//CreateGridUnitReverse(320, 6);
	
	
	//CreateGridUnitReverse(400, 4);
	//CreateGridUnitReverse(600, 6);
}
BOOL CIGridUnitManager::CreateGridUnit(int nDist, int nGradient, int nX, int nY)
{
	if ((nDist > 10 && nDist < 1537) && (nGradient >= 1 && nGradient <= 8))
	{
		if (nX == 0 && nY == 0) // Default
		{
			double dScale = 3000 / ((double)nDist);
			CIGridUnit* pUnit = new CIGridUnit;
			pUnit->m_nDist = nDist;
			pUnit->m_nWidth = nDist * dScale;
			pUnit->m_nHeight = nDist * dScale;
			pUnit->m_nGradient = nGradient;
			cv::Size size(pUnit->m_nWidth, pUnit->m_nHeight);
			pUnit->m_matGridUnit = CreateGridFilterUnit(size, pUnit->m_nDist, pUnit->m_nGradient, 1);
			m_vGridUnitSet.push_back(pUnit);
			return TRUE;
		}
	}
	return FALSE;
}
//BOOL CIGridUnitManager::CreateGridUnit(int nDist, int nGradient, int nX, int nY)
//{
//	if ((nDist > 10 && nDist < 1537) && (nGradient >= 1 && nGradient < 8))
//	{
//		if (nX == 0 && nY == 0) // Default
//		{
//			CIGridUnit* pUnit = new CIGridUnit;
//			pUnit->m_nDist = nDist;
//			pUnit->m_nWidth = nDist * 2;
//			pUnit->m_nHeight = nDist * 2;
//			pUnit->m_nGradient = nGradient;
//			cv::Size size(pUnit->m_nWidth, pUnit->m_nHeight);
//			pUnit->m_matGridUnit = CreateGridFilterUnit(size, pUnit->m_nDist, pUnit->m_nGradient, 1);
//			m_vGridUnitSet.push_back(pUnit);
//			return TRUE;
//		}
//	}
//	return FALSE;
//}
BOOL CIGridUnitManager::CreateGridUnitReverse(int nDist, int nGradient, int nX, int nY)
{
	if ((nDist > 10 && nDist < 1537) && (nGradient >= 1 && nGradient <= 10))
	{
		if (nX == 0 && nY == 0) // Default
		{
			CIGridUnit* pUnit = new CIGridUnit;

			pUnit->m_nDist = nDist;
			int nWidth = m_nWidth - 40;
			//double dScale = 3000 / ((double)nDist);
			double dScale = nWidth / ((double)nDist);
			pUnit->m_nWidth = nDist * dScale;
			pUnit->m_nHeight = nDist * dScale;
			pUnit->m_nGradient = nGradient;
			cv::Size size(pUnit->m_nWidth, pUnit->m_nHeight);
			pUnit->m_matGridUnit = CreateGridFilterUnitLowPass(size, pUnit->m_nDist, pUnit->m_nGradient, 1);
			m_vGridUnitSet.push_back(pUnit);
			return TRUE;
		}
	}
	return FALSE;
}
Mat CIGridUnitManager::CreateGridFilterUnit(cv::Size size, double dDistance, double dGradient, double dStrength)
{
	CString strLog;
	Mat tmp = Mat(size, CV_32F), filter;
	Point center = Point(tmp.rows / 2, tmp.cols / 2);
	double radius;
	double D = dDistance; // Pass Freq.
	double n = dGradient; // Gradiant.
	UINT nStart = GetTickCount();
	strLog.Format(L"[Create Grid Filter Unit] %d, %d, %f, %f, %f", tmp.cols, tmp.rows, dDistance, dGradient, dStrength);
	UniTrace(strLog);
	if ((dDistance > 0 && dDistance < 1537) && (dGradient >= 1.0 && dGradient <= 8.0) && (dStrength >= 0.1 && dStrength <= 10.0))
	{

		strLog.Format(L"[Create Grid Filter Unit] Creating Routine :  %d, %d, %f, %f, %f", tmp.cols, tmp.rows, dDistance, dGradient, dStrength);
		UniTrace(strLog);

		D = dDistance; // Pass Freq.
		n = dGradient / 2; // Gradiant.
						   // Reverse butterworth. (1 - butterworth)
		for (int i = 0; i < tmp.rows; i++)
		{
			for (int j = 0; j < tmp.cols; j++)
			{
				//if (dStrength != 1.0)
				//{
				//	radius = (double)sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
				//	//tmp.at<float>(i, j) = (1 - ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))))));
				//	tmp.at<float>(i, j) = dStrength * (1 - ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))))));
				//}
				//else
				{
					radius = (double)sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
					tmp.at<float>(i, j) = 1 - ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n)))));
				}
			}
		}
		Mat toMerge[] = { tmp, tmp };
		cv::merge(toMerge, 2, filter);
		//if(dStrength != 1.0)
		//	filter =	filter.mul(dStrength);
	}
	UINT nEnd = GetTickCount();
	CString strProcessingTime;
	strProcessingTime.Format(L"[Create Grid Filter Unit] Creation Time: %d msec\n", nEnd - nStart);

	return filter;
}

Mat CIGridUnitManager::CreateGridFilterUnitLowPass(cv::Size size, double dDistance, double dGradient, double dStrength)
{
	CString strLog;
	Mat tmp = Mat(size, CV_32F), filter;
	Point center = Point(tmp.rows / 2, tmp.cols / 2);
	double radius;
	double D = dDistance; // Pass Freq.
	double n = dGradient; // Gradiant.
	UINT nStart = GetTickCount();
	strLog.Format(L"[Create Grid Filter Unit] %d, %d, %f, %f, %f", tmp.cols, tmp.rows, dDistance, dGradient, dStrength);
	UniTrace(strLog);
	if ((dDistance > 0 && dDistance < 1537) && (dGradient >= 1.0 && dGradient <= 10.0) && (dStrength >= 0.1 && dStrength <= 10.0))
	{

		strLog.Format(L"[Create Grid Filter Unit] Creating Routine :  %d, %d, %f, %f, %f", tmp.cols, tmp.rows, dDistance, dGradient, dStrength);
		UniTrace(strLog);

		D = dDistance; // Pass Freq.
		n = dGradient / 2; // Gradiant.
						   // Reverse butterworth. (1 - butterworth)
		for (int i = 0; i < tmp.rows; i++)
		{
			for (int j = 0; j < tmp.cols; j++)
			{
				//if (dStrength != 1.0)
				//{
				//	radius = (double)sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
				//	//tmp.at<float>(i, j) = (1 - ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))))));
				//	tmp.at<float>(i, j) = dStrength * (1 - ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))))));
				//}
				//else
				{
					radius = (double)sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
					tmp.at<float>(i, j) = ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n)))));
				}
			}
		}
		Mat toMerge[] = { tmp, tmp };
		cv::merge(toMerge, 2, filter);
		//if(dStrength != 1.0)
		//	filter =	filter.mul(dStrength);
	}
	UINT nEnd = GetTickCount();
	CString strProcessingTime;
	strProcessingTime.Format(L"[Create Grid Filter Unit] Creation Time: %d msec\n", nEnd - nStart);

	return filter;
}
// Pass more than diameter.
Mat CIGridUnitManager::CreateHighPassFilter(cv::Size size, double dDistance, double dGradient, double dStrength)
{
	CString strLog;
	Mat tmp = Mat(size, CV_32F), filter;
	Point center = Point(tmp.rows / 2, tmp.cols / 2);
	double radius;
	double D = dDistance; // Pass Freq.
	double n = dGradient; // Gradiant.
	UINT nStart = GetTickCount();
	strLog.Format(L"[CreateFilter] %d, %d, %f, %f, %f", tmp.cols, tmp.rows, dDistance, dGradient, dStrength);
	UniTrace(strLog);
	if ((dDistance > 0 && dDistance < 1000) && (dGradient >= 1.0 && dGradient <= 8.0) && (dStrength >= 0.1 && dStrength <= 10.0))
	{

		strLog.Format(L"[CreateFilter] Creating Routine :  %d, %d, %f, %f, %f", tmp.cols, tmp.rows, dDistance, dGradient, dStrength);
		UniTrace(strLog);

		D = dDistance; // Pass Freq.
		n = dGradient / 2; // Gradiant.
						   // Reverse butterworth. (1 - butterworth)
		for (int i = 0; i < tmp.rows; i++)
		{
			for (int j = 0; j < tmp.cols; j++)
			{
				if (dStrength != 1.0)
				{
					radius = (double)sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
					//tmp.at<float>(i, j) = (1 - ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))))));
					tmp.at<float>(i, j) = dStrength * (1 - ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))))));
				}
				else
				{
					radius = (double)sqrt(pow((i - center.x), 2.0) + pow((double)(j - center.y), 2.0));
					tmp.at<float>(i, j) = (1 - ((float)(1 / (1 + pow((double)(radius / D), (double)(2 * n))))));
				}
			}
		}
		Mat toMerge[] = { tmp, tmp };
		cv::merge(toMerge, 2, filter);
		//if(dStrength != 1.0)
		//	filter =	filter.mul(dStrength);
	}
	UINT nEnd = GetTickCount();
	CString strProcessingTime;
	strProcessingTime.Format(L"Filter Creation Time: %d msec\n", nEnd - nStart);
	return filter;
}