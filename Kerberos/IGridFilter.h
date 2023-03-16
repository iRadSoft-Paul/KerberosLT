#pragma once
#include <vector>
using namespace std;
using namespace cv;

class CIGridFilter
{
public:
	CIGridFilter();
	~CIGridFilter();
	CString strAlias;
	CString strPosX, strPosY, strRadius;
	CIGridFilter& operator=(const CIGridFilter& gf);
	BOOL IsEmpty();
	void Clean();
};

class CIGridFilterManager
{
public:
	CIGridFilterManager();
	~CIGridFilterManager();
	vector<CIGridFilter> m_vGridFilter;
	CIGridFilter GetGridFilter(CString strAlias);
	CIGridFilter GetGridFilter(int nIndex);
	int GetGridFilterIndex(CString strAlias);
	int GetSize();
	void AddFilter(CIGridFilter gf);
	void DeleteFilter(CString strAlias);
	void DeleteFilter(int nIndex);
	void Clean();
	void Initialize();
};


class CIGridUnit
{
public:
	CIGridUnit();
	~CIGridUnit();
	void Clean();
	int m_nDist;
	int m_nWidth;
	int m_nHeight;
	int m_nGradient;
	Mat m_matGridUnit;
};

class CIGridUnitManager
{
public:
	CIGridUnitManager();
	~CIGridUnitManager();
	vector<CIGridUnit*> m_vGridUnitSet;

	int m_nWidth, m_nHeight;

	void Initialize(int nWidth, int nHeight);
	void Clean();
	int GetSize();
	CIGridUnit* GetGridUnit(int nDist);
	BOOL CreateGridUnit(int nDist, int nGradient, int nX = 0, int nY = 0);
	Mat CIGridUnitManager::CreateHighPassFilter(cv::Size size, double dDistance, double dGradient, double dStrength);
	Mat CIGridUnitManager::CreateGridFilterUnit(cv::Size size, double dDistance, double dGradient, double dStrength);
	Mat CIGridUnitManager::CreateGridFilterUnitLowPass(cv::Size size, double dDistance, double dGradient, double dStrength);
	BOOL CIGridUnitManager::CreateGridUnitReverse(int nDist, int nGradient, int nX=0, int nY=0);
};