// ImageWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "ImageWnd.h"
#include "definition.h"
#include "UniImage.h"
#include "SeriesWnd.h"
#include "StudyWnd.h"
#include "Study.h"
#include "Series.h"
#include "UniDataBox.h"
#include "Definition.h"
#include "resource.h"
#include "MagWnd.h"
#include "ObjectContent.h"
#include "MainFrm.h"
#include "MasterWnd.h"
//#include "ScoutWnd.h"
//#include "PlayCtrlWnd.h"
#include "UniImgToDcm.h"
#include "StudyManager.h"
//#include "UniComboBox.h"
#include "LayoutComboBox.h"
#include "AnnotationManager.h"
#include "Annotation.h"
#include "ACrop.h"
#include "PrintSeriesWnd.h"
#include "CaptureWnd.h"
#include "CaptureBaseWnd.h"
#include "CropSizeSettingDlg.h"

// CImageWnd


#define T_LBTN_DOWN		1000
#define T_MOUSE_MOVE	1001
#define T_LBTN_UP		1002
#define T_LBTN_DB_CLICK	1003

#define TIMER_PLAY		1004
#define TIMER_REPEAT	1005	
#define TIMER_YOYO		1006

#define IMAGEVIEW 0
#define PREVIEW 1
#define PRINTVIEW 2

#define IsCtrlPressed() ((GetKeyState(VK_CONTROL) & (1 << (sizeof(SHORT)*8-1))) != 0 )


IMPLEMENT_DYNAMIC(CImageWnd, CWnd)

CImageWnd::CImageWnd()
{
	m_nOutline = 1;
	m_outLineCol = DEFAULT_WHITE;
	m_bkCol = DEFAULT_BK_COL;

	m_pUniImage = NULL;
	m_bMouseIn = FALSE;
	m_bMouseLeave = FALSE;
	m_bLButtonDown = FALSE;
	m_bWndSelected = FALSE;
	m_nDeflateImage = 3;
	m_bDrawEdge = TRUE;
	m_bToolIn = FALSE;
	m_bZoom = FALSE;
	m_dZoomRate = 1.0;
	m_ptLBtnDown = CPoint(0, 0);
	m_ptMouseMove = CPoint(0, 0);
	m_ptLBtnUp = CPoint(0, 0);
	m_ptBasePos = CPoint(0, 0);
	m_bPan = FALSE;
	m_pMagWnd = NULL;
	m_bMag = FALSE;
	m_nMagMoveCount = 0;
	m_ptWindowLevel = CPoint(0, 0);
	m_bPixelSpout = FALSE;
	m_strPixelData = _T("PIXEL VALUE");
	m_bScoutSet = FALSE;
	m_nScoutSet = 0;
	m_pPlayCtrlWnd = NULL;
	m_bInitialized = FALSE;
	m_bPlay = FALSE;
	m_bYoyo = FALSE;
	InitializeCriticalSection(&m_critDraw);
	m_bPrintMode = FALSE;
	m_bRButtonWindowing = FALSE;
	m_bRButtonDown = FALSE;
	m_nImageViewType = IMAGEVIEW;
	m_ptMouseMoveOld = CPoint(0, 0);
	m_pBtnCrop = NULL;
	m_pBtnCropCancel = NULL;
}

CImageWnd::~CImageWnd()
{
	DeleteCriticalSection(&m_critDraw);
}


BEGIN_MESSAGE_MAP(CImageWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_LBUTTONDOWN()
	ON_WM_LBUTTONUP()
	ON_WM_LBUTTONDBLCLK()
	ON_WM_MOUSEMOVE()
	ON_WM_MOUSEHOVER()
	ON_WM_MOUSELEAVE()
	ON_WM_MOVE()
	ON_WM_RBUTTONDOWN()
	ON_WM_RBUTTONUP()
	ON_WM_RBUTTONDBLCLK()
	ON_WM_SIZE()
	ON_WM_PAINT()
	ON_WM_DROPFILES()
	//ON_BN_CLICKED(33015, &CImageWnd::OnBtnCrop)
	//ON_BN_CLICKED(33016, &CImageWnd::OnBtnCropCancel)
	ON_WM_TIMER()
END_MESSAGE_MAP()



// CImageWnd 메시지 처리기입니다.




int CImageWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	// TODO:  Add your specialized creation code here
	 Register(this);
	m_pMagWnd = NULL;// new CMagWnd;
					 //	m_pMagWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), this, 1111, NULL);
					 //	m_pMagWnd->ShowWindow(SW_HIDE);

	m_rtBtnCrop = CRect(0,0,0,0);
	m_rtBtnCropCancel = CRect(0,0,0,0);

	m_bInitialized = TRUE;

	::DragAcceptFiles(this->GetSafeHwnd(), TRUE);
	return 0;
	return 0;
}


void CImageWnd::OnDestroy()
{
	CWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	Clean();
}


void CImageWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	int nToolType = pBox->GetCurTool();

	if (m_bPrintMode)
	{
		return;
	}

	// setup slave index
	//CStudyWnd* pStudyWnd = (CStudyWnd*)(((CSeriesWnd*)this->GetParent())->GetParent());
	//if (pStudyWnd != NULL)
	//{
	//	int nSlave = pStudyWnd->GetSlaveIndex();
	//	((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->SetSelectedSlave(nSlave);
	//}

	// Draw Selecting
	if (m_pUniImage != NULL)
	{
		CSeriesWnd* pSeriesWnd = (CSeriesWnd*)GetParent();
		if (nToolType < IDT_IMAGE_MANIPULATION || (nToolType > IDT_MEASURE - 1 && nToolType < IDT_ZOOM))
		{
			pSeriesWnd->ResetImageSelection();
		}
		else
		{
			if (m_pUniImage->m_bSelected == FALSE)
			{
				pSeriesWnd->ResetImageSelection();
			}
		}
		pSeriesWnd->SetSelecting(TRUE);
		m_pUniImage->m_bSelected = TRUE;
		m_bWndSelected = TRUE;
		int nOBType = OB_NONE;
		nOBType = m_pUniImage->m_AnnotManager.GetSelectedOBType(nFlags, point);
		if (nOBType)
		{
			WORD wResult = ::GetKeyState(VK_CONTROL);
			BYTE btHigh = HIBYTE(wResult);
			if (!(btHigh & 0x01)) // for multi select with ctrl key.
			{
				m_pUniImage->m_AnnotManager.ClearSelection();
			}
			if (m_pUniImage->m_AnnotManager.CheckSelection(nFlags, point))
			{
				CClientDC dc(this);
				CUniDataBox* pBox = NULL;
				pBox = CUniDataBox::GetInstance();
				//if (pBox->GetCurTool() == 0)
				pBox->SetTool(nOBType);
				//if (nOBType == IDT_CROP)
				//{
				//	m_pUniImage->SelectMarkingAtTheSameTime();
				//}
			}
		}

		//Invalidate(FALSE);
	}
	m_bLButtonDown = TRUE;


	nToolType = pBox->GetCurTool();
	if (nToolType =! 0)
	{
		CClientDC dc(this);
		OnToolsLButtonDown(nFlags, point, &dc);

	}
	if (m_nImageViewType == IMAGEVIEW)
	{
		CSeriesWnd* pSeriesWnd = (CSeriesWnd*)GetParent();
		if (pSeriesWnd != NULL)
		{
			CStudyWnd* pStudyWnd = (CStudyWnd*)pSeriesWnd->GetParent();
			if (pStudyWnd != NULL)
				pStudyWnd->m_nCurSeriesWnd = pSeriesWnd->m_nSeriesWndNo;
		}
	}

	CWnd::OnLButtonDown(nFlags, point);
}


void CImageWnd::OnLButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (m_bPrintMode)
	{
		return;
	}

	m_bLButtonDown = FALSE;

	CSeriesWnd* pSeriesWnd = (CSeriesWnd*)GetParent();
	pSeriesWnd->SetSelecting(FALSE);

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	int nToolType = pBox->GetCurTool();
	if (nToolType != 0)
	{
		CClientDC dc(this);
		OnToolsLButtonUp(nFlags, point, &dc);
	}


	m_bZoom = FALSE;
	CWnd::OnLButtonUp(nFlags, point);
}


void CImageWnd::OnLButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (m_bPrintMode)
	{
		return;
	}

	CClientDC dc(this);
	OnToolsLButtonDbClick(nFlags, point, &dc);

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	int nToolType = pBox->GetCurTool();
	if (nToolType == 0)
	{
		if (m_pUniImage != NULL)
		{
			/*if (m_pUniImage->m_pImageDes != NULL)
			{
				((CMainFrame*)AfxGetMainWnd())->ChangeImageLayout(1, 1, m_pUniImage->m_pObjectContent->m_nImageNo, TRUE);
			}*/
		}
	}
	CWnd::OnLButtonDblClk(nFlags, point);
}


void CImageWnd::OnMouseMove(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (m_bPrintMode)
	{
		return;
	}
	//if (m_nImageViewType != PREVIEW)
	SetFocus();

	//((CMainFrame*)AfxGetMainWnd())->HideToolWnd();
	if (CheckPtInCropRect(point) == TRUE)
	{
		CUniDataBox* pBox = NULL;
		pBox = CUniDataBox::GetInstance();
		pBox->SetTool(0);
		SetCursor(LoadCursor(NULL, IDC_ARROW));
	}

	if (m_pUniImage != NULL)
	{
		if (m_bPrintMode == FALSE)
		{
			if (m_nScoutSet < 1)
			{
				CRect rtClient;
				GetClientRect(&rtClient);
				rtClient.DeflateRect(20, 20, 20, 20);
				if (rtClient.PtInRect(point))
				{
					SetScoutInfo();
					m_nScoutSet++;
				}
			}
		}
	}
	if (!m_bMouseIn)
	{
		TRACKMOUSEEVENT Tme;    // 마우스 위치를 알기 위한 구조체
		Tme.cbSize = sizeof(TRACKMOUSEEVENT);
		Tme.dwFlags = TME_HOVER;                // 마우스가 작업 영역에 들어 왔는지 확인
		Tme.hwndTrack = this->GetSafeHwnd();                    // 메세지를 받을 윈도우
		Tme.dwHoverTime = 10;                    // 0.01초기간동안 존재시 이벤트 발생
		TrackMouseEvent(&Tme);
	}

	if (m_pUniImage != NULL)
	{
		if (m_bPlay == FALSE && m_bYoyo == FALSE)
		{
			CRect rtClient;
			GetClientRect(&rtClient);
			m_pUniImage->m_AnnotManager.m_pParentWnd = this;
			m_pUniImage->CalDisplayRect(rtClient);
			Invalidate(FALSE);
		}
	}

	if (m_pUniImage != NULL && m_bWndSelected == FALSE)
	{
		BOOL bSelecting = FALSE;
		CSeriesWnd* pSeriesWnd = (CSeriesWnd*)GetParent();
		bSelecting = pSeriesWnd->GetSelecting();
		if (bSelecting) // set selection by mouse move
		{
			if (m_pUniImage->m_bSelected == FALSE)
			{
				m_pUniImage->m_bSelected = TRUE;
				Invalidate(FALSE);
			}
			m_bWndSelected = TRUE;
		}
	}

	CheckToolType();

	if (!m_bToolIn)
	{
		CUniDataBox* pBox = NULL;
		pBox = CUniDataBox::GetInstance();
		if (pBox->GetCurTool() == IDT_ZOOM)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_ZOOM)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;

		}
		if (pBox->GetCurTool() == IDT_INFO)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_INFO)));
			//SetCursor(LoadCursor(NULL, IDC_HELP));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;

		}
		if (pBox->GetCurTool() == IDT_PAN)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_PAN)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_FIT)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_FIT)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_MAGNIFICATION)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_MAG)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_REVERSE)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_REVE)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_FLIP)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_FLIP)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_INVERSE)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_INV)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_ROTATE)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_ROT90)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_ROTATE_COUNTER)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROT)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_WIDTH_LEVEL)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_WL)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
			if (m_bRButtonDown == TRUE)
			{
				m_bRButtonWindowing = TRUE;
			}
		}
		if (pBox->GetCurTool() == IDT_MEASURE)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROSS)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_ARROW)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROSS)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_ANGLE)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROSS)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_OVAL_ROI)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROSS)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_RECTANGLE_ROI)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROSS)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_CROP)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROSS)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_OVAL_SHUTTER)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROSS)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_RECTANGLE_SHUTTER)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROSS)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_FREE_ROI)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROSS)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_FREE_SHUTTER)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROSS)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_TEXT)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROSS)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_PIXEL_SPOUT)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROSS)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_MARKING)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROSS)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_KEY_IMAGE)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROSS)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
		if (pBox->GetCurTool() == IDT_CALIBRATION)
		{
			SetCapture();
			pBox->SetCurCursor(AfxGetApp()->LoadCursorW(MAKEINTRESOURCE(IDC_CUR_CROSS)));
			pBox->SetOldCursor(SetCursor(pBox->GetCurCursor()));
			m_bToolIn = TRUE;
		}
	}

	CRect rt;
	GetClientRect(&rt);
	if (!PtInRect(rt, point))
	{
		if (m_bLButtonDown == FALSE)
		{
			if (m_bRButtonWindowing == FALSE)
				ZoomClosing();
		}
	}

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	int nToolType = pBox->GetCurTool();
	if (nToolType != 0)
	{
		CClientDC dc(this);
		OnToolsMouseMove(nFlags, point, &dc);

		if (m_pUniImage != NULL)
			m_pUniImage->m_AnnotManager.OnMouseMove(nFlags, point, &dc);
	}
	if (m_bLButtonDown == TRUE && pBox->GetCurTool() == 0)
	{
		CString strLayout;
		
		CSeriesWnd* pSeriesWnd = (CSeriesWnd*)GetParent();

		pSeriesWnd->m_pComboLayout->GetWindowText(strLayout);

		strLayout.TrimLeft();
		strLayout.TrimRight();
		if ((strLayout.Left(1) == L"1") || (strLayout.Right(1) == L"1"))
		{
			int nResult = point.y % 2; // to slow down 2 times
			if (nResult > 0)
			{
				if (point.y > m_ptMouseMoveOld.y)
				{
					//SetCapture();
					// down
					((CSeriesWnd*)GetParent())->PageDown();
				}
				else
				{
					//SetCapture();
					// up
					((CSeriesWnd*)GetParent())->PageUp();
				}
			}
		}
	}
	// need to be located at last becasue it means old mouse position.
	m_ptMouseMoveOld = point;
	CWnd::OnMouseMove(nFlags, point);
}


void CImageWnd::OnMouseHover(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	TRACKMOUSEEVENT Tme;    // 마우스 위치를 알기 위한 구조체
	if (m_bPrintMode)
	{
		return;
	}
	if (!m_bMouseIn)
	{
		m_bMouseIn = TRUE;
		Tme.cbSize = sizeof(TRACKMOUSEEVENT);
		Tme.dwFlags = TME_LEAVE;
		Tme.hwndTrack = this->GetSafeHwnd();
		Tme.dwHoverTime = 10;
		TrackMouseEvent(&Tme);
		Invalidate(FALSE);
	}
	CWnd::OnMouseHover(nFlags, point);
}


void CImageWnd::OnMouseLeave()
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (m_bPrintMode)
	{
		return;
	}
	m_bMouseIn = FALSE;
	m_bMouseLeave = TRUE;
	m_bScoutSet = FALSE;
	m_nScoutSet = 0;
	if (m_pUniImage != NULL)
	{
		m_pUniImage->m_AnnotManager.ClearSelection();
	}
	Invalidate(FALSE);
	CWnd::OnMouseLeave();
}


void CImageWnd::OnMove(int x, int y)
{
	CWnd::OnMove(x, y);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CImageWnd::OnRButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (m_bPrintMode)
	{
		return;
	}

	// setup slave index
	//CStudyWnd* pStudyWnd = (CStudyWnd*)(((CSeriesWnd*)this->GetParent())->GetParent());
	//if (pStudyWnd != NULL)
	//{
	//	int nSlave = pStudyWnd->GetSlaveIndex();
	//	((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->SetSelectedSlave(nSlave);
	//}

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	pBox->SetTool(IDT_WIDTH_LEVEL);
	CClientDC dc(this);
	OnToolsLButtonDown(nFlags, point, &dc); // just for r down and move for window leveling
	CSeriesWnd* pSeriesWnd = (CSeriesWnd*)GetParent();
	if (pSeriesWnd != NULL)
	{
		CStudyWnd* pStudyWnd = (CStudyWnd*)pSeriesWnd->GetParent();
		if (pStudyWnd != NULL)
			pStudyWnd->m_nCurSeriesWnd = pSeriesWnd->m_nSeriesWndNo;
	}
	m_bRButtonDown = TRUE;
	m_ptRButtonDown = point;
	CWnd::OnRButtonDown(nFlags, point);
}


