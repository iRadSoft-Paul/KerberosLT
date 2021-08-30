#pragma once

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#include "dcmtk/dcmnet/dfindscu.h"
#include "dcmtk/dcmnet/diutil.h"
#include "dcmtk/dcmdata/cmdlnarg.h"
#include "dcmtk/ofstd/ofconapp.h"
#include "dcmtk/dcmdata/dcdict.h"
#include "dcmtk/dcmdata/dcostrmz.h"   /* for dcmZlibCompressionLevel */

using namespace std;


class CFindSCU
{
public:
	CFindSCU();
	~CFindSCU();
public:
	BOOL Query(const char *currentFilename, const char* abstractSyntax, OFBool extractResponsesToFile, const char* outputDirectory,
		const char* ourAETitle, const char* peerHostname, const char* peerAETitle, OFCmdUnsignedInt port = 104, OFCmdUnsignedInt repeatCount = 1);
public:
	OFList<OFString>      fileNameList;
	OFBool                opt_abortAssociation;
	const char *          opt_abstractSyntax;
	int                   opt_acse_timeout;
	T_DIMSE_BlockingMode  opt_blockMode;
	OFCmdSignedInt        opt_cancelAfterNResponses;
	int                   opt_dimse_timeout;
	int                   opt_outputResponsesToLogger;
	OFBool                opt_extractResponsesToFile;
	OFString              opt_outputDirectory;
	OFCmdUnsignedInt      opt_maxReceivePDULength;
	E_TransferSyntax      opt_networkTransferSyntax;
	const char *          opt_ourTitle;
	const char *          opt_peer;
	const char *          opt_peerTitle;
	OFCmdUnsignedInt      opt_port;
	OFCmdUnsignedInt      opt_repeatCount;
	OFBool                opt_secureConnection; /* default: no secure connection */
	OFList<OFString>      overrideKeys;
	OFBool                opt_automaticDataCorrection;
};


class CUniAttribute;
class CFindQuery
{
public:
	CFindQuery();
	~CFindQuery();

	CString m_strAET;
	CString m_strPID;
	CString m_strPName;
	CString m_strBirthDate;
	CString m_strAcn;
	CString m_strModality;
	CString m_strDate;
	CString m_strRefPhy;
	CString m_strSpecificCharactor;
	CString m_strScheduledStudyDesc;
	void SetCond(CUniAttribute* pAtt, CString strValue);
	DcmDataset* BuildQuerySeriesDCMFile(CString strDirectory);
	//void SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, CString strValue);
	//void SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, int nValue);
	

	void QueryMWL(CString strQueryDir, CString strResultDir);

	BOOL AccessFile(CString strPath);
	BOOL ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive);
	BOOL RemoveAllDirectory(CString strPath, CString strOriginPath);
	BOOL RemoveAllDirectoryWrap(CString strPath);
	CString GetDttmStr(CString strDate, CString strTime);
	CString CalAge(CString strBirthdate);
	CString CheckSpecificCharactor(OFString strValue);
};

