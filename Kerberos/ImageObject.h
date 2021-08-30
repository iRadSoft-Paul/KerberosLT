#pragma once
#include "UniFBManager.h"
#include "ObjectContent.h"
#include "Definition.h"
// CImageObject command target
class CUniImage;
class CImageObject : public CObject
{
public:
	CImageObject();
	virtual ~CImageObject();
	CObjectContent m_ObjectContent;
	CCoordinateMsg m_CoordinateMsg; // when save presentation status
									//imgdes* m_pImageDes;
	CUniImage* m_pUniImage;
	CUniImage* m_pUniThumb;

	CFont* m_pFontDemographic;
	CFont* m_pFontRuler;
	CFont* m_pFontImagePos;

	BOOL m_bDeleted;
	BOOL m_bDCMLoadFail;
	BOOL m_bSelectedToSend;
	__int64 GetImageObjectKey() { return m_ObjectContent.m_nObjectKey; }
	CString GetSOPInstanceUID() { return m_ObjectContent.m_strSOPInstanceUID; }

	CImageObject& operator=(CImageObject& io);
	void Clean();
	void Reset();
	void ResetLight();
	BOOL SetPixelSpacing(float fPixelSpacingX, float fPixelSpacingY);
	BOOL EditPatientInformation(CString strPName, CString strPID, CString strACN, CString strBDate, CString strAge, CString strSex, CString strBodyPart, CString strStudyDesc);
	BOOL EditPatientInformation(CString strPName, CString strPID, CString strACN, CString strBDate, CString strAge, CString strSex, CString strBodyPart, CString strStudyDesc, CString strStudyInstanceUID,CString strSeriesInstanceUID, CString strSOPInstanceUID);
	void ResetImage();
	void SetImageDeleted(BOOL bDeleted); 
	//void SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, CString strValue);
	//void SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, int nValue);
};


