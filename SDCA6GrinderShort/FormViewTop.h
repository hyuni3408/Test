#pragma once

#include "UtilClass/CtrlButtonST.h"
#include "UtilClass/CtrlLabel.h"
#include "UtilClass/TextProgressCtrl.h"
#include "UtilPCState.h"
#include "PictureEx.h"

class CFormViewTop : public CRavidFormViewBase
{
	DECLARE_DYNCREATE(CFormViewTop)

protected:
	CFormViewTop();           // 동적 만들기에 사용되는 protected 생성자입니다.
	virtual ~CFormViewTop();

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

private:
	enum eTimer
	{
		eTimer_PC_Status = 100,
		eTimer_Btn_Status = 200,
		eTimer_Seq_Status = 300,
	};
	enum eLabelPcStatus
	{
		eLabelPcStatus_CPU = 0,
		eLabelPcStatus_CPU_Value,
		eLabelPcStatus_RAM,
		eLabelPcStatus_RAM_Value,
		eLabelPcStatus_C,
		eLabelPcStatus_C_Value,
		eLabelPcStatus_D,
		eLabelPcStatus_D_Value,

		eLabelPcStatus_Count
	};

	enum eProgressPcStatus
	{
		eProgressPcStatus_CPU = 0,
		eProgressPcStatus_RAM,
		eProgressPcStatus_C,
		eProgressPcStatus_D,

		eProgressPcStatus_Count,
	};

	enum eTitle
	{
		//eLabelTitle_Time=0,
		eTitle_Name = 0,
		eTitle_Ver,

		eTitle_Count
	};

	enum eList
	{
		eList_Camera = 0,
		eList_Light,
		eList_TcpIp,

		eList_Count
	};

	enum eBtn
	{
		eBtn_Start = 0,
		eBtn_Stop,
		eBtn_Model,
		eBtn_Login,
		eBtn_Log,
		eBtn_Device,
		eBtn_Light,

		eBtn_Count
	};

private:
	CFont      m_fontLabel;
	CFont      m_fontData;
	CFont      m_fontValue;


private:

	afx_msg void OnBtnClickedStart();
	afx_msg void OnBtnClickedStop();
	afx_msg void OnBtnClickedModel();
	afx_msg void OnBtnClickedLogin();
	afx_msg void OnBtnClickedLog();
	afx_msg void OnBtnClickedDevice();
	afx_msg void OnBtnClickedLight();
	afx_msg void OnBnClickedButtonLoadImage();
	afx_msg void OnBnClickedButtonLoadImage2();


protected:
	afx_msg void OnTimer(UINT_PTR nIDEvent);
	virtual void OnInitialUpdate();
	afx_msg void OnDestroy();

	afx_msg void OnClickedStaticVersion();
	afx_msg void OnSize(UINT nType, int cx, int cy);
	afx_msg HBRUSH OnCtlColor(CDC* pDC, CWnd* pWnd, UINT nCtlColor);
	afx_msg BOOL OnEraseBkgnd(CDC* pDC);

private:

	CCtrlLabel		m_lbTitle[eTitle_Count];
	CCtrlButtonST	m_btn[eBtn_Count];
	CUtilPCState	m_pcStats;

	CImageList		m_imgListSatus;
	CListCtrl		m_lCtrl[eList_Count];
	//CCtrlLabel		m_LabelPcStatus[eLabelPcStatus_Count];


	//CDlgLightCtrl*	m_pDlgLightCtrl = nullptr;

	bool				m_bFirst = true;

private:
	bool	m_bCamStatus[int(ELineCamSel::LINE_VISONCOUNT)] = { false, };
	bool	m_bDeviceStatus[eDevice_Count] = { false, };
	bool m_bGIFFlag = true;



protected:
	void InitDeviceList();
	void InitBtn();
	void InitTitle();
	void InitProgress();

	void UpdatePcStatus();
	void UpdateDeviceStatus();
	void UpdateUserStatus();
	void SequenceCheck();

public:
	CString LoadFoldInfo();
	void RunStart();
	void RunStop();

	CPictureEx m_gif;


	afx_msg void OnBnClickedButtonLoadImage3();
	CTextProgressCtrl m_ctrlProgress[eProgressPcStatus_Count];
	void GetProgressColor(double dblUsage, COLORREF& ForeColour, COLORREF& BkColour, COLORREF& TextForeColour, COLORREF& TextBkColour);
	void UpdateProgress(int nID, double dblUsage, CString strHeader);
};




