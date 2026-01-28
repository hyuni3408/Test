#pragma once
#include "afxdialogex.h"
#include "RavidTreeViewEx.h"

// CDlgPropertyWnd 대화 상자
typedef enum tvIndex
{
	//DPW_TvIndex_Default = 0,
	DPW_TvIndex_CamParam = 0,
	DPW_TvIndex_Inspect_Deefect_CareSizeX,
	DPW_TvIndex_Inspect_Deefect_CareSizeY,
	DPW_TvIndex_Inspect_Deefect_SizeX,
	DPW_TvIndex_Inspect_Deefect_SizeY,
	DPW_TvIndex_Inspect_Deefect_BlackGv,
	DPW_TvIndex_Inspect_Deefect_WhiteGv,
	DPW_TvIndex_Inspect_Chipping_SizeX,
	DPW_TvIndex_Inspect_Chipping_SizeY,
	DPW_TvIndex_Inspect_EdgeGv,
	DPW_TvIndex_Inspect_Offset_X,
	DPW_TvIndex_Inspect_Offset_Width,
	DPW_TvIndex_Inspect_Offset_TopY,
	DPW_TvIndex_Inspect_Offset_BtmY,

	DPW_TvIndex_MASK_USED,
	DPW_TvIndex_MASK_USED_1,
	DPW_TvIndex_MASK_USED_2,
	DPW_TvIndex_MASK_USED_3,
	DPW_TvIndex_MASK_USED_4,
	DPW_TvIndex_MASK_USED_5,
	DPW_TvIndex_MASK_USED_6,
	DPW_TvIndex_MASK_USED_7,
	DPW_TvIndex_MASK_USED_8,
	DPW_TvIndex_MASK_USED_9,
	DPW_TvIndex_MASK_USED_10,

	DPW_TvIndex_MASK_AREA,
	DPW_TvIndex_MASK_AREA1,
	DPW_TvIndex_MASK_AREA2,
	DPW_TvIndex_MASK_AREA3,
	DPW_TvIndex_MASK_AREA4,
	DPW_TvIndex_MASK_AREA5,
	DPW_TvIndex_MASK_AREA6,
	DPW_TvIndex_MASK_AREA7,
	DPW_TvIndex_MASK_AREA8,
	DPW_TvIndex_MASK_AREA9,
	DPW_TvIndex_MASK_AREA10,

	DPW_TvIndex_CURVED_LIMIT,
	DPW_TvIndex_LEFT_RIGHT_CURVED,
	DPW_TvIndex_UP_DOWN_CURVED,

	DPW_TvIndex_CCUT_PARAM,
	DPW_TvIndex_CCUT_TOP_PARAM,
	DPW_TvIndex_CCUT_TOP_GRIND,
	DPW_TvIndex_CCUT_TOPTOP_GRIND,
	DPW_TvIndex_CCUT_TOP_GRIND_OFS,
	DPW_TvIndex_CCUT_BTM_PARAM,
	DPW_TvIndex_CCUT_BTM_GRIND,
	DPW_TvIndex_CCUT_BTMBTM_GRIND,
	DPW_TvIndex_CCUT_BTM_GRIND_OFS,

	DPW_TvIndex_CCUT_DEFECT_OFS,
	DPW_TvIndex_CCUT_DEFECTAREA_OFS,

	DPW_TvIndex_CCUT_DEFECT_SIZE,
	DPW_TvIndex_CCUT_DEFECT_SIZECCUT_X,
	DPW_TvIndex_CCUT_DEFECT_SIZECCUT_Y,
	DPW_TvIndex_CCUT_CHIPPING_SIZECCUT_X,
	DPW_TvIndex_CCUT_CHIPPING_SIZECCUT_Y,

	DPW_tvIndex_MAX,

}tvIndex_e;

typedef enum tvTitleIndex
{
	//DPW_TITLE_Default = 0,
	DPW_TITLE_CamParam = 0,

	DPW_TITLE_MASK_USED,

	DPW_TITLE_MASK_AREA,

	DPW_TITLE_CURVED_LIMIT,

	DPW_TITLE_CCUT_PARAM,
	DPW_TITLE_CCUT_TOP_PARAM,
	DPW_TITLE_CCUT_BTM_PARAM,

	DPW_TITLE_CCUT_DEFECT_OFS,

	DPW_TITLE_CCUT_DEFECT_SIZE,

	DPW_TITLE_MAX,

}tvTitleIndex_e;

