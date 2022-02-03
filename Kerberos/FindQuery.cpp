#include "stdafx.h"
#include "FindQuery.h"
#include "UniAttribute.h"
#include "definition.h"
#include "UserProfile.h"
#include "UniDataBox.h"
#include "LangCode.h"
#include "MsgBox.h"
#include "Study.h"
#include "StudyContent.h"
#include "StudyManager.h"
#include "resource.h"
#include "LangCode.h"
#include "UTF8Conv.h"
#include "dcmtk/dcmdata/dcspchrs.h"
#include "dcmtk/dcmdata/dcitem.h"
#include "dcmtk/dcmdata/dcbytstr.h"
#include "dcmtk/dcmdata/dcdeftag.h"
#include "UniDcmHeader.h"

CFindSCU::CFindSCU()
{
	opt_abortAssociation = OFFalse;
	opt_abstractSyntax = UID_FINDModalityWorklistInformationModel;
	opt_acse_timeout = 30;
	opt_blockMode = DIMSE_BLOCKING;
	opt_cancelAfterNResponses = -1;
	opt_dimse_timeout = 0;
	opt_outputResponsesToLogger = 0;
	opt_extractResponsesToFile = OFFalse;
	opt_outputDirectory = ".";
	opt_maxReceivePDULength = ASC_DEFAULTMAXPDU;
	opt_networkTransferSyntax = EXS_Unknown;
	opt_ourTitle = "UNIVIEW";
	opt_peer;
	opt_peerTitle = "ANY-SCP";
	opt_port = 104;
	opt_repeatCount = 1;
	opt_secureConnection = OFFalse; /* default: no secure connection */
	opt_automaticDataCorrection = OFFalse;
}


CFindSCU::~CFindSCU()
{
}

