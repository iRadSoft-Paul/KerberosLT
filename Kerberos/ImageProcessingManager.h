#pragma once
#include "ImageProcessing.h"
#include <vector>
using namespace std;

class CImageProcessingManager
{
public:
	CImageProcessingManager();
	~CImageProcessingManager();

	vector<CImageProcessing*> m_vIP	;
	
	vector<CImageProcessing*>* GetIPManagerPtr() { return &m_vIP; };
	void AddIP(CImageProcessing* pIP);
	CImageProcessing* GetIPbyIndex(int nIndex);
	CImageProcessing* GetIPbyType(int nType);
	void Clean();
	void SetImageProc(CImageProcessing* pIP);
};

