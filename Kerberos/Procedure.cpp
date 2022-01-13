#include "stdafx.h"
#include "Procedure.h"
#include "Brightness.h"
#include "Contrast.h"
#include "IGamma.h"
#include "IFFT.h"
#include "ISharpening.h"
#include "IGaussianBlur.h"
#include "IMedianBlur.h"
#include "IBilateral.h"
#include "ILookupTable.h"
#include "IPixelTune.h"
#include "IEdgeEnhance.h"
#include "UniImage.h"
#include "ImageProcessing.h"
#include "IHistogram.h"
#include "ICLAHE.h"
#include "IShiftLookup.h"
#include "IAverageBlur.h"
#include "IDRC.h"
#include "IGridRemove.h"
#include "IRescale.h"
#include "IMSE.h"
#include "GeneralProgress.h"
#include "MainFrm.h"
#include "UniDataBox.h"
#include "IEnhanceFilter.h"
#include "CaptureBaseWnd.h"
#include "CaptureWnd.h"
#include "MasterWnd.h"
#include "ISigmoidExpand.h"

UINT WINAPI ProgressDisp(void* pArg);
BOOL g_bStopProgress = FALSE;

CProcedure::CProcedure()
{
	m_pIPManager = NULL; m_nIPKey = -1;
	Initialize();
}

CProcedure::~CProcedure()
{
	Clean();
}

CImageProcessingManager* CProcedure::GetIPManager()
{
	if (m_pIPManager != NULL)
	{
		return m_pIPManager;
	}
	return NULL;
}

void CProcedure::Initialize()
{
	CImageProcessing* pIP = NULL;
	m_pIPManager = new CImageProcessingManager;

	pIP = new CIPixelTune;
	m_pIPManager->AddIP(pIP);
	// noise reduction
	pIP = new CIAverageBlur;
	m_pIPManager->AddIP(pIP);
	//
//	pIP = new CIBilateral;
//	m_pIPManager->AddIP(pIP);
	pIP = new CIDRC;
	m_pIPManager->AddIP(pIP);
//
	pIP = new CIRescale;
	m_pIPManager->AddIP(pIP);
//
	pIP = new CIGridRemove; // Grid Removal
	m_pIPManager->AddIP(pIP);
//
//	pIP = new CIMedianBlur;
//	m_pIPManager->AddIP(pIP);
//


	//pIP = new CISigmoidExpand;
	//m_pIPManager->AddIP(pIP);

	pIP = new CILookupTable;
	m_pIPManager->AddIP(pIP);
//
	pIP = new CIMSE;
	m_pIPManager->AddIP(pIP);

	//noise reduction
	//pIP = new CIAverageBlur;
	//m_pIPManager->AddIP(pIP);

	pIP = new CICLAHE;
	m_pIPManager->AddIP(pIP);
//
	pIP = new CIFFT; // Enhancement
	m_pIPManager->AddIP(pIP);
	
	//pIP = new CIGridRemove; // Grid Removal
	//m_pIPManager->AddIP(pIP);

	pIP = new CIBrightness;
	m_pIPManager->AddIP(pIP);

	pIP = new CIContrast;
	m_pIPManager->AddIP(pIP);

	pIP = new CIGamma;
	m_pIPManager->AddIP(pIP);

	pIP = new CISharpening;
	m_pIPManager->AddIP(pIP);


	pIP = new CIHistogram;
	m_pIPManager->AddIP(pIP);
}

void CProcedure::Clean()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	if (m_pIPManager != NULL)
	{
		m_pIPManager->Clean();
		delete m_pIPManager;
		m_pIPManager = NULL;

		//CString strProc = m_pProc->m_strProcName;
	
	}
}

void CProcedure::SetName(CString strName)
{
	if (strName.GetLength() > 0)
	{
		m_strProcName = strName;
	}
}
CString CProcedure::GetName()
{
	return m_strProcName;
}

