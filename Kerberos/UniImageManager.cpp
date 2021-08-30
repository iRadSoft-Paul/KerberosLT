// UniImageManager.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "UniImageManager.h"
#include "UniImage.h"

// CUniImageManager

CUniImageManager::CUniImageManager()
{
	m_pUniImageList = NULL;
	m_nSize = 0;
	CreateImageList();
}

CUniImageManager::~CUniImageManager()
{
	DeleteAllImages();
	if (m_pUniImageList != NULL)
	{
		delete m_pUniImageList;
		m_pUniImageList = NULL;
	}
}


// CUniImageManager 멤버 함수

CObList* CUniImageManager::GetImageList()
{
	if (m_pUniImageList == NULL)
	{
		return NULL;
	}
	return (CObList*)m_pUniImageList;
}

BOOL CUniImageManager::CreateImageList()
{
	if (m_pUniImageList == NULL)
	{
		m_pUniImageList = new CObList;
	}
	return TRUE;
}

// Create a CVImage and add to tail of list
CUniImage* CUniImageManager::CreateImage()
{
	CUniImage* pUniImage = NULL;
	if (m_pUniImageList == NULL)
	{
		m_pUniImageList = new CObList;
	}
	pUniImage = new CUniImage;
	if (pUniImage->CreateImage() != NO_ERROR)
	{
		return NULL;
	}
	m_pUniImageList->AddTail(pUniImage);
	m_nSize++;
	return pUniImage;
}
BOOL CUniImageManager::AddImage(CUniImage* pUniImage)
{
	if (m_pUniImageList != NULL)
	{
		m_pUniImageList->AddTail((CObject*)pUniImage);
		return TRUE;
	}
	return FALSE;
}

CUniImage* CUniImageManager::GetUniImage(int nIndex)
{
	POSITION pos = NULL;
	int nPosition = 0;
	if (m_pUniImageList != NULL)
	{
		pos = m_pUniImageList->GetHeadPosition();
		while (pos)
		{
			CUniImage* pUniImage = (CUniImage*)m_pUniImageList->GetNext(pos);
			if (pUniImage != NULL)
			{
				if (nPosition++ == nIndex)
				{
					return pUniImage;
				}

			}
		}
	}
	return NULL;
}

BOOL CUniImageManager::DeleteAllImages()
{
	POSITION pos;
	CUniImage* pUniImage = NULL;
	if (m_pUniImageList == NULL)
	{
		return FALSE;
	}
	pos = m_pUniImageList->GetHeadPosition();
	while (pos != NULL)
	{
		pUniImage = (CUniImage*)m_pUniImageList->GetNext(pos);
		pUniImage->DeleteImage();
		delete pUniImage;
	}
	m_nSize = 0;
	m_pUniImageList->RemoveAll();
	return TRUE;
}

// Load a image and add to tail of list
INT CUniImageManager::LoadJpegImage(LPTSTR strFilePath)
{
	//int rcode = BAD_FTPE;   // Invalid extension
	//JpegData jdat;
	//imgdes resimg;
	//POSITION pos = NULL;
	//CUniImage* pUniImage = NULL;
	//pUniImage = CreateImage();

	//CString csFilePath;
	//csFilePath = strFilePath;

	//// Get info on the file we're to load 
	//rcode = jpeginfo(csFilePath, &jdat);
	//if (rcode != NO_ERROR) { // Fill structure 
	//	AfxMessageBox(_T("Error in reading file"));
	//	return(rcode);
	//}

	//if (jdat.vbitcount == 8)
	//{
	//	rcode = allocimage(&resimg, (int)jdat.width, (int)jdat.length, jdat.vbitcount);
	//	if (rcode != NO_ERROR) {
	//		AfxMessageBox(_T("Not enough memory to load file"));
	//		return(rcode);
	//	}
	//	// Load image 
	//	rcode = loadjpg(csFilePath.GetBuffer(0), &resimg);
	//	if (rcode != NO_ERROR) {
	//		freeimage(pUniImage->GetImageDes()); // Free image on error
	//		AfxMessageBox(_T("Could not load file"));
	//		return(rcode);
	//	}
	//	rcode = allocimage(pUniImage->GetImageDes(), (int)jdat.width, (int)jdat.length, 24);
	//	if (rcode != NO_ERROR) {
	//		AfxMessageBox(_T("Not enough memory to load file"));
	//		return(rcode);
	//	}
	//	convertpaltorgb(&resimg, pUniImage->GetImageDes());
	//	freeimage(&resimg);
	//}
	//else
	//{
	//	// Allocate space for an image
	//	rcode = allocimage(pUniImage->GetImageDes(), (int)jdat.width, (int)jdat.length, jdat.vbitcount);
	//	if (rcode != NO_ERROR) {
	//		AfxMessageBox(_T("Not enough memory to load file"));
	//		return(rcode);
	//	}
	//	// Load image 
	//	rcode = loadjpg(csFilePath.GetBuffer(0), pUniImage->GetImageDes());
	//	if (rcode != NO_ERROR) {
	//		freeimage(pUniImage->GetImageDes()); // Free image on error
	//		AfxMessageBox(_T("Could not load file"));
	//		return(rcode);
	//	}
	//	// m_bLoad = TRUE;
	//}
	//return(rcode);
	return 0;
}

INT CUniImageManager::GetImageNum()
{
	if (m_pUniImageList != NULL)
		return m_pUniImageList->GetCount();
	else
		return 0;
}

INT CUniImageManager::LoadDCMImage(LPTSTR strFilePath)
{

	return 0;
}

BOOL CUniImageManager::ResetImageLink()
{
	if (m_pUniImageList != NULL)
	{
		m_pUniImageList->RemoveAll();
		return TRUE;
	}
	return FALSE;
}