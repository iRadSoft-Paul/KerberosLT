#pragma once

class CObjectContent
{
public:
	CObjectContent();
	~CObjectContent();

public:
	__int64 m_nObjectKey;
	__int64 m_nStudyKey;
	__int64 m_nSeriesKey;
	__int64 m_nImageKey;

	CString m_strSOPInstanceUID;
	CString m_strFullPath;
	CString m_strFilename;

	CString m_strImagePosition;
	CString m_strImageOrientation;
	CString m_strPhotometricInterpret;
	CString m_strAnnotation;
	CString m_strImageDttm;
	CString m_strObjectPath;
	CString m_strVolumeCode;
	CString m_strWebAddr;   // download full path on web
	CString m_strLocalFile; // local file full path after downloading
	CString m_strModality;
	CString m_strSent;
	int m_nImageNo;
	int m_nWindowCenter;
	int m_nWindowWidth;
	float m_fPixelSpacingX;
	float m_fPixelSpacingY;
	int m_nBitAllocated;
	int m_nBitStored;
	int m_nHighBit;
	int m_nSamplePerPixel;
	int m_nNoFrame;
	float m_fSliceThickness;
	int m_nKeyMark;
	int m_nUserControl;
	int m_nVolCode;
	CObjectContent& operator= (const CObjectContent& oc);
};

