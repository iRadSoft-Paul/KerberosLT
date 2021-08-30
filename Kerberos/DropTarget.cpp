// DropTarget.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "DropTarget.h"


// CDropTarget

IMPLEMENT_DYNAMIC(CDropTarget, COleDropTarget)


CDropTarget::CDropTarget()
{
}

CDropTarget::~CDropTarget()
{
}


BEGIN_MESSAGE_MAP(CDropTarget, COleDropTarget)
END_MESSAGE_MAP()



// CDropTarget 메시지 처리기입니다.

DROPEFFECT CDropTarget::OnDragEnter(CWnd* pWnd, COleDataObject* pDataObject, DWORD dwKeyState, CPoint point)
{
	// TODO: Add your specialized code here and/or call the base class
	if (!pDataObject->IsDataAvailable(CF_TEXT))
	{
		return DROPEFFECT_NONE;
	}
	else
		return DROPEFFECT_COPY;
	return COleDropTarget::OnDragEnter(pWnd, pDataObject, dwKeyState, point);
}


void CDropTarget::OnDragLeave(CWnd* pWnd)
{
	// TODO: Add your specialized code here and/or call the base class

	COleDropTarget::OnDragLeave(pWnd);
}


DROPEFFECT CDropTarget::OnDragOver(CWnd* pWnd, COleDataObject* pDataObject, DWORD dwKeyState, CPoint point)
{
	// TODO: Add your specialized code here and/or call the base class
	if (!pDataObject->IsDataAvailable(CF_TEXT))
	{
		return DROPEFFECT_NONE;
	}
	else
	{
		return DROPEFFECT_COPY;
	}
	return COleDropTarget::OnDragOver(pWnd, pDataObject, dwKeyState, point);
}


BOOL CDropTarget::OnDrop(CWnd* pWnd, COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point)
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
	}
	return COleDropTarget::OnDrop(pWnd, pDataObject, dropEffect, point);
}
