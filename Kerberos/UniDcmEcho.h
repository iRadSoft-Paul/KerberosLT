#pragma once
class CUniDcmEcho
{
public:
	CUniDcmEcho();
	~CUniDcmEcho();

	CStringA m_strPeerIPAddr;
	CStringA m_strPeerAET;
	CStringA m_strOurAET;

	UINT m_nPeerPortNo;

	void SetEchoDest(CString strPeerIPAddr, CString strPeerAET, CString strOurAET, UINT nPeerPortNo);
	BOOL Echo();
};

