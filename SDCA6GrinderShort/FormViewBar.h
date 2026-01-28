#pragma once

#include "UtilClass/CtrlButtonST.h"
#include "UtilClass/CtrlLabel.h"
#include "DlgLightCtrl.h"

class CFormViewBar : public CRavidFormViewBase
{
	DECLARE_DYNCREATE(CFormViewBar)

private:
	enum eButton
	{
		eBtn_Light = 0,

		eBtn_Count,
	};

protected:
	CFormViewBar();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CFormViewBar();

public:
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_FORM_VIEW_TOP };
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

protected:
	virtual void OnInitialUpdate();
	afx_msg void OnDestroy();
	afx_msg void OnSize(UINT nType, int cx, int cy);

private:
	CCtrlButtonST	m_btn[eBtn_Count];
	int				m_nID;
	CDlgLightCtrl*	m_pDlgLightCtrl = nullptr;

	bool	CreateLightCtrl();
	bool	DestroyLightCtrl();
	void	PopupLightCtrl();

protected:
	void InitBtn();

public:
	void SetID(int nID) {	m_nID = nID;	};
	int GetID() { return m_nID; };

	long GetCamID();

	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
};




