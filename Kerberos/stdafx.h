
// stdafx.h : 자주 사용하지만 자주 변경되지는 않는
// 표준 시스템 포함 파일 및 프로젝트 관련 포함 파일이 
// 들어 있는 포함 파일입니다.

#pragma once

#ifndef VC_EXTRALEAN
#define VC_EXTRALEAN            // 거의 사용되지 않는 내용은 Windows 헤더에서 제외합니다.
#endif

#include "targetver.h"

#define _ATL_CSTRING_EXPLICIT_CONSTRUCTORS      // 일부 CString 생성자는 명시적으로 선언됩니다.

// MFC의 공통 부분과 무시 가능한 경고 메시지에 대한 숨기기를 해제합니다.
#define _AFX_ALL_WARNINGS

#include <afxwin.h>         // MFC 핵심 및 표준 구성 요소입니다.
#include <afxext.h>         // MFC 확장입니다.
#include <afxole.h>
#include <afxadv.h>
#include <afxdisp.h>
#include <afx.h>
#include <wininet.h>
#include <gdiplus.h>
//using namespace Gdiplus;
#pragma comment(lib, "UxTheme.lib")
#include "ibpp.h"
//#include "MsgBox.h"
#include <XTToolkitPro.h>   // Codejock Software Components
#ifdef _DEBUG
#pragma comment(lib, "dcmtk.lib")
#else
#pragma comment(lib, "dcmtkR.lib")
#endif

// rayence detector integration
#define PATH_ROOT					_T("")
#define WM_COMPLETE_DAVINCI					WM_USER + 202
#define WM_USER_DAVINCI_ACQ_ERROR		WM_USER + 203
#define WM_USER_DAVINCI_ACQ_PROGRESS	WM_USER + 204
#define WM_USER_DAVINCI_ACQ_COMPLETE	WM_USER + 205
#define WM_USER_DAVINCI_CAL_ERROR		WM_USER + 206
#define WM_USER_DAVINCI_CAL_COMPLETE	WM_USER + 207
#define WM_USER_DAVINCI_ACQ_MODEL   	WM_USER + 208
#define WM_USER_UPDATE_MSG					WM_USER + 209

#define WM_USER_EXPOSE_UPDATE				WM_USER + 1234

// rayence detector integration

#include "dcmtk/config/osconfig.h"
#include "dcmtk/dcmdata/dctk.h"
#include "dcmtk/dcmimgle/dcmimage.h"
#include "dcmtk/dcmjpeg/djutils.h"
#include "dcmtk/dcmjpeg/djdecode.h"

#include "dcmtk/ofstd/ofstdinc.h"

// storescp includes
#include "dcmtk/ofstd/ofstd.h"
#include "dcmtk/ofstd/ofconapp.h"
#include "dcmtk/ofstd/ofdatime.h"
#include "dcmtk/dcmnet/dicom.h"         /* for DICOM_APPLICATION_ACCEPTOR */
#include "dcmtk/dcmnet/dimse.h"
#include "dcmtk/dcmnet/diutil.h"
#include "dcmtk/dcmnet/dcasccfg.h"      /* for class DcmAssociationConfiguration */
#include "dcmtk/dcmnet/dcasccff.h"      /* for class DcmAssociationConfigurationFile */
#include "dcmtk/dcmdata/dcfilefo.h"
#include "dcmtk/dcmdata/dcuid.h"
#include "dcmtk/dcmdata/dcdict.h"
#include "dcmtk/dcmdata/cmdlnarg.h"
#include "dcmtk/dcmdata/dcmetinf.h"
#include "dcmtk/dcmdata/dcuid.h"        /* for dcmtk version name */
#include "dcmtk/dcmdata/dcdeftag.h"
#include "dcmtk/dcmdata/dcdicent.h"		/* for cmove*/
#include "dcmtk/dcmdata/dcostrmz.h"     /* for dcmZlibCompressionLevel */

// storescu includes
#include "dcmtk/ofstd/ofstring.h"
#include "dcmtk/ofstd/ofstream.h"
//#include "dcmtk/dcmnet/dicom.h"      /* for DICOM_APPLICATION_REQUESTOR */
//#include "dcmtk/dcmnet/dimse.h"
#include "dcmtk/dcmnet/diutil.h"
//#include "dcmtk/dcmnet/dcasccfg.h"   /* for class DcmAssociationConfiguration */
//#include "dcmtk/dcmnet/dcasccff.h"   /* for class DcmAssociationConfigurationFile */
#include "dcmtk/dcmdata/dcdatset.h"
#include "dcmtk/dcmdata/dcmetinf.h"

#include "dcmtk/dcmdata/dcuid.h"     /* for dcmtk version name */
#include "dcmtk/dcmdata/dcostrmz.h"  /* for dcmZlibCompressionLevel */

#include "dcmtk/dcmnet/dstorscp.h"   /* for DcmStorageSCP */
#include "dcmtk/dcmnet/dstorscu.h"   /* for DcmStorageSCU */
#include "dcmtk/dcmjpeg/djdecode.h"  /* for JPEG decoders */
#include "dcmtk/dcmjpls/djdecode.h"  /* for JPEG-LS decoders */
#include "dcmtk/dcmdata/dcrledrg.h"  /* for RLE decoder */
#include "dcmtk/dcmjpeg/dipijpeg.h"  /* for dcmimage JPEG plugin */

#include "dcmtk/dcmimgle/dcmimage.h"
#include "dcmtk/dcmimage/diregist.h"   /* required to support color images */

#include "dcmtk/dcmdata/dcostrmb.h"

