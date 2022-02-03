#pragma once
#ifndef _DEFINITION_H_
#define _DEFINITION_H_

#define MIX_DET			0
#define LGDXD				1
#define HAD					2
#define RAY_DXD			3

#define EXAM_LIST		100
#define EXAM_HISTORY	101
#define EXAM_Activated	102
#define EXAM_CLOSE		103
#define ORDER_LIST		104
#define QUERY_LIST		105

// Attributes to display
// Multi Language
#define LANG_KOREAN				0x412
#define LANG_US_ENG				0x409
#define LANG_JAPANESE			0x411

#define DEFAULT_BK_COL					RGB(37, 37, 38)
#define DEFAULT_BK_COL_VS2012		RGB(51, 55, 33)
#define DEFAULT_BK_COL_LIGHT		RGB(77, 77, 78)
#define DEFAULT_BK_COL_GRID			RGB(150, 150, 150)
#define DEFAULT_TAB_OUTLINE_COL  RGB(200, 200, 200)
#define DEFAULT_BK_SELECT				RGB(0, 122, 204)
#define DEFAULT_WHITE					RGB(240, 240, 240)
#define DEFAULT_BTN_BK_OUTLINE_COL_VS2012		RGB(67, 67, 70)
#define DEFAULT_BTN_BK_COL_VS2012						RGB(45, 45, 48)

// Patient
#define PATIENT_ID			1000
#define PATIENT_NAME		1001
#define PATIENT_SEX			1002
#define PATIENT_BIRTHDATE	1003
#define PATIENT_AGE			1004
#define PATIENT_SSN			1005
#define OTHER_PATIENT_ID	1006

// Study
#define STUDY_KEY			1019
#define SOP_CLASS_UID		1020
#define STUDY_DATETIME		1021
#define ACCESSION_NO		1022
#define MODALITY			1023
#define STUDY_DESCRIPTION	1024
#define STUDY_INSTANCE_UID	1025
#define STUDY_ID			1026
#define STUDY_COMMENTS		1027
#define INSTITUTION_NAME	1028
#define BODY_PART			1029
#define STUDY_SERIES_COUNT	1030
#define STUDY_IMAGE_COUNT	1031
#define RESERVED1			1032
#define RESERVED2			1033	
#define RESERVED3			1034
#define STUDY_LEVEL			1035

#define ORDER_KEY			1036
#define MERGE_KEY			1037
#define UPDATE_DTTM			1038
#define REGISTRATION_NO		1039
#define AETITLE				1040
#define ASSIGNED_USER		1041
#define PRIORITY			1042
#define MEMO				1043
#define REQUEST_DEPARTMENT	1044
#define REFER_DOCTOR		1045
#define CONSULT_DOCTOR		1046
#define ATTEND_DOCTOR		1047
#define SPECIALTY			1048
#define SPECIAL_NEEDS		1049
#define COMMENTS			1050
#define PROC_CODE			1051
#define DESTINATION			1052
#define SCHEDULED_STATION	1053

// Series
#define SERIES_INSTANCE_UID	1060
#define SERIES_NO			1061
#define SERIES_DATE_TIME	1062
#define SERIES_DESCRIPTION	1063
#define SERIES_IMAGE_COUNT	1064

// Image
#define IMAGE_TYPE			1080
#define SOP_INSTANCE_UID	1081
#define INSTANCE_NO			1082
#define CONTENT_DATE_TIME	1083
#define SOP_CLASS_UID		1084
// Others
//#define AE_TITLE					1085

// View Type on Worklist
#define SEARCH_VIEW				10000
#define EXAM_LIST_VIEW			10001
#define EXAM_HISTORY_VIEW	10002
#define WS_TITLE_BAR				10003
#define ORDER_LIST_VIEW		10004
#define SERIES_LIST_VIEW		10005
#define IMAGE_LIST_VIEW			10006
#define LAST_SELECTED_VIEW  10007
#define SEARCH_VIEW_EDITL		10008
#define SEARCH_VIEW_EDITR	10009
#define SEARCH_VIEW_MWL		10010

// Command
#define UPDATE_EXAMLIST_VIEW	1000
#define UPDATE_MWL						1001
#define CAPTURE_SELECTED_MWL 1002
#define CAPTURE_EXAMLIST_VIEW_EDIT 1001
#define MATCH_SEARCH_VIEW			1004