BOOL CFindSCU::Query(const char *currentFilename, const char* abstractSyntax, OFBool extractResponsesToFile, const char* outputDirectory,
	const char* ourAETitle, const char* peerHostname, const char* peerAETitle, OFCmdUnsignedInt port, OFCmdUnsignedInt repeatCount)
{
	OFStandard::initializeNetwork();

	opt_abstractSyntax = abstractSyntax;

	//if (cmd.findOption("--worklist")) opt_abstractSyntax = UID_FINDModalityWorklistInformationModel;
	//if (cmd.findOption("--patient"))  opt_abstractSyntax = UID_FINDPatientRootQueryRetrieveInformationModel;
	//if (cmd.findOption("--study"))    opt_abstractSyntax = UID_FINDStudyRootQueryRetrieveInformationModel;
	//if (cmd.findOption("--psonly"))   opt_abstractSyntax = UID_RETIRED_FINDPatientStudyOnlyQueryRetrieveInformationModel;

	opt_ourTitle = ourAETitle;
	opt_peerTitle = peerAETitle;
	opt_peer = peerHostname;
	opt_port = port;
	opt_networkTransferSyntax = EXS_LittleEndianExplicit;

	//if (cmd.findOption("--enable-new-vr")) dcmEnableGenerationOfNewVRs();
	//if (cmd.findOption("--disable-new-vr")) dcmDisableGenerationOfNewVRs();
	//dcmConnectionTimeout.set(OFstatic_cast(Sint32, opt_timeout));


	//if (cmd.findOption("--max-pdu")) app.checkValue(cmd.getValueAndCheckMinMax(opt_maxReceivePDULength, ASC_MINIMUMPDUSIZE, ASC_MAXIMUMPDUSIZE));
	//if (cmd.findOption("--repeat"))  app.checkValue(cmd.getValueAndCheckMin(opt_repeatCount, 1));
	//if (cmd.findOption("--abort"))   opt_abortAssociation = OFTrue;
	//if (cmd.findOption("--cancel"))  app.checkValue(cmd.getValueAndCheckMin(opt_cancelAfterNResponses, 0));

	opt_repeatCount = repeatCount;
	opt_outputDirectory = outputDirectory;
	//if (cmd.findOption("--output-directory")) app.checkValue(cmd.getValue(opt_outputDirectory));

	//opt_automaticDataCorrection = OFTrue;
	opt_automaticDataCorrection = OFFalse;

	//if (cmd.findOption("--enable-correction")) opt_automaticDataCorrection = OFTrue;
	//if (cmd.findOption("--disable-correction")) opt_automaticDataCorrection = OFFalse;



	//if (cmd.findOption("--show-responses")) opt_outputResponsesToLogger = 1;
	//if (cmd.findOption("--hide-responses")) opt_outputResponsesToLogger = 2;

	opt_extractResponsesToFile = extractResponsesToFile;
	//if (cmd.findOption("--extract")) opt_extractResponsesToFile = OFTrue;

	/* finally parse filenames */
	if (access(currentFilename, R_OK) < 0)
	{
		return FALSE;
	}
	else
	{
		fileNameList.push_back(currentFilename);
	}

	/* make sure data dictionary is loaded */
	//if (!dcmDataDict.isDictionaryLoaded())
	//{
	//	OFLOG_WARN(findscuLogger, "no data dictionary loaded, check environment variable: "
	//		<< DCM_DICT_ENVIRONMENT_VARIABLE);
	//}

	/* make sure that output directory can be used (if needed) */
	if (opt_extractResponsesToFile)
	{
		if (!OFStandard::dirExists(opt_outputDirectory))
		{
			return FALSE;
		}
		else if (!OFStandard::isWriteable(opt_outputDirectory))
		{
			return FALSE;
		}
	}

	// enabled or disable removal of trailing padding
	dcmEnableAutomaticInputDataCorrection.set(opt_automaticDataCorrection);

	// declare findSCU handler and initialize network
	DcmFindSCU findscu;
	OFCondition cond = findscu.initializeNetwork(opt_acse_timeout);
	if (cond.bad()) {
		return FALSE;
	}

	// do the main work: negotiate network association, perform C-FIND transaction,
	// process results, and finally tear down the association.
	cond = findscu.performQuery(
		opt_peer,
		opt_port,
		opt_ourTitle,
		opt_peerTitle,
		opt_abstractSyntax,
		opt_networkTransferSyntax,
		opt_blockMode,
		opt_dimse_timeout,
		opt_maxReceivePDULength,
		opt_secureConnection,
		opt_abortAssociation,
		opt_repeatCount,
		opt_extractResponsesToFile,
		opt_cancelAfterNResponses,
		&overrideKeys,
		NULL, /* we want to use the default callback */
		&fileNameList,
		opt_outputDirectory.c_str());

	if (cond.bad())
	{
		findscu.dropNetwork();
		OFStandard::shutdownNetwork();
		if (cond.bad()) return FALSE;
	}
	else
	{
		// destroy network structure
		cond = findscu.dropNetwork();
		OFStandard::shutdownNetwork();
		if (cond.bad()) return FALSE;
	}
	return TRUE;
}


CFindQuery::CFindQuery()
{
	CUniDataBox* pBox = CUniDataBox::GetInstance();
	m_strModality = pBox->m_pUserProfile->m_BD.m_strModalityCode;

	CLangCode langCode;
	m_strSpecificCharactor = langCode.GetDefTerm(pBox->m_pUserProfile->m_BD.m_nMWLLanDecode);
}


CFindQuery::~CFindQuery()
{
}

