#pragma once
class CStudy;
class COrderManager : public CObject
{
public:
	COrderManager();
	virtual ~COrderManager();

	BOOL Initialize();
	void Clean();
	CObList* m_pOrderList;

	int		GetSize();

	CStudy* GetOrder(int nIndex);
	CStudy* GetOrder(__int64 nOrderKey);
	CStudy* GetOrder(CString strStudyInstanceUID);

	BOOL AddOrder(CStudy* pOrder);

	CStudy* DeleteOrder(int nIndex); // return val is the pointer haven't finished loading image. need to be closed.
	CStudy* DeleteOrder(__int64 nOrderKey);
	CStudy* DeleteOrder(CString strStudyInstanceUID);
	BOOL	DeleteAllOrder();
};
