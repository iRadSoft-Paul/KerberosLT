#include "stdafx.h"
#include "StudyData.h"
#include "Study.h"
//#include "Report.h"
//#define PD_
//#define PD_
//#define PD_


CStudyData::CStudyData()
{
}


CStudyData::~CStudyData()
{
}
CStudyData& CStudyData::operator=(const CStudyData& sd)
{
	if (this == &sd) return *this;

	m_nDataID = sd.m_nDataID;
	m_strDesc = sd.m_strDesc;
	m_strValue = sd.m_strValue;

	return *this;
}

CStudyDataManager::CStudyDataManager()
{

}

CStudyDataManager::~CStudyDataManager()
{
	Clear();
}

void CStudyDataManager::Initialize()
{
	CStudyData patData;
	CString strReading, strConclusion;
	
	strReading = L"곤도 파이어비어드는 작업복으로 갈아입었다.\n\
		위아래 일체의 개성없는 디자인으로 튼튼한 천을 사용하고 있다.신축성이 낮고 빳빳한 감촉으로, 평소에 입고 다닐 것은 아니지만, 열악한 환경인 갱도안에서는 가장 중요한 물건이다.착용감은 안좋아도 아젤리시아 산맥의 산소인(드워프)역사를 거슬러 올라가면 거의 알몸이나 마찬가지인 차림으로 광석을 파냈던 시절도 있었던 모양으로, 거기에 비하면 하늘과 땅정도의 차이가 있다.\
		다음으로 경보병이 장착할법한 금속제의 헬멧이다.광산내부는 장소에 따라서 다습하고, 그대로 장비하면 땀에 녹이 슬어서 사용할수 없기 때문에 광부들은 예외없이 안쪽에 두꺼운 천을 감고나서 헬멧을 썼다.\
		마지막으로 목부터 금속카드가 달린 목걸이를 찼다.금속 카드에 기재된 숫자는 5. 5일 일하고 5일 쉰다는 그들의 근무체계에서 마지막 날을 가리키는 것이다.\
		즉, 곤도는 내일부터 한동안은 자유의 몸이라는 것이다.\
		준비를 마친 곤도는 탈의실을 나와서 바로 대기실로 들어가서 항상 있는곳으로 향했다.\
		몇명의 드워프들 사이를 지나서 앞으로 나온 곤도는 게시판에 써진 자신의 이름을 찾았다.곤도의 이름이 기재된 줄에는 그 말고도 4명의 이름이 있었다.그 네명이 곤도의 작업반이고, 오늘 같이 일을 하는 동료라는 것이다.\
		그다지 넓지 않는 대기실에서 익숙한 작업동료를 찾는것은 쉬운 일이다.아무래도 곤도가 마지막인 모양이다.곤도가 당황하면서 그쪽으로 향하려는것보다 빨리저쪽에서 인사가 날라왔다.";

		strConclusion = L" 그런 말을 하면서도,\n 그들은 대기실을 나와서 곡괭이나 삽같은 채굴도구를 받아들이고 계속해서 식량과 음료수 ㅡㅡㅡ도시락과 온도 변화를 하지 않는 매직 아이템이 들어간 물 2리터 ㅡㅡㅡ를 받았다.\
		드워프가 가장 좋아하는 음료수 ㅡㅡㅡ술은 어디에도없다.있을리가없다.확실히 드워프는 알콜에 강하고, 소량으로는 취하지 않는다.하지만 위험이 존재하는 갱도안에서 일을 잘하는 노동자에게 술을 건네주는 녀석은 있을리가 없다.\
		그렇다고 해도 ㅡㅡㅡ\
		드워프중 한명이 자신의 허리에 걸려있는 배급받은 것과는 다른 물통을 한모금 마셨다.\
		그만이 아니다.곤도 자신도 몇개 가지고 있다.\
		아무리 그래도 술은 아니지만, 술이 들어간 물통과 수프가 들어간 물통, 당분을 굳힌 막대사탕 다섯개, 드워프 건빵등의 보급식량이다.\
		갱도안은 후덥지근 하고, 부여받은 이상의 칼로리를 필요로 하고, 음료수 또한 필요로한다.배급물자는 어디까지나 최소한이다.위쪽의 입장에서는 필요한 경비는 가능한 최대한 깎아내리고 싶을 것이다.\
		모든 장비의 준비가 끝난 일행은 마지막으로 갈 곳을 향했다.이 국영갱도를 관리하고 있는 드워프의 곁으로.\
		카운터의 맞은편에 앉아있는 안경을 쓴 완고하고 음험해보이는 드워프가 한쪽 눈썹을 들어올리고, 일행을 보았다.\
		몇번 코를 울리고 희미한 술냄새가 떠도는 앞에 있는 드워프를 불쾌한듯이 보았지만, 결국 거기에 관해서는 아무런 말도 하지 않았다.관리관이라고 하지만 그도 드워프이기 때문에, 마음을 잘 이해하고 있어서 그런걸까.아니면, 가게즈가 기선을 제압해서 그런걸까.\
		음험해보이는 드워프는 흥하고 코웃음을 치고 일행의 앞에있는 지도에 시선을 움직였다.카운터에 숨겨진채로 이쪽에서는 보이지 않지만, 거기에는 모든 발굴현장의 할당표가 있을것이다.\
		열광석(熱鑛石)이라는 것은 드워프에게 있어서 매우 중요한것이다.\
		드워프는 땅의 종족이고, 기본적으로 지하에서 생활한다.그렇기 때문에 석탄이나 장작등 공기를 더럽히는 것을 사용하면서 온기를 취하거나, 식사를 만들거나, 대장간에서 금속을 단련시키는 일은 어렵다.\
		확실히 공기를 깨끗하게 하는 매직 아이템도 존재하지만, 그것들을 만들라면 삼제사(森祭司 드루이드)의 힘이 필요하다.하지만 유감스럽게도 드워프 드루이드라는 것은 매우 드물다.그래서 그런 아이템을 대량으로 만들어낼수가 없었다. ";

	patData.m_nDataID = ST_PATIENT_ID;
	patData.m_strDesc = L"PATIENT ID";
	patData.m_strValue = L"TEST ID-00001";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_PATIENT_NAME;
	patData.m_strDesc = L"PATIENT NAME";
	patData.m_strValue = L"PAUL HWANG";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_STUDY_DATE;
	patData.m_strDesc = L"STUDY DATE";
	patData.m_strValue = L"2017-02-01";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_PATIENT_BIRTH_DATE;
	patData.m_strDesc = L"BIRTH DATE";
	patData.m_strValue = L"1980-01-24";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_PATIENT_SEX;
	patData.m_strDesc = L"SEX";
	patData.m_strValue = L"M";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_PATIENT_AGE;
	patData.m_strDesc = L"AGE";
	patData.m_strValue = L"38";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_MODALITY;
	patData.m_strDesc = L"MODALITY";
	patData.m_strValue = L"DR";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_STUDY_DTTM;
	patData.m_strDesc = L"STUDY DATE/TIME";
	patData.m_strValue = L"2017-02-01";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_STUDY_DESC;
	patData.m_strDesc = L"STUDY DESCRIPTION";
	patData.m_strValue = L"CHEST PA";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_ACCESS_NO;
	patData.m_strDesc = L"ACCESSION NO";
	patData.m_strValue = L"A000000001";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_BODY_PART;
	patData.m_strDesc = L"BODY PART";
	patData.m_strValue = L"CHEST";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_AETITLE;
	patData.m_strDesc = L"AE TITLE";
	patData.m_strValue = L"UNI001";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_INSTITUTION;
	patData.m_strDesc = L"INSTITUTION";
	patData.m_strValue = L"PAUL-HOSPITAL";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_STUDY_INSTANCE_UID;
	patData.m_strDesc = L"STUDY INSTANCE UID";
	patData.m_strValue = L"1.2.840.10008.0.1.24";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_STUDY_LEVEL;
	patData.m_strDesc = L"STUDY LEVEL";
	patData.m_strValue = L"APPROVED";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_REPORT_CREATER;
	patData.m_strDesc = L"REPORT CREATER";
	patData.m_strValue = L"PAUL HWANG-C";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_DICTATOR;
	patData.m_strDesc = L"DICTATOR";
	patData.m_strValue = L"PAUL HWANG-D";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_TRANSCRIBER;
	patData.m_strDesc = L"TRANSCRIBER";
	patData.m_strValue = L"PAUL HWANG-T";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_APPROVER;
	patData.m_strDesc = L"APPROVER";
	patData.m_strValue = L"PAUL HWNAG-A1";
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_APPROVER2;
	patData.m_strDesc = L"APPROVER2";
	patData.m_strValue = L"PAUL HWNAG-A2";
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_MODIFIER;
	patData.m_strDesc = L"MODIFIER";
	patData.m_strValue = L"PAUL HWNAG-M";
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_CREATE_DTTM;
	patData.m_strDesc = L"CREATE DATE/TIME";
	patData.m_strValue = L"2017-02-01";
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_MODIFIED_DTTM;
	patData.m_strDesc = L"MODIFIED DTTM";
	patData.m_strValue = L"2017-02-01";
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_DICTATE_DTTM;
	patData.m_strDesc = L"DICTATE DATE/TIME";
	patData.m_strValue = L"2017-02-01";
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_TRANSCRIBE_DTTM;
	patData.m_strDesc = L"TRANSCRIBE DATE/TIME";
	patData.m_strValue = L"2017-02-01";
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_APPROVE_DTTM;
	patData.m_strDesc = L"APPROVE DATE/TIME";
	patData.m_strValue = L"2017-02-02";
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_APPROVE2_DTTM;
	patData.m_strDesc = L"APPROVE2 DATE/TIME";
	patData.m_strValue = L"2017-02-02";
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_READING;
	patData.m_strDesc = L"READING";
	patData.m_strValue = strReading;
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_CONCLUSION;
	patData.m_strDesc = L"CONCLUSION";
	patData.m_strValue = strConclusion;
	m_vStudyData.push_back(patData);

}

