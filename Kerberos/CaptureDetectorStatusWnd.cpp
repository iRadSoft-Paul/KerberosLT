// CaptureDetectorStatusWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "CaptureDetectorStatusWnd.h"
#include "CaptureStatusWnd.h"
#include "definition.h"
#include "api.h"
#include "resource.h"
#include "UniDataBox.h"
#include "MainFrm.h"
#include "WorklistTaskbarWnd.h"
#include "DLGDXD.h"
#include "DHAD.h"
#include "UniCipherManager.h"
#include "DRYDXD.h"
#include "GeneralProgress.h"
// CCaptureDetectorStatusWnd

extern BOOL g_bStopAcq;
extern BOOL g_bEnterGetRawImage;

IMPLEMENT_DYNAMIC(CCaptureDetectorStatusWnd, CWnd)

CCaptureDetectorStatusWnd::CCaptureDetectorStatusWnd()
{
	m_bkActColor = DEFAULT_BK_SELECT;
	m_FontCol = DEFAULT_TAB_OUTLINE_COL;
	//m_FontColAct = DEFAULT_BK_COL;
	m_FontColAct = DEFAULT_TAB_OUTLINE_COL;
	m_OutCol = DEFAULT_TAB_OUTLINE_COL;
	m_bkColor = DEFAULT_TAB_OUTLINE_COL;
	m_nCreateIndex = -1;
	m_nOutline = 1;
	m_fFontHeight = 20.0;
	m_strFontName = L"Tahoma";
	m_pParent = NULL;
	m_bActive = FALSE;
	m_bInitialize = FALSE;
	m_pPlugIn = NULL;
	m_bConnect = FALSE;
	m_pDet = NULL;
}

CCaptureDetectorStatusWnd::~CCaptureDetectorStatusWnd()
{
}


BEGIN_MESSAGE_MAP(CCaptureDetectorStatusWnd, CWnd)
	ON_WM_CLOSE()
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_MOUSEMOVE()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_TIMER()
	ON_WM_LBUTTONDBLCLK()
END_MESSAGE_MAP()



// CCaptureDetectorStatusWnd 메시지 처리기입니다.




void CCaptureDetectorStatusWnd::OnClose()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnClose();
}


int CCaptureDetectorStatusWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	//m_pPlugIn = new CStatic;
	//m_pPlugIn->Create(L"", WS_CHILD | WS_VISIBLE  | SS_ICON ,CRect(0,0,0,0), this, 10);

	//m_nIcon = ::LoadIcon(AfxGetInstanceHandle(), MAKEINTRESOURCE(IDI_PLUG_IN));
	//m_pPlugIn->SetIcon(m_nIcon);
	BOOL bReturn = FALSE;
	bReturn = m_bmpPlugIn.LoadBitmapW(IDB_PLUG_IN);
	bReturn = m_bmpPlugOut.LoadBitmapW(IDB_PLUG_OUT);
	bReturn = m_bmpPlugOutNoConn.LoadBitmapW(IDB_PLUG_OUT_NO_CONN);
	m_bInitialize = TRUE;
	SetTimer(100, 3000, NULL);
	return 0;
}


void CCaptureDetectorStatusWnd::OnDestroy()
{
	CWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	int nSize = m_vBtn.size();
	for (int i = 0; i < nSize; i++)
	{
		m_vBtn[i]->DestroyWindow();
		delete m_vBtn[i];
	}
	m_vBtn.clear();
	m_vBtnRect.clear();
}

