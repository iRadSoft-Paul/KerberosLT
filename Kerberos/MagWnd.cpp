// MagWnd.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "MagWnd.h"
#include "UniImage.h"

// CMagWnd

IMPLEMENT_DYNAMIC(CMagWnd, CWnd)

CMagWnd::CMagWnd()
{
	m_ptPoint = CPoint(0, 0);
	m_rtMag = CRect(0, 0, 0, 0);
	m_szMag = CSize(0, 0);
	m_bResizeImage = FALSE;
	m_pUniImage = NULL;
}

CMagWnd::~CMagWnd()
{
}


BEGIN_MESSAGE_MAP(CMagWnd, CWnd)
	ON_WM_CREATE()
	ON_WM_DESTROY()
	ON_WM_PAINT()
END_MESSAGE_MAP()



// CMagWnd 메시지 처리기입니다.




int CMagWnd::OnCreate(LPCREATESTRUCT lpCreateStruct)
{
	if (CWnd::OnCreate(lpCreateStruct) == -1)
		return -1;

	// TODO:  여기에 특수화된 작성 코드를 추가합니다.

	return 0;
}


void CMagWnd::OnDestroy()
{
	CWnd::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
}


void CMagWnd::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CWnd::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(&rt);
	/*	CBrush brush, *poldbrush = NULL;
	brush.CreateSolidBrush(RGB(255, 255, 255));
	poldbrush = dc.SelectObject(&brush);
	dc.Rectangle(&rt);
	dc.SelectObject(poldbrush);
	*/
	DrawImage(&dc, rt);
}


BOOL CMagWnd::SetImage(CUniImage* pUniImage)
{
	if (pUniImage != NULL)
	{
		m_pUniImage = pUniImage;
	}
	return TRUE;
}


BOOL CMagWnd::DrawImage(CPaintDC* pDC, CRect rtClient)
{
	if (m_pUniImage != NULL)
	{
		// Block to compile
		//if (m_pUniImage->m_pImageDesMag == NULL)
		//{
		//	m_pUniImage->CreateImageMag();
		//}

		CDC memDC;
		CRect rtMemBitmap, rtDisplay;
		CBitmap memBitmap, *poldBitmap, memBitmap2, *poldBitmap2;

		//		rtDisplay = m_pUniImage->CalDisplayRect(rtClient);

		// Double Buffering ------------------------------------------------------
		memDC.CreateCompatibleDC(pDC);
		memBitmap.CreateCompatibleBitmap(pDC, rtClient.Width(), rtClient.Height());
		poldBitmap = memDC.SelectObject(&memBitmap);

		CBrush nullBrush, *pOldBrush = NULL;
		nullBrush.CreateStockObject(NULL_BRUSH);
		CPen pen, *pOldPen = NULL;
		pen.CreatePen(PS_SOLID, 1, RGB(255, 0, 0));

		pOldBrush = memDC.SelectObject(&nullBrush);
		pOldPen = memDC.SelectObject(&pen);

		//BLACKONWHITE
		//WHITEONBLACK
		SetStretchBltMode(memDC.GetSafeHdc(), HALFTONE);
		//SetStretchBltMode(memDC.GetSafeHdc(), WHITEONBLACK);
		SetBrushOrgEx(memDC.GetSafeHdc(), 0, 0, NULL);
		/////////////////////////////////////////////
		// Blocked below func to compile first
		StretchDIBits(
			memDC.GetSafeHdc(),
			rtClient.left,
			rtClient.top,
			rtClient.Width(), //m_pUniImage->GetImageDes()->endx,
			rtClient.Height(), //m_pUniImage->GetImageDes()->endy,
			m_rtMag.left, //0,
			m_rtMag.top, //0,
			m_rtMag.Width(),//m_pUniImage->GetImageDes()->endx,
			m_rtMag.Height(), //m_pUniImage->GetImageDes()->endy,
			m_pUniImage->m_pImageDes->ibuff,
			(BITMAPINFO*)(m_pUniImage->m_pImageDes->bmh),
			DIB_RGB_COLORS, SRCCOPY); //DIB_PAL_COLORS, DIB_RGB_COLORS

		memDC.Rectangle(&rtClient);
		/*
		StretchDIBits(
		memDC.GetSafeHdc(),
		rtClient.left,
		rtClient.top,
		rtClient.Width(), //m_pUniImage->GetImageDes()->endx,
		rtClient.Height(), //m_pUniImage->GetImageDes()->endy,
		m_rtMag.left, //0,
		m_rtMag.top, //0,
		m_rtMag.Width(),//m_pUniImage->GetImageDes()->endx,
		m_rtMag.Height(), //m_pUniImage->GetImageDes()->endy,
		m_pUniImage->GetImageDes()->ibuff,
		(BITMAPINFO*)m_pUniImage->GetImageDes()->bmh,
		DIB_RGB_COLORS, SRCCOPY); //DIB_PAL_COLORS, DIB_RGB_COLORS*/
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
		memDC.SelectObject(pOldPen);
		memDC.DeleteDC();
		memBitmap.DeleteObject();
	}
	return TRUE;
}