void CImageWnd::OnRButtonUp(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (m_bPrintMode)
	{
		return;
	}
	CPoint ptMouse;
	::GetCursorPos(&ptMouse);

	m_bRButtonDown = FALSE;
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	CStudyWnd* pStudyWnd = pCapWnd->m_pCaptureBaseWnd->GetCurStudyWnd();

	///////////////////////////////////////////////////////////////////////////////////////////////////////////////
	BOOL bMenuPoppud = FALSE;

	if (m_pUniImage != NULL)
	{
		//POSITION pos = m_pUniImage->m_AnnotManager.m_Annotation.GetHeadPosition();
		//while (pos)
		{
			CAnnotation* pAnnot = NULL;
			//pAnnot = m_pUniImage->m_AnnotManager.m_Annotation.GetNext
			pAnnot = m_pUniImage->m_AnnotManager.FindSelectedAnnotation();

			if (pAnnot != NULL) {
				
				CPoint pt(point);
				ClientToScreen(&pt);
				if (pAnnot->m_nObjectType == IDT_CROP) {
					// create arrow menu 
					CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();

					CMenu menu;
					menu.LoadMenu(IDR_MENU1);
					CMenu* pPopup = menu.GetSubMenu(3);

					int nCmd = TrackPopupMenu(pPopup->GetSafeHmenu(), TPM_LEFTALIGN | TPM_LEFTBUTTON | TPM_VERTICAL | TPM_RETURNCMD,
						pt.x, pt.y, 0, GetSafeHwnd(), 0);

					if (nCmd > 0)
					{
						CACrop* pCrop = (CACrop*)pAnnot;
						if (nCmd == ID_CROPTYPE_RECTANGLE) // rectangle
						{
							m_pUniImage->m_bCropType = 0;
							pCrop->m_bCropType = 0;
						}
						else if (nCmd == ID_CROPTYPE_ELLIPSE) // Ellipse
						{
							m_pUniImage->m_bCropType = 1;
							pCrop->m_bCropType = 1;
						}
						Invalidate();
					}
					bMenuPoppud = TRUE;
				}
				if (bMenuPoppud == TRUE)
				{
					Sleep(200);
					pAnnot->m_bSelect = 1;
					m_bRButtonWindowing = FALSE;
					pBox->SetTool(0);
					SetCursor(pBox->GetOldCursor());
					ShowCursor(SW_SHOW);
					ReleaseCapture();
					CWnd::OnRButtonUp(nFlags, point);
					return;
				}

			}
		}
	}
	///////////////////////////////////////////////////////////////////////////////////////////////////////////////

	if (m_bRButtonWindowing == FALSE && bMenuPoppud == FALSE)
	{
		if (m_ptRButtonDown == point)
		{
			CMenu menu;
			menu.LoadMenu(IDR_MENU1);
			CMenu* pPopup = menu.GetSubMenu(2);

			CPoint pt(point);
			ClientToScreen(&pt);

			//pBox->m_pUserProfile->m_VD.m_strCropSize;

			CStringArray arrSplit;
			CCropSizeSettingDlg dlg;
			dlg.SplitCropSize(arrSplit);

			pPopup->DeleteMenu(ID_CROPDYNAMIC, MF_BYCOMMAND);

			for (int i = 0; i < arrSplit.GetCount(); i++)
			{
				CString strTemp;
				strTemp = arrSplit.GetAt(i) + L" Crop";
				pPopup->AppendMenuW(MF_STRING, i + 1, strTemp);
			}


			int nCmd = TrackPopupMenu(pPopup->GetSafeHmenu(), TPM_LEFTALIGN | TPM_LEFTBUTTON | TPM_VERTICAL | TPM_RETURNCMD,
				pt.x, pt.y, 0, GetSafeHwnd(), 0);

			if (nCmd == 0) return;

			if (nCmd > 0 && nCmd < arrSplit.GetCount() + 1)
			{
				if (pStudyWnd != NULL)
				{
					CString strCropSize;

					if (m_pUniImage->IsCrop() == TRUE)
					{
						AfxMessageBox(L"Cropped Image cannot be cropped again. If you want Crop, Please 'Reset' and 'Crop' it again.");
						return;
					}

					m_pUniImage->m_bCropType = 0;
					//CCoordinateMsg msg = m_pUniImage->PackCoordinateMsg();
					//msg.m_nRotateAngle = 0;
					//m_pUniImage->m_AnnotManager.SetCoordinateCorrection(msg);

					strCropSize = arrSplit.GetAt(nCmd - 1);

					if (strCropSize.GetLength() > 0)
						CancelCropInstant(m_pUniImage);

					pStudyWnd->SetCropOnImageWnd(strCropSize);
				}
			}
		}
	}

	if (m_bRButtonWindowing == TRUE)
	{
		m_bRButtonWindowing = FALSE;
		if (IsCtrlPressed() == TRUE)
		{
			point.x *= 10;
			point.y *= 10;
		}
		else
		{
			point.x *= 4;
			point.y *= 4;
		}
		if(m_pUniImage->m_pImageDes != NULL)
			m_pUniImage->WindowLevel(point);
	}
	
	pBox->SetTool(0);
	SetCursor(pBox->GetOldCursor());
	ShowCursor(SW_SHOW);
	ReleaseCapture();
	CWnd::OnRButtonUp(nFlags, point);
}


void CImageWnd::OnRButtonDblClk(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.

	CWnd::OnRButtonDblClk(nFlags, point);
}


void CImageWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized == TRUE)
	{
		CRect rtClient;
		GetClientRect(rtClient);
		CalCropBtnLoc(rtClient);
	}
}

void CImageWnd::DrawBasicWnd(CPaintDC* pDC)
{
	CRect rt;
	GetClientRect(rt);

	CPen		pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;

	pen.CreatePen(PS_SOLID, m_nOutline, m_outLineCol);
	brush.CreateSolidBrush(m_bkCol);
	pDC->SetBkColor(m_bkCol);

	poldpen = pDC->SelectObject(&pen);
	poldbrush = pDC->SelectObject(&brush);
	pDC->Rectangle(&rt);
	pDC->SelectObject(poldbrush);
	pDC->SelectObject(poldpen);

}

void CImageWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	//DrawBasicWnd(&dc);
	if (m_bPrintMode == FALSE)
	{
		CRect rtClient;
		GetClientRect(&rtClient);
		BOOL bInvalidate = FALSE;
		CSeriesWnd* pSeriesWnd = (CSeriesWnd*)GetParent();
		EnterCriticalSection(&m_critDraw);
		bInvalidate = pSeriesWnd->GetAllInvalidate();
		if (bInvalidate == FALSE)
		{
			if (m_pUniImage != NULL)
			{
				DrawImage(&dc, rtClient);
			}
			else
			{
				CBrush brush, *poldbrush = NULL;
				if (m_bPrintMode == FALSE)
				{
					brush.CreateSolidBrush(RGB(0, 0, 0));
				}
				else
				{
					brush.CreateSolidBrush(RGB(255, 255, 255));
				}
				poldbrush = dc.SelectObject(&brush);
				dc.Rectangle(&rtClient);
				dc.SelectObject(poldbrush);
				DrawEdge(&dc, rtClient, m_bDrawEdge);
				DrawSelecting(&dc, rtClient, m_bMouseIn);
				DrawMouseLeave(&dc, rtClient, m_bMouseLeave);
			}
		}
		// To delete 'red' selection when user click 1 image at first after before selection.
		bInvalidate = pSeriesWnd->GetAllInvalidate();
		if (bInvalidate == TRUE)
		{
			if (m_pUniImage != NULL)
			{
				DrawImage(&dc, rtClient);
				//m_pUniImage->m_AnnotManager.DrawAll(&dc);
				DrawMouseLeave(&dc, rtClient, TRUE);
			}
			pSeriesWnd->SetAllInvalidate(FALSE);
		}
		LeaveCriticalSection(&m_critDraw);
	}
	else if(m_bPrintMode == TRUE)
	{
		CRect rtClient;
		GetClientRect(&rtClient);
		BOOL bInvalidate = FALSE;
		CPrintSeriesWnd* pSeriesWnd = (CPrintSeriesWnd*)GetParent();
		EnterCriticalSection(&m_critDraw);
		bInvalidate = pSeriesWnd->GetAllInvalidate();
		if (bInvalidate == FALSE)
		{
			if (m_pUniImage != NULL)
			{
				DrawImage(&dc, rtClient);
			}
			else
			{
				CBrush brush, *poldbrush = NULL;
				if (m_bPrintMode == FALSE)
				{
					brush.CreateSolidBrush(RGB(0, 0, 0));
				}
				else
				{
					brush.CreateSolidBrush(RGB(255, 255, 255));
				}
				poldbrush = dc.SelectObject(&brush);
				dc.Rectangle(&rtClient);
				dc.SelectObject(poldbrush);
				DrawEdge(&dc, rtClient, m_bDrawEdge);
				DrawSelecting(&dc, rtClient, m_bMouseIn);
				DrawMouseLeave(&dc, rtClient, m_bMouseLeave);
			}
		}
		// To delete 'red' selection when user click 1 image at first after before selection.
		bInvalidate = pSeriesWnd->GetAllInvalidate();
		if (bInvalidate == TRUE)
		{
			if (m_pUniImage != NULL)
			{
				DrawImage(&dc, rtClient);
				//m_pUniImage->m_AnnotManager.DrawAll(&dc);
				DrawMouseLeave(&dc, rtClient, TRUE);
			}
			pSeriesWnd->SetAllInvalidate(FALSE);
		}
		LeaveCriticalSection(&m_critDraw);
	}
}


void CImageWnd::OnDropFiles(HDROP hDropInfo)
{
	// TODO: Add your message handler code here and/or call default
	int nFiles;

	wchar_t szPathName[MAX_PATH];  // 파일 경로명이 들어간다.
	CString strFileName;
	CStringArray strArrFilePaths;
	// 드래그앤드롭된 파일의 갯수
	nFiles = ::DragQueryFile(hDropInfo, 0xFFFFFFFF, szPathName, MAX_PATH);

	for (int i = 0; i < nFiles; i++)
	{
		DcmFileFormat checkDCM;
		CStringA strPathA;
		// 파일의 경로 얻어옴
		::DragQueryFile(hDropInfo, i, szPathName, MAX_PATH);
		strFileName = szPathName;
		strPathA = strFileName;
		OFCondition ofcond = checkDCM.loadFile(strPathA.GetBuffer(0)); // Check DICOM file or not.
		if (ofcond.good())
		{
			strArrFilePaths.Add(szPathName);
		}
		ZeroMemory(szPathName, sizeof(szPathName));
		//MessageBox(szPathName, L"DropAndDropFile");
	}

	//int nSlave = ((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->m_nSelectedSlave;
	//CSlaveWnd* pSlaveWnd = ((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetSlaveWnd(nSlave);
	//pSlaveWnd->OpenLocalFile(&strArrFilePaths);

	strArrFilePaths.RemoveAll();
	((CMainFrame*)AfxGetMainWnd())->SetTimer(104, 1000, NULL);
	__super::OnDropFiles(hDropInfo);
}
BOOL CImageWnd::Clean()
{
	DestoryCropBtn();
	return TRUE;
}

BOOL CImageWnd::DrawSelecting(CPaintDC* pDC, CRect rtClient, BOOL bMouseIn)
{
	if (bMouseIn == TRUE)
	{
		CPen pen, *poldpen = NULL;
		CBrush brush, *poldbrush = NULL;

		pen.CreatePen(PS_SOLID, 2, RGB(100, 200, 50));
		brush.CreateStockObject(NULL_BRUSH);

		poldpen = pDC->SelectObject(&pen);
		poldbrush = pDC->SelectObject(&brush);

		pDC->Rectangle(&rtClient);

		pDC->SelectObject(poldpen);
		pDC->SelectObject(poldbrush);
	}
	else
		return FALSE;

	return TRUE;
}

BOOL CImageWnd::DrawMouseLeave(CPaintDC* pDC, CRect rtClient, BOOL bMouseLeave)
{
	if (bMouseLeave == TRUE)
	{
		DrawEdge(pDC, rtClient, m_bDrawEdge);
		/*CPen pen, *poldpen = NULL;
		CBrush brush, *poldbrush = NULL;

		pen.CreatePen(PS_SOLID, 2, RGB(0, 0, 0));
		brush.CreateStockObject(NULL_BRUSH);

		poldpen = pDC->SelectObject(&pen);
		poldbrush = pDC->SelectObject(&brush);

		pDC->Rectangle(&rtClient);

		pDC->SelectObject(poldpen);
		pDC->SelectObject(poldbrush);
		*/
		m_bMouseLeave = FALSE;
	}
	else
		return FALSE;

	return TRUE;
}

BOOL CImageWnd::DrawMouseSelected(CPaintDC* pDC, CRect rtClient, BOOL bMouseSelected)
{
	if (bMouseSelected == TRUE)
	{
		CPen pen, *poldpen = NULL;
		CBrush brush, *poldbrush = NULL;

		pen.CreatePen(PS_SOLID, 2, RGB(180, 0, 0));
		brush.CreateStockObject(NULL_BRUSH);

		poldpen = pDC->SelectObject(&pen);
		poldbrush = pDC->SelectObject(&brush);

		pDC->Rectangle(&rtClient);

		pDC->SelectObject(poldpen);
		pDC->SelectObject(poldbrush);
	}
	else
		return FALSE;

	return TRUE;
}

