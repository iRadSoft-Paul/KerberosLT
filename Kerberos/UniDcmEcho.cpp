#include "stdafx.h"
#include "UniDcmEcho.h"

#include "dcmtk/config/osconfig.h"    /* make sure OS specific configuration is included first */

#define INCLUDE_CSTDLIB
#define INCLUDE_CSTDIO
#define INCLUDE_CSTRING
#define INCLUDE_CSTDARG
#include "dcmtk/ofstd/ofstdinc.h"

#include "dcmtk/dcmnet/dimse.h"
#include "dcmtk/dcmnet/diutil.h"
#include "dcmtk/dcmdata/dcfilefo.h"
#include "dcmtk/dcmdata/dcdict.h"
#include "dcmtk/dcmdata/dcuid.h"
#include "dcmtk/dcmdata/cmdlnarg.h"
#include "dcmtk/ofstd/ofconapp.h"
#include "dcmtk/dcmdata/dcuid.h"      /* for dcmtk version name */

#define APPLICATIONTITLE     "ECHOSCU"
#define PEERAPPLICATIONTITLE "ANY-SCP"

static T_DIMSE_BlockingMode opt_blockMode = DIMSE_BLOCKING;
static int opt_dimse_timeout = 0;

static OFCondition cecho(T_ASC_Association * assoc, unsigned long num_repeat);

/* DICOM standard transfer syntaxes */
static const char* transferSyntaxes[] = {
	UID_LittleEndianImplicitTransferSyntax, /* default xfer syntax first */
	UID_LittleEndianExplicitTransferSyntax,
	UID_BigEndianExplicitTransferSyntax,
	UID_JPEGProcess1TransferSyntax,
	UID_JPEGProcess2_4TransferSyntax,
	UID_JPEGProcess3_5TransferSyntax,
	UID_JPEGProcess6_8TransferSyntax,
	UID_JPEGProcess7_9TransferSyntax,
	UID_JPEGProcess10_12TransferSyntax,
	UID_JPEGProcess11_13TransferSyntax,
	UID_JPEGProcess14TransferSyntax,
	UID_JPEGProcess15TransferSyntax,
	UID_JPEGProcess16_18TransferSyntax,
	UID_JPEGProcess17_19TransferSyntax,
	UID_JPEGProcess20_22TransferSyntax,
	UID_JPEGProcess21_23TransferSyntax,
	UID_JPEGProcess24_26TransferSyntax,
	UID_JPEGProcess25_27TransferSyntax,
	UID_JPEGProcess28TransferSyntax,
	UID_JPEGProcess29TransferSyntax,
	UID_JPEGProcess14SV1TransferSyntax,
	UID_RLELosslessTransferSyntax,
	UID_DeflatedExplicitVRLittleEndianTransferSyntax,
	UID_JPEGLSLosslessTransferSyntax,
	UID_JPEGLSLossyTransferSyntax,
	UID_JPEG2000LosslessOnlyTransferSyntax,
	UID_JPEG2000TransferSyntax,
	UID_JPEG2000Part2MulticomponentImageCompressionLosslessOnlyTransferSyntax,
	UID_JPEG2000Part2MulticomponentImageCompressionTransferSyntax,
	UID_MPEG2MainProfileAtMainLevelTransferSyntax,
	UID_MPEG2MainProfileAtHighLevelTransferSyntax,
	UID_MPEG4HighProfileLevel4_1TransferSyntax,
	UID_MPEG4BDcompatibleHighProfileLevel4_1TransferSyntax,
	UID_MPEG4HighProfileLevel4_2_For2DVideoTransferSyntax,
	UID_MPEG4HighProfileLevel4_2_For3DVideoTransferSyntax,
	UID_MPEG4StereoHighProfileLevel4_2TransferSyntax,
	UID_HEVCMainProfileLevel5_1TransferSyntax,
	UID_HEVCMain10ProfileLevel5_1TransferSyntax
};

// ********************************************

#define SHORTCOL 4
#define LONGCOL 19

CUniDcmEcho::CUniDcmEcho()
{
}


CUniDcmEcho::~CUniDcmEcho()
{
}

void CUniDcmEcho::SetEchoDest(CString strPeerIPAddr, CString strPeerAET, CString strOurAET, UINT nPeerPortNo)
{
	m_strPeerIPAddr = strPeerIPAddr;
	m_strPeerAET = strPeerAET;
	m_strOurAET = strOurAET;
	m_nPeerPortNo = nPeerPortNo;
}

