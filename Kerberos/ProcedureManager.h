#pragma once
#include "Procedure.h"
#include <vector>
using namespace std;

class CProcedureManager
{
public:
	CProcedureManager();
	~CProcedureManager();

	vector<CProcedure*> m_vProc;

	void Initialize();
	void Clean();
	void AddProc(CProcedure* pProc);
	
	CProcedure* GetProc(int nIndex);
	CProcedure* GetProc(CString strProcName);
};