BOOL CImageWnd::DrawImage(CPaintDC* pDC, CRect rtClient)
{
	CDC memDC;
	CRect rtMemBitmap, rtDisplay, rtImageClient, rtWnd;
	CBitmap memBitmap, *poldBitmap, memBitmap2, *poldBitmap2;

	if (m_pUniImage != NULL && m_pUniImage->m_pImageDes != NULL)
	{
		rtImageClient = rtClient;
		rtDisplay = m_pUniImage->CalDisplayRect(rtImageClient);
		//rtDisplay.DeflateRect(m_nDeflateImage, m_nDeflateImage);
		// Double Buffering ------------------------------------------------------
		//rtClient.DeflateRect(m_nDeflateImage, m_nDeflateImage);
		memDC.CreateCompatibleDC(pDC);
		//memBitmap.CreateCompatibleBitmap(pDC, rtDisplay.Width(), rtDisplay.Height());
		memBitmap.CreateCompatibleBitmap(pDC, rtClient.Width(), rtClient.Height());
		poldBitmap = memDC.SelectObject(&memBitmap);

		CBrush blackBrush(RGB(0, 0, 0)), *pOldBrush = NULL;
		pOldBrush = memDC.SelectObject(&blackBrush);
		memDC.Rectangle(&rtClient);

		SetStretchBltMode(memDC.GetSafeHdc(), HALFTONE);
		SetBrushOrgEx(memDC.GetSafeHdc(), 0, 0, NULL);

		StretchDIBits(
			memDC.GetSafeHdc(),
			rtDisplay.left,
			rtDisplay.top,
			rtDisplay.Width(), //m_pUniImage->GetImageDes()->endx,
			rtDisplay.Height(), //m_pUniImage->GetImageDes()->endy,
			0,
			0,
			m_pUniImage->GetImageDes()->endx,
			m_pUniImage->GetImageDes()->endy,
			m_pUniImage->GetImageDes()->ibuff,
			(BITMAPINFO*)(m_pUniImage->GetImageDes()->bmh),
			DIB_RGB_COLORS, SRCCOPY); //DIB_PAL_COLORS, DIB_RGB_COLORS
									  /* StretchDIBits Arguments
									  2: XDest [in] The x-coordinate, in logical units, of the upper-left corner of the destination rectangle.
									  3: YDest [in] The y-coordinate, in logical units, of the upper-left corner of the destination rectangle.
									  4: nDestWidth [in] The width, in logical units, of the destination rectangle.
									  5: nDestHeight [in] The height, in logical units, of the destination rectangle.
									  6: XSrc [in] The x-coordinate, in pixels, of the source rectangle in the image.
									  7: YSrc [in] The y-coordinate, in pixels, of the source rectangle in the image.
									  8: nSrcWidth [in] The width, in pixels, of the source rectangle in the image.

									  9: nSrcHeight [in] The height, in pixels, of the source rectangle in the image.
									  */
		DrawEdge((CPaintDC*)&memDC, rtClient, m_bDrawEdge);
		// Image Edge
		DrawEdge((CPaintDC*)&memDC, rtDisplay, true);
		DrawMouseLeave((CPaintDC*)&memDC, rtClient, m_bMouseLeave);
		if (m_pUniImage->m_bSelected == TRUE)
		{
			DrawMouseSelected((CPaintDC*)&memDC, rtClient, TRUE);
		}
		else
		{
			DrawEdge((CPaintDC*)&memDC, rtClient, m_bDrawEdge);
		}
		if (m_bPrintMode == FALSE)
		{
			if (((CSeriesWnd*)GetParent())->DemographicGetCheck() > 0)
			{
				m_pUniImage->m_AnnotManager.DrawAll((CPaintDC*)&memDC, rtClient, rtDisplay);
			}
			else
			{
				m_pUniImage->m_AnnotManager.DrawAll((CPaintDC*)&memDC, rtClient, rtDisplay, FALSE);
			}
		}
		else
			m_pUniImage->m_AnnotManager.DrawAllPrintScreen((CPaintDC*)&memDC, rtClient, rtDisplay);

		DrawSelecting((CPaintDC*)&memDC, rtClient, m_bMouseIn);

		DrawKeyImage((CPaintDC*)&memDC, rtClient);

		DrawPixelData((CPaintDC*)&memDC, rtClient);

		pDC->BitBlt(
			rtClient.left, //0, //rtDisplay.left, 
			rtClient.top,  //0, //rtDisplay.top, 
			rtClient.Width(), //rtDisplay.Width(), 
			rtClient.Height(), //rtDisplay.Height(), 
			&memDC,
			0,
			0,
			SRCCOPY);

		/* BitBlt Arguments
		1: x, Specifies the logical x-coordinate of the upper-left corner of the destination rectangle.
		2: y, Specifies the logical y-coordinate of the upper-left corner of the destination rectangle.
		3: nWidth, Specifies the width (in logical units) of the destination rectangle and source bitmap.
		4: nHeight, Specifies the height (in logical units) of the destination rectangle and source bitmap.
		5: pSrcDC, Pointer to a CDC object that identifies the device context from which the bitmap will be copied. It must be NULL if dwRop specifies a raster operation that does not include a source.
		6: x Src, Specifies the logical x-coordinate of the upper-left corner of the source bitmap.
		7: y Src, Specifies the logical y-coordinate of the upper-left corner of the source bitmap.
		*/

		memDC.SelectObject(poldBitmap);
		memDC.SelectObject(pOldBrush);
		memDC.DeleteDC();

	}
	return TRUE;
}

BOOL CImageWnd::DrawImagePrint(CPaintDC* pDC, CRect rtClient, CSize szDiff, float fDisplayRateX, float fDisplayRateY, UINT nDrawType)
{
	CDC memDC;
	CRect rtMemBitmap, rtDisplay, rtImageClient;
	CBitmap memBitmap, *poldBitmap, memBitmap2, *poldBitmap2;

	if (m_pUniImage != NULL && m_pUniImage->m_pImageDes != NULL)
	{
		rtClient.left = (float)rtClient.left / fDisplayRateX;
		rtClient.top = (float)rtClient.top / fDisplayRateY;
		rtClient.right = (float)rtClient.right / fDisplayRateX;
		rtClient.bottom = (float)rtClient.bottom / fDisplayRateY;

		rtImageClient = rtClient;

		rtDisplay = m_pUniImage->CalDisplayRect(rtImageClient);

		rtImageClient.top *= -1;
		rtImageClient.bottom *= -1; // because of print coordinate type

		rtImageClient.left += szDiff.cx;
		rtImageClient.top -= szDiff.cy;
		rtImageClient.right += szDiff.cx;
		rtImageClient.bottom -= szDiff.cy;

		rtDisplay.top *= -1;
		rtDisplay.bottom *= -1;
		rtDisplay.left += szDiff.cx;
		rtDisplay.top -= szDiff.cy;
		rtDisplay.right += szDiff.cx;
		rtDisplay.bottom -= szDiff.cy;
		//rtDisplay.DeflateRect(m_nDeflateImage, m_nDeflateImage);
		// Double Buffering ------------------------------------------------------
		//rtClient.DeflateRect(m_nDeflateImage, m_nDeflateImage);

		CBrush brush, blackBrush(RGB(0, 0, 0)), *pOldBrush = NULL;
		pOldBrush = pDC->SelectObject(&blackBrush);
		pDC->Rectangle(&rtImageClient);

		SetStretchBltMode(pDC->GetSafeHdc(), HALFTONE);
		SetBrushOrgEx(pDC->GetSafeHdc(), 0, 0, NULL);

		int nWidth = rtDisplay.Width();
		int nHeight = rtDisplay.Height();

		// Clip the client area because of zoom or others. zoommed image would be displayed at out of client area.
		CRgn rgnClip;
		CPoint ptLT, ptRB;
		CRect rtClipClient;

		ptLT.x = rtImageClient.left;
		ptLT.y = rtImageClient.top;
		ptRB.x = rtImageClient.right;
		ptRB.y = rtImageClient.bottom;

		pDC->LPtoDP(&ptLT);
		pDC->LPtoDP(&ptRB);
		rtClipClient.SetRect(ptLT, ptRB);

		rgnClip.CreateRectRgnIndirect(&rtClipClient);
		pDC->SelectClipRgn(&rgnClip, RGN_COPY);

		StretchDIBits(
			pDC->GetSafeHdc(),
			rtDisplay.left,
			rtDisplay.top,
			nWidth, //m_pUniImage->GetImageDes()->endx,
			nHeight, //m_pUniImage->GetImageDes()->endy,
			0,
			0,
			m_pUniImage->GetImageDes()->endx,
			m_pUniImage->GetImageDes()->endy,
			m_pUniImage->GetImageDes()->ibuff,
			(BITMAPINFO*)m_pUniImage->GetImageDes()->bmh,
			DIB_RGB_COLORS, SRCCOPY); //DIB_PAL_COLORS, DIB_RGB_COLORS

		pDC->SelectObject(pOldBrush);

		m_pUniImage->m_AnnotManager.DrawAllPrint(pDC, rtClient, szDiff, fDisplayRateX, fDisplayRateY, rtDisplay, nDrawType);

		CPen pen, *oldpen = NULL;
		pen.CreatePen(PS_SOLID, 4, RGB(255, 255, 255));
		oldpen = pDC->SelectObject(&pen);
		brush.CreateStockObject(NULL_BRUSH);
		pOldBrush = pDC->SelectObject(&brush);

		pDC->Rectangle(rtImageClient);

		pDC->SelectObject(oldpen);
		pDC->SelectObject(pOldBrush);
		// Release clipping area.
		pDC->SelectClipRgn(NULL);
		rgnClip.DeleteObject();
		//	m_pUniImage->m_AnnotManager.DrawAll((CPaintDC*)&memDC, rtImageClient);

		//		DrawKeyImage((CPaintDC*)&memDC, rtClient);
	}
	return TRUE;
}

BOOL CImageWnd::DrawKeyImage(CPaintDC* pDC, CRect rtClient)
{
	if (m_pUniImage != NULL)
	{
		if (m_pUniImage->m_pObjectContent != NULL)
		{
			if (m_pUniImage->m_pObjectContent->m_nKeyMark > 0)
			{
				CFont font, *pOldFont = NULL;
				font.CreatePointFont(120, _T("arial"));
				pOldFont = pDC->SelectObject(&font);
				pDC->SetBkMode(TRANSPARENT);
				pDC->SetTextColor(RGB(250, 0, 0));
				pDC->SetTextAlign(TA_LEFT | TA_BASELINE);
				CString strKey;
				strKey = _("KEY IMAGE");
				TEXTMETRIC tm;
				pDC->GetTextMetrics(&tm);
				int nTextHeight = tm.tmHeight + tm.tmExternalLeading;
				int nTextWidth = (tm.tmAveCharWidth * strKey.GetLength());

				CPoint ptTextOut;
				ptTextOut.x = rtClient.left + (rtClient.Width() / 2) - (nTextWidth / 2);
				ptTextOut.y = rtClient.top + 20;

				pDC->TextOutW(ptTextOut.x, ptTextOut.y, strKey);

				pDC->SelectObject(pOldFont);
			}
			else
				return FALSE;
		}
		else
			return FALSE;

		return TRUE;
	}
	return FALSE;
}

BOOL CImageWnd::DrawPixelData(CPaintDC* pDC, CRect rtClient)
{
	if (m_pUniImage != NULL)
	{
		if (m_bPixelSpout)
		{
			//COLORREF colPixelData = RGB(30, 250, 30);
			COLORREF colPixelData = RGB(250, 0, 0);
			CFont font, *pOldFont = NULL;
			font.CreatePointFont(150, _T("arial"));
			pOldFont = pDC->SelectObject(&font);
			pDC->SetBkMode(TRANSPARENT);
			pDC->SetTextColor(colPixelData);
			pDC->SetTextAlign(TA_LEFT | TA_BASELINE);

			TEXTMETRIC tm;
			pDC->GetTextMetrics(&tm);
			int nTextHeight = tm.tmHeight + tm.tmExternalLeading;
			int nTextWidth = (tm.tmAveCharWidth * m_strPixelData.GetLength());

			CPoint ptTextOut;
			ptTextOut.x = rtClient.left + (rtClient.Width() / 2) - (nTextWidth / 2);
			ptTextOut.y = rtClient.top + 40;

			pDC->TextOutW(ptTextOut.x, ptTextOut.y, m_strPixelData);

			pDC->SelectObject(pOldFont);
		}
		else
			return FALSE;

		return TRUE;
	}
	return FALSE;
}


BOOL CImageWnd::DrawBackGround(CPaintDC* pDC, CRect rtClient)
{
	CDC memDC;
	CRect rtMemBitmap, rtDisplay;
	CBitmap memBitmap, *poldBitmap, memBitmap2, *poldBitmap2;


	//	rtDisplay.DeflateRect(m_nDeflateImage, m_nDeflateImage);
	// Double Buffering ------------------------------------------------------

	memDC.CreateCompatibleDC(pDC);
	memBitmap.CreateCompatibleBitmap(pDC, rtClient.Width(), rtClient.Height());
	poldBitmap = memDC.SelectObject(&memBitmap);

	CBrush blackBrush(RGB(0, 0, 0)), *pOldBrush = NULL;
	//memDC.FillRect(&rtMemBitmap, &blackBrush);
	//memDC.FillRect(&rtClient, &blackBrush);
	pOldBrush = memDC.SelectObject(&blackBrush);
	memDC.Rectangle(&rtClient);

	//pOldBrush = pDC->SelectObject(&blackBrush);
	//pDC->Rectangle(&rtClient);
	pDC->BitBlt(
		rtClient.left,
		rtClient.top,
		rtClient.Width(),
		rtClient.Height(),
		&memDC,
		0,
		0,
		SRCCOPY);
	/* BitBlt Arguments
	1: x, Specifies the logical x-coordinate of the upper-left corner of the destination rectangle.
	2: y, Specifies the logical y-coordinate of the upper-left corner of the destination rectangle.
	3: nWidth, Specifies the width (in logical units) of the destination rectangle and source bitmap.
	4: nHeight, Specifies the height (in logical units) of the destination rectangle and source bitmap.
	5: pSrcDC, Pointer to a CDC object that identifies the device context from which the bitmap will be copied. It must be NULL if dwRop specifies a raster operation that does not include a source.
	6: x Src, Specifies the logical x-coordinate of the upper-left corner of the source bitmap.
	7: y Src, Specifies the logical y-coordinate of the upper-left corner of the source bitmap.
	*/

	memDC.SelectObject(poldBitmap);
	memDC.SelectObject(pOldBrush);
	memDC.DeleteDC();
	memBitmap.DeleteObject();

	//pDC->SelectObject(pOldBrush);
	return TRUE;
}

BOOL CImageWnd::DrawEdge(CPaintDC* pDC, CRect rtClient, BOOL bDraw)
{
	if (bDraw == TRUE)
	{
		CPen pen, *poldpen = NULL;
		CBrush brush, *poldbrush = NULL;

		pen.CreatePen(PS_SOLID, 2, RGB(200, 200, 200));
		brush.CreateStockObject(NULL_BRUSH);

		poldpen = pDC->SelectObject(&pen);
		poldbrush = pDC->SelectObject(&brush);

		pDC->Rectangle(&rtClient);

		pDC->SelectObject(poldpen);
		pDC->SelectObject(poldbrush);
	}
	else
		return FALSE;

	return TRUE;
}

//DROPEFFECT CImageWnd::OnDragEnter(CWnd* pWnd, COleDataObject* pDataObject, DWORD dwKeyState, CPoint point)
//{
//	// TODO: Add your specialized code here and/or call the base class
//
//	return __super::OnDragEnter(pWnd, pDataObject, dwKeyState, point);
//}


//void CImageWnd::OnDragLeave(CWnd* pWnd)
//{
//	// TODO: Add your specialized code here and/or call the base class
//
//	__super::OnDragLeave(pWnd);
//}


//DROPEFFECT CImageWnd::OnDragOver(CWnd* pWnd, COleDataObject* pDataObject, DWORD dwKeyState, CPoint point)
//{
//	// TODO: Add your specialized code here and/or call the base class
//
//	return __super::OnDragOver(pWnd, pDataObject, dwKeyState, point);
//}


BOOL CImageWnd::OnDrop(CWnd* pWnd, COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point)
{
	// TODO: Add your specialized code here and/or call the base class
	if (pDataObject->IsDataAvailable(CF_TEXT))
	{
		CString strData;
		LPWSTR str = NULL;
		HGLOBAL hData = hData = pDataObject->GetGlobalData(CF_TEXT);
		int nSize = ::GlobalSize(hData);
		CMemFile sf((BYTE*) ::GlobalLock(hData), nSize);
		str = (LPWSTR)strData.GetBufferSetLength(nSize);
		sf.Read(str, nSize);
		strData = str;
		::GlobalUnlock(hData);
		//((CSeriesWnd*)GetParent())
		int nSeriesNo = _wtoi(strData.GetBuffer(0));
		((CSeriesWnd*)GetParent())->ChangeSeries(nSeriesNo);
	}

	return __super::OnDrop(pWnd, pDataObject, dropEffect, point);
}



BOOL CImageWnd::PreTranslateMessage(MSG* pMsg)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.
	if (pMsg->message == WM_KEYDOWN)
	{
		if (pMsg->wParam == VK_ESCAPE)
		{
			CUniDataBox* pBox = NULL;
			pBox = CUniDataBox::GetInstance();
			pBox->SetTool(0);
			SetCursor(pBox->GetOldCursor());
			ShowCursor(SW_SHOW);
			ReleaseCapture();
		}

		if (pMsg->wParam == VK_DOWN)
		{
			if (((CSeriesWnd*)GetParent())->SyncGetCheck() < 1)
			{
				((CSeriesWnd*)GetParent())->PageDown();
				return TRUE;
			}
		}
		if (pMsg->wParam == VK_UP)
		{
			if (((CSeriesWnd*)GetParent())->SyncGetCheck() < 1)
			{
				((CSeriesWnd*)GetParent())->PageUp();
				return TRUE;
			}
		}
	}
	return __super::PreTranslateMessage(pMsg);
}