BOOL CUniDcmEcho::Echo()
{
	BOOL bSuccess = FALSE;
	const char *     opt_peer = NULL;
	OFCmdUnsignedInt opt_port = 104;
	const char *     opt_peerTitle = PEERAPPLICATIONTITLE;
	const char *     opt_ourTitle = APPLICATIONTITLE;
	OFCmdUnsignedInt opt_maxReceivePDULength = ASC_DEFAULTMAXPDU;
	OFCmdUnsignedInt opt_repeatCount = 1;
	OFBool           opt_abortAssociation = OFFalse;
	OFCmdUnsignedInt opt_numXferSyntaxes = 1;
	OFCmdUnsignedInt opt_numPresentationCtx = 1;
	OFCmdUnsignedInt maxXferSyntaxes = OFstatic_cast(OFCmdUnsignedInt, (DIM_OF(transferSyntaxes)));
	OFBool           opt_secureConnection = OFFalse; /* default: no secure connection */
	int opt_acse_timeout = 30;

	T_ASC_Network *net;
	T_ASC_Parameters *params;
	DIC_NODENAME peerHost;
	T_ASC_Association *assoc;
	OFString temp_str;

	OFStandard::initializeNetwork();

	char tempstr[20];

	opt_peer = m_strPeerIPAddr;
	opt_port = m_nPeerPortNo;

	opt_ourTitle = m_strOurAET;
	opt_peerTitle = m_strPeerAET;

	/* make sure data dictionary is loaded */
	if (!dcmDataDict.isDictionaryLoaded())
	{
		;
		//OFLOG_WARN(echoscuLogger, "no data dictionary loaded, check environment variable: "
		//	<< DCM_DICT_ENVIRONMENT_VARIABLE);
	}

	/* initialize network, i.e. create an instance of T_ASC_Network*. */
	OFCondition cond = ASC_initializeNetwork(NET_REQUESTOR, 0, opt_acse_timeout, &net);
	if (cond.bad()) {
		return FALSE;
	}

	/* initialize association parameters, i.e. create an instance of T_ASC_Parameters*. */
	cond = ASC_createAssociationParameters(&params, opt_maxReceivePDULength);
	if (cond.bad()) {
		return FALSE;
	}

	/* sets this application's title and the called application's title in the params */
	/* structure. The default values to be set here are "STORESCU" and "ANY-SCP". */
	ASC_setAPTitles(params, opt_ourTitle, opt_peerTitle, NULL);

	/* Set the transport layer type (type of network connection) in the params */
	/* structure. The default is an insecure connection; where OpenSSL is  */
	/* available the user is able to request an encrypted,secure connection. */
	cond = ASC_setTransportLayerType(params, opt_secureConnection);
	if (cond.bad()) {
		return FALSE;
	}

	/* Figure out the presentation addresses and copy the */
	/* corresponding values into the association parameters.*/
	sprintf(peerHost, "%s:%d", opt_peer, OFstatic_cast(int, opt_port));
	ASC_setPresentationAddresses(params, OFStandard::getHostName().c_str(), peerHost);

	/* Set the presentation contexts which will be negotiated */
	/* when the network connection will be established */
	int presentationContextID = 1; /* odd byte value 1, 3, 5, .. 255 */
	for (unsigned long ii = 0; ii<opt_numPresentationCtx; ii++)
	{
		cond = ASC_addPresentationContext(params, presentationContextID, UID_VerificationSOPClass,
			transferSyntaxes, OFstatic_cast(int, opt_numXferSyntaxes));
		presentationContextID += 2;
		if (cond.bad())
		{
			return FALSE;
		}
	}
	/* create association, i.e. try to establish a network connection to another */
	/* DICOM application. This call creates an instance of T_ASC_Association*. */

	cond = ASC_requestAssociation(net, params, &assoc);
	if (cond.bad()) {
		if (cond == DUL_ASSOCIATIONREJECTED)
		{
			T_ASC_RejectParameters rej;

			ASC_getRejectParameters(params, &rej);
			//OFLOG_FATAL(echoscuLogger, "Association Rejected:" << OFendl << ASC_printRejectParameters(temp_str, &rej));
			return FALSE;
		}
		else {
			//OFLOG_FATAL(echoscuLogger, "Association Request Failed: " << DimseCondition::dump(temp_str, cond));
			return FALSE;
		}
	}

	/* dump the presentation contexts which have been accepted/refused */
	//OFLOG_DEBUG(echoscuLogger, "Association Parameters Negotiated:" << OFendl << ASC_dumpParameters(temp_str, params, ASC_ASSOC_AC));

	/* count the presentation contexts which have been accepted by the SCP */
	/* If there are none, finish the execution */
	if (ASC_countAcceptedPresentationContexts(params) == 0) {
		//OFLOG_FATAL(echoscuLogger, "No Acceptable Presentation Contexts");
		return FALSE;
	}

	/* dump general information concerning the establishment of the network connection if required */
	//OFLOG_INFO(echoscuLogger, "Association Accepted (Max Send PDV: " << assoc->sendPDVLength << ")");

	/* do the real work, i.e. send a number of C-ECHO-RQ messages to the DICOM application */
	/* this application is connected with and handle corresponding C-ECHO-RSP messages. */
	cond = cecho(assoc, opt_repeatCount);

	if (cond.good())
		bSuccess = TRUE;
	/* tear down association, i.e. terminate network connection to SCP */
	if (cond == EC_Normal)
	{
		if (opt_abortAssociation) {
			//OFLOG_INFO(echoscuLogger, "Aborting Association");
			cond = ASC_abortAssociation(assoc);
			if (cond.bad())
			{
				//OFLOG_FATAL(echoscuLogger, "Association Abort Failed: " << DimseCondition::dump(temp_str, cond));
				//return FALSE;
			}
		}
		else {
			/* release association */
			//OFLOG_INFO(echoscuLogger, "Releasing Association");
			cond = ASC_releaseAssociation(assoc);
			if (cond.bad())
			{
				//OFLOG_FATAL(echoscuLogger, "Association Release Failed: " << DimseCondition::dump(temp_str, cond));
				//return FALSE;
			}
		}
	}
	else if (cond == DUL_PEERREQUESTEDRELEASE)
	{
		//OFLOG_FATAL(echoscuLogger, "Protocol Error: Peer requested release (Aborting)");
		//OFLOG_INFO(echoscuLogger, "Aborting Association");
		cond = ASC_abortAssociation(assoc);
		if (cond.bad()) {
			//OFLOG_FATAL(echoscuLogger, "Association Abort Failed: " << DimseCondition::dump(temp_str, cond));
			return FALSE;
		}
	}
	else if (cond == DUL_PEERABORTEDASSOCIATION)
	{
		;//OFLOG_INFO(echoscuLogger, "Peer Aborted Association");
		return FALSE;
	}
	else
	{
		//OFLOG_ERROR(echoscuLogger, "Echo SCU Failed: " << DimseCondition::dump(temp_str, cond));
		//OFLOG_INFO(echoscuLogger, "Aborting Association");
		cond = ASC_abortAssociation(assoc);
		if (cond.bad()) {
			//OFLOG_FATAL(echoscuLogger, "Association Abort Failed: " << DimseCondition::dump(temp_str, cond));
			return FALSE;
		}
	}

	/* destroy the association, i.e. free memory of T_ASC_Association* structure. This */
	/* call is the counterpart of ASC_requestAssociation(...) which was called above. */
	cond = ASC_destroyAssociation(&assoc);
	if (cond.bad()) {
		//OFLOG_FATAL(echoscuLogger, DimseCondition::dump(temp_str, cond));
		//exit(1);
	}

	/* drop the network, i.e. free memory of T_ASC_Network* structure. This call */
	/* is the counterpart of ASC_initializeNetwork(...) which was called above. */
	cond = ASC_dropNetwork(&net);
	if (cond.bad()) {
		//OFLOG_FATAL(echoscuLogger, DimseCondition::dump(temp_str, cond));
		//exit(1);
	}

	OFStandard::shutdownNetwork();


	return bSuccess;
}