void CFindQuery::SetCond(CUniAttribute* pAtt, CString strValue)
{
	if (pAtt != NULL)
	{
		if (strValue.IsEmpty() == FALSE)
		{
			if (pAtt->m_nID != PATIENT_BIRTHDATE && pAtt->m_nID != STUDY_DATETIME)
			{
				strValue += L"*";
			}
		}

		switch (pAtt->m_nID)
		{
		case PATIENT_ID:
			m_strPID = strValue;
			break;
		case PATIENT_NAME:
			m_strPName = strValue;
			break;
		case PATIENT_BIRTHDATE:
			m_strBirthDate = strValue;
			break;
		case ACCESSION_NO:
			m_strAcn = strValue;
			break;
		case MODALITY:
			m_strModality = strValue;
			break;
		case STUDY_DATETIME:
			m_strDate = strValue;
			break;
		case REFER_DOCTOR:
			m_strRefPhy = strValue;
			break;
		case AETITLE:
			m_strAET= strValue;
			break;
		case STUDY_DESCRIPTION:
			m_strScheduledStudyDesc = strValue;
			break;
		default:
			break;
		}
	}
}
//
//void CFindQuery::SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, CString strValue)
//{
//	DcmTag dTag;
//	DcmVR  dVR;
//	CStringA strValueA;
//	CLangCode lang;
//	CUniDataBox* pBox = CUniDataBox::GetInstance();
//	dVR.setVR(EVR);
//	dTag.setVR(dVR);
//	dTag.setGroup(uGroup);
//	dTag.setElement(uElement);
//	strValueA = strValue;
//	if (EVR == EVR_SH || EVR == EVR_LO || EVR == EVR_UC || EVR == EVR_ST || EVR == EVR_LT || EVR == EVR_PN || EVR == EVR_UT)
//	{
//		// Adjust charactor encoding
//		char* pEncodeStr = lang.EncodeFromUTF16(pBox->m_pUserProfile->m_BD.m_nMWLLanDecode, strValue);
//		strValueA = pEncodeStr;
//		delete[] pEncodeStr;
//	}
//	dSet->putAndInsertString(dTag, strValueA);
//}
//
//
//void CFindQuery::SetTagData(DcmDataset* dSet, DcmEVR EVR, UINT uGroup, UINT uElement, int nValue)
//{
//	DcmTag dTag;
//	DcmVR  dVR;
//	dVR.setVR(EVR);
//	dTag.setVR(dVR);
//	dTag.setGroup(uGroup);
//	dTag.setElement(uElement);
//	dSet->putAndInsertSint32(dTag, nValue);
//}