void CImageWnd::OnToolsLButtonDown(UINT nFlag, CPoint point, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();


	int nToolType = pBox->m_nToolType;
	switch (nToolType)
	{
	case IDT_ZOOM:
		OnZoom(nFlag, point, T_LBTN_DOWN);
		break;
	case IDT_PAN:
		OnPan(nFlag, point, T_LBTN_DOWN);
		break;
	case IDT_FIT:
		OnFit(nFlag, point, T_LBTN_DOWN);
		break;
	case IDT_MAGNIFICATION:
		OnMag(nFlag, point, T_LBTN_DOWN);
		break;
	case IDT_WIDTH_LEVEL:
		OnWindowLevel(nFlag, point, T_LBTN_DOWN);
		break;
	case IDT_REVERSE:
		OnReverse(nFlag, point, T_LBTN_DOWN);
		break;
	case IDT_FLIP:
		OnFlip(nFlag, point, T_LBTN_DOWN);
		break;
	case IDT_INVERSE:
		OnInverse(nFlag, point, T_LBTN_DOWN);
		break;
	case IDT_ROTATE:
		OnRotate(nFlag, point, T_LBTN_DOWN);

		break;
	case IDT_ROTATE_COUNTER:
		OnRotateC(nFlag, point, T_LBTN_DOWN);

		break;
	case IDT_IMAGE_SCROLL:
		break;
	case IDT_MEASURE:
		OnMeasure(nFlag, point, T_LBTN_DOWN, pDC);
		break;

	case IDT_ARROW:
		OnArrow(nFlag, point, T_LBTN_DOWN, pDC);
		break;
	case IDT_ANGLE:
		OnAngle(nFlag, point, T_LBTN_DOWN, pDC);
		break;
	case IDT_TEXT:
		if (m_nImageViewType != PREVIEW)
		{
			OnText(nFlag, point, T_LBTN_DOWN, pDC);
		}

		break;
	case IDT_OVAL_ROI:
	case IDT_OVAL_SHUTTER:
		if (m_nImageViewType != PREVIEW)
		{
			OnOvalRoi(nFlag, point, T_LBTN_DOWN, pDC);
		}

		break;
	case IDT_RECTANGLE_ROI:
	case IDT_RECTANGLE_SHUTTER:
		if (m_nImageViewType != PREVIEW)
			OnRectangleRoi(nFlag, point, T_LBTN_DOWN, pDC);
		break;
	case IDT_CROP:
		OnCrop(nFlag, point, T_LBTN_DOWN, pDC);
		break;
	case IDT_FREE_ROI:
	case IDT_FREE_SHUTTER:
		if (m_nImageViewType != PREVIEW)
			OnFreeRoi(nFlag, point, T_LBTN_DOWN, pDC);
		break;
	case IDT_MARKING:
		if (m_nImageViewType != PREVIEW)
			OnMarking(nFlag, point, T_LBTN_DOWN, pDC);
		break;
	case IDT_KEY_IMAGE:
		if (m_nImageViewType != PREVIEW)
			OnKeyImage(nFlag, point, T_LBTN_DOWN, pDC);
		break;
	case IDT_CALIBRATION:
		if (m_nImageViewType != PREVIEW)
			OnCalibration(nFlag, point, T_LBTN_DOWN, pDC);
		break;
	case IDT_PIXEL_SPOUT:
		if (m_nImageViewType != PREVIEW)
			OnPixelSpout(nFlag, point, T_LBTN_DOWN, pDC);
		break;
	case IDT_INFO:
		if (m_nImageViewType != PREVIEW)
			OnInfo(nFlag, point, T_LBTN_DOWN, pDC);
		break;
	default:
		break;
	}

}

void CImageWnd::OnToolsMouseMove(UINT nFlag, CPoint point, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	int nToolType = pBox->m_nToolType;
	switch (nToolType)
	{
	case IDT_ZOOM:
		OnZoom(nFlag, point, T_MOUSE_MOVE);
		break;
	case IDT_PAN:
		OnPan(nFlag, point, T_MOUSE_MOVE);
		break;
	case IDT_FIT:
		OnFit(nFlag, point, T_MOUSE_MOVE);
		break;
	case IDT_MAGNIFICATION:
		OnMag(nFlag, point, T_MOUSE_MOVE);
		break;
	case IDT_WIDTH_LEVEL:
		OnWindowLevel(nFlag, point, T_MOUSE_MOVE);
		break;
	case IDT_REVERSE:
		OnReverse(nFlag, point, T_MOUSE_MOVE);
		break;
	case IDT_FLIP:
		OnFlip(nFlag, point, T_MOUSE_MOVE);
		break;
	case IDT_INVERSE:
		OnInverse(nFlag, point, T_MOUSE_MOVE);
		break;
	case IDT_ROTATE:
		OnRotate(nFlag, point, T_MOUSE_MOVE);
		break;
	case IDT_ROTATE_COUNTER:
		OnRotateC(nFlag, point, T_MOUSE_MOVE);
		break;
	case IDT_IMAGE_SCROLL:
		break;
	case IDT_MEASURE:
		OnMeasure(nFlag, point, T_MOUSE_MOVE, pDC);
		//if (m_pUniImage != NULL)
		//	m_pUniImage->m_AnnotManager.OnMouseMove(nFlag, point, pDC);
		break;

	case IDT_ARROW:
		OnArrow(nFlag, point, T_MOUSE_MOVE, pDC);
		//if (m_pUniImage != NULL)
		//	m_pUniImage->m_AnnotManager.OnMouseMove(nFlag, point, pDC);
		break;
	case IDT_ANGLE:
		OnAngle(nFlag, point, T_MOUSE_MOVE, pDC);
		//if (m_pUniImage != NULL)
		//	m_pUniImage->m_AnnotManager.OnMouseMove(nFlag, point, pDC);
		break;
	case IDT_TEXT:
		OnText(nFlag, point, T_MOUSE_MOVE, pDC);
		break;
	case IDT_OVAL_ROI:
	case IDT_OVAL_SHUTTER:
		OnOvalRoi(nFlag, point, T_MOUSE_MOVE, pDC);
		break;
	case IDT_RECTANGLE_ROI:
	case IDT_RECTANGLE_SHUTTER:
		OnRectangleRoi(nFlag, point, T_MOUSE_MOVE, pDC);
		break;
	case IDT_CROP:
		OnCrop(nFlag, point, T_MOUSE_MOVE, pDC);
		break;
	case IDT_FREE_ROI:
	case IDT_FREE_SHUTTER:
		OnFreeRoi(nFlag, point, T_MOUSE_MOVE, pDC);
		break;
	case IDT_MARKING:
		OnMarking(nFlag, point, T_MOUSE_MOVE, pDC);
		break;
	case IDT_KEY_IMAGE:
		OnKeyImage(nFlag, point, T_MOUSE_MOVE, pDC);
		break;
	case IDT_CALIBRATION:
		OnCalibration(nFlag, point, T_MOUSE_MOVE, pDC);
		break;
	case IDT_PIXEL_SPOUT:
		OnPixelSpout(nFlag, point, T_MOUSE_MOVE, pDC);
		break;
	case IDT_INFO:
		if (m_nImageViewType != PREVIEW)
			OnInfo(nFlag, point, T_MOUSE_MOVE, pDC);
	default:
		break;
	}
}

void CImageWnd::OnToolsLButtonUp(UINT nFlag, CPoint point, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	if (m_pUniImage == NULL || m_pUniImage->m_pImageDes == NULL || m_pUniImage->m_pImageDes->ibuff == NULL)
		return;

	int nToolType = pBox->m_nToolType;
	switch (nToolType)
	{
	case IDT_ZOOM:
		OnZoom(nFlag, point, T_LBTN_UP);
		break;
	case IDT_PAN:
		OnPan(nFlag, point, T_LBTN_UP);
		break;
	case IDT_FIT:
		OnFit(nFlag, point, T_LBTN_UP);
		//		Invalidate(FALSE);
		break;
	case IDT_MAGNIFICATION:
		OnMag(nFlag, point, T_LBTN_UP);
		break;
	case IDT_WIDTH_LEVEL:
		OnWindowLevel(nFlag, point, T_LBTN_UP);
		break;
	case IDT_REVERSE:
		OnReverse(nFlag, point, T_LBTN_UP);
		break;
	case IDT_FLIP:
		OnFlip(nFlag, point, T_LBTN_UP);
		break;
	case IDT_INVERSE:
		OnInverse(nFlag, point, T_LBTN_UP);
		break;
	case IDT_ROTATE:
		OnRotate(nFlag, point, T_LBTN_UP);
		//		Invalidate(TRUE);
		break;
	case IDT_ROTATE_COUNTER:
		OnRotateC(nFlag, point, T_LBTN_UP);
		//		Invalidate(FALSE);
		break;
	case IDT_IMAGE_SCROLL:
		break;
	case IDT_MEASURE:
		OnMeasure(nFlag, point, T_LBTN_UP, pDC);
		break;
	case IDT_ARROW:
		OnArrow(nFlag, point, T_LBTN_UP, pDC);
		break;
	case IDT_ANGLE:
		OnAngle(nFlag, point, T_LBTN_UP, pDC);
		break;
	case IDT_TEXT:
		OnText(nFlag, point, T_LBTN_UP, pDC);
		break;
	case IDT_OVAL_ROI:
	case IDT_OVAL_SHUTTER:
		OnOvalRoi(nFlag, point, T_LBTN_UP, pDC);
		break;
	case IDT_RECTANGLE_ROI:
	case IDT_RECTANGLE_SHUTTER:
		OnRectangleRoi(nFlag, point, T_LBTN_UP, pDC);
		break;
	case IDT_CROP:
		OnCrop(nFlag, point, T_LBTN_UP, pDC);
		if (m_pUniImage != nullptr)
		{
			if(m_pUniImage->m_AnnotManager.IsCropSizeMove() == TRUE)
				m_pUniImage->MoveMarkingToInsideCrop();
		}
			
		break;
	case IDT_FREE_ROI:
	case IDT_FREE_SHUTTER:
		OnFreeRoi(nFlag, point, T_LBTN_UP, pDC);
		break;
	case IDT_MARKING:
		OnMarking(nFlag, point, T_LBTN_UP, pDC);
		break;
	case IDT_KEY_IMAGE:
		OnKeyImage(nFlag, point, T_LBTN_UP, pDC);
		break;
	case IDT_CALIBRATION:
		OnCalibration(nFlag, point, T_LBTN_UP, pDC);
		break;
	case IDT_PIXEL_SPOUT:
		OnPixelSpout(nFlag, point, T_LBTN_UP, pDC);
		break;
	case IDT_INFO:
		if (m_nImageViewType != PREVIEW)
			OnInfo(nFlag, point, T_LBTN_UP, pDC);
	default:
		break;
	}
}

void CImageWnd::OnToolsLButtonDbClick(UINT nFlag, CPoint point, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	int nToolType = pBox->m_nToolType;
	switch (nToolType)
	{
	case IDT_ZOOM:
		break;
	case IDT_PAN:
		break;
	case IDT_FIT:
		break;
	case IDT_MAGNIFICATION:
		break;
	case IDT_WIDTH_LEVEL:
		break;
	case IDT_REVERSE:
		break;
	case IDT_FLIP:
		break;
	case IDT_INVERSE:
		break;
	case IDT_ROTATE:
		break;
	case IDT_ROTATE_COUNTER:
		break;
	case IDT_IMAGE_SCROLL:
		break;
	case IDT_MEASURE:
		OnMeasure(nFlag, point, T_LBTN_DB_CLICK, pDC);
		break;
	case IDT_ARROW:
		OnArrow(nFlag, point, T_LBTN_DB_CLICK, pDC);
		break;
	case IDT_ANGLE:
		OnAngle(nFlag, point, T_LBTN_DB_CLICK, pDC);
		break;
	case IDT_TEXT:
		OnText(nFlag, point, T_LBTN_DB_CLICK, pDC);
		break;
	case IDT_OVAL_ROI:
	case IDT_OVAL_SHUTTER:
		OnOvalRoi(nFlag, point, T_LBTN_DB_CLICK, pDC);
		break;
	case IDT_RECTANGLE_ROI:
	case IDT_RECTANGLE_SHUTTER:
		OnRectangleRoi(nFlag, point, T_LBTN_DB_CLICK, pDC);
		break;
	case IDT_CROP:
		OnCrop(nFlag, point, T_LBTN_DB_CLICK, pDC);
		break;
	case IDT_FREE_ROI:
	case IDT_FREE_SHUTTER:
		OnFreeRoi(nFlag, point, T_LBTN_DB_CLICK, pDC);
		break;
	case IDT_MARKING:
		OnMarking(nFlag, point, T_LBTN_DB_CLICK, pDC);
		break;
	case IDT_KEY_IMAGE:
		OnKeyImage(nFlag, point, T_LBTN_DB_CLICK, pDC);
		break;
	case IDT_CALIBRATION:
		OnCalibration(nFlag, point, T_LBTN_DB_CLICK, pDC);
		break;
	case IDT_PIXEL_SPOUT:
		OnPixelSpout(nFlag, point, T_LBTN_DB_CLICK, pDC);
		break;
	default:
		break;
	}
}

void CImageWnd::OnZoom(UINT nFlag, CPoint point, int nMouseAct)
{
	int nDistanceX = 0, nDistanceY = 0;
	float fZoomRate = 0.0;
	double dDistX = 0, dDistY = 0, dDist = 0, dDiff = 0, dZoomRate = 0;

	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		m_bZoom = TRUE;
		m_dZoomDist = 0;
		//m_dZoomRate = 1.0;
		m_ptLBtnDown = point;
		m_ptBasePos = point;
		if (m_pUniImage != NULL)
		{
			m_pUniImage->SetZoom(TRUE);
			m_pUniImage->SetZoomWorking(TRUE);
			m_pUniImage->SetClickPos(point, IDT_ZOOM);
		}
		break;
	case T_MOUSE_MOVE:
		if (m_bZoom == TRUE && m_pUniImage != NULL)
		{
			m_ptMouseMove = point;
			// Distance between two point.
			dZoomRate = m_pUniImage->GetZoomRate();

			dDistX = point.x - m_ptBasePos.x;
			dDistY = point.y - m_ptBasePos.y;
			dDist = sqrt(pow(dDistX, 2) + pow(dDistY, 2));
			dDiff = dDist - m_dZoomDist;
			//TRACE(_T("(A)Distance: %f, Difference: %f, ZoomRate: %f\n"), dDist, dDiff, m_dZoomRate);
			if (abs(point.x - m_ptBasePos.x) > abs(point.y - m_ptBasePos.y))
			{
				if (dDiff > 0)
					m_dZoomDist = (float)(((float)m_ptBasePos.x - (float)point.x));
				else
					m_dZoomDist = (float)(((float)m_ptBasePos.x - (float)point.x)) * -1;
			}
			else
			{
				if (dDiff > 0)
					m_dZoomDist = (float)(((float)point.y - (float)m_ptBasePos.y));
				else
					m_dZoomDist = (float)(((float)point.y - (float)m_ptBasePos.y)) * -1;
			}
			//TRACE(_T("(B)Distance: %f, Difference: %f, ZoomRate: %f\n"), dDist, dDiff, m_dZoomRate);
			if (m_dZoomDist > 0) // Zoom in
			{
				dZoomRate -= abs(dDiff) / 200.0;

			}
			else if (m_dZoomDist < 0) // Zoom out
			{
				dZoomRate += abs(dDiff) / 200.0;
			}
			else
				break;

			//TRACE(_T("(C)Distance: %f, Difference: %f, ZoomRate: %f\n"), dDist, dDiff, dZoomRate);
			//if (m_dZoomDist != 0)
			{
				if (dZoomRate > 7) dZoomRate = 7;
				if (dZoomRate < 0.1) dZoomRate = 0.1;
				m_pUniImage->SetZoomRate(dZoomRate);
				Invalidate(FALSE);
			}
			m_dZoomDist = dDist;
			m_pUniImage->SetUserControl(1);
		}

		break;
	case T_LBTN_UP:
		ZoomClosing();
		if (m_pUniImage != NULL)
		{
			if (m_bPrintMode == FALSE)
			{
				CAction act;
				act.m_bZoom = TRUE;
				act.m_fZoomRate = m_pUniImage->m_fZoomRate;
				act.m_ptZoomClickStart = m_pUniImage->m_ptClickZoomStart;

				CRect rtClient;
				GetClientRect(&rtClient);
				act.m_rtClient = rtClient;

				((CSeriesWnd*)GetParent())->ApplySelectAll(m_pUniImage, act);
			}
		}
		break;
	default:
		break;
	}
}