void CCaptureDetectorStatusWnd::DXDControl()
{
	((CCaptureStatusWnd*)m_pParent)->SetActive(m_nCreateIndex);

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CDetector* pDec = pBox->GetDetectorAlias(m_strText), *pCurDec = NULL;

	CMainFrame* pMainFrm = NULL;
	pMainFrm = ((CMainFrame*)AfxGetMainWnd());

	((CCaptureStatusWnd*)GetParent())->ResetSelection(m_strText);

	CString strLog;
	strLog.Format(L"CCaptureDetectorStatusWnd::Select Detector Start by LButtonDown, Det Index : %d", m_nCreateIndex);
	UniTrace(strLog);

	if (pBox->m_bStandAlone == FALSE)
	{
		if (pDec != NULL)
		{
			SetCursor(LoadCursor(NULL, IDC_WAIT));
			pCurDec = pBox->GetCurrentDetector();
			if (pDec == pCurDec)
			{
				if (pDec->IsConnected() == FALSE)
				{
					///////////////////////////////////////
					if (pCurDec->StopAcquisition() == FALSE)
					{
						Invalidate();
					}
					Sleep(300);
					/////////////////////////////////////////
					//Invalidate();
					if (pDec->Initialize() == TRUE)
					{
						pBox->SetCurrentDetector(pDec);

						strLog.Format(L"CCaptureDetectorStatusWnd::Initialize Successful [%s]", pDec->m_strAlias);
						UniTrace(strLog);

						// Run Acquisition with current detector

						strLog.Format(L"CCaptureDetectorStatusWnd::Run Acquisition");
						UniTrace(strLog);

						pDec->RunAcquisition(pMainFrm, pDec);
					}
					else
					{
						CString str;
						str.Format(L"Please Check The Connection/Status of Detector(%s).", pCurDec->m_strAlias);
						AfxMessageBox(str);
					}
				}
				else
				{
					//////////////////////////////////////////////////////////////////////////////
					// Return previous GetRawImage and Retry GetRawImage Again.
					//if (pDec->m_nStatus != _DET_WAITING_IMAGE_)
					//{
					//	for (int i = 0; i < 20; i++)
					//	{
					//		if (g_bEnterGetRawImage == TRUE) // Waiting by GetRawImage();
					//		{
					//			Sleep(100);
					//			break;
					//		}
					//		strLog.Format(L"CCaptureDetectorStatusWnd::Waiting Enter Get Raw Image.");
					//		Sleep(300);
					//	}
					//	
					//	pDec->StopAcquisition();
					//	
					//	// Waiting till end of AcqLGDXD
					//	for (int i = 0; i < 20; i++)
					//	{
					//		if (pDec->m_nStatus == _DET_CONNECTED_ONLY_)
					//		{
					//			Sleep(100);
					//			break;
					//		}
					//	}

					//	// Start run Acquisition
					//	pDec->RunAcquisition(pMainFrm, pDec);
					//}
					////////////////////////////////////////////////////////////////////////////////
					strLog.Format(L"CCaptureDetectorStatusWnd::Selected Detector is same as current Detector.");
					UniTrace(strLog);
				}

				SetCursor(LoadCursor(NULL, IDC_ARROW));
			}
			else
			{
				SetCursor(LoadCursor(NULL, IDC_WAIT));

				for (int i = 0; i < 30; i++)
				{
					if (g_bEnterGetRawImage == TRUE)
					{
						Sleep(100);
						break;
					}
					strLog.Format(L"CCaptureDetectorStatusWnd::Waiting Enter Get Raw Image.");
					Sleep(300);
				}

				strLog.Format(L"CCaptureDetectorStatusWnd::Stop Acquisition");
				UniTrace(strLog);
				// Stop Acquision

				pCurDec->StopAcquisition();

				m_bConnect = TRUE;
				Invalidate();

				strLog.Format(L"CCaptureDetectorStatusWnd::Initialize");
				UniTrace(strLog);
				// Connect current detector
				Sleep(100);
				if (pDec->Initialize() == TRUE)
				{
					//Invalidate();

					pBox->SetCurrentDetector(pDec);

					strLog.Format(L"CCaptureDetectorStatusWnd::Initialize Successful [%s]", pDec->m_strAlias);
					UniTrace(strLog);

					// Run Acquisition with current detector

					strLog.Format(L"CCaptureDetectorStatusWnd::Run Acquisition");
					UniTrace(strLog);

					pDec->RunAcquisition(pMainFrm, pDec);
				}
				else
				{
					Invalidate();

					CString str;
					str.Format(L"Please Check The Connection/Status of Detector(%s).", pDec->m_strAlias);
					AfxMessageBox(str);
				}

				SetCursor(LoadCursor(NULL, IDC_ARROW));
			}
		}
	}
	SetCursor(LoadCursor(NULL, IDC_ARROW));
}