CString CStudyDataManager::GetStudyData(int nID)
{
	int nSize = m_vStudyData.size();
	CStudyData studyTemp;
	for (int i = 0; i < nSize; i++)
	{
		studyTemp = m_vStudyData.at(i);
		if (studyTemp.m_nDataID == nID)
			return studyTemp.m_strValue;
	}
}
void CStudyDataManager::Clear()
{
	int nSize = m_vStudyData.size();
	for (int i = 0; i < nSize; i++)
	{
		m_vStudyData[i].m_nDataID = 0;
		m_vStudyData[i].m_strDesc.Empty();
		m_vStudyData[i].m_strValue.Empty();
	}
	m_vStudyData.clear();
}

void CStudyDataManager::SetStudy(CStudy* pStudy)
{
	
	//CReport* pReport = new CReport(pStudy);
	//if (pReport->GetReportData() == FALSE)
	//{
	//	CString strMessage = _T("Report Initialization Fail");
	//	AfxMessageBox(strMessage);
	//	delete pReport;
	//	return;
	//}

	if (m_vStudyData.size() > 0)
	{
		Clear();
	}

	CStudyData patData;

	patData.m_nDataID = ST_PATIENT_ID;
	patData.m_strDesc = L"PATIENT ID";
	patData.m_strValue = pStudy->m_StudyContent.m_strPatientID;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_PATIENT_NAME;
	patData.m_strDesc = L"PATIENT NAME";
	patData.m_strValue = pStudy->m_StudyContent.m_strPatientName;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_STUDY_DATE;
	patData.m_strDesc = L"STUDY DATE";
	patData.m_strValue = pStudy->m_StudyContent.m_strStudyDttm.Left(10);
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_PATIENT_BIRTH_DATE;
	patData.m_strDesc = L"BIRTH DATE";
	patData.m_strValue = pStudy->m_StudyContent.m_strPatientBirthDate;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_PATIENT_SEX;
	patData.m_strDesc = L"SEX";
	patData.m_strValue = pStudy->m_StudyContent.m_strPatientSex;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_PATIENT_AGE;
	patData.m_strDesc = L"AGE";
	patData.m_strValue = pStudy->m_StudyContent.m_strPatientAge;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_MODALITY;
	patData.m_strDesc = L"MODALITY";
	patData.m_strValue = pStudy->m_StudyContent.m_strModality;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_STUDY_DTTM;
	patData.m_strDesc = L"STUDY DATE/TIME";
	patData.m_strValue = pStudy->m_StudyContent.m_strStudyDttm;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_STUDY_DESC;
	patData.m_strDesc = L"STUDY DESCRIPTION";
	patData.m_strValue = pStudy->m_StudyContent.m_strStudyDesc;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_ACCESS_NO;
	patData.m_strDesc = L"ACCESSION NO";
	patData.m_strValue = pStudy->m_StudyContent.m_strAccessNo;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_BODY_PART;
	patData.m_strDesc = L"BODY PART";
	patData.m_strValue = pStudy->m_StudyContent.m_strBodyPart;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_AETITLE;
	patData.m_strDesc = L"AE TITLE";
	patData.m_strValue = pStudy->m_StudyContent.m_strAETitle;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_INSTITUTION;
	patData.m_strDesc = L"INSTITUTION";
	patData.m_strValue = pStudy->m_StudyContent.m_strInstitution;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_STUDY_INSTANCE_UID;
	patData.m_strDesc = L"STUDY INSTANCE UID";
	patData.m_strValue = pStudy->m_StudyContent.m_strStudyInstanceUID;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_STUDY_LEVEL;
	patData.m_strDesc = L"STUDY LEVEL";
	patData.m_strValue = pStudy->m_StudyContent.m_strStudyLevel;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_REPORT_CREATER;
	patData.m_strDesc = L"REPORT CREATER";
	patData.m_strValue = L"";// pReport->m_strCreate;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_DICTATOR;
	patData.m_strDesc = L"DICTATOR";
	patData.m_strValue = L"";// pReport->m_strDictate;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_TRANSCRIBER;
	patData.m_strDesc = L"TRANSCRIBER";
	patData.m_strValue = L"";// pReport->m_strTranscribe;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_APPROVER;
	patData.m_strDesc = L"APPROVER";
	patData.m_strValue = L"";// pReport->m_strApprove;
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_APPROVER2;
	patData.m_strDesc = L"APPROVER2";
	patData.m_strValue = L"";// pReport->m_strApprove2;
	m_vStudyData.push_back(patData);

	patData.m_nDataID = ST_MODIFIER;
	patData.m_strDesc = L"MODIFIER";
	patData.m_strValue = L"";// pReport->m_strModifier;
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_CREATE_DTTM;
	patData.m_strDesc = L"CREATE DATE/TIME";
	patData.m_strValue = L"";//  pReport->m_strCreateDttm;
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_MODIFIED_DTTM;
	patData.m_strDesc = L"MODIFIED DTTM";
	patData.m_strValue = L"";// pReport->m_strModifiedDttm;
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_DICTATE_DTTM;
	patData.m_strDesc = L"DICTATE DATE/TIME";
	patData.m_strValue = L"";// pReport->m_strDictateDttm;
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_TRANSCRIBE_DTTM;
	patData.m_strDesc = L"TRANSCRIBE DATE/TIME";
	patData.m_strValue = L"";//  pReport->m_strTranscribeDttm;
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_APPROVE_DTTM;
	patData.m_strDesc = L"APPROVE DATE/TIME";
	patData.m_strValue = L"";// pReport->m_strApproveDttm;
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_APPROVE2_DTTM;
	patData.m_strDesc = L"APPROVE2 DATE/TIME";
	patData.m_strValue = L"";// pReport->m_strApprove2Dttm;
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_READING;
	patData.m_strDesc = L"READING";
	patData.m_strValue = L"";// pReport->m_strReading;
	m_vStudyData.push_back(patData);


	patData.m_nDataID = ST_CONCLUSION;
	patData.m_strDesc = L"CONCLUSION";
	patData.m_strValue = L"";// pReport->m_strConclusion;
	m_vStudyData.push_back(patData);

	//delete pReport;
	
}