void CImageWnd::ZoomClosing()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	//SetCursor(pBox->GetOldCursor());
	SetCursor(LoadCursor(0, IDC_ARROW));
	if (m_pUniImage != NULL)
	{
		m_pUniImage->m_ptOldClickZoomStart = m_pUniImage->m_ptClickZoomStart;
		m_pUniImage->m_fOldZoomRate = m_pUniImage->m_fZoomRate;
		m_pUniImage->SetZoomWorking(FALSE);

	}
	m_bZoom = FALSE;
	m_bToolIn = FALSE;
	//m_dZoomRate = 1.0;
	ReleaseCapture();
	m_dZoomDist = 0;
	m_ptBasePos = CPoint(0, 0);
}

void CImageWnd::CheckToolType()
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	if (pBox->GetCurTool() == 0)
	{
		ZoomClosing();
	}
}

void CImageWnd::OnPan(UINT nFlag, CPoint point, int nMouseAct)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			m_bPan = TRUE;
			m_pUniImage->SetClickPos(point, IDT_PAN);
			m_pUniImage->CalPanMove(point, T_LBTN_DOWN);
			m_pUniImage->m_bPan = TRUE;
		}
		Invalidate(FALSE);
		break;
	case T_MOUSE_MOVE:
		if (m_pUniImage != NULL)
		{
			if (m_bPan)
			{
				m_pUniImage->CalPanMove(point, T_MOUSE_MOVE);
				m_pUniImage->SetUserControl(1);
				Invalidate(FALSE);
			}
		}
		break;

	case T_LBTN_UP:
		m_bPan = FALSE;
		if (m_pUniImage != NULL)
		{
			//m_pUniImage->SetClickPos(point, IDT_PAN);
			m_pUniImage->CalPanMove(point, T_LBTN_UP);
			m_pUniImage->m_bPan = FALSE;

			if (m_bPrintMode == FALSE)
			{
				CAction act;
				act.m_bPan = TRUE;
				act.m_fPanMoveX = m_pUniImage->m_fPanMoveX;
				act.m_fPanMoveY = m_pUniImage->m_fPanMoveY;
				//act.m_ptPanMove.x = (int) m_pUniImage->m_fPanMoveX;
				//act.m_ptPanMove.y = (int) m_pUniImage->m_fPanMoveY;
				CRect rtClient;
				GetClientRect(&rtClient);
				act.m_rtClient = rtClient;

				((CSeriesWnd*)GetParent())->ApplySelectAll(m_pUniImage, act);
			}
		}
		SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		break;
	default:
		break;

	}
}

void CImageWnd::OnFit(UINT nFlag, CPoint point, int nMouseAct)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CRect rtClient;
	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			GetClientRect(&rtClient);
			m_pUniImage->Fit(rtClient);
			m_pUniImage->SetUserControl(1);
			Invalidate(TRUE);
			Invalidate(FALSE);
		}
		break;
	case T_MOUSE_MOVE:

		break;
	case T_LBTN_UP:

		SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		if (m_pUniImage != NULL)
		{
			if (m_bPrintMode == FALSE)
			{
				CAction act;
				act.m_bFit = TRUE;
				act.m_rtClient = rtClient;
				((CSeriesWnd*)GetParent())->ApplySelectAll(m_pUniImage, act);
			}
		}
		break;
	default:
		break;
	}
}

void CImageWnd::OnMag(UINT nFlag, CPoint point, int nMouseAct)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	switch (nMouseAct)
	{
	case T_LBTN_DOWN:

		if (GetCursor() != pBox->GetCurCursor())
		{
			pBox->SetTool(0);
			SetCursor(pBox->GetOldCursor());
			ShowCursor(SW_SHOW);
			ReleaseCapture();
			return;
		}
		if (m_pUniImage != NULL)
		{
			CRect rtWnd;
			CPoint ptPoint(0, 0), ptImagePoint(0, 0), ptCursor;
			CSize szMag(350, 350);
			::GetCursorPos(&ptCursor);
			rtWnd.left = ptCursor.x - szMag.cx / 2;
			rtWnd.top = ptCursor.y - szMag.cy / 2;
			rtWnd.right = rtWnd.left + szMag.cx;
			rtWnd.bottom = rtWnd.top + szMag.cy;
			//m_pMagWnd->ShowWindow(SW_SHOW);
			//m_pMagWnd->MoveWindow(&rtWnd);
			CRect rtDisplay = m_pUniImage->GetDisplayRect();
			//if (PtInRect(&rtDisplay, point) == TRUE)
			{
				if (m_pMagWnd == NULL)
				{
					m_pMagWnd = new CMagWnd;
					m_pMagWnd->Create(rtWnd, this);
				}
				ptPoint = m_pUniImage->GetPositionOnImage(point);
				m_pMagWnd->SetImage(m_pUniImage);
				m_pMagWnd->CalSourceRect(ptPoint, szMag, 1.5);
				m_pMagWnd->Invalidate(FALSE);
				m_pMagWnd->MoveWindow(&rtWnd);
			}
			ShowCursor(SW_HIDE);
			//::ShowCursor(pBox->m_hCurCursor)
			m_bMag = TRUE;
		}
		break;
	case T_MOUSE_MOVE:
		if (m_pUniImage != NULL)
		{
			if (m_bMag == TRUE)
			{
				if (m_pMagWnd != NULL)
				{
					CRect rtWnd;
					CPoint ptPoint(0, 0), ptImagePoint(0, 0), ptCursor;
					CRect rtDisplay = m_pUniImage->GetDisplayRect();
					CSize szMag(350, 350);
					::GetCursorPos(&ptCursor);
					//::ScreenToClient(GetSafeHwnd(), &ptCursor);
					//rtWnd.left = point.x - szMag.cx / 2;
					//rtWnd.top = point.y - szMag.cy / 2;
					rtWnd.left = ptCursor.x - szMag.cx / 2;
					rtWnd.top = ptCursor.y - szMag.cy / 2;
					rtWnd.right = rtWnd.left + szMag.cx;
					rtWnd.bottom = rtWnd.top + szMag.cy;
					m_nMagMoveCount++;
					// to prevent slow down because of image generation to display.
					int nSkip = m_nMagMoveCount % 3;
					if (nSkip == 0)
					{
						//if (PtInRect(&rtDisplay, point) == TRUE)
						{
							ptPoint = m_pUniImage->GetPositionOnImage(point);
							m_pMagWnd->SetImage(m_pUniImage);
							m_pMagWnd->CalSourceRect(ptPoint, szMag, 1.5);
							m_pMagWnd->Invalidate(FALSE);
							//ScreenToClient(&rtWnd);
							m_pMagWnd->MoveWindow(&rtWnd);
							TRACE(L"rtWnd : %d %d %d %d / Width : %d, Height : %d\n", rtWnd.left, rtWnd.top, rtWnd.right, rtWnd.bottom, rtWnd.Width(), rtWnd.Height());
						}
					}
					if (m_nMagMoveCount > 10000) m_nMagMoveCount = 0;
				}
			}
		}
		break;
	case T_LBTN_UP:
		m_bMag = FALSE;
		if (m_pMagWnd != NULL)
		{
			m_pMagWnd->FreeImage();
			m_pMagWnd->ShowWindow(SW_HIDE);
			m_pMagWnd->DestroyWindow();
			delete m_pMagWnd;
			m_pMagWnd = NULL;
		}
		SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ShowCursor(SW_SHOW);
		ReleaseCapture();
		break;
	default:
		break;
	}
}
void CImageWnd::OnReverse(UINT nFlag, CPoint point, int nMouseAct)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->ReverseImage();
			m_pUniImage->SetUserControl(1);
			Invalidate(FALSE);
		}
		break;
	case T_MOUSE_MOVE:

		break;
	case T_LBTN_UP:

		SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		if (m_pUniImage != NULL)
		{
			if (m_bPrintMode == FALSE)
			{
				CAction act;
				act.m_bReverse = TRUE;

				CRect rtClient;
				GetClientRect(&rtClient);
				act.m_rtClient = rtClient;

				((CSeriesWnd*)GetParent())->ApplySelectAll(m_pUniImage, act);
			}
		}
		break;
	default:
		break;
	}
}
void CImageWnd::OnInverse(UINT nFlag, CPoint point, int nMouseAct)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->InverseImage();
			m_pUniImage->SetUserControl(1);
			Invalidate(FALSE);
		}
		break;
	case T_MOUSE_MOVE:

		break;
	case T_LBTN_UP:

		SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		if (m_pUniImage != NULL)
		{
			if (m_bPrintMode == FALSE)
			{
				CAction act;
				act.m_bInverse = TRUE;

				CRect rtClient;
				GetClientRect(&rtClient);
				act.m_rtClient = rtClient;

				((CSeriesWnd*)GetParent())->ApplySelectAll(m_pUniImage, act);
			}
		}
		break;
	default:
		break;
	}
}


void CImageWnd::OnFlip(UINT nFlag, CPoint point, int nMouseAct)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->FlipImage();
			m_pUniImage->SetUserControl(1);
			Invalidate(FALSE);
		}
		break;
	case T_MOUSE_MOVE:

		break;
	case T_LBTN_UP:

		SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		if (m_pUniImage != NULL)
		{
			if (m_bPrintMode == FALSE)
			{
				CAction act;
				act.m_bFlip = TRUE;

				CRect rtClient;
				GetClientRect(&rtClient);
				act.m_rtClient = rtClient;

				((CSeriesWnd*)GetParent())->ApplySelectAll(m_pUniImage, act);
			}
		}
		break;
	default:
		break;
	}
}
void CImageWnd::OnRotate(UINT nFlag, CPoint point, int nMouseAct)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_fVariationX = 1.0;
			m_pUniImage->m_fVariationY = 1.0;
			m_pUniImage->Rotate90();
			m_pUniImage->SetRecalZoomRect();
			m_pUniImage->SetUserControl(1);
			Invalidate(FALSE);
		}
		break;
	case T_MOUSE_MOVE:

		break;
	case T_LBTN_UP:

		SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		if (m_pUniImage != NULL)
		{
			if (m_bPrintMode == FALSE)
			{
				CAction act;
				act.m_bRotate = TRUE;

				CRect rtClient;
				GetClientRect(&rtClient);
				act.m_rtClient = rtClient;

				((CSeriesWnd*)GetParent())->ApplySelectAll(m_pUniImage, act);
			}
		}
		break;
	default:
		break;
	}
}
void CImageWnd::OnRotateC(UINT nFlag, CPoint point, int nMouseAct)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_fVariationX = 1.0;
			m_pUniImage->m_fVariationY = 1.0;
			m_pUniImage->Rotate90C();
			m_pUniImage->SetRecalZoomRect();
			m_pUniImage->SetUserControl(1);
			Invalidate(FALSE);
		}
		break;
	case T_MOUSE_MOVE:

		break;
	case T_LBTN_UP:

		SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		if (m_pUniImage != NULL)
		{
			if (m_bPrintMode == FALSE)
			{
				CAction act;
				act.m_bRotateC = TRUE;

				CRect rtClient;
				GetClientRect(&rtClient);
				act.m_rtClient = rtClient;

				((CSeriesWnd*)GetParent())->ApplySelectAll(m_pUniImage, act);
			}
		}
		break;
	default:
		break;
	}
}
void CImageWnd::OnWindowLevel(UINT nFlag, CPoint point, int nMouseAct)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	int nDistanceX = 0, nDistanceY = 0;
	float fZoomRate = 0.0;
	double dDistX = 0, dDistY = 0, dDist = 0, dDiff = 0, dZoomRate = 0;
	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			if(m_pUniImage->m_pImageDes != NULL)
				m_pUniImage->WindowLevel(CPoint(0, 0));
		}
		break;
	case T_MOUSE_MOVE:
		m_ptMouseMove = point;
		if (m_bLButtonDown || m_bRButtonDown)
		{
			if (m_pUniImage != NULL)
			{
				if (m_pUniImage->m_pImageDes != NULL)
				{
					m_nMagMoveCount++;
					int nSkip = m_nMagMoveCount % 3; // use same variable with magnification box.
					if (nSkip == 0)
					{
						if (IsCtrlPressed() == TRUE)
						{
							point.x *= 10;
							point.y *= 10;
						}
						else
						{
							point.x *= 4;
							point.y *= 4;
						}

						if (m_pUniImage->m_nOriWidth > 1000 || m_pUniImage->m_nOriHeight > 1000)
							m_pUniImage->WindowLevelSpeed(point);
						else
							m_pUniImage->WindowLevel(point);

						Invalidate(FALSE);
					}
					if (m_nMagMoveCount > 10000) m_nMagMoveCount = 0;

					m_pUniImage->SetUserControl(1);
				}
			}
		}
		break;
	case T_LBTN_UP:
		if (m_pUniImage != NULL)
		{
			if (m_pUniImage->m_pImageDes != NULL)
			{
				if (IsCtrlPressed() == TRUE)
				{
					point.x *= 10;
					point.y *= 10;
				}
				else
				{
					point.x *= 4;
					point.y *= 4;
				}
				m_pUniImage->WindowLevel(point);
				if (m_bPrintMode == FALSE)
				{
					CAction act;
					act.m_bWindowWL = TRUE;
					act.m_nWWidth = m_pUniImage->m_nWWidth;
					act.m_nWLevel = m_pUniImage->m_nWLevel;

					CRect rtClient;
					GetClientRect(&rtClient);
					act.m_rtClient = rtClient;

					((CSeriesWnd*)GetParent())->ApplySelectAll(m_pUniImage, act);
				}
				Invalidate(FALSE);
			}
		}
		SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		break;
	default:
		break;
	}
}

BOOL CImageWnd::SetUniImagePointer(CUniImage* pUniImage)
{
	if (pUniImage != NULL)
	{
		EnterCriticalSection(&m_critDraw);
		m_pUniImage = pUniImage;
		m_pUniImage->m_AnnotManager.m_pParentWnd = this;
//		CreatePlayCtrlWnd();
		LeaveCriticalSection(&m_critDraw);
	}
	else
	{
		m_pUniImage = NULL;
		return FALSE;
	}
	return TRUE;
}; // only refer. do not keep the image.

void CImageWnd::OnMeasure(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.SetDrawCommand(IDT_MEASURE);
			m_pUniImage->m_AnnotManager.OnLButtonDown(nFlag, point, pDC);
		}
		break;
	case T_MOUSE_MOVE:
		m_ptMouseMove = point;
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnMouseMove(nFlag, point, pDC);
		}
		//Invalidate(FALSE);
		break;
	case T_LBTN_UP:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonUp(nFlag, point, pDC);
			m_pUniImage->SetUserControl(1);
		}
		//SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		break;
	case T_LBTN_DB_CLICK:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonDblClk(nFlag, point, pDC);
		}
		break;
	default:
		break;
	}
}

BOOL CImageWnd::DeleteAnnotation()
{
	if (m_pUniImage != NULL)
	{
		if (m_pUniImage->DeleteAnnotation() == FALSE)
			return FALSE;

		Invalidate(FALSE);
	}
	return TRUE;
}

void CImageWnd::OnArrow(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.SetDrawCommand(IDT_ARROW);
			m_pUniImage->m_AnnotManager.OnLButtonDown(nFlag, point, pDC);
		}
		break;
	case T_MOUSE_MOVE:
		m_ptMouseMove = point;
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnMouseMove(nFlag, point, pDC);
		}
		//Invalidate(FALSE);
		break;
	case T_LBTN_UP:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonUp(nFlag, point, pDC);
			m_pUniImage->SetUserControl(1);
		}
		//SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		break;
	case T_LBTN_DB_CLICK:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonDblClk(nFlag, point, pDC);
		}
		break;
	default:
		break;
	}
}

void CImageWnd::OnAngle(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.SetDrawCommand(IDT_ANGLE);
			m_pUniImage->m_AnnotManager.OnLButtonDown(nFlag, point, pDC);
		}
		break;
	case T_MOUSE_MOVE:
		m_ptMouseMove = point;
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnMouseMove(nFlag, point, pDC);
		}
		//Invalidate(FALSE);
		break;
	case T_LBTN_UP:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonUp(nFlag, point, pDC);
			m_pUniImage->SetUserControl(1);
		}
		//SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		break;
	case T_LBTN_DB_CLICK:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonDblClk(nFlag, point, pDC);
		}
		break;
	default:
		break;
	}
}

