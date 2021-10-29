// CaptureStatusWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "CaptureStatusWnd.h"
#include "definition.h"
#include "Study.h"
#include "StudyContent.h"
#include "Series.h"
#include "SeriesContent.h"
#include "UniImage.h"
#include "Patient.h"
#include "ExamBuilder.h"
#include "Detector.h"
#include "CaptureWnd.h"
#include "CaptureProcessFrame.h"
#include "CaptureProcessView.h"
#include "ProcessWnd.h"
#include "CaptureBaseWnd.h"
#include "MainFrm.h"
#include "StudyWnd.h"
#include "ImageObject.h"
#include "CaptureDetectorStatusWnd.h"
#include "UniDataBox.h"
#include "Detector.h"

// CCaptureStatusWnd
void ResizeImageByInterpToDest(imgdes *image, imgdes*timage);

IMPLEMENT_DYNAMIC(CCaptureStatusWnd, CWnd)

CCaptureStatusWnd::CCaptureStatusWnd()
{
	m_pPatient = NULL;
	m_bInitialized = FALSE;
	m_colFont = DEFAULT_WHITE;
	m_outLineCol = DEFAULT_WHITE;
	m_fFontHeight = 16;
	m_strFontInputName = L"Tahoma";
	m_pStudy = NULL;
	m_pStudyWnd = NULL;
}

CCaptureStatusWnd::~CCaptureStatusWnd()
{
	m_vRectDetector.clear();
	m_vRectPatientInfo.clear();
	if (m_vBtnDetector.size() > 0)
	{
		for (int i = 0; i < m_vBtnDetector.size(); i++)
		{
			m_vBtnDetector[i]->DestroyWindow();
			delete m_vBtnDetector[i];
		}
		m_vBtnDetector.clear();
	}
	m_Font.DeleteObject();
}


BEGIN_MESSAGE_MAP(CCaptureStatusWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_LBUTTONDOWN()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_BN_CLICKED(16, &CCaptureStatusWnd::OnBtnGetImageMobile1)
	ON_WM_DESTROY()
	ON_WM_TIMER()
END_MESSAGE_MAP()



// CCaptureStatusWnd 메시지 처리기입니다.




int CCaptureStatusWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	//CXTPButton* pBtn = NULL;
	CCaptureDetectorStatusWnd* pBtn = NULL;
	CBitmap bitmap;
	bitmap.LoadBitmapW(IDB_DETECTOR);

	CImageList imageList;
	imageList.Create(32, 32, ILC_COLOR24 | ILC_MASK, 3, 12);
	imageList.Add(&bitmap, RGB(38, 38, 38));
	HICON hIcon = NULL;

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	int nSize = pBox->GetUseDetectorNum();
	for (int i = 0; i < nSize; i++)
	{
		pBtn = new CCaptureDetectorStatusWnd;
		if (pBtn != NULL)
		{
			CDetector* pDet = pBox->GetDetectorInstance(i);
			if (pDet != NULL)
			{
				if (i == 0)
				{
					pBtn->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 1, NULL);
					pBtn->SetParent(this);
					pBtn->SetActive(TRUE);
					pBtn->SetFontRenew(L"Tahoma", 20, DEFAULT_BK_COL, DEFAULT_WHITE);
					pBtn->SetText(pDet->m_strAlias);
					pBtn->SetCreateIndex(i);
					pBtn->m_pDet = pDet;
				}
				else if (i == 1)
				{
					pBtn->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 2, NULL);
					pBtn->SetParent(this);
					pBtn->SetActive(FALSE);
					pBtn->SetFontRenew(L"Tahoma", 20, DEFAULT_BK_COL, DEFAULT_WHITE);
					//pBtn->SetText(L"LG DXD 2");
					pBtn->SetText(pDet->m_strAlias);
					pBtn->SetCreateIndex(i);
					pBtn->m_pDet = pDet;
				}
				else if (i == 2)
				{
					pBtn->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 3, NULL);
					pBtn->SetParent(this);
					pBtn->SetActive(FALSE);
					pBtn->SetFontRenew(L"Tahoma", 20, DEFAULT_BK_COL, DEFAULT_WHITE);
					//pBtn->SetText(L"LG DXD 3");
					pBtn->SetText(pDet->m_strAlias);
					pBtn->SetCreateIndex(i);
					pBtn->m_pDet = pDet;
				}
				m_vDetectorStatusWnd.push_back(pBtn);
			}
		}
	}
		//pBtn = new CXTPButton;
		//if (pBtn != NULL)
		//{
		//	if (i == 0)
		//	{
		//		pBtn->Create(L"M 2", WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 15 + i);
		//		hIcon = imageList.ExtractIconW(1);
		//		pBtn->SetIcon(CSize(24, 24), hIcon, 0, TRUE);
		//		pBtn->SetIcon(CSize(32, 32), hIcon, 0, TRUE);
		//		//pBtn->SetImageAlignment(BS_LEFT);
		//	}
		//	else if (i == 1)
		//	{
		//		pBtn->Create(L"M 1", WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 15 + i);
		//		hIcon = imageList.ExtractIconW(0);
		//		pBtn->SetIcon(CSize(32, 32), hIcon, 0, TRUE);
		//	}
		//	else if (i == 2)
		//	{
		//		pBtn->Create(L"Fixed", WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 15 + i);
		//		hIcon = imageList.ExtractIconW(2);
		//		pBtn->SetIcon(CSize(32, 32), hIcon, 0, TRUE);
		//	}
		//}
		//pBtn->SetTheme(xtpControlThemeVisualStudio2012Dark);

		//m_vBtnDetector.push_back(pBtn);

	//m_Font.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
	//	CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontInputName);

	
	
	Initialize();

	m_bInitialized = TRUE;
	return 0;
}


void CCaptureStatusWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonDown(nFlags, point);
}


void CCaptureStatusWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	DrawBasicWnd(&dc);
	DrawPatientInfo(&dc);
}


void CCaptureStatusWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized)
	{
		CalStatusRect();
		//for (int i = 0; i < m_vBtnDetector.size(); i++)
		for (int i = 0; i < m_vDetectorStatusWnd.size(); i++)
		{
			CRect rt;
			rt = m_vRectDetector[i];
			//m_vBtnDetector[i]->MoveWindow(rt);
			m_vDetectorStatusWnd[i]->MoveWindow(rt);
		}
	}
	//if (m_bInitialized)
	//{
	//	CalStatusRect();
	//	//for (int i = 0; i < m_vBtnDetector.size(); i++)
	//	for (int i = 0; i < m_vDetectorStatusWnd.size(); i++)
	//	{
	//		CRect rt;
	//		rt = m_vRectDetector[i];
	//		//m_vBtnDetector[i]->MoveWindow(rt);
	//		m_vDetectorStatusWnd[i]->MoveWindow(rt);
	//	}
	//}
}

void CCaptureStatusWnd::CalStatusRect()
{
	CRect rtClient;
	GetClientRect(rtClient);
	
	int nStatusWidth = rtClient.Width() / 2;
	int nStatusHeight = rtClient.Height() / nStatusLine;

	m_vRectPatientInfo.clear();
	for (int i = 0; i < nStatusLine; i++)
	{
		CRect rt;
		rt.SetRect(rtClient.left, rtClient.top + (i*nStatusHeight), rtClient.left + nStatusWidth, rtClient.top + ((i+1)*nStatusHeight));
		//rt.SetRect(rtClient.left, rtClient.top + (i*nStatusHeight), rtClient.left + rtClient.Width(), rtClient.top + ((i + 1) * nStatusHeight));
		rt.DeflateRect(2, 2, 2, 2);
		rt.top += 2; rt.bottom += 2;
		m_vRectPatientInfo.push_back(rt);
	}
	//m_rtPatientInfo.SetRect(rtClient.left, rtClient.top, rtClient.left + nStatusWidth, rtClient.top + rtClient.Height());
	m_rtPatientInfo.SetRect(rtClient.left, rtClient.top, rtClient.left + rtClient.Width(), rtClient.top + rtClient.Height());
	m_rtPatientInfo.DeflateRect(2, 2, 2, 2);
	m_rtPatientInfo.DeflateRect(2, 2, 2, 2);

	m_Font.DeleteObject();
	m_Font.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontInputName);

	int nBtnWidth = (rtClient.Width() / 2) / 3;
	int nBtnHeight = (rtClient.Height());

	m_vRectDetector.clear();

	for (int i = 0; i < nDetector; i++)
	{
		CRect rt;
		rt.SetRect(rtClient.left + nStatusWidth, rtClient.top + (i*nStatusHeight), rtClient.left + nStatusWidth + nStatusWidth, rtClient.top + ((i + 1)*nStatusHeight));
		rt.DeflateRect(2, 2, 2, 2);
		rt.left -= 2;  rt.right -= 2;
		rt.top += 2; rt.bottom += 2;
		//rt.SetRect(0, 0, 0, 0);
		m_vRectDetector.push_back(rt);
	}
}

