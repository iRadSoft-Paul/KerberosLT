#pragma once

#include "ImageProcessingManager.h"
class CImageProcessing;
class CUniImage;
class CProcedure
{
public:
	CProcedure();
	~CProcedure();
	
	CString m_strProcName;
	__int64 m_nIPKey;

	CImageProcessingManager* m_pIPManager;
	
	void Initialize();
	void Clean();
	void SetName(CString strName);
	CString GetName();
	CImageProcessing* GetIP(int nType);
	CImageProcessingManager* GetIPManager();
	void RunImageProcessing(CUniImage* pImage);
	void RunFirstImageProcessing(CUniImage* pImage);
	CProcedure& operator=(CProcedure& proc);

	void SetIPMsg(int nType, CIPMsg msg);
};