void CImageWnd::OnOvalRoi(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			int nToolType = pBox->m_nToolType;

			if (nToolType == IDT_OVAL_ROI)
				m_pUniImage->m_AnnotManager.SetDrawCommand(IDT_OVAL_ROI);
			else
				m_pUniImage->m_AnnotManager.SetDrawCommand(IDT_OVAL_SHUTTER);

			m_pUniImage->m_AnnotManager.OnLButtonDown(nFlag, point, pDC);
		}
		break;
	case T_MOUSE_MOVE:
		m_ptMouseMove = point;
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnMouseMove(nFlag, point, pDC);
		}
		//Invalidate(FALSE);
		break;
	case T_LBTN_UP:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonUp(nFlag, point, pDC);
			m_pUniImage->SetUserControl(1);
		}
		//SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		break;
	case T_LBTN_DB_CLICK:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonDblClk(nFlag, point, pDC);
		}
		break;
	default:
		break;
	}
}
void CImageWnd::OnRectangleRoi(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			int nToolType = pBox->m_nToolType;

			if (nToolType == IDT_RECTANGLE_ROI)
				m_pUniImage->m_AnnotManager.SetDrawCommand(IDT_RECTANGLE_ROI);
			else
				m_pUniImage->m_AnnotManager.SetDrawCommand(IDT_RECTANGLE_SHUTTER);

			m_pUniImage->m_AnnotManager.OnLButtonDown(nFlag, point, pDC);
		}
		break;
	case T_MOUSE_MOVE:
		m_ptMouseMove = point;
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnMouseMove(nFlag, point, pDC);
		}
		//Invalidate(FALSE);
		break;
	case T_LBTN_UP:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonUp(nFlag, point, pDC);
			m_pUniImage->SetUserControl(1);
		}
		//SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		break;
	case T_LBTN_DB_CLICK:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonDblClk(nFlag, point, pDC);
		}
		break;
	default:
		break;
	}
}
void CImageWnd::OnCrop(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			int nToolType = pBox->m_nToolType;

			if (nToolType == IDT_CROP)
				m_pUniImage->m_AnnotManager.SetDrawCommand(IDT_CROP);

			m_pUniImage->m_AnnotManager.OnLButtonDown(nFlag, point, pDC);
		}
		break;
	case T_MOUSE_MOVE:
		m_ptMouseMove = point;
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnMouseMove(nFlag, point, pDC);
		}
		//Invalidate(FALSE);
		break;
	case T_LBTN_UP:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonUp(nFlag, point, pDC);
			m_pUniImage->SetUserControl(1);
		}
		//SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		break;
	case T_LBTN_DB_CLICK:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonDblClk(nFlag, point, pDC);
		}
		break;
	default:
		break;
	}
}

void CImageWnd::OnFreeRoi(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			int nToolType = pBox->m_nToolType;

			if (nToolType == IDT_FREE_ROI)
				m_pUniImage->m_AnnotManager.SetDrawCommand(IDT_FREE_ROI);
			else
				m_pUniImage->m_AnnotManager.SetDrawCommand(IDT_FREE_SHUTTER);

			m_pUniImage->m_AnnotManager.OnLButtonDown(nFlag, point, pDC);
		}
		break;
	case T_MOUSE_MOVE:
		m_ptMouseMove = point;
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnMouseMove(nFlag, point, pDC);
		}
		//Invalidate(FALSE);
		break;
	case T_LBTN_UP:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonUp(nFlag, point, pDC);
			m_pUniImage->SetUserControl(1);
		}
		//SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		break;
	case T_LBTN_DB_CLICK:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonDblClk(nFlag, point, pDC);
		}
		break;
	default:
		break;
	}
}

void CImageWnd::OnText(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			int nToolType = pBox->m_nToolType;

			m_pUniImage->m_AnnotManager.SetDrawCommand(IDT_TEXT);

			m_pUniImage->m_AnnotManager.OnLButtonDown(nFlag, point, pDC);
		}
		break;
	case T_MOUSE_MOVE:
		m_ptMouseMove = point;
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnMouseMove(nFlag, point, pDC);
		}
		//Invalidate(FALSE);
		break;
	case T_LBTN_UP:
		if (m_pUniImage != NULL)
		{
			((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->PostMessage(WM_KEYDOWN, VK_ESCAPE);
			m_pUniImage->m_AnnotManager.OnLButtonUp(nFlag, point, pDC);
			m_pUniImage->SetUserControl(1);
		}
		//SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		break;
	case T_LBTN_DB_CLICK:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonDblClk(nFlag, point, pDC);
		}
		break;
	default:
		break;
	}
}

void CImageWnd::OnMarking(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			int nToolType = pBox->m_nToolType;

			m_pUniImage->m_AnnotManager.SetDrawCommand(IDT_MARKING);

			m_pUniImage->m_AnnotManager.OnLButtonDown(nFlag, point, pDC);
		}
		break;
	case T_MOUSE_MOVE:
		m_ptMouseMove = point;
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnMouseMove(nFlag, point, pDC);
		}
		break;
	case T_LBTN_UP:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonUp(nFlag, point, pDC);
			m_pUniImage->SetUserControl(1);
		}
		m_bToolIn = FALSE;
		ReleaseCapture();
		break;
	case T_LBTN_DB_CLICK:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_AnnotManager.OnLButtonDblClk(nFlag, point, pDC);
		}
		break;
	default:
		break;
	}
}

void CImageWnd::OnKeyImage(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			m_pUniImage->m_pObjectContent->m_nKeyMark = !(m_pUniImage->m_pObjectContent->m_nKeyMark);
			m_pUniImage->SetUserControl(1);
			Invalidate(FALSE);
		}
		break;
	case T_MOUSE_MOVE:
		m_ptMouseMove = point;
		if (m_pUniImage != NULL)
		{
		}
		break;
	case T_LBTN_UP:
		if (m_pUniImage != NULL)
		{
		}
		m_bToolIn = FALSE;
		ReleaseCapture();
		break;
	case T_LBTN_DB_CLICK:
		if (m_pUniImage != NULL)
		{
		}
		break;
	default:
		break;
	}
}

void CImageWnd::OnPixelSpout(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL)
		{
			m_bPixelSpout = TRUE;
			CRect rtInvalid;
			GetClientRect(&rtInvalid);
			rtInvalid.left = rtInvalid.left + 50;
			rtInvalid.right = rtInvalid.right - 50;
			rtInvalid.top = 10;
			rtInvalid.bottom = 70;
			CString str = m_pUniImage->GetPixelData(point);
			if (str.GetLength() > 0)
			{
				CString strModality = ((CStudyWnd*)((CSeriesWnd*)GetParent())->GetParent())->m_pStudy->GetStudyContent(MODALITY);
				if (strModality == _T("CT"))
				{
					m_strPixelData = _T("Hounsfield Unit: ") + str;
				}
				else
				{
					m_strPixelData = _T("Pixel Value: ") + str;
				}
			}
			InvalidateRect(&rtInvalid, FALSE);
		}
		break;
	case T_MOUSE_MOVE:
		m_ptMouseMove = point;
		if (m_pUniImage != NULL)
		{
			CRect rtInvalid;
			GetClientRect(&rtInvalid);
			rtInvalid.left = rtInvalid.left + 50;
			rtInvalid.right = rtInvalid.right - 50;
			rtInvalid.top = 10;
			rtInvalid.bottom = 70;
			CString str = m_pUniImage->GetPixelData(point);
			if (str.GetLength() > 0)
			{
				CStudy* pStudy = NULL;
				pStudy = ((CStudyWnd*)((CSeriesWnd*)GetParent())->GetParent())->m_pStudy;
				if (pStudy != NULL)
				{
					CString strModality = pStudy->GetStudyContent(MODALITY);
					if (strModality == _T("CT"))
					{
						m_strPixelData = _T("Hounsfield Unit: ") + str;
					}
					else
					{
						m_strPixelData = _T("Pixel Value: ") + str;
					}
				}
			}
			InvalidateRect(&rtInvalid, FALSE);
		}
		break;
	case T_LBTN_UP:
		if (m_pUniImage != NULL)
		{
			// true means that the copyed dcm pointer exist and need to delete
			m_strPixelData = m_pUniImage->GetPixelData(point, TRUE);
			m_bPixelSpout = FALSE;
			Invalidate(FALSE);
		}
		m_bToolIn = FALSE;
		ReleaseCapture();
		break;
	case T_LBTN_DB_CLICK:
		if (m_pUniImage != NULL)
		{
		}
		break;
	default:
		break;
	}
}

void CImageWnd::OnCalibration(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();

	//switch (nMouseAct)
	//{
	//case T_LBTN_DOWN:
	//	if (m_pUniImage != NULL)
	//	{
	//		m_pUniImage->m_AnnotManager.SetDrawCommand(IDT_CALIBRATION);
	//		m_pUniImage->m_AnnotManager.OnLButtonDown(nFlag, point, pDC);
	//	}
	//	break;
	//case T_MOUSE_MOVE:
	//	m_ptMouseMove = point;
	//	if (m_pUniImage != NULL)
	//	{
	//		m_pUniImage->m_AnnotManager.OnMouseMove(nFlag, point, pDC);
	//	}
	//	//Invalidate(FALSE);
	//	break;
	//case T_LBTN_UP:
	//	if (m_pUniImage != NULL)
	//	{
	//		m_pUniImage->m_AnnotManager.OnLButtonUp(nFlag, point, pDC);
	//		m_pUniImage->SetUserControl(1);
	//	}
	//	//SetCursor(pBox->GetOldCursor());
	//	m_bToolIn = FALSE;
	//	ReleaseCapture();
	//	break;
	//case T_LBTN_DB_CLICK:
	//	if (m_pUniImage != NULL)
	//	{
	//		m_pUniImage->m_AnnotManager.OnLButtonDblClk(nFlag, point, pDC);
	//	}
	//	break;
	//default:
	//	break;
	//}
}


void CImageWnd::OnInfo(UINT nFlag, CPoint point, int nMouseAct, CClientDC* pDC)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	switch (nMouseAct)
	{
	case T_LBTN_DOWN:
		if (m_pUniImage != NULL && m_pUniImage->m_pImageDes != NULL && m_pUniImage->m_pImageDes->ibuff != NULL)
		{
			CString strFile, strExe, strCall;
			if (m_pUniImage->m_pObjectContent != NULL)
			{
				strFile = m_pUniImage->m_pObjectContent->m_strFullPath + m_pUniImage->m_pObjectContent->m_strFilename;
				strExe = ((CKerberosApp*)AfxGetApp())->GetCurrentDirectory() + L"UniDcmInfo.exe";
				strCall = strExe + L" " + strFile;

				STARTUPINFO si;
				PROCESS_INFORMATION pi;
				memset(&pi, 0, sizeof(pi));
				memset(&si, 0, sizeof(si));
				// create child process.
				if (!CreateProcess(NULL, strCall.GetBuffer(0), NULL, NULL, TRUE, 0, NULL, NULL, &si, &pi))
				{
					int a = 0;
				}
				Sleep(1000);
				SetCursor(pBox->GetCurCursor());
				//SetCursor(LoadCursor(NULL, IDC_HELP));
				//SetCursor(pBox->GetOldCursor());
				m_bToolIn = FALSE;
				ReleaseCapture();
			}

		}
		break;
	case T_MOUSE_MOVE:

		break;
	case T_LBTN_UP:
		SetCursor(pBox->GetCurCursor());
		//SetCursor(LoadCursor(NULL, IDC_HELP));
		//SetCursor(pBox->GetOldCursor());
		m_bToolIn = FALSE;
		ReleaseCapture();
		break;
	case T_LBTN_DB_CLICK:

		break;
	default:
		break;
	}
}

BOOL CImageWnd::SetPixelSpacing(float fPixelSpacingX, float fPixelSpacingY)
{
	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	CStudy* pStudy = ((CStudyWnd*)((CSeriesWnd*)GetParent())->GetParent())->m_pStudy;
	if (pStudy != NULL)
	{
		pStudy->SetPixelSpacing(fPixelSpacingX, fPixelSpacingY);
	}

	return TRUE;
}

void CImageWnd::SetScoutInfo()
{
	//if (m_bPrintMode == FALSE)
	//{
	//	((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->SetSelectedImage(m_pUniImage);

	//	CSeries* pSeries = ((CSeriesWnd*)GetParent())->m_pSeries;

	//	if (pSeries != NULL)
	//		((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->SetSelectedSeries(pSeries);
	//}
}

void CImageWnd::CalPlayCtrlRect(CRect rtClient)
{
	int nWidth = 0, nHeight = 20;
	nWidth = rtClient.Width() / 2;
	//nWidth = m_pUniImage->m_rtDisplay.Width();
	//nWidth = m_pUniImage->m_pImageDes->endx;
	m_rtPlayCtrlWnd.left = (rtClient.Width() - nWidth) / 2;
	m_rtPlayCtrlWnd.right = m_rtPlayCtrlWnd.left + nWidth;
	m_rtPlayCtrlWnd.top = rtClient.top + 2;
	m_rtPlayCtrlWnd.bottom = nHeight + 2;
}

void CImageWnd::CreateBitmapForDICOMPrint(CString strFilePath, int nIndex, BOOL bDrawAnnot, BOOL bDrawInfo)
{
	CClientDC dc(this);
	CRect rtClient;
	GetClientRect(&rtClient);

	CPrintSeriesWnd* pSeriesWnd = (CPrintSeriesWnd*)GetParent();
	//CSeriesWnd* pSeriesWnd = (CSeriesWnd*)GetParent();

	if (pSeriesWnd->GetAllInvalidate() == FALSE)
	{
		if (m_pUniImage != NULL)
		{
			DrawImageForDicomPrint(&dc, rtClient, strFilePath, nIndex, bDrawAnnot, bDrawInfo);
		}
		else
		{
			CBrush brush, *poldbrush = NULL;
			if (m_bPrintMode == FALSE)
			{
				brush.CreateSolidBrush(RGB(0, 0, 0));
			}
			else
			{
				brush.CreateSolidBrush(RGB(255, 255, 255));
			}
			poldbrush = dc.SelectObject(&brush);
			dc.Rectangle(&rtClient);
			dc.SelectObject(poldbrush);
			DrawEdge((CPaintDC*)&dc, rtClient, m_bDrawEdge);
		}
	}
}
/*
PBITMAPINFO CreateBitmapInfoStruct(HBITMAP hBmp)
{
BITMAP bmp;
WORD cClrBits;
static PBITMAPINFO pbmi = { 0 };
if (!GetObject(hBmp, sizeof(BITMAP), (LPSTR)&bmp))
return NULL;
cClrBits = (WORD)(bmp.bmPlanes * bmp.bmBitsPixel);
if (cClrBits == 1) cClrBits = 1;
else if (cClrBits <= 4) cClrBits = 4;
else if (cClrBits <= 8) cClrBits = 8;
else if (cClrBits <= 16) cClrBits = 16;
else if (cClrBits <= 24) cClrBits = 24;
else cClrBits = 32;

if (cClrBits != 24)
{
pbmi = (PBITMAPINFO)LocalAlloc(LPTR, sizeof(BITMAPINFOHEADER) + sizeof(RGBQUAD) * (1 << cClrBits));
}
else
{
pbmi = (PBITMAPINFO)LocalAlloc(LPTR, sizeof(BITMAPINFOHEADER));
}
pbmi->bmiHeader.biSize = sizeof(BITMAPINFOHEADER);
pbmi->bmiHeader.biWidth = bmp.bmWidth;
pbmi->bmiHeader.biHeight = bmp.bmHeight;
pbmi->bmiHeader.biPlanes = bmp.bmPlanes;
pbmi->bmiHeader.biBitCount = bmp.bmBitsPixel;
if (cClrBits < 24)
pbmi->bmiHeader.biClrUsed = (1 << cClrBits);
pbmi->bmiHeader.biCompression = BI_RGB;
pbmi->bmiHeader.biSizeImage = ((pbmi->bmiHeader.biWidth * cClrBits + 31) & ~31) ⁄ 8 * pbmi->bmiHeader.biHeight;
pbmi->bmiHeader.biClrImportant = 0;
return pbmi;
}
*/


