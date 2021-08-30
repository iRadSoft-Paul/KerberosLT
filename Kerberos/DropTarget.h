
#pragma once


// CDropTarget 명령 대상입니다.

class CDropTarget : public COleDropTarget
{
	DECLARE_DYNAMIC(CDropTarget)

public:
	CDropTarget();
	virtual ~CDropTarget();

	virtual DROPEFFECT OnDragEnter(CWnd* pWnd, COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
	virtual void OnDragLeave(CWnd* pWnd);
	virtual DROPEFFECT OnDragOver(CWnd* pWnd, COleDataObject* pDataObject, DWORD dwKeyState, CPoint point);
	virtual BOOL OnDrop(CWnd* pWnd, COleDataObject* pDataObject, DROPEFFECT dropEffect, CPoint point);
protected:
	DECLARE_MESSAGE_MAP()
};