void CCaptureDetectorStatusWnd::DXDControl2()
{
	((CCaptureStatusWnd*)m_pParent)->SetActive(m_nCreateIndex);

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CDetector* pDec = pBox->GetDetectorAlias(m_strText), *pCurDec = NULL;

	CMainFrame* pMainFrm = NULL;
	pMainFrm = ((CMainFrame*)AfxGetMainWnd());

	((CCaptureStatusWnd*)GetParent())->ResetSelection(m_strText);

	CString strLog;
	strLog.Format(L"CCaptureDetectorStatusWnd::Select Detector Start by LButtonDown, Det Index : %d", m_nCreateIndex);
	UniTrace(strLog);

	if (pBox->m_bStandAlone == FALSE)
	{
		if (pDec != NULL)
		{
			SetCursor(LoadCursor(NULL, IDC_WAIT));
			pCurDec = pBox->GetCurrentDetector();

			if (pCurDec == NULL) return;

			if (pDec == pCurDec)
			{
				strLog.Format(L"CCaptureDetectorStatusWnd::Same Detector [%s]", pDec->m_strAlias);
				UniTrace(strLog);
				if (pDec->IsConnected() == FALSE)
				{
					///////////////////////////////////////
					if (pCurDec->StopAcquisition() == FALSE)
					{
						Invalidate();
					}
					//Sleep(300);
					/////////////////////////////////////////
					//Invalidate();
					if (pDec->Initialize() == TRUE)
					{
						pBox->SetCurrentDetector(pDec);

						strLog.Format(L"CCaptureDetectorStatusWnd::Initialize Successful [%s]", pDec->m_strAlias);
						UniTrace(strLog);

						// Run Acquisition with current detector

						strLog.Format(L"CCaptureDetectorStatusWnd::Run Acquisition");
						UniTrace(strLog);
						Sleep(200);
						((CDLGDXD*)pDec)->RunAcquisition2(pMainFrm, pDec);
					}
					else
					{
						CString str;
						str.Format(L"Please Check The Connection/Status of Detector(%s).", pDec->m_strAlias);
						AfxMessageBox(str);
					}
				}
				else
				{
					//////////////////////////////////////////////////////////////////////////////
					// Return previous GetRawImage and Retry GetRawImage Again.
					//if (pDec->m_nStatus != _DET_WAITING_IMAGE_)
					//{
					//	for (int i = 0; i < 20; i++)
					//	{
					//		if (g_bEnterGetRawImage == TRUE) // Waiting by GetRawImage();
					//		{
					//			Sleep(100);
					//			break;
					//		}
					//		strLog.Format(L"CCaptureDetectorStatusWnd::Waiting Enter Get Raw Image.");
					//		Sleep(300);
					//	}
					//	
					//	pDec->StopAcquisition();
					//	
					//	// Waiting till end of AcqLGDXD
					//	for (int i = 0; i < 20; i++)
					//	{
					//		if (pDec->m_nStatus == _DET_CONNECTED_ONLY_)
					//		{
					//			Sleep(100);
					//			break;
					//		}
					//	}
					
					strLog.Format(L"CCaptureDetectorStatusWnd::Is Connected Successful [%s]", pDec->m_strAlias);
					UniTrace(strLog);
					if (pCurDec->StopAcquisition() == FALSE)
					{
						Invalidate();
					}
					Sleep(500); // because of disconnection by GetStatus();
					//	// Start run Acquisition
					pDec->m_bInitialized = TRUE;
					((CDLGDXD*)pDec)->RunAcquisition2(pMainFrm, pDec);
					//}
					////////////////////////////////////////////////////////////////////////////////
					strLog.Format(L"CCaptureDetectorStatusWnd::Selected Detector is same as current Detector.");
					UniTrace(strLog);
				}

				SetCursor(LoadCursor(NULL, IDC_ARROW));
			}
			else
			{
				strLog.Format(L"CCaptureDetectorStatusWnd::Different Detector [%s]", pDec->m_strAlias);
				UniTrace(strLog);
				SetCursor(LoadCursor(NULL, IDC_WAIT));

				//for (int i = 0; i < 30; i++)
				//{
				//	if (g_bEnterGetRawImage == TRUE)
				//	{
				//		Sleep(100);
				//		break;
				//	}
				//	strLog.Format(L"CCaptureDetectorStatusWnd::Waiting Enter Get Raw Image.");
				//	Sleep(300);
				//}

				strLog.Format(L"CCaptureDetectorStatusWnd::Stop Acquisition");
				UniTrace(strLog);
				// Stop Acquision

				pCurDec->StopAcquisition();

				m_bConnect = TRUE;
				Invalidate();

				strLog.Format(L"CCaptureDetectorStatusWnd::Initialize");
				UniTrace(strLog);
				// Connect current detector
				
				if (pDec->Initialize() == TRUE)
				{
					//Invalidate();

					pBox->SetCurrentDetector(pDec);

					strLog.Format(L"CCaptureDetectorStatusWnd::Initialize Successful [%s]", pDec->m_strAlias);
					UniTrace(strLog);

					// Run Acquisition with current detector

					strLog.Format(L"CCaptureDetectorStatusWnd::Run Acquisition");
					UniTrace(strLog);
					Sleep(200);
					((CDLGDXD*)pDec)->RunAcquisition2(pMainFrm, pDec);
				}
				else
				{
					Invalidate();

					CString str;
					str.Format(L"Please Check The Connection/Status of Detector(%s).", pDec->m_strAlias);
					AfxMessageBox(str);
				}

				SetCursor(LoadCursor(NULL, IDC_ARROW));
			}
		}
	}
	SetCursor(LoadCursor(NULL, IDC_ARROW));
}
void CCaptureDetectorStatusWnd::HADControl()
{
	((CCaptureStatusWnd*)m_pParent)->SetActive(m_nCreateIndex);

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CDetector* pDec = pBox->GetDetectorAlias(m_strText), *pCurDec = NULL;

	CMainFrame* pMainFrm = NULL;
	pMainFrm = ((CMainFrame*)AfxGetMainWnd());

	((CCaptureStatusWnd*)GetParent())->ResetSelection(m_strText);

	CString strLog;
	strLog.Format(L"CCaptureDetectorStatusWnd::Select Detector Start by LButtonDown, Det Index : %d", m_nCreateIndex);
	UniTrace(strLog);

	CDHADManager* pHADM = NULL;
	pHADM = pBox->GetHADMan();

	if (pBox->m_bStandAlone == FALSE)
	{
		if (pDec != NULL)
		{
			SetCursor(LoadCursor(NULL, IDC_WAIT));
			pCurDec = pBox->GetCurrentDetector();
			
			if (pCurDec == NULL) return;

			if (pDec == pCurDec)
			{
				//if (pDec->IsConnected() == FALSE) // IsConnected is true..?
				{
					///////////////////////////////////////
					if (pCurDec->StopAcquisition() == FALSE)
					{
						Invalidate();
					}
					Sleep(900);
					/////////////////////////////////////////
					//Invalidate();
					if (pDec->Initialize() == TRUE)
					{
						pBox->SetCurrentDetector(pDec);

						strLog.Format(L"CCaptureDetectorStatusWnd::Initialize Successful [%s]", pDec->m_strAlias);
						UniTrace(strLog);

						// Run Acquisition with current detector

						strLog.Format(L"CCaptureDetectorStatusWnd::Run Acquisition");
						UniTrace(strLog);
						
						Sleep(900);

						pDec->RunAcquisition(pMainFrm, pDec);
					}
					else
					{
						CString str;
						str.Format(L"Please Check The Connection/Status of Detector(%s).", pCurDec->m_strAlias);
						AfxMessageBox(str);
					}
				}
				//else
				//{

				//	strLog.Format(L"CCaptureDetectorStatusWnd::Selected Detector is same as current Detector.");
				//	UniTrace(strLog);
				//}
				Sleep(900);
				SetCursor(LoadCursor(NULL, IDC_ARROW));
			}
			else
			{
				SetCursor(LoadCursor(NULL, IDC_WAIT));

				strLog.Format(L"CCaptureDetectorStatusWnd::Stop Acquisition");
				UniTrace(strLog);
				// Stop Acquision

				pCurDec->StopAcquisition();

				m_bConnect = TRUE;
				Invalidate();

				strLog.Format(L"CCaptureDetectorStatusWnd::Initialize");
				UniTrace(strLog);
				// Connect current detector
				Sleep(900);
				if (pDec->Initialize() == TRUE)
				{
					//Invalidate();

					pBox->SetCurrentDetector(pDec);

					strLog.Format(L"CCaptureDetectorStatusWnd::Initialize Successful [%s]", pDec->m_strAlias);
					UniTrace(strLog);

					// Run Acquisition with current detector

					strLog.Format(L"CCaptureDetectorStatusWnd::Run Acquisition");
					UniTrace(strLog);
					Sleep(900);
					pDec->RunAcquisition(pMainFrm, pDec);
				}
				else
				{
					Invalidate();

					CString str;
					str.Format(L"Please Check The Connection/Status of Detector(%s).", pDec->m_strAlias);
					AfxMessageBox(str);
				}
				Sleep(900);
				SetCursor(LoadCursor(NULL, IDC_ARROW));
			}
		}
	}
	SetCursor(LoadCursor(NULL, IDC_ARROW));
}

