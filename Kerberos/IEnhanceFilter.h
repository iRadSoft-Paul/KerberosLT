#pragma once
#include "UserProfile.h"

using namespace cv;
using namespace std;

class CEnhanceDataSet;
class CIEnhanceFilter
{
public:
	CIEnhanceFilter();
	CIEnhanceFilter(CEnhanceDataSet* pParent);
	~CIEnhanceFilter();
	CEnhanceDataSet* m_pParent;
	Mat m_matEnFilter;
	CString m_strAlias;
	BOOL m_bFilterCreated;
	BOOL m_bFilterCreating;
	int m_nWidth, m_nHeight;
	int m_nFreqStart, m_nFreqEnd, m_nGradient;
	int m_nLife, m_nLifeInitial, m_nDiff;

	void BuildRegisteredFilter();

	Mat CreateHighPassFilter(cv::Size size, double dDistance, double dGradient, double dStrength = 1.0);
	Mat CreateBandRejectFilter(cv::Size size, double dFreqStart, double dFreqEnd, double dGradient = 2.0, double dStrength = 1.0);
	Mat CreateBandPassFilter(cv::Size size, double dFreqStart, double dFreqEnd, double dGradient = 2.0, double dStrength = 1.0);
	Mat GetButterWorthFilter(Size size, double dDistance, double dGradient = 2.0 , double dStrength = 1.0);

	void Initialize();
	void Clean();
	BOOL CleanRegistered();

	//Mat GetEnhanceFilter(CString strAlias);
	Mat GetEnhanceFilter(CEnhanceDataSet& en);
	Mat SetEnhanceFilter(CEnhanceDataSet& en, BOOL bSave = TRUE);
	void SetParameters(int nWidth, int nHeight, int nFreqStart, int nFreqEnd, int nGradient);
	BOOL CheckAliasExist(CString strAlias);
	BOOL LoadFilterFromFile(CEnhanceDataSet& en);
	void displayDFT(Mat& src, cv::String strDisp);
	BOOL IsSameParamenters(CIEnhanceFilter* ef);
};

