#pragma once
#include "Detector.h"
using namespace std;

class CDetectorManager
{
public:
	CDetectorManager();
	~CDetectorManager();

	vector<CDetector*> m_vDetector;
	BOOL m_bLoadSetting;

	BOOL AddDetector(CDetector* pDet);
	BOOL Clean();
	CDetector* GetDetector(int nIndex);
	int GetSize();
};