#include "dcmtk/dcmdata/libi2d/i2d.h"
#include "dcmtk/dcmdata/libi2d/i2djpgs.h"
#include "dcmtk/dcmdata/libi2d/i2dbmps.h"
#include "dcmtk/dcmdata/libi2d/i2dplsc.h"
#include "dcmtk/dcmdata/libi2d/i2dplvlp.h"
#include "dcmtk/dcmdata/libi2d/i2dplnsc.h"

// dcmpsprt
#include "dcmtk/dcmpstat/dviface.h"
#include "dcmtk/dcmpstat/dvpssp.h"
#include "dcmtk/ofstd/oflist.h"
#include "dcmtk/ofstd/ofstream.h"

#include "dcmtk/dcmjpeg/djencode.h"  /* for dcmjpeg encoders */
#include "dcmtk/dcmjpeg/djrplol.h"   /* for DJ_RPLossless */
#include "dcmtk/dcmjpeg/djrploss.h"  /* for DJ_RPLossy */
#include "dcmtk/dcmjpeg/dipijpeg.h"  /* for dcmimage JPEG plugin */
#include "dcmtk/dcmimage/diregist.h"  /* include to support color images */

#ifndef _AFX_NO_OLE_SUPPORT
#include <afxdtctl.h>           // Internet Explorer 4 공용 컨트롤에 대한 MFC 지원입니다.
#endif
#ifndef _AFX_NO_AFXCMN_SUPPORT
#include <afxcmn.h>             // Windows 공용 컨트롤에 대한 MFC 지원입니다.
#endif // _AFX_NO_AFXCMN_SUPPORT

#include <afxcontrolbars.h>     // MFC의 리본 및 컨트롤 막대 지원

#include "opencv2/opencv.hpp"
#include "opencv2/imgproc.hpp"
#include "opencv2/core/ocl.hpp"
#include "vic7defs.h"
#define min(x, y) __min(x, y)
#define max(x, y) __max(x, y)

#define VISION_MAKER
extern CRITICAL_SECTION g_CritTrace;
extern CRITICAL_SECTION g_CritTraceA;
extern BOOL g_bOutputDebug;

static void UniTrace(const wchar_t* szFormat, ...)
{
	COleDateTime oleDateTime;
	oleDateTime = COleDateTime::GetCurrentTime();

	EnterCriticalSection(&g_CritTrace);
	if (g_bOutputDebug == TRUE)
	{
		va_list vlMarker;
		wchar_t szTempBuf[4096];
		ZeroMemory(szTempBuf, 4096);

		va_start(vlMarker, szFormat);
		vswprintf(szTempBuf, 4096, szFormat, vlMarker);
		va_end(vlMarker);

		DWORD dwThreadID = 0, dwProcessID = 0;

		dwProcessID = GetCurrentProcessId();
		dwThreadID = GetCurrentThreadId();

		CStringW strPrintW, strW, strTemp;
		CStringA strHead, date, str;

		date = oleDateTime.Format(_T("%y-%m-%d (%H:%M:%S) "));
		strHead.Format(("[VM][PID:%08x][TID:%08x] "), dwProcessID, dwThreadID);
		strHead.MakeUpper();
		str = strHead + date;

		strW = str;
		strTemp = szTempBuf;
		strPrintW = strW + strTemp;
		OutputDebugStringW(strPrintW);

		//OutputDebugString(szTempBuf);
	}
	LeaveCriticalSection(&g_CritTrace);
};

static void UniTraceA(const char* szFormat, ...)
{
	COleDateTime oleDateTime;
	oleDateTime = COleDateTime::GetCurrentTime();
	EnterCriticalSection(&g_CritTraceA);
	if (g_bOutputDebug == TRUE)
	{
		//CString szTempBufW;
		char szTempBuf[4096];
		va_list vlMarker;

		va_start(vlMarker, szFormat);
		vsnprintf(szTempBuf, 4096, szFormat, vlMarker);
		va_end(vlMarker);
		//szTempBufW = szTempBuf;

		DWORD dwThreadID = 0, dwProcessID = 0;

		dwProcessID = GetCurrentProcessId();
		dwThreadID = GetCurrentThreadId();

		CStringW strPrintW, strW, strTemp;
		CStringA strHead, date, str;

		date = oleDateTime.Format(_T("%y-%m-%d (%H:%M:%S)  "));
		strHead.Format(("[VM][PID:%08x][TID:%08x] "), dwProcessID, dwThreadID);
		strHead.MakeUpper();
		str = strHead + date;

		strW = str;
		strTemp = szTempBuf;
		strPrintW = strW + strTemp;
		OutputDebugStringW(strPrintW);
		//OutputDebugString(szTempBufW.GetBuffer(0));
	}
	LeaveCriticalSection(&g_CritTraceA);
}

//static void UniTrace(const wchar_t* szFormat, ...)
//{
//	//if (g_bOutputDebug == TRUE)
//	{
//		va_list vlMarker;
//		wchar_t szTempBuf[4096];
//		ZeroMemory(szTempBuf, 4096);
//
//		va_start(vlMarker, szFormat);
//		vswprintf(szTempBuf, 4096, szFormat, vlMarker);
//		va_end(vlMarker);
//
//		OutputDebugString(szTempBuf);
//	}
//};
//
//static void UniTraceA(const char* szFormat, ...)
//{
//	//if (g_bOutputDebug == TRUE)
//	{
//		CString szTempBufW;
//		char szTempBuf[4096];
//		va_list vlMarker;
//
//		va_start(vlMarker, szFormat);
//		vsnprintf(szTempBuf, 4096, szFormat, vlMarker);
//		va_end(vlMarker);
//		szTempBufW = szTempBuf;
//		OutputDebugString(szTempBufW.GetBuffer(0));
//	}
//}
static CString GetString(int nNum)
{
	CString strNum;
	strNum.Format(L"%d", nNum);
	return strNum;
}