void CCaptureDetectorStatusWnd::RAYControl()
{
	((CCaptureStatusWnd*)m_pParent)->SetActive(m_nCreateIndex);

	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CDetector* pDec = pBox->GetDetectorAlias(m_strText), *pCurDec = NULL;

	CMainFrame* pMainFrm = NULL;
	pMainFrm = ((CMainFrame*)AfxGetMainWnd());

	((CCaptureStatusWnd*)GetParent())->ResetSelection(m_strText);

	CString strLog;
	strLog.Format(L"CCaptureDetectorStatusWnd::Select Detector Start by LButtonDown, Det Index : %d", m_nCreateIndex);
	UniTrace(strLog);

	CDRYManager* pRYM = NULL;
	pRYM = pBox->GetRyMan();

	CGeneralProgress prog;
	if (pBox->m_bStandAlone == FALSE)
	{
		if (pDec != NULL)
		{
			SetCursor(LoadCursor(NULL, IDC_WAIT));

			CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
			prog.Create(IDD_GENERAL_PROG, pMainFrm->GetMasterWnd());
			prog.SetWindowTextW(L"Connecting Detector...");
			CRect rtWindow, rtClient;
			pMainFrm->GetWindowRect(rtWindow);
			prog.SetRange(0, 3);
			prog.SetPos(0);
			prog.GetClientRect(rtClient);
			prog.MoveWindow(rtWindow.left + (rtWindow.Width() / 2) - (rtClient.Width() / 2), rtWindow.top + (rtWindow.Height() / 2) - (rtClient.Height() / 2), rtClient.Width() + 10, rtClient.Height() + 20);
			prog.ShowWindow(SW_SHOW);

			pCurDec = pBox->GetCurrentDetector();
			
			if (pCurDec == NULL) return;

			if (pDec == pCurDec)
			{
				//if (pDec->IsConnected() == FALSE) // IsConnected is true..?
				{
					///////////////////////////////////////
					if (pCurDec->StopAcquisition() == FALSE)
					{
						Invalidate();
					}
					prog.OnPaint();
					prog.SetPos(1);
					prog.Invalidate(TRUE);
					//Sleep(900);
					/////////////////////////////////////////
					//Invalidate();
					if (pDec->Initialize() == TRUE)
					{
						pBox->SetCurrentDetector(pDec);

						strLog.Format(L"CCaptureDetectorStatusWnd::Initialize Successful [%s]", pDec->m_strAlias);
						UniTrace(strLog);

						// Run Acquisition with current detector

						strLog.Format(L"CCaptureDetectorStatusWnd::Run Acquisition");
						UniTrace(strLog);

						prog.OnPaint();
						prog.SetPos(2);
						prog.Invalidate(TRUE);
						//Sleep(900);

						pDec->RunAcquisition(pMainFrm, pDec);

						prog.OnPaint();
						prog.SetPos(3);
						prog.Invalidate(TRUE);
					}
					else
					{
						CString str;
						str.Format(L"Please Check The Connection/Status of Detector(%s).", pCurDec->m_strAlias);
						AfxMessageBox(str);
					}
				}
				//else
				//{

				//	strLog.Format(L"CCaptureDetectorStatusWnd::Selected Detector is same as current Detector.");
				//	UniTrace(strLog);
				//}
				//Sleep(900);
				SetCursor(LoadCursor(NULL, IDC_ARROW));
			}
			else
			{
				SetCursor(LoadCursor(NULL, IDC_WAIT));

				strLog.Format(L"CCaptureDetectorStatusWnd::Stop Acquisition");
				UniTrace(strLog);
				// Stop Acquision

				pCurDec->StopAcquisition();

				m_bConnect = TRUE;
				Invalidate();

				strLog.Format(L"CCaptureDetectorStatusWnd::Initialize");
				UniTrace(strLog);
				// Connect current detector
				prog.OnPaint();
				prog.SetPos(1);
				prog.Invalidate(TRUE);
				//Sleep(900);
				if (pDec->Initialize() == TRUE)
				{
					pBox->SetCurrentDetector(pDec);

					strLog.Format(L"CCaptureDetectorStatusWnd::Initialize Successful [%s]", pDec->m_strAlias);
					UniTrace(strLog);

					// Run Acquisition with current detector

					strLog.Format(L"CCaptureDetectorStatusWnd::Run Acquisition");
					UniTrace(strLog);
					prog.OnPaint();
					prog.SetPos(2);
					prog.Invalidate(TRUE);
					//Sleep(900);
					pDec->RunAcquisition(pMainFrm, pDec);

					prog.OnPaint();
					prog.SetPos(3);
					prog.Invalidate(TRUE);
				}
				else
				{
					Invalidate();

					CString str;
					str.Format(L"Please Check The Connection/Status of Detector(%s).", pDec->m_strAlias);
					AfxMessageBox(str);
				}
				//Sleep(900);
				SetCursor(LoadCursor(NULL, IDC_ARROW));
			}
			prog.DestroyWindow();
		}
	}
	SetCursor(LoadCursor(NULL, IDC_ARROW));
}
void CCaptureDetectorStatusWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CDetector* pDec = pBox->GetDetectorAlias(m_strText), *pCurDec = NULL;
	CUniCipherManager* pCipher = CUniCipherManager::GetInstance();

	// 2 is All, 0 is LGDXD, 1 is HAD, 3 is RAYDXD
	if (pDec->GetDetType() == LGDXD)
	{
		if (pCipher->m_strLicenseType == L"0" || pCipher->m_strLicenseType == L"2") 
		{
			DXDControl2();
		}
		else
			AfxMessageBox(L"Fail to connect detector because of license for detector is wrong");
	}
	else if (pDec->GetDetType() == HAD)
	{
		if (pCipher->m_strLicenseType == L"1" || pCipher->m_strLicenseType == L"2")
		{
			HADControl();
		}
		else
			AfxMessageBox(L"Fail to connect detector because of license for detector is wrong");
	}
	else if (pDec->GetDetType() == RAY_DXD)
	{
		if (pCipher->m_strLicenseType == L"3" || pCipher->m_strLicenseType == L"2")
		{
			RAYControl();
		}
		else
			AfxMessageBox(L"Fail to connect detector because of license for detector is wrong");
	}
	CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
	CMasterWnd* pMasterWnd = pMainFrm->GetMasterWnd();
	pMasterWnd->m_pWorklistTaskbarWnd->RefreshDetStatusWnd();

	Sleep(300);

	//SetTimer(1001, 1000, NULL);

	CWnd::OnLButtonDown(nFlags, point);
}


void CCaptureDetectorStatusWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnLButtonUp(nFlags, point);
}


void CCaptureDetectorStatusWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnMouseMove(nFlags, point);
}


void CCaptureDetectorStatusWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);
	CPen pen, *poldpen;
	CBrush brush, *poldbrush = NULL, brushTitle;
	CFont* poldfont = NULL;
	COLORREF textCol;
	if (m_bActive)
	{
		brush.CreateSolidBrush(m_bkActColor);
		pen.CreatePen(PS_SOLID, m_nOutline, m_OutCol);
		poldbrush = dc.SelectObject(&brush);
		poldpen = dc.SelectObject(&pen);
		textCol = m_FontColAct;
		dc.SetBkColor(m_bkActColor);
	}
	else
	{
		brush.CreateSolidBrush(m_bkColor);
		pen.CreatePen(PS_SOLID, m_nOutline, m_OutCol);
		poldbrush = dc.SelectObject(&brush);
		poldpen = dc.SelectObject(&pen);
		textCol = m_FontCol;
		dc.SetBkColor(m_bkColor);
	}
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);

	CString strText;
	strText = m_strText;
	dc.SetTextColor(textCol);
	poldfont = dc.SelectObject(&m_Font);
	rt.left += 10; rt.right -= 20;
	//dc.DrawText(strText, rt, DT_CENTER | DT_VCENTER | DT_SINGLELINE);
	dc.DrawText(strText, rt, DT_LEFT | DT_VCENTER | DT_SINGLELINE);
	dc.SelectObject(poldfont);

	CDC MemDC;  // 메모리 DC 선언
	MemDC.CreateCompatibleDC(&dc);  //화면 DC와 동일한 메모리 DC를 만든다
	CBitmap *pOldBmp;  // 비트맵 객체를 선언한다
	if (m_bActive)
	{
		if (m_bConnect == TRUE)
			pOldBmp = MemDC.SelectObject(&m_bmpPlugIn);  // 메모리 DC에 비트맵 선택
		else
		{
			pOldBmp = MemDC.SelectObject(&m_bmpPlugOut);  // 메모리 DC에 비트맵 선택
		}
	}
	else
	{
		pOldBmp = MemDC.SelectObject(&m_bmpPlugOutNoConn);  // 메모리 DC에 비트맵 선택
	}

	//if (m_bConnect == TRUE)
	//	pOldBmp = MemDC.SelectObject(&m_bmpPlugIn);  // 메모리 DC에 비트맵 선택
	//else
	//{
	//	if (m_bActive)
	//		pOldBmp = MemDC.SelectObject(&m_bmpPlugOut);  // 메모리 DC에 비트맵 선택
	//	else
	//		pOldBmp = MemDC.SelectObject(&m_bmpPlugOutNoConn);  // 메모리 DC에 비트맵 선택
	//}
	SetStretchBltMode(dc.GetSafeHdc(), HALFTONE);
	dc.StretchBlt(m_rtPlugIn.left, m_rtPlugIn.top, m_rtPlugIn.Width(), m_rtPlugIn.Height(), &MemDC, 0, 0, 64, 64, SRCCOPY);
	MemDC.SelectObject(pOldBmp);  // 비트맵 객체 해제

}

