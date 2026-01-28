#pragma once

#include "UtilClass/CtrlButtonST.h"
#include "UtilClass/CtrlLabel.h"
//#include "DlgLightCtrl.h"
#

using namespace Ravid::Framework;

class CFormViewMain : public CRavidFormViewBase
{
	DECLARE_DYNCREATE(CFormViewMain)

	public:
	CFormViewMain();
	virtual ~CFormViewMain();

public:
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_FORM_VIEW_MAIN };
#endif
#ifdef _DEBUG
	virtual void AssertValid() const;
#ifndef _WIN32_WCE
	virtual void Dump(CDumpContext& dc) const;
#endif
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);


	DECLARE_MESSAGE_MAP()


private:
	CFont      m_fontLabel;

	CFont      m_fontData;
	CFont      m_fontValue;


public:
	virtual void OnInitialUpdate();
public:
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

	
public:
	enum
	{
		eTitle_Left = 0,
		eTitle_Rgight,
	
		eTitle_Count
	};
	enum
	{
		eInput_Left_Curved = 0,
		eInput_Right_Curved,
		eInput_Left_Param1,
		eInput_Left_Param2,
		eInput_Right_Param1,
		eInput_Right_Param2,

		eInput_Count
	};
	enum
	{
		eInfo_Network = 0,
		eInfo_Model,
		eTitle_GlassID,
		eInfo_GlassIID,

		eInfo_Count
	};

private:
	CCtrlLabel m_lbTitle[eTitle_Count];
	CCtrlLabel m_lbInput[eInput_Count];
	CCtrlLabel m_lbInfo[eInfo_Count];




public:
	bool SetDisplayGlassID(CString strGlassID);
	bool SetDisplayModelName(CString strGlassID);
	bool SetDisplayCrack_Curved(EInpLineCam eCam, CString strCurved);
	bool SetDisplayCrack_Left_Curved(CString strCurved);
	bool SetDisplayCrack_Right_Curved(CString strCurved);
	bool SetDisplayParamLeft_Crack(CString strParam);
	bool SetDisplayParamLeft_Chipping(CString strParam);
	bool SetDisplayParamRight_Crack(CString strParam);
	bool SetDisplayParamRight_Chipping(CString strParam);


	void SetDisplayNetWork();

	void SetGlassData(int nIndex, CString strGlassID, CString strFlowID, CString strStepID, CString strLotID);
	afx_msg void OnTimer(UINT_PTR nIDEvent);

	//////////////////////////////////////////////////////////////////////////

	//Test
	bool m_TestFlag=false;

	afx_msg void OnDestroy();
	afx_msg void OnBnClickedBtnMvsol();
	afx_msg void OnBnClickedButton1();
	afx_msg void OnBnClickedButton4();
	afx_msg void OnBnClickedButton7();
	afx_msg void OnBnClickedButton8();
	afx_msg void OnBnClickedButton9();
	afx_msg void OnBnClickedButton10();
};
