#pragma once
#include "CaptureParentWnd.h"
#include <XTToolkitPro.h>
// CToolWnd
class CStudyWnd;
class CCaptureToolWnd : public CCaptureParentWnd
{
	DECLARE_DYNAMIC(CCaptureToolWnd)

public:
	CCaptureToolWnd();
	virtual ~CCaptureToolWnd();
	CXTPTaskPanel m_wndTaskPanel;
	BOOL m_bInitialized;

	HCURSOR m_hZoom;
	HCURSOR m_hFit;
	HCURSOR m_hOldCursor;

	BOOL CreateTaskPanel();
	void ResetToolboxItems();
	void ToolboxInitialization();
	BOOL TaskPanelFunction(UINT nId);
	CXTPTaskPanelGroup* CreateToolboxGroup(UINT nID);
	LRESULT OnTaskPanelNotify(WPARAM wParam, LPARAM lParam);
	void OnTaskPanelRButtonDown(CXTPTaskPanelItem* pItem);
	BOOL IsToggleButtons();

	BOOL MoveToDest(CString strSrc, CString strDest);
	BOOL FromTempToSpool();

	BOOL OnZoom();
	BOOL OnFit();
	BOOL OnPan();
	BOOL OnMeasure();
	BOOL OnArrow();
	BOOL OnAngle();
	BOOL OnRectangle();
	BOOL OnOvalROI();
	BOOL OnPolygon();
	BOOL OnWindowLevel();
	BOOL OnMag();
	BOOL OnMinimize();
	BOOL OnExit();
	BOOL OnToolLayoutChange();
	BOOL OnReverse();
	BOOL OnInverse();
	BOOL OnFlip();
	BOOL OnRotate();
	BOOL OnRotateC();
	BOOL OnMarking();
	BOOL OnSave();
	BOOL OnCrop();
	BOOL OnConfiguration();
	BOOL OnPrint();
	BOOL OnExport();
	BOOL OnInfo();
	BOOL OnPixelSpout();
	BOOL OnReset();
	BOOL Save(CStudyWnd* pStudyWnd);
	BOOL GeneralSave(CStudyWnd* pStudyWnd); // exclude send option from Save.
	BOOL GeneralSend(CStudyWnd* pStudyWnd); // only send without thread.
	BOOL ThreadSend(CStudyWnd* pStudyWnd); // only send without thread.
	BOOL Reset();

	BOOL OnSend();
	BOOL OnMarkingL();
	BOOL OnMarkingR();
	BOOL OnRotateFree();
	BOOL OnClose();
	BOOL OnSelect();

	BOOL OnStitching();
	BOOL SaveOnly(CStudyWnd* pStudyWnd);

protected:
	DECLARE_MESSAGE_MAP()
public:
	afx_msg int OnCreate(LPCREATESTRUCT lpCreateStruct);
	afx_msg void OnLButtonDown(UINT nFlags, CPoint point);
	afx_msg void OnPaint();
	afx_msg void OnSize(UINT nType, int cx, int cy);
};