void CCaptureDetectorStatusWnd::CalBtnRect()
{
	CRect rtClient;
	GetClientRect(rtClient);
	m_vBtnRect.clear();
	if (rtClient.Width() > 0 && rtClient.Height() > 0)
	{
		rtClient.DeflateRect(1, 1);
		int nWidth = rtClient.Height() * 1.5;
		for (int i = 0; i < DetStatusBtnNum; i++)
		{
			CRect rt;
			rt.SetRect(rtClient.left + (nWidth*i), rtClient.top, rtClient.left + (nWidth*(i + 1)), rtClient.bottom);
			rt.DeflateRect(1, 1);
			m_vBtnRect.push_back(rt);
		}
	}
	m_rtPlugIn.SetRect(rtClient.right - rtClient.Height() - 2, rtClient.top, rtClient.right, rtClient.bottom);
	m_rtPlugIn.DeflateRect(3, 3);
}

void CCaptureDetectorStatusWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialize == TRUE)
	{
		CalBtnRect();
		//m_pPlugIn->MoveWindow(m_rtPlugIn);
		if (m_vBtnRect.size() > 0)
		{
			for (int i = 0; i < m_vBtn.size(); i++)
			{
				CXTPButton* pBtn = NULL;
				pBtn = m_vBtn[i];
				if (pBtn != NULL)
				{
					pBtn->MoveWindow(m_vBtnRect[i]);
				}
			}
		}
	}
}