typedef enum tvCheckIndex
{
	DPW_CHECK_MASK_USED_1 = 0,
	DPW_CHECK_MASK_USED_2,
	DPW_CHECK_MASK_USED_3,
	DPW_CHECK_MASK_USED_4,
	DPW_CHECK_MASK_USED_5,
	DPW_CHECK_MASK_USED_6,
	DPW_CHECK_MASK_USED_7,
	DPW_CHECK_MASK_USED_8,
	DPW_CHECK_MASK_USED_9,
	DPW_CHECK_MASK_USED_10,

	DPW_CHECK_MAX,

}tvCheckIndex_e;

typedef enum tvEditIndex
{
	DPW_EDIT_DBL_Inspect_Deefect_CareSizeX = 0,
	DPW_EDIT_DBL_Inspect_Deefect_CareSizeY,
	DPW_EDIT_DBL_Inspect_Deefect_SizeX,
	DPW_EDIT_DBL_Inspect_Deefect_SizeY,
	DPW_EDIT_LONG_Inspect_Deefect_BlackGv,
	DPW_EDIT_LONG_Inspect_Deefect_WhiteGv,
	DPW_EDIT_DBL_Inspect_Chipping_SizeX,
	DPW_EDIT_DBL_Inspect_Chipping_SizeY,
	DPW_EDIT_LONG_Inspect_EdgeGv,
	DPW_EDIT_DBL_Inspect_Offset_X,
	DPW_EDIT_DBL_Inspect_Offset_Width,
	DPW_EDIT_DBL_Inspect_Offset_TopY,
	DPW_EDIT_DBL_Inspect_Offset_BtmY,

	DPW_EDIT_STR_MASK_AREA1,
	DPW_EDIT_STR_MASK_AREA2,
	DPW_EDIT_STR_MASK_AREA3,
	DPW_EDIT_STR_MASK_AREA4,
	DPW_EDIT_STR_MASK_AREA5,
	DPW_EDIT_STR_MASK_AREA6,
	DPW_EDIT_STR_MASK_AREA7,
	DPW_EDIT_STR_MASK_AREA8,
	DPW_EDIT_STR_MASK_AREA9,
	DPW_EDIT_STR_MASK_AREA10,

	DPW_EDIT_DBL_LEFT_RIGHT_CURVED,
	DPW_EDIT_DBL_UP_DOWN_CURVED,

	DPW_EDIT_DBL_CCUT_TOP_GRIND,
	DPW_EDIT_DBL_CCUT_TOPTOP_GRIND,
	DPW_EDIT_DBL_CCUT_TOP_GRIND_OFS,

	DPW_EDIT_DBL_CCUT_BTM_GRIND,
	DPW_EDIT_DBL_CCUT_BTMBTM_GRIND,
	DPW_EDIT_DBL_CCUT_BTM_GRIND_OFS,

	DPW_EDIT_DBL_CCUT_DEFECTAREA_OFS,

	DPW_EDIT_DBL_CCUT_DEFECT_SIZECCUT_X,
	DPW_EDIT_DBL_CCUT_DEFECT_SIZECCUT_Y,
	DPW_EDIT_DBL_CCUT_CHIPPING_SIZECCUT_X,
	DPW_EDIT_DBL_CCUT_CHIPPING_SIZECCUT_Y,

	DPW_EDIT_MAX,

}tvEditIndex_e;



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
	void SetObjectID(int nID) {
		m_ObjectID = nID;
		//SetSettingDlg();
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

public:
	virtual BOOL OnInitDialog();
	afx_msg void OnDestroy();

	void UpdateTitle();

	void SaveLeftParameter();
	void SaveRightParameter();

	void UpdateParameter();
	void UpdateLeftParameter();
	void UpdateRightParameter();
	virtual BOOL OnCommand(WPARAM wParam, LPARAM lParam);
};