DcmDataset* CFindQuery::BuildQuerySeriesDCMFile(CString strDirectory)
{
	CStringA strDirectoryA;
	CUniDcmHeader dHeader;
	DcmDataset* dSet = NULL;
	dSet = new DcmDataset;
	DcmDataset* pDcmSeq = NULL;
	DcmItem* pDcmItem = NULL;
	
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	if (dSet != NULL) // SH, LO, UC, ST, LT, UT, PN
	{
		CLangCode lang;
		if (pBox->m_pUserProfile->m_BD.m_nMWLLanDecode != lang.GetSize() - 1)
		{
			dHeader.SetTagData(dSet, EVR_CS, 0x0008, 0x0005, m_strSpecificCharactor); // 
		}
		dHeader.SetTagData(dSet, EVR_SH, 0x0008, 0x0050, m_strAcn); // accession number
		dHeader.SetTagData(dSet, EVR_PN, 0x0008, 0x0090, m_strRefPhy); // Referring Physician's Name

		dHeader.SetTagData(dSet, EVR_PN, DCM_PatientName.getGroup(), DCM_PatientName.getElement(), m_strPName); // patient name
		dHeader.SetTagData(dSet, EVR_LO, DCM_PatientID.getGroup(), DCM_PatientID.getElement(), m_strPID); // patient id
		dHeader.SetTagData(dSet, EVR_DA, 0x0010, 0x0030, m_strBirthDate); // patient birthdate
		dHeader.SetTagData(dSet, EVR_CS, 0x0010, 0x0040, L""); // patient sex
		dHeader.SetTagData(dSet, EVR_DS, 0x0010, 0x1030, L""); // patient weight
		dHeader.SetTagData(dSet, EVR_AS, 0x0010, 0x1010, L""); // patient age
		
		dHeader.SetTagData(dSet, EVR_UI, DCM_StudyInstanceUID.getGroup(), DCM_StudyInstanceUID.getElement(), L"");
		dHeader.SetTagData(dSet, EVR_PN, DCM_RequestingPhysician.getGroup(), DCM_RequestingPhysician.getElement(), L""); //
		dHeader.SetTagData(dSet, EVR_LO, DCM_RequestedProcedureDescription.getGroup(), DCM_RequestedProcedureDescription.getElement(), L""); //
		dHeader.SetTagData(dSet, EVR_LO, DCM_AdmissionID.getGroup(), DCM_AdmissionID.getElement(), L""); //
		dHeader.SetTagData(dSet, EVR_LO, DCM_SpecialNeeds.getGroup(), DCM_SpecialNeeds.getElement(), L""); //
		dHeader.SetTagData(dSet, EVR_LO, DCM_CurrentPatientLocation.getGroup(), DCM_CurrentPatientLocation.getElement(), L""); //
		dHeader.SetTagData(dSet, EVR_AS, DCM_PatientState.getGroup(), DCM_PatientState.getElement(), L""); //

		dHeader.SetTagData(dSet, EVR_SQ, DCM_ScheduledProcedureStepSequence.getGroup(), DCM_ScheduledProcedureStepSequence.getElement(), L""); //

		//SetTagData(dSet, EVR_OB, DCM_Item.getGroup(), DCM_Item.getElement(), L""); //
		//dSet->insertSequenceItem(DCM_ScheduledProcedureStepSequence, pDcmSeq, 0);
		//pDcmSeq->insertSequenceItem(DCM_Item, pDcmItem, 0);

		dSet->findOrCreateSequenceItem(DCM_ScheduledProcedureStepSequence, (DcmItem*)pDcmItem, 0);
		dHeader.SetTagData((DcmDataset*)pDcmItem, EVR_CS, DCM_Modality.getGroup(), DCM_Modality.getElement(), m_strModality); //
		dHeader.SetTagData((DcmDataset*)pDcmItem, EVR_AE, DCM_ScheduledStationAETitle.getGroup(), DCM_ScheduledStationAETitle.getElement(), m_strAET); //
		dHeader.SetTagData((DcmDataset*)pDcmItem, EVR_DA, DCM_ScheduledProcedureStepStartDate.getGroup(), DCM_ScheduledProcedureStepStartDate.getElement(), m_strDate); //
		dHeader.SetTagData((DcmDataset*)pDcmItem, EVR_TM, DCM_ScheduledProcedureStepStartTime.getGroup(), DCM_ScheduledProcedureStepStartTime.getElement(), L""); //
		dHeader.SetTagData((DcmDataset*)pDcmItem, EVR_PN, DCM_ScheduledPerformingPhysicianName.getGroup(), DCM_ScheduledPerformingPhysicianName.getElement(), L""); //
		dHeader.SetTagData((DcmDataset*)pDcmItem, EVR_LO, DCM_ScheduledProcedureStepDescription.getGroup(), DCM_ScheduledProcedureStepDescription.getElement(), m_strScheduledStudyDesc); //
		dHeader.SetTagData((DcmDataset*)pDcmItem, EVR_SH, DCM_ScheduledProcedureStepID.getGroup(), DCM_ScheduledProcedureStepID.getElement(), L""); //
		dHeader.SetTagData((DcmDataset*)pDcmItem, EVR_SH, DCM_ScheduledStationName.getGroup(), DCM_ScheduledStationName.getElement(), L""); //
		dHeader.SetTagData((DcmDataset*)pDcmItem, EVR_SH, DCM_ScheduledProcedureStepLocation.getGroup(), DCM_ScheduledProcedureStepLocation.getElement(), L""); //
		dHeader.SetTagData((DcmDataset*)pDcmItem, EVR_LO, DCM_PreMedication.getGroup(), DCM_PreMedication.getElement(), L""); //
		dHeader.SetTagData((DcmDataset*)pDcmItem, EVR_LT, DCM_CommentsOnTheScheduledProcedureStep.getGroup(), DCM_CommentsOnTheScheduledProcedureStep.getElement(), L""); //
		
		//SetTagData(dSet, EVR_SQ, DCM_ScheduledProcedureStepSequence.getGroup(), DCM_ScheduledProcedureStepSequence.getElement(), L""); //
		//SetTagData(dSet, EVR_OB, DCM_Item.getGroup(), DCM_Item.getElement(), L""); //
		//SetTagData(dSet, EVR_CS, DCM_Modality.getGroup(), DCM_Modality.getElement(), m_strModality); //
		//SetTagData(dSet, EVR_AE, DCM_ScheduledStationAETitle.getGroup(), DCM_ScheduledStationAETitle.getElement(), m_strAET); //
		//SetTagData(dSet, EVR_DA, DCM_ScheduledProcedureStepStartDate.getGroup(), DCM_ScheduledProcedureStepStartDate.getElement(), m_strDate); //
		//SetTagData(dSet, EVR_TM, DCM_ScheduledProcedureStepStartTime.getGroup(), DCM_ScheduledProcedureStepStartTime.getElement(), L""); //
		//SetTagData(dSet, EVR_PN, DCM_ScheduledPerformingPhysicianName.getGroup(), DCM_ScheduledPerformingPhysicianName.getElement(), L""); //
		//SetTagData(dSet, EVR_LO, DCM_ScheduledProcedureStepDescription.getGroup(), DCM_ScheduledProcedureStepDescription.getElement(), L""); //
		//SetTagData(dSet, EVR_SH, DCM_ScheduledProcedureStepID.getGroup(), DCM_ScheduledProcedureStepID.getElement(), L""); //
		//SetTagData(dSet, EVR_SH, DCM_ScheduledStationName.getGroup(), DCM_ScheduledStationName.getElement(), L""); //
		//SetTagData(dSet, EVR_SH, DCM_ScheduledProcedureStepLocation.getGroup(), DCM_ScheduledProcedureStepLocation.getElement(), L""); //
		//SetTagData(dSet, EVR_LO, DCM_PreMedication.getGroup(), DCM_PreMedication.getElement(), L""); //
		//SetTagData(dSet, EVR_LT, DCM_CommentsOnTheScheduledProcedureStep.getGroup(), DCM_CommentsOnTheScheduledProcedureStep.getElement(), L""); //
		//
		dHeader.SetTagData(dSet, EVR_SH, DCM_RequestedProcedureID.getGroup(), DCM_RequestedProcedureID.getElement(), L""); //
		dHeader.SetTagData(dSet, EVR_SH, DCM_RequestedProcedurePriority.getGroup(), DCM_RequestedProcedurePriority.getElement(), L""); //
		dHeader.SetTagData(dSet, EVR_LO, DCM_ConfidentialityConstraintOnPatientDataDescription	.getGroup(), DCM_ConfidentialityConstraintOnPatientDataDescription.getElement(), L""); //
		

		//SetTagData(dSet, EVR_UI, 0x0020, 0x000E, L""); // series instance UID
		//SetTagData(dSet, EVR_SH, 0x0020, 0x0010, L""); // study ID
		//SetTagData(dSet, EVR_IS, 0x0020, 0x0011, L""); // series number
		//SetTagData(dSet, EVR_IS, 0x0020, 0x0013, L""); // instance number
		//SetTagData(dSet, EVR_IS, 0x0020, 0x1206, L""); // number of related series
		//SetTagData(dSet, EVR_IS, 0x0020, 0x1208, L""); // number of study related insances
		//SetTagData(dSet, EVR_IS, 0x0020, 0x1209, L""); // number of series related instances

	}



	DcmFileFormat dFileFormat(dSet);
	OFCondition ec = dFileFormat.error();
	if (ec.bad()) {
		return dSet;
	}

	strDirectoryA = strDirectory;

	OFFilename oFilename;
	oFilename.set(strDirectoryA);
	ec = dFileFormat.saveFile(oFilename, EXS_LittleEndianExplicit);
	if (ec.bad()) {
		delete dSet;
		dSet = NULL;
		return dSet;
	}
	return dSet;
}