void CImageWnd::DrawImageForDicomPrint(CClientDC* pDC, CRect rtClient, CString strFilePath, int nIndex, BOOL bDrawAnnot, BOOL bDrawInfo)
{
	CDC memDC;
	CRect rtMemBitmap, rtDisplay, rtImageClient, rtWnd;
	CBitmap memBitmap, *poldBitmap, memBitmap2, *poldBitmap2;

	if (m_pUniImage != NULL && m_pUniImage->m_pImageDes != NULL)
	{
		rtImageClient = rtClient;
		rtDisplay = m_pUniImage->CalDisplayRect(rtImageClient);

		memDC.CreateCompatibleDC(pDC);
		memBitmap.CreateCompatibleBitmap(pDC, rtClient.Width(), rtClient.Height());
		poldBitmap = memDC.SelectObject(&memBitmap);

		CBrush blackBrush(RGB(0, 0, 0)), *pOldBrush = NULL;
		pOldBrush = memDC.SelectObject(&blackBrush);
		memDC.Rectangle(&rtClient);

		SetStretchBltMode(memDC.GetSafeHdc(), HALFTONE);
		SetBrushOrgEx(memDC.GetSafeHdc(), 0, 0, NULL);

		StretchDIBits(
			memDC.GetSafeHdc(),
			rtDisplay.left,
			rtDisplay.top,
			rtDisplay.Width(), //m_pUniImage->GetImageDes()->endx,
			rtDisplay.Height(), //m_pUniImage->GetImageDes()->endy,
			0,
			0,
			m_pUniImage->GetImageDes()->endx,
			m_pUniImage->GetImageDes()->endy,
			m_pUniImage->GetImageDes()->ibuff,
			(BITMAPINFO*)m_pUniImage->GetImageDes()->bmh,
			DIB_RGB_COLORS, SRCCOPY); //DIB_PAL_COLORS, DIB_RGB_COLORS

									  /* StretchDIBits Arguments
									  2: XDest [in] The x-coordinate, in logical units, of the upper-left corner of the destination rectangle.
									  3: YDest [in] The y-coordinate, in logical units, of the upper-left corner of the destination rectangle.
									  4: nDestWidth [in] The width, in logical units, of the destination rectangle.
									  5: nDestHeight [in] The height, in logical units, of the destination rectangle.
									  6: XSrc [in] The x-coordinate, in pixels, of the source rectangle in the image.
									  7: YSrc [in] The y-coordinate, in pixels, of the source rectangle in the image.
									  8: nSrcWidth [in] The width, in pixels, of the source rectangle in the image.

									  9: nSrcHeight [in] The height, in pixels, of the source rectangle in the image.
									  */
									  //DrawEdge((CPaintDC*)&memDC, rtClient, m_bDrawEdge);
									  //DrawMouseLeave((CPaintDC*)&memDC, rtClient, m_bMouseLeave);
		if (m_pUniImage->m_bSelected == TRUE)
		{
			//	DrawMouseSelected((CPaintDC*)&memDC, rtClient, TRUE);
		}
		else
		{
			//	DrawEdge((CPaintDC*)&memDC, rtClient, m_bDrawEdge);
		}
		if (m_bPrintMode == FALSE)
		{
			//if (((CSeriesWnd*)GetParent())->DemographicGetCheck() > 0)
			{
				//m_pUniImage->m_AnnotManager.DrawAll((CPaintDC*)&memDC, rtClient, rtDisplay);
				m_pUniImage->m_AnnotManager.DrawAllDicomPrint((CPaintDC*)&memDC, rtClient, rtDisplay, bDrawAnnot, bDrawInfo);
			}
			//else
			{
				//	m_pUniImage->m_AnnotManager.DrawAll((CPaintDC*)&memDC, rtClient, rtDisplay, FALSE);
			}
		}
		//else
		//	m_pUniImage->m_AnnotManager.DrawAllPrintScreen((CPaintDC*)&memDC, rtClient, rtDisplay);

		//		DrawSelecting((CPaintDC*)&memDC, rtClient, m_bMouseIn);

		//		DrawKeyImage((CPaintDC*)&memDC, rtClient);

		//		DrawPixelData((CPaintDC*)&memDC, rtClient);

		pDC->BitBlt(
			rtClient.left, //0, //rtDisplay.left, 
			rtClient.top,  //0, //rtDisplay.top, 
			rtClient.Width(), //rtDisplay.Width(), 
			rtClient.Height(), //rtDisplay.Height(), 
			&memDC,
			0,
			0,
			SRCCOPY);

		/* BitBlt Arguments
		1: x, Specifies the logical x-coordinate of the upper-left corner of the destination rectangle.
		2: y, Specifies the logical y-coordinate of the upper-left corner of the destination rectangle.
		3: nWidth, Specifies the width (in logical units) of the destination rectangle and source bitmap.
		4: nHeight, Specifies the height (in logical units) of the destination rectangle and source bitmap.
		5: pSrcDC, Pointer to a CDC object that identifies the device context from which the bitmap will be copied. It must be NULL if dwRop specifies a raster operation that does not include a source.
		6: x Src, Specifies the logical x-coordinate of the upper-left corner of the source bitmap.
		7: y Src, Specifies the logical y-coordinate of the upper-left corner of the source bitmap.
		*/
		//m_pUniImage->m_AnnotManager.DrawAll((CPaintDC*)&memDC);
		// Writing bmp file from cbitmap.
		// get general information

		// get hbitmap
		//		HBITMAP hBitmap;
		//		hBitmap = (HBITMAP)memBitmap.Detach();

		//BITMAPINFO* pih = NULL;
		unsigned char* pByte = NULL;

		BITMAPFILEHEADER fh;
		BITMAPINFOHEADER ih;
		BITMAP bit;
		BITMAPINFO *pih;
		int PalSize = 0;
		HDC hdc;

		hdc = memDC.GetSafeHdc();
		memBitmap.GetBitmap(&bit);

		ih.biSize = sizeof(BITMAPINFOHEADER);
		ih.biWidth = bit.bmWidth;
		ih.biHeight = bit.bmHeight;
		ih.biPlanes = 1;
		ih.biBitCount = bit.bmPlanes * bit.bmBitsPixel;
		if (ih.biBitCount > 8) ih.biBitCount = 24;
		ih.biCompression = BI_RGB;
		ih.biSizeImage = 0;
		ih.biXPelsPerMeter = 0;
		ih.biYPelsPerMeter = 0;
		ih.biClrUsed = 0;
		ih.biClrImportant = 0;

		PalSize = (ih.biBitCount == 24 ? 0 : 1 << ih.biBitCount) * sizeof(RGBQUAD);
		//pih = (BITMAPINFO*)malloc(ih.biSize + PalSize);
		pih = (BITMAPINFO*) new BYTE[ih.biSize + PalSize];
		pih->bmiHeader = ih;

		HBITMAP hbit = (HBITMAP)memBitmap.Detach();
		GetDIBits(hdc, hbit, 0, bit.bmHeight, NULL, pih, DIB_RGB_COLORS);
		ih = pih->bmiHeader;

		if (ih.biSizeImage == 0)
		{
			ih.biSizeImage = ((((ih.biWidth * ih.biBitCount) + 31) & ~31) >> 3) * ih.biHeight;
		}
		int nSize = ih.biSize + PalSize + ih.biSizeImage;
		//pih = (BITMAPINFO*)realloc(pih, nSize);
		delete[] pih;
		pih = (BITMAPINFO*) new BYTE[nSize];
		pih->bmiHeader = ih;
		if (GetDIBits(hdc, hbit, 0, bit.bmHeight, (PBYTE)pih + ih.biSize + PalSize, pih, DIB_RGB_COLORS) == 0)
		{
			//return FALSE;
		}
		else
		{
			pByte = (unsigned char*)pih + ih.biSize + PalSize;
		}


		//if (GetDIBImagePointer(memBitmap, memDC, pih, pByte) == TRUE)
		if (pByte != NULL)
		{
			//CImage image;
			//image.Attach(hBitmap);
			CString strTemp;
			strTemp.Format(L"%s\\P%03d_%s.jpg", strFilePath, nIndex, m_pUniImage->m_pObjectContent->m_strSOPInstanceUID);
			//strFilePath = strFilePath + L"\\" + m_pUniImage->m_pObjectContent->m_strSOPInstanceUID + L".jpg";
			strFilePath = strTemp;
			//image.Save(strFilePath);
			//image.Create(nWidth, nHeight, nBytes * 8);

			imgdes idsPrint, idsGrayPrint;
			idsPrint.ibuff = NULL;
			idsPrint.palette = NULL;
			idsPrint.bmh = NULL;
			idsPrint.buffwidth = 0;
			idsPrint.hBitmap = NULL;
			idsPrint.colors = 0;
			idsPrint.endx = 0;
			idsPrint.endy = 0;
			idsPrint.imgtype = 0;

			if (pih != NULL && pByte != NULL)
			{
				int rcode, rows = 0, cols = 0;
				rcode = allocimage(&idsPrint, pih->bmiHeader.biWidth, pih->bmiHeader.biHeight, pih->bmiHeader.biBitCount);
				if (rcode == NO_ERROR)
				{
					idsPrint.ibuff = pByte;
				}
				rows = idsPrint.endy - idsPrint.sty + 1;
				cols = idsPrint.endx - idsPrint.stx + 1;
				rcode = allocimage(&idsGrayPrint, cols, rows, 8);
				if (rcode == NO_ERROR)
				{
					if (idsPrint.bmh->biBitCount == 1) {
						/* Convert a 1-bit image to an 8-bit image */
						rcode = convert1bitto8bit(&idsPrint, &idsGrayPrint);
						if (rcode != NO_ERROR);
						//	puts("\nError in converting 1-bit image");
					}
					else { /* Image is 8- or 24-bits per pixel */
						   /* Convert color 8- or 24-bit image to 8-bit grayscale */
						rcode = colortogray(&idsPrint, &idsGrayPrint);
						if (rcode != NO_ERROR);
						//	puts("\nError in creating gray image");
					}
				}
				//savebmpW(strFilePath.GetBuffer(0), &idsPrint, 0);
				if (savejpg(strFilePath.GetBuffer(0), &idsGrayPrint, 100) == NO_ERROR)
				{
					CString strFileDcmPath;
					strFileDcmPath = strFilePath.Left(strFilePath.ReverseFind(L'.') + 1);
					strFileDcmPath += L"dcm";
					m_pImageToDcm->startConversion(strFilePath, strFileDcmPath, m_pUniImage->m_pObjectContent->m_strFullPath + m_pUniImage->m_pObjectContent->m_strFilename, L"JPEG");
				}
				freeimage(&idsPrint);
				freeimage(&idsGrayPrint);
				delete[] pih;
			}
		}


		///////////////////////////////////

		memDC.SelectObject(poldBitmap);
		memDC.SelectObject(pOldBrush);
		memDC.DeleteDC();

		//image.Destroy();
	}
}
BOOL CImageWnd::GetDIBImagePointer(CBitmap &Bitmap, CDC& dc, BITMAPINFO* pih, unsigned char* pByte)
{
	BITMAPFILEHEADER fh;
	BITMAPINFOHEADER ih;
	BITMAP bit;
	//BITMAPINFO *pih;
	int PalSize = 0;
	HDC hdc;

	hdc = dc.GetSafeHdc();
	Bitmap.GetBitmap(&bit);

	ih.biSize = sizeof(BITMAPINFOHEADER);
	ih.biWidth = bit.bmWidth;
	ih.biHeight = bit.bmHeight;
	ih.biPlanes = 1;
	ih.biBitCount = bit.bmPlanes * bit.bmBitsPixel;
	if (ih.biBitCount > 8) ih.biBitCount = 24;
	ih.biCompression = BI_RGB;
	ih.biSizeImage = 0;
	ih.biXPelsPerMeter = 0;
	ih.biYPelsPerMeter = 0;
	ih.biClrUsed = 0;
	ih.biClrImportant = 0;

	PalSize = (ih.biBitCount == 24 ? 0 : 1 << ih.biBitCount) * sizeof(RGBQUAD);
	//pih = (BITMAPINFO*)malloc(ih.biSize + PalSize);
	pih = (BITMAPINFO*) new BYTE[ih.biSize + PalSize];
	pih->bmiHeader = ih;

	HBITMAP hbit = (HBITMAP)Bitmap.Detach();
	GetDIBits(hdc, hbit, 0, bit.bmHeight, NULL, pih, DIB_RGB_COLORS);
	ih = pih->bmiHeader;

	if (ih.biSizeImage == 0)
	{
		ih.biSizeImage = ((((ih.biWidth * ih.biBitCount) + 31) & ~31) >> 3) * ih.biHeight;
	}
	int nSize = ih.biSize + PalSize + ih.biSizeImage;
	//pih = (BITMAPINFO*)realloc(pih, nSize);
	delete[] pih;
	pih = (BITMAPINFO*) new BYTE[nSize];
	pih->bmiHeader = ih;
	if (GetDIBits(hdc, hbit, 0, bit.bmHeight, (PBYTE)pih + ih.biSize + PalSize, pih, DIB_RGB_COLORS) == 0)
	{
		return FALSE;
	}
	else
	{
		pByte = (unsigned char*)pih + ih.biSize + PalSize;
		return TRUE;
	}

}

void CImageWnd::CalCropBtnLoc(CRect rtClient)
{
	m_rtBtnCrop;
	m_rtBtnCropCancel;
	
	int nCenterX = 0, nGapCenter = 20, nBtnWidth = 150, nBtnHeight = 50;
	nCenterX = rtClient.Width() / 2;

	m_rtBtnCrop.SetRect(nCenterX - nBtnWidth - nGapCenter, rtClient.bottom - nGapCenter - nBtnHeight, nCenterX - nGapCenter, rtClient.bottom - nGapCenter);
	m_rtBtnCropCancel.SetRect(nCenterX + nGapCenter, rtClient.bottom - nGapCenter - nBtnHeight, nCenterX + nGapCenter + nBtnWidth, rtClient.bottom - nGapCenter);
}

