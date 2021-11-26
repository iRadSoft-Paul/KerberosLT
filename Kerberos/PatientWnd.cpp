// PatientWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "PatientWnd.h"
#include "definition.h"
#include "Patient.h"
#include "PatientWnd.h"
#include "Study.h"
#include "StudyWnd.h"
#include "StudyManager.h"
#include "UniDataBox.h"
#include "ToolWnd.h"
#include "Mainfrm.h"
#include "CaptureWnd.h"
// CPatientWnd

IMPLEMENT_DYNAMIC(CPatientWnd, CWnd)

CPatientWnd::CPatientWnd()
{
	m_pPatient = NULL;
	m_nOutline = 1;
	m_outLineCol = DEFAULT_WHITE;
	m_bkCol = DEFAULT_BK_COL;
}

CPatientWnd::~CPatientWnd()
{
	m_wndTabCtrl.DeleteAllItems();
}


BEGIN_MESSAGE_MAP(CPatientWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
	ON_WM_SIZE()
	ON_WM_LBUTTONDOWN()
END_MESSAGE_MAP()



// CPatientWnd 메시지 처리기입니다.




int CPatientWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.
	m_wndTabCtrl.Create(WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN | WS_CLIPSIBLINGS, CRect(0, 0, 0, 0), this, 2);

	//m_wndTabCtrl.SetPaintManager((CXTPTabPaintManager*)&m_UniXTPPaintManager);

	m_wndTabCtrl.SetColorSet(new CUniXTPTabPaintManagerColorSet());
	//m_wndTabCtrl.SetColor(xtpTabColorVisualStudio2012Dark);
	//m_wndTabCtrl.GetPaintManager()->SetAppearanceSet((CXTPTabPaintManagerTheme*)&m_UniXTPTabPaintManagerTheme);
	m_wndTabCtrl.GetPaintManager()->SetAppearanceSet(new CUniXTPTabPaintManagerTheme());
	//m_wndTabCtrl.GetPaintManager()->SetAppearance(xtpTabAppearanceFlat);

	m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrControlFace.SetCustomValue(DEFAULT_BK_COL_VS2012);
	m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrPaneFace.SetCustomValue(DEFAULT_BK_COL_VS2012);
	m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrTabClientBorder.SetCustomValue(DEFAULT_BK_COL_VS2012);

	//DEFAULT_BK_SELECT
	//m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrButtonSelected.SetCustomValue(DEFAULT_TAB_OUTLINE_COL);
	m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrButtonSelected.SetCustomValue(DEFAULT_BK_SELECT);
	//m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrTextSelected.SetCustomValue(DEFAULT_BK_COL);
	m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrTextSelected.SetCustomValue(DEFAULT_WHITE);

	m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrButtonNormal.SetCustomValue(RGB(100, 100, 100));
	m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrTextNormal.SetCustomValue(DEFAULT_TAB_OUTLINE_COL);

	//m_wndTabCtrl.GetPaintManager()->GetColorSet()->m_clrTabClientBack.SetCustomValue(DEFAULT_BK_COL_VS2012);

	m_wndTabCtrl.GetPaintManager()->m_bHotTracking = TRUE;
	m_wndTabCtrl.GetPaintManager()->m_bShowIcons = TRUE;
	m_wndTabCtrl.GetPaintManager()->DisableLunaColors(FALSE);
	m_wndTabCtrl.GetPaintManager()->EnableToolTips(xtpTabToolTipAlways);
	m_wndTabCtrl.EnableToolTips(xtpTabToolTipAlways);
	m_wndTabCtrl.GetPaintManager()->m_bBoldSelected = TRUE;
	m_wndTabCtrl.GetPaintManager()->m_bFillBackground = TRUE;
	m_wndTabCtrl.GetPaintManager()->m_bDrawFocusRect = TRUE;

	//m_wndTabCtrl.GetPaintManager()->m_nFixedTabWidth = 210;
	//m_wndTabCtrl.GetPaintManager()->m_nMinTabWidth = 200;
	//m_wndTabCtrl.GetPaintManager()->m_nMaxTabWidth = 200;


	// To change font color, need to define new class drived from CXTPTabPaintManagerColorSet and set up the color on there.
	//CXTPTabPaintManagerColorSet* pXTPTabColorSet = m_wndTabCtrl.GetPaintManager()->GetColorSet();
	////pXTPTabColorSet->m_clrTextNormal.SetDefaultValue();
	////pXTPTabColorSet->m_clrTextNormal.SetStandardValue(RGB(255, 100, 150));
	//pXTPTabColorSet->
	//m_wndTabCtrl.SetColorSet(pXTPTabColorSet);

	m_fFontHeight = 25; m_strFontName = L"Tahoma";
	m_Font.CreateFont(m_fFontHeight, 0, 0, 0, FW_EXTRABOLD, FALSE, FALSE, 0, DEFAULT_CHARSET, OUT_DEFAULT_PRECIS,
		CLIP_DEFAULT_PRECIS, DEFAULT_QUALITY, DEFAULT_PITCH, m_strFontName);

	m_wndTabCtrl.SetFont(&m_Font);
	m_Font.GetLogFont(&m_lFont);
	m_wndTabCtrl.GetPaintManager()->SetFontIndirect(&m_lFont, FALSE);

	// Setting of Tab ICON
	//m_wndTabControl.GetImageManager()->SetIcons(IDB_TAB_ICONS, NULL, 0, CSize(16, 16), xtpImageNormal);

	// To reflect Font Size
	//m_wndTabCtrl.SetAppearance(m_wndTabCtrl.GetAppearance());

	//m_wndTabCtrl.SetColor(m_wndTabCtrl.GetColor());
	m_wndTabCtrl.ShowCloseItemButton(xtpTabNavigateButtonAlways);
	m_wndTabCtrl.SetLayoutStyle(xtpTabLayoutSizeToFit);
	//m_wndTabCtrl.SetLayoutStyle(xtpTabLayoutFixed);

	// Setting of Tab ICON
	//m_wndTabControl.GetImageManager()->SetIcons(IDB_TAB_ICONS, NULL, 0, CSize(16, 16), xtpImageNormal);

	// To set height of Tab
	m_wndTabCtrl.SetItemMetrics(CSize(300, 100), CSize(150, 100), CSize(500, 100));
	m_wndTabCtrl.SetAllowReorder(FALSE);

	// Multi row tab setting
	//m_wndTabControl.SetLayoutStyle(xtpTabLayoutMultiRow);

	// Use multiline text on Tab
	m_wndTabCtrl.EnableMarkup();
	m_wndTabCtrl.Reposition();

	m_bInitialized = TRUE;
	m_wndTabCtrl.ShowWindow(SW_HIDE);

	return 0;
}