static OFCondition
echoSCU(T_ASC_Association * assoc)
/*
* This function will send a C-ECHO-RQ over the network to another DICOM application
* and handle the response.
*
* Parameters:
*   assoc - [in] The association (network connection to another DICOM application).
*/
{
	DIC_US msgId = assoc->nextMsgID++;
	DIC_US status;
	DcmDataset *statusDetail = NULL;

	/* dump information if required */
	//OFLOG_INFO(echoscuLogger, "Sending Echo Request (MsgID " << msgId << ")");

	/* send C-ECHO-RQ and handle response */
	OFCondition cond = DIMSE_echoUser(assoc, msgId, opt_blockMode, opt_dimse_timeout, &status, &statusDetail);

	/* depending on if a response was received, dump some information */
	if (cond.good()) {
		//OFLOG_INFO(echoscuLogger, "Received Echo Response (" << DU_cechoStatusString(status) << ")");
	}
	else {
		OFString temp_str;
		//OFLOG_ERROR(echoscuLogger, "Echo Failed: " << DimseCondition::dump(temp_str, cond));
	}

	/* check for status detail information, there should never be any */
	if (statusDetail != NULL) {
		//OFLOG_DEBUG(echoscuLogger, "Status Detail (should never be any):" << OFendl << DcmObject::PrintHelper(*statusDetail));
		delete statusDetail;
	}

	/* return result value */
	return cond;
}

static OFCondition
cecho(T_ASC_Association * assoc, unsigned long num_repeat)
/*
* This function will send num_repeat C-ECHO-RQ messages to the DICOM application
* this application is connected with and handle corresponding C-ECHO-RSP messages.
*
* Parameters:
*   assoc      - [in] The association (network connection to another DICOM application).
*   num_repeat - [in] The amount of C-ECHO-RQ messages which shall be sent.
*/
{
	OFCondition cond = EC_Normal;
	unsigned long n = num_repeat;

	/* as long as no error occurred and the counter does not equal 0 */
	/* send an C-ECHO-RQ and handle the response */
	while (cond.good() && n--) cond = echoSCU(assoc);

	return cond;
}