void CImageWnd::CreateCropBtn()
{
	CRect rtClient;
	GetClientRect(rtClient);
	CalCropBtnLoc(rtClient);

	m_UniBtnFac.SetParentWnd(this);
	CUniButton* pBtn = NULL;
	m_UniBtnFac.RegisterEventHandler((UniBtnNotify)CImageWnd::CallbackNotify);

	if (m_pBtnCrop == NULL)
	{
		pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(1, CRect(0, 0, 0, 0), L"CROP", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
		if (pBtn != NULL) m_pBtnCrop = pBtn;
	}

	if (m_pBtnCropCancel == NULL)
	{
		pBtn = (CUniButton*)m_UniBtnFac.CreateBtn(1, CRect(0, 0, 0, 0), L"CANCEL", L"Tahoma", 20.0, DEFAULT_TAB_OUTLINE_COL, DEFAULT_TAB_OUTLINE_COL, DEFAULT_BK_COL, DEFAULT_BK_SELECT);
		if (pBtn != NULL) 	m_pBtnCropCancel = pBtn;
	}
	if (m_pBtnCrop != NULL)
	{
		m_pBtnCrop->MoveWindow(m_rtBtnCrop);
	}
	if (m_pBtnCropCancel != NULL)
	{
		m_pBtnCropCancel->MoveWindow(m_rtBtnCropCancel);
	}
}

void CImageWnd::DestoryCropBtn()
{
	if (m_pBtnCrop != NULL)
	{
		m_rtBtnCrop = CRect(0, 0, 0, 0);

		m_pBtnCrop->ShowWindow(SW_HIDE);
		m_pBtnCrop->MoveWindow(m_rtBtnCrop);
		m_pBtnCrop->DestroyWindow();
		delete m_pBtnCrop;
		m_pBtnCrop = NULL;
	}
	if (m_pBtnCropCancel != NULL)
	{
		m_rtBtnCropCancel = CRect(0, 0, 0, 0);
		m_pBtnCropCancel->ShowWindow(SW_HIDE);
		m_pBtnCropCancel->MoveWindow(m_rtBtnCropCancel);
		m_pBtnCropCancel->DestroyWindow();
		delete m_pBtnCropCancel;
		m_pBtnCropCancel = NULL;
	}
}

void CImageWnd::SetCropRect(CRect rtCrop)
{
	//m_pUniImage->m_AnnotManager.SetDrawCommand(IDT_CROP);
	CPoint ptStart(0, 0), ptEnd(0, 0);
	CACrop* pCrop = NULL;

	if (m_pUniImage->m_AnnotManager.CheckCropExist() == TRUE) return;

	pCrop = static_cast<CACrop*>(m_pUniImage->m_AnnotManager.CreateObject(IDT_CROP));

	pCrop->SetCoordinateMsg(m_pUniImage->m_AnnotManager.m_CoordMsg);

	ptStart = CPoint(rtCrop.left, rtCrop.top);
	ptEnd = CPoint(rtCrop.right, rtCrop.bottom);

	pCrop->SetPointStart(ptStart);
	pCrop->SetPointEnd(ptEnd);

	pCrop->m_ptRealStart = pCrop->RewindCoordinate(ptStart);
	pCrop->m_ptRealEnd = pCrop->RewindCoordinate(ptEnd);

	pCrop->m_bSelect = TRUE;

	m_pUniImage->m_AnnotManager.m_Annotation.AddTail(pCrop);

	pCrop->KeepOldPoint();
	pCrop->SetDrawGripRect(TRUE);
}

CRect  CImageWnd::RegularCrop()
{
	CRect rtClient, rtReturn;
	GetClientRect(rtClient);

	CreateCropBtn();
	if (m_pUniImage != NULL)
	{
		m_pUniImage->SetCrop(TRUE);
		m_pUniImage->m_bCropType = 0;
		Fit(rtClient);

		m_pUniImage->ApplyImageManipulation();

		// Refresh m_pDSet
		m_pUniImage->RefreshDataset();
		// Refrest m_pDcmImage
		m_pUniImage->RefreshImage();

		m_pUniImage->GetWinDIBfromDSet(m_pUniImage->m_pDSet, m_pUniImage->m_nOriWidth, m_pUniImage->m_nOriHeight, 0, 24);
		
		m_pUniImage->m_RotateAngle.SetAngle(0);
		m_pUniImage->m_bFlip = FALSE;
		m_pUniImage->m_bReverse = FALSE;
		//m_pUniImage->DeleteAnnotationType(IDT_MARKING);
		
		m_pUniImage->CalDisplayRect(rtClient);

		if (m_pUniImage->m_bZoom == TRUE)
		{
			CRect rtCrop(m_pUniImage->m_rtZoomDisplay);
			rtCrop.DeflateRect(20, 20, 20, 20);
			SetCropRect(rtCrop);
			rtReturn = rtCrop;
		}
		else
		{
			CRect rtCrop(m_pUniImage->m_rtDisplay);
			rtCrop.DeflateRect(20, 20, 20, 20);
			SetCropRect(rtCrop);
			rtReturn = rtCrop;
		}
	}
	Invalidate();

	return rtReturn;
}

CRect  CImageWnd::CropSize(int nType)
{
	CRect rtClient, rtReturn;
	GetClientRect(rtClient);

	CreateCropBtn();
	if (m_pUniImage != NULL)
	{
		m_pUniImage->SetCrop(TRUE);
		Fit(rtClient);

		m_pUniImage->ApplyImageManipulation();

		// Refresh m_pDSet
		m_pUniImage->RefreshDataset();
		// Refrest m_pDcmImage
		m_pUniImage->RefreshImage();

		m_pUniImage->GetWinDIBfromDSet(m_pUniImage->m_pDSet, m_pUniImage->m_nOriWidth, m_pUniImage->m_nOriHeight, 0, 24);

		m_pUniImage->m_RotateAngle.SetAngle(0);
		m_pUniImage->m_bFlip = FALSE;
		m_pUniImage->m_bReverse = FALSE;
		//m_pUniImage->DeleteAnnotationType(IDT_MARKING);

		m_pUniImage->CalDisplayRect(rtClient);
		
		CPoint ptCropSize = m_pUniImage->CalCropSize(nType, m_pUniImage->m_fDisplayRate);

		int nMoveX = m_pUniImage->m_rtDisplay.Width() - ptCropSize.x;
		int nMoveY = m_pUniImage->m_rtDisplay.Height() - ptCropSize.y;

		nMoveX = nMoveX / 2 + m_pUniImage->m_rtDisplay.left;
		nMoveY = nMoveY / 2 + m_pUniImage->m_rtDisplay.top;

		CRect rtCrop(0 + nMoveX , 0 + nMoveY, ptCropSize.x + (nMoveX), ptCropSize.y + (nMoveY));
		
		if (nType == ID_CROP_REGULARCROP)
		{
			if (m_pUniImage->m_bZoom == TRUE)
			{
				CRect rtCrop(m_pUniImage->m_rtZoomDisplay);
				rtCrop.DeflateRect(20, 20, 20, 20);
				SetCropRect(rtCrop);
				rtReturn = rtCrop;
			}
			else
			{
				CRect rtCrop(m_pUniImage->m_rtDisplay);
				rtCrop.DeflateRect(20, 20, 20, 20);
				SetCropRect(rtCrop);
				rtReturn = rtCrop;
			}
		}
		else
		{
			if (m_pUniImage->m_bZoom == TRUE)
			{
				SetCropRect(rtCrop);
				rtReturn = rtCrop;
			}
			else
			{
				SetCropRect(rtCrop);
				rtReturn = rtCrop;
			}
		}
		
	}
	Invalidate();

	return rtReturn;
}

CRect  CImageWnd::CropSize(int nWidth, int nHeight)
{
	CRect rtClient, rtReturn;
	GetClientRect(rtClient);

	CreateCropBtn();
	if (m_pUniImage != NULL)
	{
//		m_pUniImage->SetCrop(TRUE);
		
		Fit(rtClient);

		m_pUniImage->RemoveAnnotationExceptMarking();

		//m_pUniImage->ApplyImageManipulation();
		
		// Refresh m_pDSet
		//m_pUniImage->RefreshDataset();
		// Refrest m_pDcmImage
		//m_pUniImage->RefreshImage();

		//m_pUniImage->GetWinDIBfromDSet(m_pUniImage->m_pDSet, m_pUniImage->m_nOriWidth, m_pUniImage->m_nOriHeight, 0, 24);

		//m_pUniImage->m_RotateAngle.SetAngle(0);
		//m_pUniImage->m_bFlip = FALSE;
		//m_pUniImage->m_bReverse = FALSE;

		m_pUniImage->CalDisplayRect(rtClient);

		CPoint ptCropSize = m_pUniImage->CalCropSize(nWidth, nHeight, m_pUniImage->m_fDisplayRate);

		int nMoveX = m_pUniImage->m_rtDisplay.Width() - ptCropSize.x;
		int nMoveY = m_pUniImage->m_rtDisplay.Height() - ptCropSize.y;

		nMoveX = nMoveX / 2 + m_pUniImage->m_rtDisplay.left;
		nMoveY = nMoveY / 2 + m_pUniImage->m_rtDisplay.top;

		CRect rtCrop(0 + nMoveX, 0 + nMoveY, ptCropSize.x + (nMoveX), ptCropSize.y + (nMoveY));

		if (m_pUniImage->m_bZoom == TRUE)
		{
			SetCropRect(rtCrop);
			rtReturn = rtCrop;
		}
		else
		{
			SetCropRect(rtCrop);
			rtReturn = rtCrop;
		}
		//////////////////////////////////////////////////////
		// Move marking to nearest point.
		m_pUniImage->MoveMarkingToInsideCrop();
		//////////////////////////////////////////////////////
	}
	Invalidate();

	return rtReturn;
}


void CImageWnd::ClearCrop()
{
	if(m_pUniImage != NULL)
		m_pUniImage->m_AnnotManager.RemoveCrop();
}


int CImageWnd::CallbackNotify(int nBtnID, void* pBtnPack)
{
	CUniButtonEvent event;
	event.m_nStep = ((CUniButtonEvent*)pBtnPack)->m_nStep;
	event.m_strBtnName = ((CUniButtonEvent*)pBtnPack)->m_strBtnName;
	event.m_bReset = ((CUniButtonEvent*)pBtnPack)->m_bReset;
	event.m_pParentWnd = ((CUniButtonEvent*)pBtnPack)->m_pParentWnd;
	delete pBtnPack;

	CImageWnd* pWnd = (CImageWnd*)event.m_pParentWnd;
	if (pWnd != NULL)
	{
		if (nBtnID%2 == 0) // Execute Crop
		{
			pWnd->Crop();

			POSITION pos = NULL, old_pos = NULL;
			if (pWnd->m_pUniImage != NULL)
			{
				pos = pWnd->m_pUniImage->m_AnnotManager.m_Annotation.GetHeadPosition();
				while (pos)
				{
					old_pos = pos;
					CAnnotation* pAnnot = (CAnnotation*)pWnd->m_pUniImage->m_AnnotManager.m_Annotation.GetNext(pos);
					if (pAnnot->GetOBType() == IDT_CROP)
					{
						pWnd->m_pUniImage->m_AnnotManager.m_Annotation.RemoveAt(old_pos);
						CACrop* pCrop = (CACrop*)pAnnot;
						delete pCrop;
						pCrop = NULL;
					}
				}
				pWnd->SetTimer(100, 500, 0);
			}
		}
		else if (nBtnID%2 == 1) // Cancel Crop
		{
			POSITION pos = NULL, old_pos = NULL;
			if (pWnd->m_pUniImage != NULL)
			{
				pos = pWnd->m_pUniImage->m_AnnotManager.m_Annotation.GetHeadPosition();
				while (pos)
				{
					old_pos = pos;
					CAnnotation* pAnnot = (CAnnotation*)pWnd->m_pUniImage->m_AnnotManager.m_Annotation.GetNext(pos);
					if (pAnnot->GetOBType() == IDT_CROP)
					{
						pWnd->m_pUniImage->m_AnnotManager.m_Annotation.RemoveAt(old_pos);
						CACrop* pCrop = (CACrop*)pAnnot;
						delete pCrop;
						pCrop = NULL;
					}
				}
				pWnd->SetTimer(101, 500, 0);
			}
		}
	}
	return 0;
}

BOOL CImageWnd::CancelCrop(CUniImage* pImage)
{
	POSITION pos = NULL, old_pos = NULL;
	if (m_pUniImage != NULL)
	{
		if (m_pUniImage == pImage)
		{
			pos = m_pUniImage->m_AnnotManager.m_Annotation.GetHeadPosition();
			while (pos)
			{
				old_pos = pos;
				CAnnotation* pAnnot = (CAnnotation*)m_pUniImage->m_AnnotManager.m_Annotation.GetNext(pos);
				if (pAnnot->GetOBType() == IDT_CROP)
				{
					m_pUniImage->m_AnnotManager.m_Annotation.RemoveAt(old_pos);
					CACrop* pCrop = (CACrop*)pAnnot;
					delete pCrop;
					pCrop = NULL;
				}
			}
			SetTimer(101, 300, 0);
			Sleep(500);
			//((CStudyWnd*)((CSeriesWnd*)GetParent())->GetParent())->ClearSameImageOnCrop(m_pUniImage);
			return TRUE;
		}
	}
	return FALSE;
}
BOOL CImageWnd::CancelCropInstant(CUniImage* pImage)
{
	POSITION pos = NULL, old_pos = NULL;
	if (m_pUniImage != NULL)
	{
		if (m_pUniImage == pImage)
		{
			pos = m_pUniImage->m_AnnotManager.m_Annotation.GetHeadPosition();
			while (pos)
			{
				old_pos = pos;
				CAnnotation* pAnnot = (CAnnotation*)m_pUniImage->m_AnnotManager.m_Annotation.GetNext(pos);
				if (pAnnot->GetOBType() == IDT_CROP)
				{
					m_pUniImage->m_AnnotManager.m_Annotation.RemoveAt(old_pos);
					CACrop* pCrop = (CACrop*)pAnnot;
					delete pCrop;
					pCrop = NULL;
				}
			}

			m_UniBtnFac.ClearBtnIndex();
			DestoryCropBtn();
			Invalidate();
			((CStudyWnd*)GetParent()->GetParent())->SetCrop(FALSE);
			if (m_pUniImage != NULL)
			{
				CRect rtClient;
				GetClientRect(rtClient);
				m_pUniImage->SetCrop(FALSE);
				//Fit(rtClient);
			}
			//((CStudyWnd*)((CSeriesWnd*)GetParent())->GetParent())->ClearSameImageOnCrop(m_pUniImage);
			return TRUE;
		}
	}
	return FALSE;
}
void CImageWnd::OnTimer(UINT_PTR nIDEvent)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	if (nIDEvent == 100) // Destory Crop Buttons
	{
		KillTimer(100);
		m_UniBtnFac.ClearBtnIndex();
		DestoryCropBtn();
		Invalidate();
		((CStudyWnd*)GetParent()->GetParent())->SetCrop(FALSE);
		if (m_pUniImage != NULL)
		{
			CRect rtClient;
			GetClientRect(rtClient);
			//m_pUniImage->SetCrop(FALSE);
			Fit(rtClient);
		}
	}
	else if (nIDEvent == 101) // Destory Crop Buttons
	{
		KillTimer(101);
		m_UniBtnFac.ClearBtnIndex();
		DestoryCropBtn();
		Invalidate();
		((CStudyWnd*)GetParent()->GetParent())->SetCrop(FALSE);
		if (m_pUniImage != NULL)
		{
			CRect rtClient;
			GetClientRect(rtClient);
			m_pUniImage->SetCrop(FALSE);
			Fit(rtClient);
		}
	}
	__super::OnTimer(nIDEvent);
}

BOOL CImageWnd::CheckPtInCropRect(CPoint point)
{
	if (m_rtBtnCrop.PtInRect(point) == TRUE)
		return TRUE;

	if (m_rtBtnCropCancel.PtInRect(point) == TRUE)
		return TRUE;

	return FALSE;
}

void CImageWnd::Crop()
{
	CRect rtCrop;
	((CStudyWnd*)(GetParent()->GetParent()))->SetCrop(FALSE);

	if (m_pUniImage != NULL)
	{
		// 1. Get the rect of crop.
		POSITION pos = NULL; 
		
		m_pUniImage->ApplyImageManipulation();
		
		pos = m_pUniImage->m_AnnotManager.m_Annotation.GetHeadPosition();
		while (pos)
		{
			CAnnotation* pAnnot = (CAnnotation*)m_pUniImage->m_AnnotManager.m_Annotation.GetNext(pos);
			if (pAnnot->GetOBType() == IDT_CROP)
			{
				CACrop* pCrop = (CACrop*)pAnnot;
				//CPoint ptStart, ptEnd;
				//ptStart = m_pUniImage->RewindCoordinate(pCrop->m_ptStart);jn	
				//ptEnd = m_pUniImage->RewindCoordinate(pCrop->m_ptEnd);
				//rtCrop.SetRect(ptStart.x, ptStart.y, ptEnd.x, ptEnd.y);
				rtCrop = m_pUniImage->CalRealLoc(pCrop->m_ptStart, pCrop->m_ptEnd);
				if (rtCrop.left < 0) rtCrop.left = 0;
				if (rtCrop.top < 0) rtCrop.top = 0;
				if (rtCrop.right > m_pUniImage->m_nOriWidth) rtCrop.right = m_pUniImage->m_nOriWidth;
				if (rtCrop.bottom > m_pUniImage->m_nOriHeight) rtCrop.bottom = m_pUniImage->m_nOriHeight;
				//if (rtCrop.right > m_pUniImage->m_nOriWidth) rtCrop.right = m_pUniImage->m_nOriWidth - rtCrop.left;
				//if (rtCrop.bottom > m_pUniImage->m_nOriHeight) rtCrop.bottom = m_pUniImage->m_nOriHeight - rtCrop.top;
			}
		}
		// 2. Rearrange x value as multiple of 4.
		int nGap = 0, nTemp = 0;
		nTemp = rtCrop.Width() % 4;
		if (nTemp != 0)
		{
			if (nTemp == 1)
			{
				rtCrop.left += 1;
			}
			else if (nTemp == 2)
			{
				rtCrop.left += 1;
				rtCrop.right -= 1;
			}
			else if(nTemp == 3)
			{
				rtCrop.left += 2;
				rtCrop.right -= 1;
			}
		}
		ShowWindow(SW_HIDE);
		m_pUniImage->CropImage(rtCrop, TRUE);

		ShowWindow(SW_SHOW);
		Invalidate();
	}
}

void CImageWnd::Fit(CRect rtClient)
{
	m_pUniImage->Fit(rtClient);
	m_pUniImage->SetUserControl(1);
	Invalidate(TRUE);
}