#pragma once
#include "XTToolkitPro.h"

class CUniXTPTabPaintManagerTheme: public CXTPTabPaintManagerTheme
	//class CUniXTPTabPaintManagerTheme : public CXTPTabPaintManager::CAppearanceSetFlat
{
public:
	CUniXTPTabPaintManagerTheme();
	~CUniXTPTabPaintManagerTheme();

	virtual void RefreshMetrics();
	virtual void DrawSingleButton(CDC *pDC, CXTPTabManagerItem *pItem);
	virtual void DrawWorkspacePart(CDC* pDC, LPRECT lpRect, XTPTabWorkspacePart workspacePart);
	virtual CRect FillTabControl(CXTPTabManager* pTabManager, CDC* pDC, CRect rcControl);
};