void CFindQuery::QueryMWL(CString strQueryDir, CString strResultDir)
{
	CFindSCU findSCU;
	CString strValue;
	
	CStringA strValueA, strInFileA, strOutputDirectoryA, strMyAETitleA, strDestAETitleA, strDestHostnameA;
	CStringArray arrScannedDCM;
	
	CFindSCU findscu;

	CUniDataBox* pBox = NULL;
	pBox = CUniDataBox::GetInstance();
	
	CStudyManager* pExamList = NULL;
	pExamList = pBox->GetExamList(MWL);
	pExamList->DeleteAllStudy();

	// Delete all fine in output directory
	RemoveAllDirectoryWrap(strResultDir);
	
	// Query with InFille
	strInFileA = strQueryDir;
	strOutputDirectoryA = strResultDir;

	CNetDestInfo netDest;
//	int nSelect = m_cbQRServer.GetCurSel();
//	netDest = pBox->m_pUserProfile->m_BD.m_vDcmSendDest[nSelect];

	for (int i = 0; i < pBox->m_pUserProfile->m_ND.m_vServerInfo.size(); i++)
	{
		if (pBox->m_pUserProfile->m_ND.m_vServerInfo[i].m_bDefaultWLS == TRUE)
		{
			netDest = pBox->m_pUserProfile->m_ND.m_vServerInfo[i];
		}
	}
	if (netDest.m_bDefaultWLS == TRUE)
	{
		if (pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle.IsEmpty()) 
			pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle = L"VISIONMAKER";
		//strMyAETitleA = (pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle + L"_CFIND");
		strMyAETitleA = (pBox->m_pUserProfile->m_ND.m_Net.m_strAETitle);
		strDestAETitleA = netDest.m_strAETitle;
		strDestHostnameA = netDest.m_strHostname;
		
		if (findscu.Query(strInFileA, UID_FINDModalityWorklistInformationModel, TRUE, strOutputDirectoryA, strMyAETitleA, strDestHostnameA, strDestAETitleA, _tstoi(netDest.m_strPortNo)) == FALSE)
		{
			//AfxMessageBox()
		//	CMsgBox message;
			//message.MessageBox(pBox->LS(MSG_CFIND_FAILURE), pBox->LS(MSG_CFIND_FAILURE), 700, MB_OK, TRUE);
			return;
		}
		// Scan Query Result
		ScanDirectory(strResultDir, &arrScannedDCM, L"dcm", TRUE);

		// Load Query Result
		for (int i = 0; i < arrScannedDCM.GetCount(); i++)
		{
			OFFilename oFilename;
			strValue = arrScannedDCM.GetAt(i);
			strValueA = strValue;
			oFilename.set(strValueA);

			DcmFileFormat dFileformat;
			dFileformat.loadFile(oFilename);

			OFString value;
			DcmDataset* dSet = dFileformat.getDataset();

			CStudy* pStudy = NULL;
			pStudy = new CStudy;
			
			pStudy->m_StudyContent.m_nStudyKey = 500000000 + (pBox->m_nIndexStudyKey++);

			dSet->findAndGetOFString(DCM_PatientID, value);
			pStudy->m_StudyContent.m_strPatientID = CheckSpecificCharactor(value);
			dSet->findAndGetOFString(DCM_PatientName, value);
			pStudy->m_StudyContent.m_strPatientName = CheckSpecificCharactor(value);
			dSet->findAndGetOFString(DCM_PatientBirthDate, value);
			pStudy->m_StudyContent.m_strPatientBirthDate = value.c_str();
			dSet->findAndGetOFString(DCM_PatientSex, value);
			pStudy->m_StudyContent.m_strPatientSex = value.c_str();
			dSet->findAndGetOFString(DCM_PatientAge, value);
			pStudy->m_StudyContent.m_strPatientAge = value.c_str();
			if(pStudy->m_StudyContent.m_strPatientAge.IsEmpty() == TRUE)
			{
				// Calculate Age based on birthday
				pStudy->m_StudyContent.m_strPatientAge = CalAge(pStudy->m_StudyContent.m_strPatientBirthDate);
			}
			DcmItem* dItem = NULL;
			dSet->findAndGetSequenceItem(DCM_ScheduledProcedureStepSequence, dItem, 0);
			

			dSet->findAndGetOFString(DCM_AccessionNumber, value);
			pStudy->m_StudyContent.m_strAccessNo = CheckSpecificCharactor(value);

			
			//dSet->findAndGetOFString(DCM_StudyDate, value);
			CString strDate, strTime;
			dItem->findAndGetOFString(DCM_ScheduledProcedureStepStartDate, value);
			strDate = value.c_str();
			dItem->findAndGetOFString(DCM_ScheduledProcedureStepStartTime, value);
			strTime = value.c_str();

			if(strTime.Find('.') > 0)
				strTime = strTime.Left(strTime.Find('.'));

			pStudy->m_StudyContent.m_strStudyDttm = GetDttmStr(strDate, strTime);

			dItem->findAndGetOFString(DCM_Modality, value);
			//dSet->findAndGetOFString(DCM_Modality, value);
			pStudy->m_StudyContent.m_strModality = CheckSpecificCharactor(value);
			dSet->findAndGetOFString(DCM_BodyPartExamined, value);
			pStudy->m_StudyContent.m_strBodyPart = CheckSpecificCharactor(value);

			dItem->findAndGetOFString(DCM_ScheduledProcedureStepID, value);
			pStudy->m_StudyContent.m_strProcedureCode = CheckSpecificCharactor(value);

			if (pStudy->m_StudyContent.m_strProcedureCode.IsEmpty() == TRUE)
			{
				dItem->findAndGetOFString(DCM_RequestedProcedureID, value);
				pStudy->m_StudyContent.m_strProcedureCode = CheckSpecificCharactor(value);
			}

			dItem->findAndGetOFString(DCM_ScheduledProcedureStepDescription, value);
			pStudy->m_StudyContent.m_strStudyDesc = CheckSpecificCharactor(value);

			if (pStudy->m_StudyContent.m_strStudyDesc.IsEmpty() == TRUE)
			{
				dItem->findAndGetOFString(DCM_RequestedProcedureDescription, value);
				pStudy->m_StudyContent.m_strStudyDesc = CheckSpecificCharactor(value);
			}
			
			dItem->findAndGetOFString(DCM_ScheduledStationAETitle, value);
			pStudy->m_StudyContent.m_strScheduledStation = CheckSpecificCharactor(value);

			dSet->findAndGetOFString(DCM_StudyInstanceUID, value);
			pStudy->m_StudyContent.m_strStudyInstanceUID = value.c_str();

			/*pStudy->m_StudyContent.m_strBodyPart = 
				pStudy->m_StudyContent.m_strStudyDesc.Left(
					pStudy->m_StudyContent.m_strStudyDesc.Find(' '));*/
			//pStudy->m_StudyContent.m_strBodyPart = pStudy->m_StudyContent.m_strStudyDesc;
			pStudy->m_StudyContent.m_strBodyPart = L"";

			pStudy->m_StudyContent.m_strInstitution = pBox->m_pUserProfile->m_BD.m_strInstitutionName;

			pStudy->m_StudyContent.m_nStudyLevel = 100; // ORDER

			pStudy->m_strQueryResult = strValue;

			pExamList->AddStudy(pStudy);
		}
	}
	arrScannedDCM.RemoveAll();
}
CString CFindQuery::CheckSpecificCharactor(OFString strValue)
{
	CString strReturn;
	CStringA strValueA;
	CLangCode langCode;
	CUniDataBox* pBox = CUniDataBox::GetInstance();

	strValueA = strValue.c_str();
	strReturn = langCode.DecodeToUTF16(pBox->m_pUserProfile->m_BD.m_nMWLLanDecode, strValueA.GetBuffer(0));

	return strReturn;
}
CString CFindQuery::GetDttmStr(CString strDate, CString strTime)
{
	CString strDttm;

	if(strDate.GetLength() == 8 && strTime.GetLength() == 6)
	{
		//strDttm.Format(_T("%04d-%02d-%02d %02d:%02d:%02d"), nYear, nMonth, nDay, nHour, nMin, nSec);
		strDttm.Format(_T("%s-%s-%s %s:%s:%s"),
			strDate.Left(4),
			strDate.Mid(4, 2),
			strDate.Right(2),
			strTime.Left(2),
			strTime.Mid(2, 2),
			strTime.Right(2)
		);
	}
	else if (strDate.GetLength() == 8 && strTime.GetLength() != 6)
	{
		strDttm.Format(_T("%s-%s-%s 00:00:00"),
			strDate.Left(4),
			strDate.Mid(4, 2),
			strDate.Right(2));
	}
	else
	{
		strDttm.Format(_T("0000-00-00 00:00:00"),
			strDate.Left(4),
			strDate.Mid(4, 2),
			strDate.Right(2));
	}
	return strDttm;
}
CString CFindQuery::CalAge(CString strBirthdate)
{
	CString strAge;
	if (strBirthdate.GetLength() == 8)
	{
		int nYear = 0, nMon = 0, nDay = 0, nYearC = 0, nMonC = 0, nDayC = 0, nAge = 0;

		nYear = _tstoi(strBirthdate.Left(4));
		nMon = _tstoi(strBirthdate.Mid(4, 2));
		nDay = _tstoi(strBirthdate.Right(2));

		COleDateTime Datetime;
	
		Datetime = COleDateTime::GetCurrentTime();

		nYearC = Datetime.GetYear();
		nMonC = Datetime.GetMonth();
		nDayC = Datetime.GetDay();

		nAge = nYearC - nYear;
		if (nMonC - nMon < 0) // not yet nAge
		{
			nAge -= 1;
		}
		else if (nMonC - nMon == 0)
		{
			if (nDayC - nDay < 0)
			{
				nAge -= 1;
			}
		}
		if (nAge > -1)
		{
			strAge.Format(L"%d", nAge);
		}
	}
	return strAge;
}

