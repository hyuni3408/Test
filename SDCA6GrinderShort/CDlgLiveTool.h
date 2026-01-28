#pragma once


// CDlgLiveTool 대화 상자

class CDlgLiveTool : public CDialog
{
	DECLARE_DYNAMIC(CDlgLiveTool)

public:
	CDlgLiveTool(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CDlgLiveTool();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_EASY_TOOL };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

private:
	long m_lCamID;

private:

public:
	long GetCamID() { return	m_lCamID; };
	void SetCamID(long lCamID) { m_lCamID = lCamID; };

	CCtrlButtonST m_Btn_Live;
	CCtrlButtonST m_Btn_Stop;
	afx_msg void OnBnClickedBtnLive();
	afx_msg void OnBnClickedBtnStop();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
};
