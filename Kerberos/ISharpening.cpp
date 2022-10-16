#include "stdafx.h"
#include "ISharpening.h"


CISharpening::CISharpening()
{
	m_nType = IP_SHARPEN;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
	m_nSharpen = 1;
	float weights5[9] = {0, -1, 0, -1, 5, -1, 0, -1, 0};
	float weights9[9] = {-1, -1, -1, -1, 9, -1, -1, -1, -1};
	//m_mask5 = Mat(3, 3, CV_32F, weights5);
//	m_mask9 = Mat(3, 3, CV_32F, weights9);
	m_nSharpenStrength = 1;
}


CISharpening::~CISharpening()
{
//	m_mask5.release();
//	m_mask9.release();
}
void CISharpening::Clean()
{
	//m_mask5.release();
//	m_mask9.release();
}

void CISharpening::Run(CUniImage* pImage)
{
	Mat matDest, matDest2, matIntermediate;
	if (m_bUse == TRUE)
	{
		if (pImage != NULL && (pImage->m_matRaw.rows > 0 && pImage->m_matRaw.cols > 0))
		{
			double dMul;
			dMul = m_nSharpenStrength;
			for (int i = 0; i < m_nSharpenStrength; i++)
			{
				int	nBoxSize = 3 + (2 * m_nSharpen);
				//Blur Gaussian or BoxFilter(Average)
				GaussianBlur(pImage->m_matRaw, matDest, cv::Size(nBoxSize, nBoxSize), 2);

				/*
				//Subtract to get outline (sharpening)
				cv::subtract(pImage->m_matRaw, matDest, matIntermediate);
				matDest.release();

				// Add original + sharpen image
				cv::addWeighted(pImage->m_matRaw, 1, matIntermediate, dMul, 0.0, pImage->m_matRaw);
				*/
				cv::addWeighted(pImage->m_matRaw, 1.5, matDest, -0.5, 0.0, pImage->m_matRaw);
			}
		}
		//if (pImage != NULL)
		//{
		//	double dMul;
		//	dMul = m_nSharpenStrength;
		//	//Filtering to connect line
		//	//boxFilter(pImage->m_matRaw, pImage->m_matRaw, -1, cv::Size(5, 5));
		//	int nMinus = m_nSharpen % 2, nBoxSize = 1;
		//	if (nMinus != 1)
		//		nBoxSize = m_nSharpen + 1;
		//	else
		//		nBoxSize = m_nSharpen;
		//	//Blur Gaussian or BoxFilter(Average)
		//	//GaussianBlur(pImage->m_matRaw, matDest, cv::Size(nBoxSize, nBoxSize), 2);
		//	boxFilter(pImage->m_matRaw, matDest, -1, cv::Size(nBoxSize, nBoxSize));
		//	boxFilter(matDest, matDest2, -1, cv::Size(nBoxSize, nBoxSize));
		//	matDest.release();
		//	//boxFilter(pImage->m_matRaw, matDest, -1, cv::Size(m_nBoxSize, m_nBoxSize));

		//	//Subtract to get outline (sharpening)
		//	cv::subtract(pImage->m_matRaw, matDest2, matIntermediate);
		//	matDest2.release();
		//	// Add original + sharpen image
		//	cv::addWeighted(pImage->m_matRaw, 1, matIntermediate, dMul, 0.0, pImage->m_matRaw);
		//}


	}
}
//void CISharpening::Run(CUniImage* pImage)
//{
//	Mat matDest, matDest2;
//	if (m_bUse == TRUE)
//	{
//		if (pImage != NULL)
//		{
//			float weights5[9] = { 0, -1, 0, -1, 5, -1, 0, -1, 0 };
//			float weights9[9] = { -1, -1, -1, -1, 9, -1, -1, -1, -1 };
//			m_mask5 = Mat(3, 3, CV_32F, weights5);
//			m_mask9 = Mat(3, 3, CV_32F, weights9);
//			switch (m_nSharpen)
//			{
//			case 1:
//				filter2D(pImage->m_matRaw, matDest, -1, m_mask5, Point(-1, -1), 0, BORDER_DEFAULT);
//				pImage->m_matRaw = matDest;
//				break;
//			case 2:
//				filter2D(pImage->m_matRaw, matDest, -1, m_mask9, Point(-1, -1), 0, BORDER_DEFAULT);
//				pImage->m_matRaw = matDest;
//				break;
//			case 3:
//				filter2D(pImage->m_matRaw, matDest, -1, m_mask5, Point(-1, -1), 0, BORDER_DEFAULT);
//				filter2D(matDest, pImage->m_matRaw, -1, m_mask5, Point(-1, -1), 0, BORDER_DEFAULT);
//				break;
//			case 4:
//				filter2D(pImage->m_matRaw, matDest, -1, m_mask5, Point(-1, -1), 0, BORDER_DEFAULT);
//				filter2D(matDest, pImage->m_matRaw, -1, m_mask9, Point(-1, -1), 0, BORDER_DEFAULT);
//				break;
//			default:
//				break;
//			}
//		}
//		matDest.release();
//	}
//}
void CISharpening::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}

CISharpening& CISharpening::operator=(const CISharpening& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	m_nSharpen = ip.m_nSharpen;
	m_nSharpenStrength = ip.m_nSharpenStrength;
	return *this;
}
void CISharpening::Assign(const CImageProcessing& ip)
{
	CISharpening* pIP = (CISharpening*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
	m_nSharpen = pIP->m_nSharpen;
	m_nSharpenStrength = pIP->m_nSharpenStrength;
}
void CISharpening::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
	m_nSharpen = msg.m_nSharpening;
	m_nSharpenStrength = msg.m_nSharpenStrength;
}

//int nThreLow = 10, nThreHigh = 255;
//matDest.create(pImage->m_nOriWidth, pImage->m_nOriHeight, CV_8U);
//pImage->m_matRaw.convertTo(matDest, CV_8U, 0.00769);
//Mat matShow = matDest.clone();
//cv::resize(matShow, matShow, cv::Size(matShow.cols / 4, matShow.rows / 4), 0, 0, INTER_AREA);
////imshow("Convert", matShow);
//blur(matDest, matDest, Size(5, 5));
////imshow("Blur", matDest);
//Canny(matDest, matDest, nThreLow, nThreLow + (10 * m_nSharpen));
//
//
//cv::resize(matDest, matShow, cv::Size(matDest.cols / 4, matDest.rows / 4), 0, 0, INTER_AREA);
//imshow("Canny", matShow);
//matDest.convertTo(matDest2, CV_16U, 100);
//
//add(pImage->m_matRaw, matDest2, pImage->m_matRaw);;