void CCaptureDetectorStatusWnd::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	CString strLog;
	if (nIDEvent == 100)
	{
		//CDetector* pDet = pBox->GetCurrentDetector();
		if (m_pDet != NULL)
		{
			if (m_pDet->GetCurStatus() == _DET_WAITING_IMAGE_)// || m_pDet->GetCurStatus() == _DET_CONNECTED_ONLY_)
			{
				//strLog.Format(L"[CCaptureDetectorStatusWnd] Connected\n");
				//UniTrace(strLog);
				m_bConnect = TRUE;
			}
			else
			{
				//strLog.Format(L"[CCaptureDetectorStatusWnd] Disconnected\n");
			    //UniTrace(strLog);
				m_bConnect = FALSE;
			}
			Invalidate();
		}
	}
	if (nIDEvent == 1001)
	{
		KillTimer(1001);

		
		//cv::VideoCapture cap(0, cv::CAP_DSHOW);
		//
		//if (!cap.isOpened())
		//{
		//	AfxMessageBox(L"Can't open the camera");
		//	return;
		//}
		//
		//Mat img, img2;
		//while (1)
		//{
		//	//cap.read(img);
		//	cap.set(cv::CAP_PROP_FRAME_WIDTH, 1280);
		//	cap.set(cv::CAP_PROP_FRAME_HEIGHT, 720);
		//	cap >> img;
		//	/*auto sz = img.size();
		//	sz.width = sz.width * 1.5;
		//	sz.height = sz.height * 1.5;
		//	cv::resize(img, img2, sz, 0, 0, cv::INTER_CUBIC);*/
		//	
		//	imshow("VisionMaker Camera", img);
		//	
		//	if (waitKey(1) == 27)
		//		break;
		//}
	}
	CWnd::OnTimer(nIDEvent);
}

