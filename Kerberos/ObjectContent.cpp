#include "stdafx.h"
#include "ObjectContent.h"


CObjectContent::CObjectContent()
{
	m_nStudyKey = -1; m_nSeriesKey = -1; m_nObjectKey = -1;

	m_nImageKey = -1;
	m_nImageNo = 0;
	m_nWindowCenter = 0;
	m_nWindowWidth = 0;
	m_fPixelSpacingX = 0.0;
	m_fPixelSpacingY = 0.0;
	m_nBitAllocated = 0;
	m_nBitStored = 0;
	m_nHighBit = 0;
	m_nSamplePerPixel = 0;
	m_nNoFrame = 0;
	m_fSliceThickness = 0.0;
	m_nKeyMark = 0;
	m_nUserControl = 0;
	m_nVolCode = 0;
}


CObjectContent::~CObjectContent()
{
}

CObjectContent& CObjectContent::operator= (const CObjectContent& oc)
{
	if (this == &oc) return *this;

	m_nStudyKey = oc.m_nStudyKey;
	m_nSeriesKey = oc.m_nSeriesKey;
	m_nObjectKey = oc.m_nObjectKey;
	m_nImageKey = oc.m_nImageKey;

	m_strSOPInstanceUID = oc.m_strSOPInstanceUID;
	m_strFullPath = oc.m_strFullPath;
	m_strFilename = oc.m_strFilename;



	m_strImagePosition = oc.m_strImagePosition;
	m_strImageOrientation = oc.m_strImageOrientation;
	m_strPhotometricInterpret = oc.m_strPhotometricInterpret;
	m_strAnnotation = oc.m_strAnnotation;
	m_strImageDttm = oc.m_strImageDttm;

	m_nImageNo = oc.m_nImageNo;
	m_nWindowCenter = oc.m_nWindowCenter;
	m_nWindowWidth = oc.m_nWindowWidth;
	m_fPixelSpacingX = oc.m_fPixelSpacingX;
	m_fPixelSpacingY = oc.m_fPixelSpacingY;
	m_nBitAllocated = oc.m_nBitAllocated;
	m_nBitStored = oc.m_nBitStored;
	m_nHighBit = oc.m_nHighBit;
	m_nSamplePerPixel = oc.m_nSamplePerPixel;
	m_nNoFrame = oc.m_nNoFrame;
	m_fSliceThickness = oc.m_fSliceThickness;
	m_nKeyMark = oc.m_nKeyMark;
	m_nUserControl = oc.m_nUserControl;
	m_strObjectPath = oc.m_strObjectPath;
	m_strVolumeCode = oc.m_strVolumeCode;
	m_strWebAddr = oc.m_strWebAddr;
	m_strLocalFile = oc.m_strLocalFile;
	m_nVolCode = oc.m_nVolCode;
	m_strModality = oc.m_strModality;
	m_strSent = oc.m_strSent;

	return *this;
}