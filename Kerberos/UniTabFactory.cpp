#include "stdafx.h"
#include "UniTabFactory.h"
#include "WorklistBaseWnd.h"
#include "UniTabWnd.h"
#include "WorklistTabWnd.h"
#include "UniWorklist.h"
#include "ModalityWorklist.h"
#include "NewPatient.h"
#include "EditWnd.h"
#include "UniMasterTabWnd.h"
#include "UniMasterTabTitle.h"
#include "CaptureWnd.h"
#include "StitchingWnd.h"
#include "MasterWnd.h"

CUniTabFactory::CUniTabFactory()
{
}


CUniTabFactory::~CUniTabFactory()
{
}


CWorklistTabWndFac::CWorklistTabWndFac()
{
	nCreateIndex = 0;
}
CWorklistTabWndFac::~CWorklistTabWndFac()
{

}
CWorklistTabWnd* CWorklistTabWndFac::CreateUniTab(CString strType, CWorklistBaseWnd* pParentWnd,
	COLORREF bkColor, COLORREF bkActColor, COLORREF FontCol,	COLORREF FontColAct,COLORREF OutCol)
//CWorklistTabWnd* CWorklistTabWndFac::CreateUniTab(CString strType, CWorklistBaseWnd* pParentWnd)
{
	CString str = strType.MakeUpper();
	CWorklistTabWnd* pTabWnd = NULL;
	if (str == L"UNIWORKLIST")
	{
		pTabWnd = new CUniWorklist;
		pTabWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), pParentWnd, ++nCreateIndex, NULL);
		pTabWnd->SetCreateIndex(nCreateIndex);
		pTabWnd->SetWorklistType(str);
		pTabWnd->SetTabBase(pParentWnd);
	}
	else if (str == L"MWL")
	{
		pTabWnd = new CModalityWorklist;
		pTabWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), pParentWnd, ++nCreateIndex, NULL);
		pTabWnd->SetCreateIndex(nCreateIndex);
		pTabWnd->SetWorklistType(str);
		pTabWnd->SetTabBase(pParentWnd);
		//pTabWnd->SetBkColor(RGB(30 * (i + 1), 40 * (i + 1), 50 * (i + 1)));
	}
	else if (str == L"NP")
	{
		pTabWnd = new CNewPatient;
		pTabWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), pParentWnd, ++nCreateIndex, NULL);
		pTabWnd->SetCreateIndex(nCreateIndex);
		pTabWnd->SetWorklistType(str);
		pTabWnd->SetTabBase(pParentWnd);
	}
	else if (str == L"EDIT")
	{
		pTabWnd = new CEditWnd;
		pTabWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE, CRect(0, 0, 0, 0), pParentWnd, ++nCreateIndex, NULL);
		pTabWnd->SetCreateIndex(nCreateIndex);
		pTabWnd->SetWorklistType(str);
		pTabWnd->SetTabBase(pParentWnd);
	}

	if (pTabWnd != NULL)
	{
		pTabWnd->m_bkActColor = bkActColor;
		pTabWnd->m_bkColor = bkColor;
		pTabWnd->m_FontCol = FontCol;
		pTabWnd->m_FontColAct = FontColAct;
		pTabWnd->m_OutCol = OutCol;
		return pTabWnd;
	}
	return NULL;
}


CUniMasterTabWndFac::CUniMasterTabWndFac()
{
	nCreateIndex = 0;
}
CUniMasterTabWndFac::~CUniMasterTabWndFac()
{

}
CUniMasterTabWnd* CUniMasterTabWndFac::CreateUniTab(CString strType, CMasterWnd* pParentWnd,
	COLORREF bkColor, COLORREF bkActColor, COLORREF FontCol, COLORREF FontColAct, COLORREF OutCol)
	//CWorklistTabWnd* CWorklistTabWndFac::CreateUniTab(CString strType, CWorklistBaseWnd* pParentWnd)
{
	CString str = strType.MakeUpper();
	CUniMasterTabWnd* pTabWnd = NULL;
	if (str == L"WORKLIST")
	{
		pTabWnd = new CCaptureWnd;
		pTabWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), pParentWnd, ++nCreateIndex, NULL);
		pTabWnd->SetCreateIndex(nCreateIndex);
		pTabWnd->SetWorklistType(str);
		pTabWnd->SetTabBase(pParentWnd);
	}
	if (str == L"CAPTURE")
	{
		pTabWnd = new CCaptureWnd;
		pTabWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), pParentWnd, ++nCreateIndex, NULL);
		pTabWnd->SetCreateIndex(nCreateIndex);
		pTabWnd->SetWorklistType(str);
		pTabWnd->SetTabBase(pParentWnd);
	}
	else if (str == L"STITCHING")
	{
		pTabWnd = new CStitchingWnd;
		pTabWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), pParentWnd, ++nCreateIndex, NULL);
		pTabWnd->SetCreateIndex(nCreateIndex);
		pTabWnd->SetWorklistType(str);
		pTabWnd->SetTabBase(pParentWnd);
		//pTabWnd->SetBkColor(RGB(30 * (i + 1), 40 * (i + 1), 50 * (i + 1)));
	}
	else if (str == L"CONFIGURATION")
	{
		pTabWnd = new CStitchingWnd;
		pTabWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), pParentWnd, ++nCreateIndex, NULL);
		pTabWnd->SetCreateIndex(nCreateIndex);
		pTabWnd->SetWorklistType(str);
		pTabWnd->SetTabBase(pParentWnd);
	}
	else if (str == L"PROCESSING")
	{
		pTabWnd = new CStitchingWnd;
		pTabWnd->Create(NULL, NULL, WS_CHILD | WS_VISIBLE | WS_CLIPCHILDREN, CRect(0, 0, 0, 0), pParentWnd, ++nCreateIndex, NULL);
		pTabWnd->SetCreateIndex(nCreateIndex);
		pTabWnd->SetWorklistType(str);
		pTabWnd->SetTabBase(pParentWnd);
	}
	if (pTabWnd != NULL)
	{
		pTabWnd->m_bkActColor = bkActColor;
		pTabWnd->m_bkColor = bkColor;
		pTabWnd->m_FontCol = FontCol;
		pTabWnd->m_FontColAct = FontColAct;
		pTabWnd->m_OutCol = OutCol;
		return pTabWnd;
	}
	return NULL;
}