BOOL CMagWnd::SetPosition(CPoint ptPoint)
{
	m_ptPoint = ptPoint;
	return TRUE;
}

CRect CMagWnd::CalSourceRect(CPoint ptPoint, CSize szMag, float fZoomRate)
{
	CRect rtReturn(0, 0, 0, 0);

	// Block to compile
//	if (m_pUniImage->m_pImageDesMag == NULL)
	///{
	//	m_pUniImage->CreateImageMag();
	//}

	if (szMag.cx != 0 && szMag.cy != 0)
	{
		m_ptPoint = ptPoint;
		m_szMag = szMag;

		int nZoomSizeX = m_szMag.cx / fZoomRate;
		int nZoomSizeY = m_szMag.cy / fZoomRate;

		m_rtMag.left = m_ptPoint.x - (nZoomSizeX / 2);
		m_rtMag.top = m_ptPoint.y - (nZoomSizeY / 2);

		m_rtMag.right = m_rtMag.left + nZoomSizeX;
		m_rtMag.bottom = m_rtMag.top + nZoomSizeY;
	
		rtReturn = m_rtMag;
	}
	return rtReturn;
}

BOOL CMagWnd::SetMagSize(CSize szMag)
{
	if (szMag.cx != 0 && szMag.cy != 0)
	{
		m_szMag = szMag;

		m_rtMag.left = m_ptPoint.x - m_szMag.cx;
		m_rtMag.top = m_ptPoint.y - m_szMag.cy;
		m_rtMag.right = m_ptPoint.x;
		m_rtMag.bottom = m_ptPoint.y;
		return TRUE;
	}
	return FALSE;
}

BOOL CMagWnd::FreeImage()
{
	// Block to compile
	//if (m_pUniImage != NULL)
	//{
	//	if (m_pUniImage->m_pImageDesMag != NULL)
	//	{
	//		freeimage(m_pUniImage->m_pImageDesMag);
	//	}
	//}
	m_bResizeImage = FALSE;
	return TRUE;
}

BOOL CMagWnd::Create(CRect rect, CWnd* pParentWnd)
{
	CString className = AfxRegisterWndClass(CS_DBLCLKS | CS_VREDRAW | CS_HREDRAW,
		::LoadCursor(NULL, IDC_ARROW), (HBRUSH)GetStockObject(NULL_BRUSH));

	return CWnd::CreateEx(WS_EX_TOOLWINDOW | WS_EX_WINDOWEDGE,
		className, L"Magnifier", WS_POPUP | WS_VISIBLE, rect.left, rect.top,
		rect.Width(), rect.Height(), pParentWnd->GetSafeHwnd(), NULL);
} //WS_POPUP |