void CPatientWnd::OnDestroy()
{
	CWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CPatientWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	DrawBasicWnd(&dc);
}


void CPatientWnd::OnSize(UINT nType, int cx, int cy)
{
	CWnd::OnSize(nType, cx, cy);

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	if (m_bInitialized == TRUE)
	{
		//CalPosition();
		CRect rtClient;
		GetClientRect(rtClient);
		if (m_wndTabCtrl.GetSafeHwnd())
		{
			m_wndTabCtrl.MoveWindow(rtClient);
		}
	}
}


void CPatientWnd::OnLButtonDown(UINT nFlags, CPoint point)
{
	// TODO: 여기에 메시지 처리기 코드를 추가 및/또는 기본값을 호출합니다.
	//AfxMessageBox(L"CPatientWnd");
	CWnd::OnLButtonDown(nFlags, point);
}
// CCaptureParentWnd 메시지 처리기입니다.
void CPatientWnd::DrawBasicWnd(CPaintDC* pDC)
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

BOOL CPatientWnd::ActivateTab(__int64 nStudyKey)
{
	int nCount = 0;
	nCount = m_wndTabCtrl.GetItemCount();
	for (int i = 0; i < nCount; i++)
	{
		CXTPTabManagerItem* pItem = m_wndTabCtrl.GetItem(i);
		if (pItem != NULL)
		{
			CStudyWnd* pStudyWnd = (CStudyWnd*)m_wndTabCtrl.FromHandle(pItem->GetHandle());
			if (pStudyWnd != NULL)
			{
				if (pStudyWnd->m_pStudy != NULL)
				{
					if (pStudyWnd->m_pStudy->m_StudyContent.m_nStudyKey == nStudyKey)
					{
						m_wndTabCtrl.SetSelectedItem(pItem);
						return TRUE;
					}
				}
			}
		}
	}
	return FALSE;
}

void CPatientWnd::Clear()
{
	if (IsWindow(m_wndTabCtrl.GetSafeHwnd()))
	{
		m_wndTabCtrl.DestroyWindow();
		m_wndTabCtrl.DeleteAllItems();
	}
}

BOOL CPatientWnd::CloseAllStudy()
{
	if (m_wndTabCtrl.DeleteAllTabItem() == TRUE)
		return TRUE;
	else
		return FALSE;
}
BOOL CPatientWnd::CloseCurStudy()
{
	if (m_wndTabCtrl.CloseCurStudy() == TRUE)
		return TRUE;
	else
		return FALSE;
}