void CCaptureDetectorStatusWnd::SetParent(CWnd* pParent)
{
	if (pParent != NULL)
	{
		m_pParent = pParent;
	}
	else
	{
		m_pParent = NULL;
	}
}
void CCaptureDetectorStatusWnd::SetText(CString strText)
{
	if (strText.GetLength() > 0)
	{
		m_strText = strText;
	}
}

void CCaptureDetectorStatusWnd::SetFontRenew(CString strFontName, float fFontHeight, COLORREF colFontBk, COLORREF colFontAct)
{
	if (strFontName.GetLength() > 0)
	{
		m_strFontName = strFontName;
	}
	if (fFontHeight > 0)
	{
		m_fFontHeight = fFontHeight;
	}
	if (colFontBk > 0)
	{
		m_FontCol = colFontBk;
	}
	if (colFontAct > 0)
	{
		m_FontColAct = colFontAct;
	}	
	
	m_Font.DeleteObject();

	m_Font.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontName);
	
	SetFont(&m_Font);
}

void CCaptureDetectorStatusWnd::SetBkCol(COLORREF colBk, COLORREF colAc)
{

}
void CCaptureDetectorStatusWnd::SetOutline(COLORREF colOut, int nOutline)
{

}
void CCaptureDetectorStatusWnd::SetActive(BOOL bAct)
{
	m_bActive = bAct;
}
void CCaptureDetectorStatusWnd::SetCreateIndex(int nIndex)
{
	if (nIndex > -1)
	{
		m_nCreateIndex = nIndex;
	}
	else
		m_nCreateIndex = 0;
}

void CCaptureDetectorStatusWnd::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.


	CWnd::OnLButtonDblClk(nFlags, point);
}