// STUDY LEVEL
#define STL_ARRIVED					100
#define STL_CHECKED					150
#define STL_MATCHED					200
#define STL_REPORTED					300
#define STL_APPROVED					400
#define STL_REPORTING				250

// STUDY STATUS
#define STS_ALL					0
#define STS_MWL					100
#define STS_EXAM					200
#define STS_SENT					300
#define STS_SENT_FAIL			400

// STUDY TYPE
#define DEFAULT_STUDY	0
#define COMPARE_STUDY	1

// User Message
#define WM_SCOUT_MSG				10000
#define WM_CLOSE_STUDY				10001
#define WM_PRINT_MSG_CLOSE			10002
#define WM_FREE_LAYOUT_SELECTED		10003
#define WM_PRINT_IMAGE_SCROLL_PREV	10004
#define WM_PRINT_IMAGE_SCROLL_NEXT	10005


// Annotation selection type
#define SELECT_NONE		0
#define SELECT_POINT	1
#define SELECT_OBJECT	2

// Annotation Drawing type
#define OB_NONE			0
#define OB_LINE			1
#define OB_ARROW		2

// Annotation seleting type
#define ANNOT_MODE_NEW					0
#define ANNOT_MODE_SELECT_GRIP			1
#define ANNOT_MODE_SELECT_OB_SINGLE		2
#define ANNOT_MODE_SELECT_OB_MULTI		3

#define PI 3.14159

// User Message
//#define WM_SCOUT_MSG				10000
#define WM_CLOSE_STUDY				10001
#define WM_PRINT_MSG_CLOSE			10002
#define WM_FREE_LAYOUT_SELECTED		10003
#define WM_PRINT_IMAGE_SCROLL_PREV	10004
#define WM_PRINT_IMAGE_SCROLL_NEXT	10005

#define TOOL_LINE			10
#define TOOL_RECT			20
#define TOOL_STATIC_TEXT	30
#define TOOL_DYNAMIC_TEXT	40
#define TOOL_IMAGE_RECT		50
#define TOOL_INFO_BAR		60
#define TOOL_INFO_BAR2		61

#define PRINT_PAPER_A4 1 // 210 x 297
#define PRINT_PAPER_B5 2 // 182 x 257
#define PRINT_PAPER_A3 3 // 297 x 420
#define PRINT_PAPER_B4 4 // 257 x 364
#define PRINT_FILM_8INX10IN   5//  20.32 x 25.4
#define PRINT_FILM_10INX12IN  6// 25.4  x 30.48
#define PRINT_FILM_10INX14IN  7// 30.48 x 35.56
#define PRINT_FILM_11INX14IN  8// 27.94 x 35.56
#define PRINT_FILM_14INX14IN  9// 35.56 x 35.56
#define PRINT_FILM_14INX17IN  10// 35.56 x 43.18

#define IDC_BTN_PREV	13100
#define IDC_BTN_NEXT	13101

#define DXD_MAN_LGE		0


class CObAttribute {
public:
	CObAttribute() {
		m_colorPen = 0;
		m_colorRect = 0;
		m_colorFont = 0;
		m_strFont = L"Arial";
		m_nPenWidth = 1;
		m_nFontSize = 10;
		m_pImageDes = NULL;
		m_nAlign = 0;
		m_nStudyDateType = 0;
		m_nGridSize = 0;
	};
	~CObAttribute() {};
public:
	COLORREF m_colorPen;
	COLORREF m_colorFont;
	COLORREF m_colorRect;
	CString m_strFont;
	int m_nPenWidth;
	int m_nRectWidth;
	int m_nFontSize;
	int m_nAlign; // 0 left, 1 center, 2 right
	int m_nStudyDateType;
	int m_nGridSize;
	imgdes* m_pImageDes;

	CString m_strImagePath;
	CString m_strStaticText;
	CString m_strDynamicText;
	CString m_strInfoBar1;
	CString m_strInfoBar2;
};

