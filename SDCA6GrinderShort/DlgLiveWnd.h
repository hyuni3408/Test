#pragma once
#include "afxdialogex.h"


// CDlgLiveWnd 대화 상자

class CDlgLiveWnd : public CRavidDlgImageView
{
	RavidUseDynamicCreation();

	DECLARE_DYNCREATE(CDlgLiveWnd)

public:
	CDlgLiveWnd(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CDlgLiveWnd();

// 대화 상자 데이터입니다.
//#ifdef AFX_DESIGN_TIME
//	enum { IDD = IDD_DLG_LIVE_WND };
//#endif

private:
	long m_lCamID;


public:
	long GetCamID() { return	m_lCamID; };
	void SetCamID(long lCamID) { m_lCamID = lCamID; };

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();
	afx_msg void OnClose();
};
