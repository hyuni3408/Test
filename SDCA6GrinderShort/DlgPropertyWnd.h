#pragma once
#include "afxdialogex.h"
#include "RavidTreeViewEx.h"
#include "DlgPropertyWnd_ParameterHeader.h"

// CDlgPropertyWnd 대화 상자




class CDlgPropertyWnd : public CDialogEx
{
	DECLARE_DYNAMIC(CDlgPropertyWnd)

public:
	CDlgPropertyWnd(CWnd* pParent = nullptr);   // 표준 생성자입니다.
	virtual ~CDlgPropertyWnd();

	// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = DLG_PROPERTY_WND };
#endif

protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

	DECLARE_MESSAGE_MAP()

private:

	unsigned int m_ObjectID = 0;


public:
	void SetObjectID(int nID) {\
		m_ObjectID = nID;
//#if 1
//		if (nID == (int)ELineCamSel::LEFT_VISION)\
//			m_ObjectID = (int)ELineCamSel::SIDE_VISION;\
//		else\
//			m_ObjectID = (int)ELineCamSel::LINE_LEFT;\
//
//#endif // 1

	}

	int GetObjectID() { return m_ObjectID; }

protected:
	CRavidTreeViewEx	m_ctrlTreeView;
	vecTvItemCnt		m_vecTreeViewCnt;

private:
	bool InitTreeView(vecTvItemCnt& vec);
	bool FillTreeViewItem();
	bool FreeTreeViewItem();
	bool FillTreeViewCnt(vecTvItemCnt& vec);
	bool FillCrackParameterHeader(CString* stArray);
#ifndef DF_PG_SHORT
	bool FillSideParameterHeader(CString* stArray);
	bool FillGrinderParameterHeader(CString* stArray);

#endif
public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();

	void UpdateTitle();

	void SaveLeftCrackParameter();
	void SaveRightCrackParameter();
#ifndef DF_PG_SHORT
	void SaveSideParameter();
	void SaveGrindParameter();
#endif

	void UpdateParameter();
	void UpdateLeftCrackParameter();
	void UpdateRightCrackParameter();
#ifndef DF_PG_SHORT
	void UpdateSideParameter();
	void UpdateGrindParameter();
#endif


	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
};
