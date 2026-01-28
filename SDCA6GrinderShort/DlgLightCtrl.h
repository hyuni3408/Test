#pragma once

// CDlgLightCtrl 대화 상자

enum eLightUnit
{
	eLightUnit_Top = 0,
	eLightUnit_Bot,

	eLightUnit_Count,
};

enum eSliderCtrl
{
	eSliderCtrl_None = -1,
	eSliderCtrl_ValueTop = 0,
	eSliderCtrl_ValueBot,

	eSliderCtrl_Count
};

class CDlgLightCtrl : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgLightCtrl)

public:
	CDlgLightCtrl(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CDlgLightCtrl();

	// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_DLG_LIGHT_CTRL };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()
public:

	//afx_msg void OnBnClickedRadio1();
	//afx_msg void OnBnClickedRadio2();
	//afx_msg void OnBnClickedBtnViewCameraLive();
	//afx_msg void OnBnClickedBtnViewCameraLiveStop();

	//////////////////////////////////////////////////////////////////////////
	afx_msg void OnNMCustomdrawSliderViewLightTop(NMHDR *pNMHDR, LRESULT *pResult);
	afx_msg void OnNMCustomdrawSliderViewLightBot(NMHDR *pNMHDR, LRESULT *pResult);
	virtual BOOL PreTranslateMessage(MSG* pMsg);
	afx_msg void OnSysCommand(UINT nID, LPARAM lParam);
public:
	virtual BOOL OnInitDialog();


private:
	enum eLabel
	{
		eLabel_Front_Light = 0,
		eLabel_Front_Light_Limit,
		eLabel_Back_Light,
		eLabel_Back_Light_Limit,

		eLabel_Count,
	};

	enum eButton
	{
		eButton_TopMinus10 = 0,
		eButton_TopMinus1,
		eButton_TopPlus1,
		eButton_Topplus10,
		eButton_BotMinus10,
		eButton_BotMinus1,
		eButton_BotPlus1,
		eButton_Botplus10,
		eButton_Top_LightOn,
		eButton_Top_LightOff,
		eButton_Bot_LightOn,
		eButton_Bot_LightOff,
		eButton_Load,
		eButton_Save,

		eButton_Count,
	};

	enum eEditBox
	{
		eEditBox_ValueTOP = 0,
		eEditBox_ValueBOT,

		eEditBox_Count,
	};


	enum eLightPos
	{
		eLightPos_RightFront = 0,
		eLightPos_RightBack,
		eLightPos_LeftFront,
		eLightPos_LeftBack,

		eLightPos_Count,
	};



private:
	CCtrlLabel				m_Label[eLabel_Count];
	CCtrlGradientButton		m_Button[eButton_Count];
	CEdit					m_EditBox[eEditBox_Count];
	CSliderCtrl				m_SliderCtrl[eSliderCtrl_Count];
	CFont					m_font;

private:
	bool m_bLight;

	CCreateContext m_context;


public:

	// Form
	void InitLabel();
	void InitButton();
	void InitEditBox();
	void InitSliderCtrl();

	void InitFont();

	bool LoadLightValue(ELineCamSel eIndex);
	bool SaveLightValue(ELineCamSel eIndex);

	int	 ComputeLightValue(int& nValue, bool bPlus, bool bTenOperation);

	int GetEditValue(eEditBox eSelect);
	bool SetSlideCtrl(eSliderCtrl eSelect, int nValue);

private:
	ELineCamSel m_eCurrentDevice;
	int GetLightChannel(ELineCamSel eCam, eLightUnit eUnit);

public:
	afx_msg void OnDestroy();
	afx_msg void OnHScroll(UINT nSBCode, UINT nPos, CScrollBar* pScrollBar);
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
	void LightOn(ELineCamSel eCam, eLightUnit eUnit, bool bOn);
	void ChangeLightValue(const DWORD cmdID);
	void GetLightResourceID(eEditBox& eResEdtID, eSliderCtrl& eResSldID, const eLightUnit& eUnit);
	eLightUnit GetLightUnit(DWORD cmdID);
	bool IsPlusOperation(DWORD cmdID);
	bool IsTenOperation(DWORD cmdID);

	void SetDeviceCamID(ELineCamSel eCamera) { m_eCurrentDevice = eCamera; };
	ELineCamSel GetDeviceCamID() { return m_eCurrentDevice ; };

	void UpdateTitleString();
	eSliderCtrl CDlgLightCtrl::GetSliderCtrlIndex(CScrollBar* pScrollBar);
	void SendLightValue(int nIndex);
	CString GetChennelName(int nCh);
};
