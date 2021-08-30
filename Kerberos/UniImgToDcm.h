#pragma once
class CUniImgToDcm
{
public:
	CUniImgToDcm();
	~CUniImgToDcm();

	// strImageType is "JPEG" or "BMP"
	OFCondition startConversion(CString strInputFile, CString strOutputFile, CString strTemplateFile, CString strImageType);
	OFCondition evaluateFromFileOptions(int nTemplate, Image2Dcm& converter, CString strFilePath);
};