void CProcedure::RunImageProcessing(CUniImage* pImage)
{
	CGeneralProgress prog;
	//CProgressArgument* pArg = new CProgressArgument;
	if (m_pIPManager != NULL)
	{
		int nSize = m_pIPManager->m_vIP.size();
		if (nSize> 0)
		{
			CMainFrame* pMainFrm = (CMainFrame*)AfxGetMainWnd();
			prog.Create(IDD_GENERAL_PROG, pMainFrm->GetMasterWnd());
			prog.SetWindowTextW(L"Image Processing is in progress.....");
			CRect rtWindow, rtClient;
			pMainFrm->GetWindowRect(rtWindow);
			prog.SetRange(0, nSize);
			prog.SetPos(0);
			prog.GetClientRect(rtClient);
			prog.MoveWindow(rtWindow.left + (rtWindow.Width() / 2) - (rtClient.Width() / 2), rtWindow.top + (rtWindow.Height() / 2) - (rtClient.Height() / 2), rtClient.Width() + 10, rtClient.Height() + 20);
			prog.ShowWindow(SW_SHOW);

			//UINT dwThreadID;
			//HANDLE hThread = NULL;
			//hThread = (HANDLE)_beginthreadex(NULL, 0, ProgressDisp, (void*)&pArg, 0, &dwThreadID);
			//CloseHandle(hThread);

			//while (1) {
			//	if (pArg->pProg == NULL) Sleep(50);
			//	else break;
			//}
			//pArg->nStart = 0; pArg->nEnd = nSize; pArg->nSetPos = 0;
			//pArg->pProg->SetRange(pArg->nStart, pArg->nEnd);
			//pArg->pProg->SetPos(pArg->nSetPos);
			CString strProcessingTime;
			UINT nTotalStart = GetTickCount();
			for (int i = 0; i < nSize; i++)
			{
				CImageProcessing* pIP = m_pIPManager->GetIPbyIndex(i);
				if (pIP != NULL)
				{
					if (pIP->IsUse() == TRUE)
					{
						UINT nStart = GetTickCount();

						pIP->Run(pImage);
						
						UINT nEnd = GetTickCount();

						strProcessingTime.Format(L"[Image Processing : %d] takes : %d msec \n", pIP->m_nType, nEnd - nStart);
						UniTrace(strProcessingTime);
					}
					prog.OnPaint();
					prog.SetPos(i);
					prog.Invalidate(TRUE);
					
					if (pIP->GetIPType() == IP_FFT)
					{
						pImage->SetAutoWindowWidthLevel();
						pImage->SetWindowWidthLevel(pImage->m_nWWidth, pImage->m_nWLevel);
					}
					//if (pIP->GetIPType() == IP_FFT)
					//{
					//	UINT nStart = GetTickCount();
					//	pIP->Run(pImage);
					//	UINT nEnd = GetTickCount();
					//	CString strProcessingTime;
					//	strProcessingTime.Format(L"Type: %d, Time: %d msec\n", pIP->m_nType, nEnd - nStart);
					//	UniTrace(strProcessingTime);
					//}
				}
			}
			UINT nTotalEnd = GetTickCount();
			strProcessingTime.Format(L"[Image Processing : %s] takes : %d msec total. \n", m_strProcName , nTotalEnd - nTotalStart);
			UniTrace(strProcessingTime);
			g_bStopProgress = TRUE;
		}
	}
	prog.DestroyWindow();
	//if (pArg != NULL) delete pArg;
}

void CProcedure::RunFirstImageProcessing(CUniImage* pImage)
{
	if (m_pIPManager != NULL)
	{
		int nSize = m_pIPManager->m_vIP.size();
		if (nSize> 0)
		{
//			for (int i = 0; i < nSize; i++)
			{
				//CImageProcessing* pIP = m_pIPManager->GetIPbyIndex(i);
				CImageProcessing* pIP = m_pIPManager->GetIPbyType(IP_PIXEL_TUNE);
				if (pIP != NULL)
				{
					pIP->Run(pImage);
				}
					//if (pIP->IsUse() == TRUE)
					//{
					//	pIP->Run(pImage);
					//}
			}
		}
	}
}

CProcedure& CProcedure::operator=(CProcedure& proc)
{
	if (this == &proc && &proc != NULL) return *this;

	m_strProcName = proc.m_strProcName;
	m_nIPKey = proc.m_nIPKey;

	if (proc.m_pIPManager != NULL)
	{
		int nSize = proc.m_pIPManager->m_vIP.size();
		for (int i = 0; i < nSize; i++)
		{
			CImageProcessing* pIP = proc.m_pIPManager->GetIPbyIndex(i);
			if (pIP != NULL)
			{
				m_pIPManager->SetImageProc(pIP);
			}
		}
	}
	return *this;
}

void CProcedure::SetIPMsg(int nType, CIPMsg msg)
{
	CImageProcessing* pIP = m_pIPManager->GetIPbyType(nType);
	if (pIP != NULL)
	{
		pIP->SetVariable(msg);
	}
	

}

CImageProcessing* CProcedure::GetIP(int nType)
{
	CImageProcessing* pIP = m_pIPManager->GetIPbyType(nType);
	if (pIP != NULL)
	{
		return pIP;
	}
	else
		return NULL;
}

UINT WINAPI ProgressDisp(void* pArg)
{
	CProgressArgument* pProgArg = (CProgressArgument*)pArg;
	pProgArg->pProg = new CGeneralProgress;
	CGeneralProgress* pDlg = pProgArg->pProg;
	g_bStopProgress = FALSE;
	//pDlg->SetRange(pProgArg->nStart, pProgArg->nEnd);
	//pDlg->SetPos(pProgArg->nSetPos);
	pDlg->DoModal();


	//while (1)
	//{
	//	Sleep(50);
	//	if (g_bStopProgress)
	//	{
	//		break;
	//	}
	//}
	if (pProgArg->pProg != NULL)
	{
		delete pProgArg->pProg;
	}
	return 0;
}