class CCoordinateMsg
{
public:
	CCoordinateMsg() {
		m_nRotateAngle = 0;
		m_nZoomDiffX = 0, m_nZoomDiffY = 0;
		m_fDisplayRate = 1.0;
		m_fZoomRate = 1.0;
		m_bFlip = FALSE;
		m_bReverse = FALSE;
		m_ptImageCenter = CPoint(0, 0);
		m_rtDisplay = CRect(0, 0, 0, 0);
		m_rtClient = CRect(0, 0, 0, 0);
		m_nZDiffX = 0, m_nZDiffY = 0;
		m_fPanMoveX = 0, m_fPanMoveY = 0;
		m_fPixelSpacingX = 0.0;
		m_fPixelSpacingY = 0.0;
		m_nWindowWidth = 0;
		m_nWindowLevel = 0;
		m_bInverse = 0;
		m_ptClickStart = CPoint(0, 0);
		m_ptDisplay = CPoint(0, 0);
		m_pUniImage = NULL;
		m_bFitRotate = FALSE;
		m_nFitOffsetX = 0;
		m_nFitOffsetY = 0;
	};
	~CCoordinateMsg() {};
	CCoordinateMsg& operator= (const CCoordinateMsg& msg)
	{
		if (this == &msg) return *this;
		m_nRotateAngle = msg.m_nRotateAngle;
		m_nZoomDiffX = msg.m_nZoomDiffX;
		m_nZoomDiffY = msg.m_nZoomDiffY;
		m_fDisplayRate = msg.m_fDisplayRate;
		m_fZoomRate = msg.m_fZoomRate;
		m_bFlip = msg.m_bFlip;
		m_bReverse = msg.m_bReverse;
		m_ptImageCenter = msg.m_ptImageCenter;
		m_rtDisplay = msg.m_rtDisplay;
		m_rtClient = msg.m_rtClient;
		m_nZDiffX = msg.m_nZDiffX; m_nZDiffY = msg.m_nZDiffY;
		m_fPanMoveX = msg.m_fPanMoveX; m_fPanMoveY = msg.m_fPanMoveY;
		if (msg.m_fPixelSpacingX > 0 && msg.m_fPixelSpacingY > 0)
		{
			m_fPixelSpacingX = msg.m_fPixelSpacingX;
			m_fPixelSpacingY = msg.m_fPixelSpacingY;
		}
		if (msg.m_nWindowLevel > 0 && m_nWindowWidth > 0)
		{
			m_nWindowWidth = msg.m_nWindowWidth;
			m_nWindowLevel = msg.m_nWindowLevel;
		}
		m_bInverse = msg.m_bInverse;
		m_ptClickStart = msg.m_ptClickStart;
		m_ptDisplay = msg.m_ptDisplay;
		m_bFitRotate = msg.m_bFitRotate;
		m_nFitOffsetX = msg.m_nFitOffsetX;
		m_nFitOffsetY = msg.m_nFitOffsetY;

		return *this;
	}
	int		m_nRotateAngle;
	int		m_nZoomDiffX, m_nZoomDiffY; // for point zoom
	int		m_nZDiffX, m_nZDiffY; // back to rtDisplay(display when fit)
	float	m_fDisplayRate;
	float	m_fZoomRate;
	float	m_fPanMoveX;
	float	m_fPanMoveY;

	float m_fPixelSpacingX;
	float m_fPixelSpacingY;

	int		m_nWindowWidth;
	int		m_nWindowLevel;

	BOOL	m_bFitRotate;
	int		m_nFitOffsetX;
	int		m_nFitOffsetY;

	BOOL	m_bFlip;
	BOOL	m_bReverse;
	CPoint  m_ptImageCenter;
	CRect	m_rtDisplay;
	CRect   m_rtClient;

	int m_bInverse;
	CPoint m_ptClickStart;
	CPoint m_ptDisplay;
	void* m_pUniImage; // added to cal roi in annotation draw function.
};


class CRoiInfoMsg
{
public:
	CRoiInfoMsg() {
		m_fAve = 0;
		m_fStd = 0;
		m_nMaxVal = 0;
		m_nMinVal = 0;
		m_nTotalPixelNo = 0;
		m_nSumVal = 0;

	};
	~CRoiInfoMsg() {};
	float m_fAve;
	float m_fStd;
	int m_nMaxVal;
	int m_nMinVal;
	int m_nTotalPixelNo;
	__int64 m_nSumVal;

	BOOL IsEmpty() {
		if (m_nTotalPixelNo == 0) return TRUE;
		else return FALSE;
	};
};

class CPoint64
{
public:
	CPoint64() { x = 0; y = 0; };
	CPoint64(__int64 x64, __int64 y64) { x = x64; y = y64; };
	~CPoint64() {};
	__int64 x;
	__int64 y;
	CPoint64& operator=(const CPoint64& pt) { x = pt.x; y = pt.y; return *this; };
};
#endif