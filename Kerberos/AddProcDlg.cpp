// AddProcDlg.cpp : 구현 파일입니다.
//

#include "stdafx.h"
#include "Kerberos.h"
#include "AddProcDlg.h"
#include "afxdialogex.h"
#include "libxl.h"
#include "definition.h"
using namespace libxl;

// CAddProcDlg 대화 상자입니다.

IMPLEMENT_DYNAMIC(CAddProcDlg, CDialogEx)

CAddProcDlg::CAddProcDlg(CWnd* pParent /*=NULL*/)
	: CDialogEx(IDD_ADD_PROC_CODE, pParent)
{

}

CAddProcDlg::~CAddProcDlg()
{
	int nSize = m_vProcCodeAndDesc.size();
	for (int i = 0; i < nSize; i++)
	{
		m_vProcCodeAndDesc[i].first.Empty();
		m_vProcCodeAndDesc[i].second.Empty();
	}
	m_vProcCodeAndDesc.clear();
}

void CAddProcDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_ED_PROC_CODE_ADD, m_edProcCodeAdd);
	DDX_Control(pDX, IDC_ED_PROC_DESC_ADD, m_edProcDescAdd);
	DDX_Control(pDX, IDOK, m_btnOK);
	DDX_Control(pDX, IDCANCEL, m_btnCancel);
	DDX_Control(pDX, IDIMPORT_PROC_CODE, m_btnImportProcCode);
}


BEGIN_MESSAGE_MAP(CAddProcDlg, CDialogEx)
	ON_BN_CLICKED(IDIMPORT_PROC_CODE, &CAddProcDlg::OnBtnImportProcCode)
	ON_WM_CTLCOLOR()
	ON_WM_PAINT()
END_MESSAGE_MAP()


// CAddProcDlg 메시지 처리기입니다.


BOOL CAddProcDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.
	m_btnOK.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnCancel.SetTheme(xtpControlThemeVisualStudio2012Dark);
	m_btnImportProcCode.SetTheme(xtpControlThemeVisualStudio2012Dark);
	return TRUE;  // return TRUE unless you set the focus to a control
				  // 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CAddProcDlg::OnOK()
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	m_edProcCodeAdd.GetWindowTextW(m_strProcCode);

	m_edProcDescAdd.GetWindowTextW(m_strProcDesc);

	CDialogEx::OnOK();
}


void CAddProcDlg::OnBtnImportProcCode()
{
	// TODO: 여기에 컨트롤 알림 처리기 코드를 추가합니다.

	TCHAR BASED_CODE szFilter[] = _T("Raw File(*.xls, *.xlsx)|*.xls;*.xlsx|All Files (*.*)|*.*||");

	CFileDialog dlg(TRUE, NULL, _T("ProcedureCode.xls"), OFN_HIDEREADONLY, szFilter);
	CString pathName;
	if (IDOK == dlg.DoModal())
	{
		pathName = dlg.GetPathName();
		if (pathName.IsEmpty())
		{
			return;
		}
		else
		{
			CString strLog, strCode, strDesc;
			Book* book = xlCreateBook();
			
			book->setKey(L"HANSOL HWANG", L"windows-2a2f210a06cde2076fb8656ea2nfl3k7");

			if (book->load(pathName))
			{
				Sheet* sheet = book->getSheet(0);
				if (sheet)
				{
					for (int row = sheet->firstRow(); row < sheet->lastRow(); ++row)
					{
						for (int col = sheet->firstCol(); col < sheet->lastCol(); ++col)
						{
							CellType cellType = sheet->cellType(row, col);

							if (sheet->isFormula(row, col))
							{
								const wchar_t* s = sheet->readFormula(row, col);
								std::wcout << (s ? s : L"null") << " [formula]";
							}
							else
							{
								switch (cellType)
								{
									case CELLTYPE_EMPTY: std::wcout << "[empty]"; break;
									case CELLTYPE_NUMBER:
									{
										double d = sheet->readNum(row, col);
										//std::wcout << d << " [number]";

										strLog.Format(L"[%d ROW, %d COL] : %f \n", row, col, d);
										UniTrace(strLog);
										if (col == 0)
										{
											strCode.Format(L"%d", d);
										}
										break;
									}
									case CELLTYPE_STRING:
									{
										const wchar_t* s = sheet->readStr(row, col);

										strLog.Format(L"[%d ROW, %d COL] : %s \n", row, col, s);
										UniTrace(strLog);

										if (col == 0)
										{
											strCode = s;
										}
										else if (col == 1)
										{
											strDesc = s;
										}
										break;
									}
									case CELLTYPE_BOOLEAN:
									{
										bool b = sheet->readBool(row, col);

										strLog.Format(L"[%d ROW, %d COL] : %s \n", row, col, b ? L"T" : L"F");
										UniTrace(strLog);

										break;
									}
									case CELLTYPE_BLANK:
									{
										strLog.Format(L"[%d ROW, %d COL] : Blank \n");
										UniTrace(strLog);
										break;
									}
									case CELLTYPE_ERROR:
									{
										strLog.Format(L"[%d ROW, %d COL] : Error \n");
										break;
									}
								}
							}
							std::wcout << std::endl;
						}
						pair<CString, CString> pairCodeSet;
						pairCodeSet.first = strCode;
						pairCodeSet.second = strDesc;

						m_vProcCodeAndDesc.push_back(pairCodeSet);
					}
				}
			}
			CString str;
			str = book->errorMessage();
			book->release();
		}
	}
	CDialogEx::OnOK();
}


HBRUSH CAddProcDlg::OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor)
{
	HBRUSH hbr = CDialogEx::OnCtlColor(pDC, pWnd, nCtlColor);

	// TODO:  여기서 DC의 특성을 변경합니다.
	switch (nCtlColor)
	{
		case CTLCOLOR_STATIC:
		{
			pDC->SetTextColor(DEFAULT_WHITE);
			pDC->SetBkColor(DEFAULT_BK_COL_LIGHT);
			return (HBRUSH)GetStockObject(NULL_BRUSH);
		}
	}
	// TODO:  기본값이 적당하지 않으면 다른 브러시를 반환합니다.
	return hbr;
}


void CAddProcDlg::OnPaint()
{
	CPaintDC dc(this); // device context for painting
					   // TODO: 여기에 메시지 처리기 코드를 추가합니다.
					   // 그리기 메시지에 대해서는 CDialogEx::OnPaint()을(를) 호출하지 마십시오.
	CRect rt;
	GetClientRect(rt);
	CPen pen, *poldpen = NULL;
	CBrush brush, *poldbrush = NULL, brushTitle;
	//brush.CreateSolidBrush(DEFAULT_BK_COL);
	brush.CreateSolidBrush(DEFAULT_BK_COL_LIGHT);
	pen.CreatePen(PS_SOLID, 4, DEFAULT_BK_COL_LIGHT);
	//brush.CreateStockObject(NULL_BRUSH);
	poldbrush = dc.SelectObject(&brush);
	poldpen = dc.SelectObject(&pen);
	dc.Rectangle(&rt);

	dc.SelectObject(poldbrush);
	dc.SelectObject(poldpen);
}