BOOL CFindQuery::RemoveAllDirectoryWrap(CString strPath)
{
	// Delete all directory except strPath directory
	RemoveAllDirectory(strPath, strPath);
	return TRUE;
}

// Delete all file and directory; need to insert same path to 2 parameter.
BOOL CFindQuery::RemoveAllDirectory(CString strPath, CString strOriginPath)
{
	HANDLE hFindFile/*,hFindFile2*/;
	WIN32_FIND_DATA stFindFileBuf/*,stFindFileBuf2*/;
	CString strWildCardDirName = _T("\\*.*");

	hFindFile = FindFirstFile(strPath + strWildCardDirName, &stFindFileBuf);
	if (hFindFile != INVALID_HANDLE_VALUE)
	{
		do {
			CString strFileName = stFindFileBuf.cFileName;
			if (!(strFileName.Compare(_T(".")) == 0) && !(strFileName.Compare(_T("..")) == 0))
			{

				if (stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
				{
					CString strPath2 = strPath + _T("\\") + strFileName;
					RemoveAllDirectory(strPath2, strOriginPath);
				}
				else
				{
					if (stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_READONLY)
					{
						SetFileAttributes(strPath + _T("\\") + stFindFileBuf.cFileName, FILE_ATTRIBUTE_NORMAL);
					}
					DeleteFile((LPCTSTR)(strPath + _T("\\") + stFindFileBuf.cFileName));
				}
			}
		} while (FindNextFile(hFindFile, &stFindFileBuf));
		FindClose(hFindFile);
	}
	if (strPath != strOriginPath) RemoveDirectory(strPath);
	return TRUE;
}

BOOL CFindQuery::ScanDirectory(CString strPath, CStringArray* strPathArray, CString strExtension, BOOL bRecusive)
{
	HANDLE hFindFile/*,hFindFile2*/;
	WIN32_FIND_DATA stFindFileBuf/*,stFindFileBuf2*/;
	CString strWildCardDirName = _T("\\*.*");

	strExtension.MakeLower();

	hFindFile = FindFirstFile(strPath + strWildCardDirName, &stFindFileBuf);
	if (hFindFile != INVALID_HANDLE_VALUE)
	{
		do {
			CString strFileName = stFindFileBuf.cFileName;
			if (!(strFileName.Compare(_T(".")) == 0) && !(strFileName.Compare(_T("..")) == 0))
			{

				if ((stFindFileBuf.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY) && bRecusive)
				{
					CString strPath2 = strPath + _T("\\") + strFileName;
					ScanDirectory(strPath2, strPathArray, strExtension, bRecusive);
				}
				else // file
				{
					CString str = strPath + _T("\\") + stFindFileBuf.cFileName;
					if (strExtension == _T("*"))
					{
						strPathArray->Add(str);
					}
					else
					{
						if (AccessFile(str)) // available to read.
						{
							CString strFileExtension = str.Right(4);
							if (strFileExtension.Left(1) == _T("."))
							{
								strFileExtension = strFileExtension.Right(3);
								strFileExtension.MakeLower();
								if (strFileExtension == strExtension)
								{
									strPathArray->Add(str);
								}
							}
							else
							{
								continue;
							}
						}
					}
				}
			}
		} while (FindNextFile(hFindFile, &stFindFileBuf));
		FindClose(hFindFile);
	}
	return TRUE;
}

BOOL CFindQuery::AccessFile(CString strPath) // full path
{
	if (strPath.GetLength())
	{
		HANDLE hFile = NULL;
		hFile = CreateFile(strPath.GetBuffer(0), GENERIC_READ, FILE_SHARE_READ, NULL, OPEN_EXISTING, FILE_ATTRIBUTE_NORMAL | FILE_FLAG_OVERLAPPED, NULL);
		if (hFile == INVALID_HANDLE_VALUE)
		{
			return FALSE;
		}
		CloseHandle(hFile);
	}
	return TRUE;
}
