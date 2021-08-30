#pragma once
#include "XTToolkitPro.h"

//class CUniXTPTabPaintManagerColorSet : public CXTPTabPaintManagerColorSet
class CUniXTPTabPaintManagerColorSet : public CXTPTabPaintManager::CColorSetDefault
{
public:
	CUniXTPTabPaintManagerColorSet();
	~CUniXTPTabPaintManagerColorSet();
	virtual void FillHeader(CDC* pDC, CRect rc,CXTPTabManager* pTabManager);
	virtual void FillNavigateButton(
		CDC* pDC,
		CXTPTabManagerNavigateButton* pButton,
		CRect& rc
	);
	void RefreshMetrics()
	{
		CColorSetDefault::RefreshMetrics();
	//	m_clrFrameBorder = RGB(132, 130, 132);
	//	m_clrTabClientBack = RGB(37, 37, 37);
	//	m_clrTabClientBack.SetCustomValue(RGB(37, 37, 37));
		//if ((((CEclipseTabPaintManager*)m_pPaintManager)->m_bFillTab))
		m_clrTextSelected = GetXtremeColor(COLOR_CAPTIONTEXT);

		//if ((((CEclipseTabPaintManager*)m_pPaintManager)->m_bFillTab))
			m_clrHeaderFace.SetStandardValue(XTPPaintManager()->GetXtremeColor(XPCOLOR_TOOLBAR_FACE));
		//else
		//	m_clrHeaderFace.SetStandardValue(XTPPaintManager()->GetXtremeColor(XPCOLOR_3DFACE));
	}
	void Test();
};

