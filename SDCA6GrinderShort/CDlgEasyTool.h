#pragma once
#include "DlgLightCtrl.h"
#include "DlgPropertyWnd.h"

// CDlgEasyTool 대화 상자

class CDlgEasyTool : public CDialog
{
	DECLARE_DYNAMIC(CDlgEasyTool)

public:
	CDlgEasyTool(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CDlgEasyTool();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DIALOG_EASY_TOOL };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

public:
	CDlgLightCtrl* m_pDlgLightCtrl = nullptr;
	CDlgPropertyWnd* m_pDlgPropertWnd = nullptr;

private:
	long m_lCamID;

	bool	CreateLightCtrl();
	bool	DestroyLightCtrl();
	void	PopupLightCtrl();

private:
	bool	CreatePropertyWnd();
	bool	DestroyPropertyWnd();
	void	PopupPropertyWnd();

private:

	unsigned int m_ObjectID = 0;


public:
	void SetObjectID(int nID) {
		m_ObjectID = nID;
		//SetSettingDlg();
	}

	int GetObjectID() { return m_ObjectID; }

	CCtrlButtonST m_Btn_Camera;
	CCtrlButtonST m_Btn_Light;
	CCtrlButtonST m_Btn_Setting;
	afx_msg void OnBnClickedBtnCamera();
	afx_msg void OnBnClickedBtnLight();
	afx_msg void OnBnClickedBtnSetting();
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnDestroy();
};