void CCaptureStatusWnd::SetPatient(CPatient* pPatient)
{
	if (pPatient != NULL)
	{
		m_pPatient = pPatient;
	}
	else
		m_pPatient = NULL;
}

CPatient* CCaptureStatusWnd::GetPatient()
{
	return m_pPatient;
}

void CCaptureStatusWnd::Initialize()
{
	m_pPatient = NULL;
	m_strPatientID.Format(L"ID : ");
	m_strPatientName.Format(L"Name : ");
	m_strBirthdate.Format(L"Birthdate : ");
}

void CCaptureStatusWnd::SetStatus(CString strPatientID, CString strPatientName, CString strBirthdate, CString strSex, CString strAge)
{
	m_strPatientID.Format(L"ID : %s", strPatientID);
	m_strPatientName.Format(L"Name : %s (%s)", strPatientName, strSex);
	m_strBirthdate.Format(L"Birthdate : %s (%s)", strBirthdate, strAge);
}

void CCaptureStatusWnd::DrawPatientInfo(CPaintDC* pDC)
{
	CRect rt;
	CFont* poldfont = NULL;
	CString strText;

//	GetClientRect(rt);

	CPen		pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;

	pen.CreatePen(PS_SOLID, m_nOutline, DEFAULT_BTN_BK_OUTLINE_COL_VS2012);
	brush.CreateSolidBrush(DEFAULT_BTN_BK_COL_VS2012);
	pDC->SetBkColor(DEFAULT_BTN_BK_COL_VS2012);

	poldpen = pDC->SelectObject(&pen);
	poldbrush = pDC->SelectObject(&brush);

	pDC->SetTextColor(m_colFont);
	poldfont = pDC->SelectObject(&m_Font);
	
	pDC->Rectangle(m_rtPatientInfo);
	strText = m_strPatientID;
	rt = m_vRectPatientInfo[0];
	//pDC->Rectangle(&rt); 
	rt.left += 10;
	pDC->DrawText(strText, rt, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
	strText = m_strPatientName;
	rt = m_vRectPatientInfo[1];
	//pDC->Rectangle(&rt); 
	rt.left += 10;
	pDC->DrawText(strText, rt, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
	strText = m_strBirthdate;
	rt = m_vRectPatientInfo[2];
	//pDC->Rectangle(&rt); 
	rt.left += 10;
	pDC->DrawText(strText, rt, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
	
	pDC->SelectObject(poldfont);
	pDC->SelectObject(poldbrush);
	pDC->SelectObject(poldpen);
}


void CCaptureStatusWnd::SetStudy(CStudy* pStudy)
{
	if (pStudy != NULL)
	{
		SetStatus(pStudy->m_StudyContent.m_strPatientID, pStudy->m_StudyContent.m_strPatientName, 
			pStudy->m_StudyContent.m_strPatientBirthDate, pStudy->m_StudyContent.m_strPatientSex, 
			pStudy->m_StudyContent.m_strPatientAge);
		m_pStudy = pStudy;
	}
	else
	{
		m_pStudy = NULL;
		SetStatus(L"", L"", L"", L"", L"");
	}
	Invalidate(FALSE);
}

void CCaptureStatusWnd::OnBtnGetImageMobile1()
{
	CExamBuilder* pEB = CExamBuilder::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();

	if (pStudyWnd != NULL) 
	{
		m_pStudy = pStudyWnd->m_pStudy;
	}
	else
		return;

	if (m_pStudy != NULL)
	{
		// Get Detector Information.
		CDetector det;
		det.m_strFilePath = L"D:\\LG-Sample\\Second\\LGEDXD_TEST   828342102_cal-80-20.raw";
		det.m_strCol.Format(L"%d",3072);
		det.m_strRow.Format(L"%d", 3072);
		det.m_strBitsAllocated.Format(L"%d", 16);

		/*det.m_strFilePath = L"D:\\ConsoleTest\\i413_1776_3016.raw";
		det.m_strCol.Format(L"%d", 1776);
		det.m_strRow.Format(L"%d", 3016);
		det.m_strBitsAllocated.Format(L"%d", 16);*/
		
		CSeries* pSeries = pStudyWnd->GetCurProcedure(); // Get Current Series has (m_bCurImageReceive == TRUE)
		if(pSeries == NULL)
		{
			pStudyWnd->ResetThumbImgSelection();
		}
		CUniImage* pUniImage = NULL;
		if (pSeries != NULL && m_pStudy != NULL)
		{
			CImageObject* pIO = pSeries->GetImageObject(0);

			if (pIO != NULL)
			{
				if (pIO->m_pUniImage != NULL)
				{
					if (pIO->m_pUniImage->m_pImageDes == NULL)
					{
						pUniImage = pEB->GetImageOnDisk(m_pStudy, pSeries, &det);
						if (pUniImage != NULL)
						{
							pStudyWnd->Invalidate(FALSE);
							pUniImage->AddMarking(L"", 0, TRUE);
							pIO->m_pUniThumb->CreateThumbImage();
							ResizeImageByInterpToDest(pUniImage->m_pImageDes, pIO->m_pUniThumb->m_pImageDes);
							pIO->m_pUniThumb->m_nOriWidth = pIO->m_pUniThumb->m_pImageDes->endx;
							pIO->m_pUniThumb->m_nOriHeight = pIO->m_pUniThumb->m_pImageDes->endy;

							//pUniImage->CreateRawBackup();
							
							// If images loaded correctly, then update thumbnail status and image, update series to (m_bCurImageReceive == TRUE)
							//pStudyWnd->LoadThumbnail();
							pStudyWnd->UpdateThumbnailStatus();
						}
					}
				}
			}
		}
	}
}

void CCaptureStatusWnd::GetImageFromLocal()
{
	CExamBuilder* pEB = CExamBuilder::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;

	if (pStudyWnd != NULL)
	{
		m_pStudy = pStudyWnd->m_pStudy;
	}
	else
		return;

	if (m_pStudy != NULL)
	{
		// Get Detector Information.
		
		TCHAR BASED_CODE szFilter[] = _T("Raw File(*.raw, *.dcm)|*.raw;*.dcm|All Files (*.*)|*.*||");

		CFileDialog dlg(TRUE, NULL, _T("raw"), OFN_HIDEREADONLY, szFilter);
		CString pathName;
		if (IDOK == dlg.DoModal())
		{
			pathName = dlg.GetPathName();
			if (pathName.IsEmpty())
			{
				return;
			}
		}
		CDetector *pDec = pBox->GetCurrentDetector();
		pDec->m_strFilePath = pathName;

		//CSeries* pSeries = pStudyWnd->GetCurProcedure(); // Get Current Series has (m_bCurImageReceive == TRUE)
		CSeries* pSeries = pStudyWnd->GetCurProcedure(FALSE); // Get Current Series has (m_bCurImageReceive == TRUE)
		if (pSeries == NULL)
		{
			pStudyWnd->ResetThumbImgSelection();
		}
		CUniImage* pUniImage = NULL;
		if (pSeries != NULL && m_pStudy != NULL)
		{
			CImageObject* pIO = pSeries->GetImageObject(0);

			if (pIO != NULL)
			{
				if (pIO->m_pUniImage != NULL)
				{
					if (pIO->m_pUniImage->m_pImageDes != NULL && pIO->m_pUniImage->m_pImageDes->ibuff == NULL)
					{
						pIO->m_pUniImage->DeleteImage();
						strLog.Format(L"CMainFrame::SetAcqRawImage() - Wrong Acq preparation, UniImage->DeleteImage() Called to prepare");
						UniTrace(strLog);
					}
					if (pIO->m_pUniImage->m_pImageDes == NULL)
					{
						pUniImage = pEB->GetImageOnDisk(m_pStudy, pSeries, pDec);
						//pUniImage = pEB->GetImageOnMem(m_pStudy, pSeries, pDec);

						if (pUniImage != NULL)
						{
							//pSeries->SaveSeries();
							pStudyWnd->Invalidate(FALSE);
							pStudyWnd->RefreshImageWnd();
							pStudyWnd->AddMarking(pUniImage);
							pIO->m_pUniThumb->CreateThumbImage();
							ResizeImageByInterpToDest(pUniImage->m_pImageDes, pIO->m_pUniThumb->m_pImageDes);
							pIO->m_pUniThumb->m_nOriWidth = pIO->m_pUniThumb->m_pImageDes->endx;
							pIO->m_pUniThumb->m_nOriHeight = pIO->m_pUniThumb->m_pImageDes->endy;

							pStudyWnd->UpdateThumbnailStatus(pSeries);
						}
					}
				}
			}
		}
	}
}

void ResizeImageByInterpToDest(imgdes *image, imgdes*timage)
{
	//imgdes timage;
	int dx, dy, rcode, pct = 10; // 50% reduction
	int mode = RESIZEBILINEAR; // Bilinear interpolation

							   // Allocate space for the new DIB
	dx = (int)(((long)(image->endx - image->stx + 1)) * pct / 100);
	dy = (int)(((long)(image->endy - image->sty + 1)) * pct / 100);

	if ((rcode = allocimage(timage, dx, dy,
		image->bmh->biBitCount)) == NO_ERROR) {
		// Resize Image into timage
		if ((rcode = resizeex(image, timage, mode)) == NO_ERROR) {
			;
		}
		else // Error in resizing image, release timage memory
			freeimage(timage);
	}
}

void CCaptureStatusWnd::SetActive(int nAct)
{
	int nSize = m_vDetectorStatusWnd.size();
	if (nSize > 0 && nSize <= 3)
	{
		for (int i = 0; i < nSize; i++)
		{
			if (nAct == i)
			{
				m_vDetectorStatusWnd[i]->SetActive(TRUE);
			}
			else
			{
				m_vDetectorStatusWnd[i]->SetActive(FALSE);
			}
			m_vDetectorStatusWnd[i]->Invalidate(TRUE);
		}
	}
}

void CCaptureStatusWnd::OnDestroy()
{
	CCaptureParentWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	int nSize = m_vDetectorStatusWnd.size();
	for (int i = 0; i < nSize; i++)
	{
		CCaptureDetectorStatusWnd* pDetWnd = m_vDetectorStatusWnd[i];
		pDetWnd->DestroyWindow();
		delete pDetWnd;
	}
	m_vDetectorStatusWnd.clear();
}

void CCaptureStatusWnd::ResetSelection(CString strAlias)
{
	int nSize = m_vDetectorStatusWnd.size();
	for (int i = 0; i < nSize; i++)
	{
		CCaptureDetectorStatusWnd* pDetWnd = m_vDetectorStatusWnd[i];
		if (pDetWnd->m_strText != strAlias)
		{
			pDetWnd->m_bConnect == FALSE;
			pDetWnd->Invalidate();
		}
	}
}

void CCaptureStatusWnd::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CCaptureParentWnd::OnTimer(nIDEvent);
}
