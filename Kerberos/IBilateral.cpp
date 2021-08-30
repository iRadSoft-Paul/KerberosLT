#include "stdafx.h"
#include "IBilateral.h"

CIBilateral::CIBilateral()
{
	m_nType = IP_BILATERAL;
	m_nIndex = 0;
	m_bUse = FALSE;
	m_dSigma = 1;
	m_nMinValue = 32167;
	m_nMaxValue = 32167;
	m_nWidth=0, m_nHeight = 0;
}

CIBilateral::~CIBilateral()
{
}
void CIBilateral::Clean()
{

}
void CIBilateral::Run(CUniImage* pImage)
{
	if (m_bUse == TRUE)
	{
		Mat matDest;

		InitializeBilateralFilter(pImage, m_dSigma, m_dSigma);
		UINT nStart = 0, nEnd = 0, nTime = 0;
		CString str;
		for (int i = 0; i<pImage->m_nOriHeight; i++) 
		{
			nStart = GetTickCount();
			for (int j = 0; j<pImage->m_nOriWidth; j++)
			{
				apply(pImage, i, j);
			}
			if (i % 100 == 0)
			{
				nEnd = GetTickCount();
				nTime = nEnd - nStart;
			}
		}
		//bilateralFilter(pImage->m_matRaw, matDest, -1, m_dSigma, m_dSigma);
		//pImage->m_matRaw = matDest;
		//matDest.release();
		int a = 1;
	}
}

void CIBilateral::DrawSpecific(CPaintDC* pDC, CRect rtDraw)
{

}

CIBilateral& CIBilateral::operator=(const CIBilateral& ip)
{
	if (this == &ip) return *this;

	m_nType = ip.m_nType;
	m_nIndex = ip.m_nIndex;
	m_bUse = ip.m_bUse;
	m_dSigma = ip.m_dSigma;
	m_nMinValue = ip.m_nMinValue;
	m_nMaxValue = ip.m_nMaxValue;
	return *this;
}

void CIBilateral::SetVariable(CIPMsg msg)
{
	m_nType = msg.m_nType;
	m_nIndex = msg.m_nIndex;
	m_bUse = msg.m_bUse;
	m_dSigma = msg.m_dSigmaBilateral;
	m_nMinValue = msg.m_nMinValue;
	m_nMaxValue = msg.m_nMaxValue;
}


//
//int getValue(IplImage * image, int i, int j)
//{
//	CvScalar pixel = cvGet2D(image, i, j);
//	int pixelValue = pixel.val[0];
//	return pixelValue;
//}



void CIBilateral::InitializeBilateralFilter(CUniImage* pImage, double sigmaD, double sigmaR)
{
	//this->image = cvCloneImage(image);

	m_nWidth = pImage->m_nOriWidth; m_nHeight = pImage->m_nOriHeight;

	int sigmaMax = max(sigmaD, sigmaR);
	
	this->kernelRadius = ceil((double)2 * sigmaMax);
	
	double twoSigmaRSquared = 2 * sigmaR * sigmaR;

	int kernelSize = this->kernelRadius * 2 + 1;

	kernelD = new double*[kernelSize];
	
	for (int i = 0; i<kernelSize; i++) 
	{
		kernelD[i] = new double[kernelSize];
	}

	int center = (kernelSize - 1) / 2;

	for (int x = -center; x < -center + kernelSize; x++) 
	{
		for (int y = -center; y < -center + kernelSize; y++) 
		{
			kernelD[x + center][y + center] = this->gauss(sigmaD, x, y);
		}
	}
	calGaussSimilarity(65536, twoSigmaRSquared);
	//rimage = cvCloneImage(image);
}

void CIBilateral::calGaussSimilarity(int nLength, double nTwoSigmaRSquared)
{
	gaussSimilarity = new double[nLength];

	for (int i = 0; i < nLength; i++)
	{
		gaussSimilarity[i] = exp((double)-((i) / nTwoSigmaRSquared));
	}
}


void CIBilateral::apply(CUniImage* pImage, int i, int j) {// ~i=y j=x

	if (i>0 && j>0 && i<m_nHeight && j< m_nWidth) 
	{
		double sum = 0;
		double totalWeight = 0;
		int intensityCenter = pImage->m_matRaw.at<unsigned short>(i, j);

		int mMax = i + kernelRadius;
		int nMax = j + kernelRadius;
		double weight;

		for (int m = i - kernelRadius; m < mMax; m++) 
		{
			for (int n = j - kernelRadius; n < nMax; n++) 
			{
				if (this->isInsideBoundaries(m, n)) 
				{
					int intensityKernelPos = pImage->m_matRaw.at<unsigned short>(m, n);
					weight = getSpatialWeight(m, n, i, j) * similarity(intensityKernelPos, intensityCenter);
					totalWeight += weight;
					sum += (weight * intensityKernelPos);
				}
			}
		}
		int newvalue = (int)floor(sum / totalWeight);
		pImage->m_matRaw.at<unsigned short>(i, j) = (unsigned short) newvalue;
	}
}

double CIBilateral::similarity(int p, int s) {
	// this equals: Math.exp(-(( Math.abs(p-s)) /  2 * this->sigmaR * this->sigmaR));
	// but is precomputed to improve performance
	return gaussSimilarity[abs(p - s)];
}


double CIBilateral::gauss(double sigma, int x, int y) 
{
	return exp(-((x * x + y * y) / (2 * sigma * sigma)));
}


bool CIBilateral::isInsideBoundaries(int m, int n) 
{
	if (m>-1 && n>-1 && m<m_nHeight && n <m_nWidth)
		return true;
	else
		return false;
}

double CIBilateral::getSpatialWeight(int m, int n, int i, int j) 
{
	return kernelD[(int)(i - m + kernelRadius)][(int)(j - n + kernelRadius)];
}

void CIBilateral::Assign(const CImageProcessing& ip)
{
	CIBilateral* pIP = (CIBilateral*)&ip;

	m_nType = pIP->m_nType;
	m_nIndex = pIP->m_nIndex;
	m_bUse = pIP->m_bUse;
	m_dSigma = pIP->m_dSigma;
	m_nMinValue = pIP->m_nMinValue;
	m_nMaxValue = pIP->m_nMaxValue;
}