void CPatientWnd::CalPosition()
{

}

UINT CPatientWnd::AddStudyWnd(CStudy* pStudy, BOOL bSetTab)
{
	int nIcon = 0;
	CString strTabTitle, strTemp;
	CStudyWnd* pStudyWnd = new CStudyWnd;

	DWORD dwStyle = AFX_WS_DEFAULT_VIEW;
	dwStyle &= ~WS_BORDER;

	int nTab = m_wndTabCtrl.GetItemCount();

	// Create with the right size (wrong position)
	CRect rect(0, 0, 0, 0);

	pStudyWnd->m_pStudy = pStudy;
	if (!pStudyWnd->Create(NULL, NULL, dwStyle,
		rect, &m_wndTabCtrl, (AFX_IDW_PANE_FIRST + nTab)))
	{
		// pWnd will be cleaned up by PostNcDestroy
		return FALSE;
	}
	//pStudyWnd->SetSlaveIndex(m_nSlaveIndex);

	CString strStudyDttm = pStudy->m_StudyContent.m_strStudyDttm.Left(pStudy->m_StudyContent.m_strStudyDttm.GetLength() - 3);
	if (pStudy->m_bDummyStudy == FALSE)
	{
		if (strTabTitle.IsEmpty())
		{
			//strTabTitle.Format(_T("<TextBlock>%s/%s          1</TextBlock>")
			//	, pStudy->m_StudyContent.m_strStudyDesc
			//	, strStudyDttm
			//	);
			strTabTitle.Format(_T("%s/%s")
				, pStudy->m_StudyContent.m_strStudyDesc
				, strStudyDttm
			);
		}  
	}
	//CPaintDC dc(this);
	//strTemp.Format(L"%s/%s", pStudy->m_StudyContent.m_strStudyDesc, strStudyDttm);
	//CSize szText = dc.GetTextExtent(strTemp);
	//pStudyWnd->ShowWindow(SW_HIDE);
	pStudyWnd->SetOwner(this);
	pStudyWnd->SetStudy(pStudy);
	pStudyWnd->FindandSetCurImgRecv();

	CXTPTabManagerItem* pItem = m_wndTabCtrl.InsertItem(nTab, strTabTitle, pStudyWnd->GetSafeHwnd(), nIcon);
	pItem->SetTooltip(strTabTitle);
	//CRect rt = pItem->GetRect();
	//rt.right += 50;
	//pItem->SetRect(rt);

	if (bSetTab == TRUE)
	{
		m_wndTabCtrl.SetCurSel(nTab);
		m_wndTabCtrl.Reposition();
		m_wndTabCtrl.ShowWindow(SW_SHOW);
	}

	//pStudyWnd->Invalidate();
	//m_ToolWndBT.SetStudy(pStudy);
	return nTab;
}
void CPatientWnd::SaveAll()
{
	int nCount = 0;
	nCount = m_wndTabCtrl.GetItemCount();
	// Retrieve pointer of wnd.
	CCaptureWnd* pCapWnd = static_cast<CCaptureWnd*>(((CMainFrame*)AfxGetMainWnd())->GetMasterWnd()->GetMasterTabWnd(MASTER_WND::M_CAP));
	for (int i = 0; i < nCount; i++)
	{
		CXTPTabManagerItem* pItem = m_wndTabCtrl.GetItem(i);
		if (pItem != NULL)
		{
			CStudyWnd* pStudyWnd = (CStudyWnd*)m_wndTabCtrl.FromHandle(pItem->GetHandle());
			if (pStudyWnd != NULL)
			{
				if (pStudyWnd->m_pStudy != NULL)
				{
					pCapWnd->m_pToolWnd->GeneralSave(pStudyWnd);
				}
			}
		}
	}

	for (int i = 0; i < nCount; i++)
	{
		CXTPTabManagerItem* pItem = m_wndTabCtrl.GetItem(i);
		if (pItem != NULL)
		{
			CStudyWnd* pStudyWnd = (CStudyWnd*)m_wndTabCtrl.FromHandle(pItem->GetHandle());
			if (pStudyWnd != NULL)
			{
				if (pStudyWnd->m_pStudy != NULL)
				{
					//pCapWnd->m_pToolWnd->GeneralSend(pStudyWnd);
					pCapWnd->m_pToolWnd->ThreadSend(pStudyWnd);
				}
			}
		}
	}
}