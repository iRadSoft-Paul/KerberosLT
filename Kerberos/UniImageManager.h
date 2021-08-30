#pragma once

// CUniImageManager 명령 대상입니다.
class CUniImage;
class CUniImageManager : public CObject
{
public:
	CUniImageManager();
	virtual ~CUniImageManager();

	// attribute
	CObList* m_pUniImageList;
	UINT m_nSize;

	// operation
	CObList* GetImageList();

	BOOL CreateImageList();
	CUniImage* CreateImage();			// create 1 CVImage 

	BOOL AddImage(CUniImage* pUniImage);
	BOOL DeleteAllImages();		// delete all CVImages in ptrlist
	CUniImage* GetUniImage(int nIndex);
	INT LoadJpegImage(LPTSTR strFilePath);
	INT LoadImages(LPTSTR strDirectoryPath);

	INT LoadDCMImage(LPTSTR strFilePath);

	INT GetImageNum();
	// Remove Only Link.
	BOOL ResetImageLink();
};


