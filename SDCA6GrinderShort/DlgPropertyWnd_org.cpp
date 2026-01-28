// DlgPropertyWnd.cpp: 구현 파일
//

#include "stdafx.h"
#include "SDCA3GrinderShort.h"
#include "afxdialogex.h"
#include "DlgPropertyWnd.h"
#include "RavidPreHeaderFormView.h"

#define DF_DECIMAL	(3)
#define MASK_COUNT	(10)

static CString stEditLabelArrar[DPW_EDIT_MAX] = {
	_T("Inspect_Deefect_CareSizeX"),
	_T("Inspect_Deefect_CareSizeY"),
	_T("Inspect_Deefect_SizeX"),
	_T("Inspect_Deefect_SizeY"),
	_T("Inspect_Deefect_BlackGv"),
	_T("Inspect_Deefect_WhiteGv"),
	_T("Inspect_Chipping_SizeX"),
	_T("Inspect_Chipping_SizeY"),
	_T("Inspect_EdgeGv"),
	_T("Inspect_Offset_X"),
	_T("Inspect_Offset_Width"),
	_T("Inspect_Offset_TopY"),
	_T("Inspect_Offset_BtmY"),

	_T("[DEVELOPER] 마스크 영역 1"),
	_T("[DEVELOPER] 마스크 영역 2"),
	_T("[DEVELOPER] 마스크 영역 3"),
	_T("[DEVELOPER] 마스크 영역 4"),
	_T("[DEVELOPER] 마스크 영역 5"),
	_T("[DEVELOPER] 마스크 영역 6"),
	_T("[DEVELOPER] 마스크 영역 7"),
	_T("[DEVELOPER] 마스크 영역 8"),
	_T("[DEVELOPER] 마스크 영역 9"),
	_T("[DEVELOPER] 마스크 영역 10"),

	_T("Left/Right Curved"),
	_T("Up/Down Curved"),

	_T("Ccut LeftTop LeftGrind"),
	_T("Ccut LeftTop TopGrind"),
	_T("Ccut LeftTop GrindOffset"),

	_T("Ccut LeftBtm LeftGrind"),
	_T("Ccut LeftBtm BtmGrind"),
	_T("Ccut LeftBtm GrindOffset"),

	_T("Ccut DefectArea Offset Cam"),

	_T("Inspect Defect SizeCcut X"),
	_T("Inspect Defect SizeCcut Y"),
	_T("Inspect Chipping SizeCcut X"),
	_T("Inspect Chipping SizeCcut Y"),
};

static CString stChckLabelArray[DPW_CHECK_MAX] =
{
	_T("마스크 1"),
	_T("마스크 2"),
	_T("마스크 3"),
	_T("마스크 4"),
	_T("마스크 5"),
	_T("마스크 6"),
	_T("마스크 7"),
	_T("마스크 8"),
	_T("마스크 9"),
	_T("마스크 10"),
};

static	CString stLeftTitleLabelArray[DPW_TITLE_MAX] = {
	_T("Cam 1 Param (Left)"),

	_T("왼쪽 마스크 사용 여부"),

	_T("왼쪽 마스크 영역"),

	_T("Curved Limit"),

	_T("Ccut Parameter"),
	_T("Ccut LeftTop"),

	_T("Ccut LeftBtm"),

	_T("Ccut DefectOffset"),

	_T("Ccut Defect Size Cam"),

};

static	CString stRightTitleLabelArray[DPW_TITLE_MAX] = {
	_T("Cam 2 Param (Right)"),

	_T("오른쪽 마스크 사용 여부"),

	_T("오른쪽 마스크 영역"),

	_T("Curved Limit"),

	_T("Ccut Parameter"),
	_T("Ccut RightTop"),

	_T("Ccut Right Btm"),

	_T("Ccut DefectOffset"),

	_T("Ccut Defect Size Cam1"),
};
// CDlgPropertyWnd 대화 상자

IMPLEMENT_DYNAMIC(CDlgPropertyWnd, CDialogEx)

CDlgPropertyWnd::CDlgPropertyWnd(CWnd* pParent /*=nullptr*/)
	: CDialogEx(DLG_PROPERTY_WND, pParent)
{

}

CDlgPropertyWnd::~CDlgPropertyWnd()
{
}

void CDlgPropertyWnd::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

bool CDlgPropertyWnd::InitTreeView(vecTvItemCnt& vec)
{
	bool ret = false;

	DWORD dwstyle, dwOption;
	CRect	crResult;
	TvInitInfo	tvInfo;

	dwstyle = WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN;
	dwOption = RT_OPTIONS_SHADEEXPANDCOLUMN | RT_OPTIONS_SHADEROOTITEMS | RT_OPTIONS_SHOWINFOWINDOW;

	GetDlgItem(ST_TREEVIEW)->GetClientRect(crResult);
	GetDlgItem(ST_TREEVIEW)->ClientToScreen(crResult);

	//crResult.MoveToY(30);
	ScreenToClient(crResult);

	tvInfo.FillTvInitInfo(this, ST_TREEVIEW, vec, dwstyle, dwOption, crResult);
	Init_CtrlTreeView(&m_ctrlTreeView, tvInfo);

	ret = true;	

	return ret;
}

bool CDlgPropertyWnd::FillTreeViewItem()
{
	bool ret = false;
	CString* stArray = nullptr;

	if (GetObjectID() == (int)ELineCamSel::LEFT_VISION)
		stArray = stLeftTitleLabelArray;
	else
		stArray = stRightTitleLabelArray;


	TvInsertItem	istItem;
	TvNodeItem		nodeItem;
	TvItemOPT		uTvOpt;

	for (int nTitle = 0; nTitle < DPW_TITLE_MAX; nTitle++)
	{
		nodeItem.clear();
		uTvOpt.clear();

		switch (nTitle)
		{
		case DPW_TITLE_CamParam:
		{
			nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
				CLR_BLACK, CLR_WHITE);
			istItem.FillTvInsertItem(nTitle, -1, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
			if (false == m_ctrlTreeView.NodeItemInsert(istItem))
				CLogManager::Write(0, _T("생성 실패"));

			for (int nEdit = DPW_EDIT_DBL_Inspect_Deefect_CareSizeX; nEdit <= DPW_EDIT_DBL_Inspect_Offset_BtmY; nEdit++)
			{
				nodeItem.clear();
				uTvOpt.clear();

				nodeItem.FillTvNodeItem(stEditLabelArrar[nEdit], stEditLabelArrar[nEdit], CLR_BLACK, CLR_WHITE);

				switch (nEdit)
				{
				case DPW_EDIT_LONG_Inspect_Deefect_BlackGv:
				case DPW_EDIT_LONG_Inspect_Deefect_WhiteGv:
				case DPW_EDIT_LONG_Inspect_EdgeGv:
					uTvOpt.EditItem.FillTvEditItem(RT_EDIT_NUMERICAL, NULL);
					break;
				default:
					uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
					break;
				}


				istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));
			}
			break;
		}

		case DPW_TITLE_MASK_USED:
		{
			nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
				CLR_BLACK, CLR_WHITE);
			istItem.FillTvInsertItem(nTitle, -1, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
			if (false == m_ctrlTreeView.NodeItemInsert(istItem))
				CLogManager::Write(0, _T("생성 실패"));

			for (int nChcek = 0; nChcek < DPW_CHECK_MAX; nChcek++)
			{
				nodeItem.clear();
				uTvOpt.clear();

				nodeItem.FillTvNodeItem(stChckLabelArray[nChcek], stChckLabelArray[nChcek], CLR_BLACK, CLR_WHITE);
				uTvOpt.CheckItem.FillTvCheckItem(true, 0);
				istItem.FillTvInsertItem(nTitle, nChcek, TREEVIEW_ITEM_CHKBOX, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));

				m_ctrlTreeView.ChcekBoxSetOption(nChcek, false, true);
			}
			break;
		}
		case DPW_TITLE_MASK_AREA:
		{
			nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
				CLR_BLACK, CLR_WHITE);
			istItem.FillTvInsertItem(nTitle, -1, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
			if (false == m_ctrlTreeView.NodeItemInsert(istItem))
				CLogManager::Write(0, _T("생성 실패"));

			for (int nEdit = DPW_EDIT_STR_MASK_AREA1; nEdit <= DPW_EDIT_STR_MASK_AREA10; nEdit++)
			{
				nodeItem.clear();
				uTvOpt.clear();

				nodeItem.FillTvNodeItem(stEditLabelArrar[nEdit], stEditLabelArrar[nEdit], CLR_BLACK, CLR_WHITE);
				uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
				istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));
			}
			break;
		}
		case DPW_TITLE_CURVED_LIMIT:
		{
			nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
				CLR_BLACK, CLR_WHITE);
			istItem.FillTvInsertItem(nTitle, -1, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
			if (false == m_ctrlTreeView.NodeItemInsert(istItem))
				CLogManager::Write(0, _T("생성 실패"));

			for (int nEdit = DPW_EDIT_DBL_LEFT_RIGHT_CURVED; nEdit <= DPW_EDIT_DBL_UP_DOWN_CURVED; nEdit++)
			{
				nodeItem.clear();
				uTvOpt.clear();

				nodeItem.FillTvNodeItem(stEditLabelArrar[nEdit], stEditLabelArrar[nEdit], CLR_BLACK, CLR_WHITE);
				uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
				istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));
			}
			break;
		}
		case DPW_TITLE_CCUT_PARAM:
		{
			nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
				CLR_BLACK, CLR_WHITE);
			istItem.FillTvInsertItem(nTitle, -1, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
			if (false == m_ctrlTreeView.NodeItemInsert(istItem))
				CLogManager::Write(0, _T("생성 실패"));

			
			//nTitle++;
			break;
		}
		case DPW_TITLE_CCUT_TOP_PARAM:
		{
			nodeItem.clear();
			uTvOpt.clear();
			nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
				CLR_BLACK, CLR_WHITE);
			istItem.FillTvInsertItem(nTitle - 1, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
			if (false == m_ctrlTreeView.NodeItemInsert(istItem))
				CLogManager::Write(0, _T("생성 실패"));

			for (int nEdit = DPW_EDIT_DBL_CCUT_TOP_GRIND; nEdit <= DPW_EDIT_DBL_CCUT_TOP_GRIND_OFS; nEdit++)
			{
				nodeItem.clear();
				uTvOpt.clear();

				nodeItem.FillTvNodeItem(stEditLabelArrar[nEdit], stEditLabelArrar[nEdit], CLR_BLACK, CLR_WHITE);
				uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
				istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));
			}
			break;
		}
		case DPW_TITLE_CCUT_BTM_PARAM:
		{
			nodeItem.clear();
			uTvOpt.clear();
			nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
				CLR_BLACK, CLR_WHITE);
			istItem.FillTvInsertItem(nTitle - 2, nTitle, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
			if (false == m_ctrlTreeView.NodeItemInsert(istItem))
				CLogManager::Write(0, _T("생성 실패"));

			for (int nEdit = DPW_EDIT_DBL_CCUT_BTM_GRIND; nEdit <= DPW_EDIT_DBL_CCUT_BTM_GRIND_OFS; nEdit++)
			{
				nodeItem.clear();
				uTvOpt.clear();

				nodeItem.FillTvNodeItem(stEditLabelArrar[nEdit], stEditLabelArrar[nEdit], CLR_BLACK, CLR_WHITE);
				uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
				istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));
			}
			break;
		}
		case DPW_TITLE_CCUT_DEFECT_OFS:
		{
			nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
				CLR_BLACK, CLR_WHITE);
			istItem.FillTvInsertItem(nTitle, -1, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
			if (false == m_ctrlTreeView.NodeItemInsert(istItem))
				CLogManager::Write(0, _T("생성 실패"));
			for (int nEdit = DPW_EDIT_DBL_CCUT_DEFECTAREA_OFS; nEdit <= DPW_EDIT_DBL_CCUT_DEFECTAREA_OFS; nEdit++)
			{
				nodeItem.clear();
				uTvOpt.clear();

				nodeItem.FillTvNodeItem(stEditLabelArrar[nEdit], stEditLabelArrar[nEdit], CLR_BLACK, CLR_WHITE);
				uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
				istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));
			}

			break;
		}
		case DPW_TITLE_CCUT_DEFECT_SIZE:
		{
			nodeItem.FillTvNodeItem(stArray[nTitle], stArray[nTitle],
				CLR_BLACK, CLR_WHITE);
			istItem.FillTvInsertItem(nTitle, -1, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
			if (false == m_ctrlTreeView.NodeItemInsert(istItem))
				CLogManager::Write(0, _T("생성 실패"));
			for (int nEdit = DPW_EDIT_DBL_CCUT_DEFECT_SIZECCUT_X; nEdit <= DPW_EDIT_DBL_CCUT_CHIPPING_SIZECCUT_Y; nEdit++)
			{
				nodeItem.clear();
				uTvOpt.clear();

				nodeItem.FillTvNodeItem(stEditLabelArrar[nEdit], stEditLabelArrar[nEdit], CLR_BLACK, CLR_WHITE);
				uTvOpt.EditItem.FillTvEditItem(NULL, NULL);
				istItem.FillTvInsertItem(nTitle, nEdit, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
				if (false == m_ctrlTreeView.NodeItemInsert(istItem))
					CLogManager::Write(0, _T("생성 실패"));
			}

			break;
		}
		default:
			break;
		}
	}

	//메인 타이틀1
	//nodeItem.clear();
	//uTvOpt.clear();
	//nodeItem.FillTvNodeItem(stArray[DPW_TvIndex_CamParam], stArray[DPW_TvIndex_CamParam],
	//	CLR_BLACK, CLR_WHITE);
	//istItem.FillTvInsertItem(DPW_TITLE_CamParam, -1, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
	//if (false == m_ctrlTreeView.NodeItemInsert(istItem))
	//	CLogManager::Write(0, _T("생성 실패"));


	//서브 타이틀1_1
	//nodeItem.clear();
	//uTvOpt.clear();
	//nodeItem.FillTvNodeItem(stArray[DPW_Title1_1], stArray[DPW_Title1_1], CLR_BLACK, CLR_WHITE);
	//istItem.FillTvInsertItem(DPW_tvTitle_1, DPW_tvTitle_1_1, TREEVIEW_ITEM_TITLE, nodeItem, uTvOpt);
	//if (false == m_ctrlTreeView.NodeItemInsert(istItem))
	//	CLogManager::Write(0, _T("생성 실패"));

	//nodeItem.clear();
	//uTvOpt.clear();
	//nodeItem.FillTvNodeItem(stArray[DPW_EDIT_DBL_Inspect_Deefect_CareSizeX], stArray[DPW_EDIT_DBL_Inspect_Deefect_CareSizeX], CLR_BLACK, CLR_WHITE);
	//uTvOpt.EditItem.FillTvEditItem(RT_EDIT_NUMERICAL, NULL);
	//istItem.FillTvInsertItem(DPW_TITLE_CamParam, DPW_EDIT_DBL_Inspect_Deefect_CareSizeX, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
	//if (false == m_ctrlTreeView.NodeItemInsert(istItem))
	//	CLogManager::Write(0, _T("생성 실패"));

	//nodeItem.clear();
	//uTvOpt.clear();
	//nodeItem.FillTvNodeItem(stArray[DPW_EDIT_DBL_Inspect_Deefect_CareSizeY], stArray[DPW_EDIT_DBL_Inspect_Deefect_CareSizeY], CLR_BLACK, CLR_WHITE);
	//uTvOpt.EditItem.FillTvEditItem(RT_EDIT_NUMERICAL, NULL);
	//istItem.FillTvInsertItem(DPW_TITLE_CamParam, DPW_EDIT_DBL_Inspect_Deefect_CareSizeY, TREEVIEW_ITEM_EDIT, nodeItem, uTvOpt);
	//if (false == m_ctrlTreeView.NodeItemInsert(istItem))
	//	CLogManager::Write(0, _T("생성 실패"));


	return ret;
}

bool CDlgPropertyWnd::FreeTreeViewItem()
{
	bool ret = false;

	if (false == Free_CtrlTreeView(&m_ctrlTreeView))
	{
		CLogManager::Write(0, _T("TreeView 소먈 실패"));
		return ret;
	}

	ret = true;

	return ret;
}

bool CDlgPropertyWnd::FillTreeViewCnt(vecTvItemCnt& vec)
{
	bool ret = false;

	for (size_t i = 0; i < TREEVIEW_MAX_CNT; i++)
	{
		switch (i)
		{
		case TREEVIEW_ITEM_TITLE:
			vec.push_back(DPW_TITLE_MAX);
			break;
		case TREEVIEW_ITEM_CHKBOX:
			vec.push_back(DPW_CHECK_MAX);
			break;
		//case TREEVIEW_ITEM_CMBBOX:
		//	vec.push_back(DPW_tvCombo_MAX);
		//	break;
		case TREEVIEW_ITEM_EDIT:
			vec.push_back(DPW_EDIT_MAX);
			break;
		default:
			vec.push_back(0);
		}
	}
	ret = true;

	return ret;
}


BEGIN_MESSAGE_MAP(CDlgPropertyWnd, CDialogEx)
	ON_WM_DESTROY()
END_MESSAGE_MAP()


// CDlgPropertyWnd 메시지 처리기


BOOL CDlgPropertyWnd::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// TODO:  여기에 추가 초기화 작업을 추가합니다.

	//if (false == FillTreeViewCnt(m_vecTreeViewCnt))
	//	CLogManager::Write(0, _T("생성 실패"));
	//if(false == InitTreeView(m_vecTreeViewCnt))
	//	CLogManager::Write(0, _T("생성 실패"));
	//if(FillTreeViewItem())
	//	CLogManager::Write(0, _T("생성 실패"));


	return TRUE;  // return TRUE unless you set the focus to a control
	// 예외: OCX 속성 페이지는 FALSE를 반환해야 합니다.
}


void CDlgPropertyWnd::OnDestroy()
{
	CDialogEx::OnDestroy();

	// TODO: 여기에 메시지 처리기 코드를 추가합니다.
	FreeTreeViewItem();
}

void CDlgPropertyWnd::UpdateTitle()
{
	long lCam = GetObjectID();

	switch ((EInpLineCam)lCam)
	{
	case EInpLineCam::LEFT_VISION:
	{
		SetWindowTextW(_T("Left Cam 속성 화면"));
		break;
	}
	case EInpLineCam::RIGHT_VISION:
	{
		SetWindowTextW(_T("Right Cam 속성 화면"));
		break;
	}
	default:
		break;
	}

	if (false == FillTreeViewCnt(m_vecTreeViewCnt))
		CLogManager::Write(0, _T("생성 실패"));
	if (false == InitTreeView(m_vecTreeViewCnt))
		CLogManager::Write(0, _T("생성 실패"));
	if (FillTreeViewItem())
		CLogManager::Write(0, _T("생성 실패"));

}

void CDlgPropertyWnd::SaveLeftParameter()
{
	SModelParam pModel = theApp.GetEvtMain()->GetModelParam();

	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeX, pModel.lDefectSize_X1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeY, pModel.lDefectSize_Y1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeX, pModel.lDefectSize_Care_X1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeY, pModel.lDefectSize_Care_Y1);
	m_ctrlTreeView.EditBoxGetLong(DPW_EDIT_LONG_Inspect_Deefect_BlackGv, pModel.lDefectGv1);
	m_ctrlTreeView.EditBoxGetLong(DPW_EDIT_LONG_Inspect_Deefect_WhiteGv, pModel.lWhiteDefectGv1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeX, pModel.lChippingSize_X1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeY, pModel.lChippingSize_Y1);
	m_ctrlTreeView.EditBoxGetLong(DPW_EDIT_LONG_Inspect_EdgeGv, pModel.lEdgeGv1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_X, pModel.lInspect_Offset_X1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_Width, pModel.lInspect_Width_X1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_TopY, pModel.lInspect_Offset_TopY1);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_BtmY, pModel.lInspect_Offset_BtmY1);

	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_LEFT_RIGHT_CURVED, pModel.dblCurved_LroR_Limit);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_UP_DOWN_CURVED, pModel.dblCurved_TroB_Limit);

	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND, pModel.dblCcut_LeftTop_LeftGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_TOPTOP_GRIND, pModel.dblCcut_LeftTop_TopGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND_OFS, pModel.dblCcut_LeftTop_GrindOffset);

	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND, pModel.dblCcut_LeftBtm_LeftGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_BTMBTM_GRIND, pModel.dblCcut_LeftBtm_BtmGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND_OFS, pModel.dblCcut_LeftBtm_GrindOffset);

	bool bChcek = false;
	for (int i = 0; i < MASK_COUNT; i++)
	{
		m_ctrlTreeView.ChcekBoxGetChcek(i, bChcek);
		pModel.lMaskUsed_Left[i] = bChcek;
		m_ctrlTreeView.EditBoxGetText(DPW_EDIT_STR_MASK_AREA1 + i, pModel.lpszRegionMask_Left[i]);
	}

	theApp.GetEvtMain()->GetModelCtrl().SaveModelParam(pModel);

}


void CDlgPropertyWnd::UpdateLeftParameter()
{
	SModelParam pModel = theApp.GetEvtMain()->GetModelParam();

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeX, DF_DECIMAL, pModel.lDefectSize_X1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeY, DF_DECIMAL, pModel.lDefectSize_Y1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeX, DF_DECIMAL, pModel.lDefectSize_Care_X1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeY, DF_DECIMAL, pModel.lDefectSize_Care_Y1);
	m_ctrlTreeView.EditBoxSetLong(DPW_EDIT_LONG_Inspect_Deefect_BlackGv, pModel.lDefectGv1);
	m_ctrlTreeView.EditBoxSetLong(DPW_EDIT_LONG_Inspect_Deefect_WhiteGv, pModel.lWhiteDefectGv1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeX, DF_DECIMAL, pModel.lChippingSize_X1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeY, DF_DECIMAL, pModel.lChippingSize_Y1);
	m_ctrlTreeView.EditBoxSetLong(DPW_EDIT_LONG_Inspect_EdgeGv, pModel.lEdgeGv1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_X, DF_DECIMAL, pModel.lInspect_Offset_X1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_Width, DF_DECIMAL, pModel.lInspect_Width_X1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_TopY, DF_DECIMAL, pModel.lInspect_Offset_TopY1);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_BtmY, DF_DECIMAL, pModel.lInspect_Offset_BtmY1);

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_LEFT_RIGHT_CURVED, DF_DECIMAL, pModel.dblCurved_LroR_Limit);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_UP_DOWN_CURVED, DF_DECIMAL, pModel.dblCurved_TroB_Limit);

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND, DF_DECIMAL, pModel.dblCcut_LeftTop_LeftGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_TOPTOP_GRIND, DF_DECIMAL, pModel.dblCcut_LeftTop_TopGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND_OFS, DF_DECIMAL, pModel.dblCcut_LeftTop_GrindOffset);

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND, DF_DECIMAL, pModel.dblCcut_LeftBtm_LeftGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_BTMBTM_GRIND, DF_DECIMAL, pModel.dblCcut_LeftBtm_BtmGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND_OFS, DF_DECIMAL, pModel.dblCcut_LeftBtm_GrindOffset);

	for (int i = 0; i < MASK_COUNT; i++)
	{
		m_ctrlTreeView.ChcekBoxSetChcek(i, pModel.lMaskUsed_Left[i]);
		m_ctrlTreeView.EditBoxSetText(DPW_EDIT_STR_MASK_AREA1 + i, pModel.lpszRegionMask_Left[i]);
	}

}

void CDlgPropertyWnd::SaveRightParameter()
{
	SModelParam pModel = theApp.GetEvtMain()->GetModelParam();

	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeX, pModel.lDefectSize_X2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeY, pModel.lDefectSize_Y2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeX, pModel.lDefectSize_Care_X2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeY, pModel.lDefectSize_Care_Y2);
	m_ctrlTreeView.EditBoxGetLong(DPW_EDIT_LONG_Inspect_Deefect_BlackGv, pModel.lDefectGv2);
	m_ctrlTreeView.EditBoxGetLong(DPW_EDIT_LONG_Inspect_Deefect_WhiteGv, pModel.lWhiteDefectGv2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeX, pModel.lChippingSize_X2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeY, pModel.lChippingSize_Y2);
	m_ctrlTreeView.EditBoxGetLong(DPW_EDIT_LONG_Inspect_EdgeGv, pModel.lEdgeGv2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_X, pModel.lInspect_Offset_X2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_Width, pModel.lInspect_Width_X2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_TopY, pModel.lInspect_Offset_TopY2);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_Inspect_Offset_BtmY, pModel.lInspect_Offset_BtmY2);

	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_LEFT_RIGHT_CURVED, pModel.dblCurved_LroR_Limit);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_UP_DOWN_CURVED, pModel.dblCurved_TroB_Limit);

	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND, pModel.dblCcut_RightTop_RightGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_TOPTOP_GRIND, pModel.dblCcut_RightTop_TopGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND_OFS, pModel.dblCcut_RightTop_GrindOffset);

	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND, pModel.dblCcut_RightBtm_RightGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_BTMBTM_GRIND, pModel.dblCcut_RightBtm_BtmGrind);
	m_ctrlTreeView.EditBoxGetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND_OFS, pModel.dblCcut_RightBtm_GrindOffset);

	bool bCheck = false;
	for (int i = 0; i < MASK_COUNT; i++)
	{
		m_ctrlTreeView.ChcekBoxGetChcek(i, bCheck);
		pModel.lMaskUsed_Right[i] = bCheck;
		m_ctrlTreeView.EditBoxGetText(DPW_EDIT_STR_MASK_AREA1 + i, pModel.lpszRegionMask_Right[i]);
	}
	theApp.GetEvtMain()->GetModelCtrl().SaveModelParam(pModel);

}

void CDlgPropertyWnd::UpdateRightParameter()
{
	SModelParam pModel = theApp.GetEvtMain()->GetModelParam();

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeX, DF_DECIMAL, pModel.lDefectSize_X2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_CareSizeY, DF_DECIMAL, pModel.lDefectSize_Y2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeX, DF_DECIMAL, pModel.lDefectSize_Care_X2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Deefect_SizeY, DF_DECIMAL, pModel.lDefectSize_Care_Y2);
	m_ctrlTreeView.EditBoxSetLong(DPW_EDIT_LONG_Inspect_Deefect_BlackGv, pModel.lDefectGv2);
	m_ctrlTreeView.EditBoxSetLong(DPW_EDIT_LONG_Inspect_Deefect_WhiteGv, pModel.lWhiteDefectGv2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeX, DF_DECIMAL, pModel.lChippingSize_X2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Chipping_SizeY, DF_DECIMAL, pModel.lChippingSize_Y2);
	m_ctrlTreeView.EditBoxSetLong(DPW_EDIT_LONG_Inspect_EdgeGv, pModel.lEdgeGv2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_X, DF_DECIMAL, pModel.lInspect_Offset_X2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_Width, DF_DECIMAL, pModel.lInspect_Width_X2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_TopY, DF_DECIMAL, pModel.lInspect_Offset_TopY2);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_Inspect_Offset_BtmY, DF_DECIMAL, pModel.lInspect_Offset_BtmY2);

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_LEFT_RIGHT_CURVED, DF_DECIMAL, pModel.dblCurved_LroR_Limit);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_UP_DOWN_CURVED, DF_DECIMAL, pModel.dblCurved_TroB_Limit);

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND, DF_DECIMAL, pModel.dblCcut_RightTop_RightGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_TOPTOP_GRIND, DF_DECIMAL, pModel.dblCcut_RightTop_TopGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_TOP_GRIND_OFS, DF_DECIMAL, pModel.dblCcut_RightTop_GrindOffset);

	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND, DF_DECIMAL, pModel.dblCcut_RightBtm_RightGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_BTMBTM_GRIND, DF_DECIMAL, pModel.dblCcut_RightBtm_BtmGrind);
	m_ctrlTreeView.EditBoxSetDouble(DPW_EDIT_DBL_CCUT_BTM_GRIND_OFS, DF_DECIMAL, pModel.dblCcut_RightBtm_GrindOffset);

	for (int i = 0; i < MASK_COUNT; i++)
	{
		m_ctrlTreeView.ChcekBoxSetChcek(i, pModel.lMaskUsed_Right[i]);
		m_ctrlTreeView.EditBoxSetText(DPW_EDIT_STR_MASK_AREA1 + i, pModel.lpszRegionMask_Right[i]);
	}

}

void CDlgPropertyWnd::UpdateParameter()
{
	int nCam = GetObjectID();

	switch ((ELineCamSel)nCam)
	{
	case ELineCamSel::LEFT_VISION:
	{
		UpdateLeftParameter();
		break;
	}
	case ELineCamSel::RIGHT_VISION:
	{
		UpdateRightParameter();
		break;
	}
	default:
		break;
	}
}


BOOL CDlgPropertyWnd::OnCommand(WPARAM wParam, LPARAM lParam)
{
	// TODO: 여기에 특수화된 코드를 추가 및/또는 기본 클래스를 호출합니다.

	DWORD		cmdID, notiMsg;
	long lCam = 0;

	cmdID = LOWORD(wParam);
	notiMsg = HIWORD(wParam);

	lCam = GetObjectID();

	if (notiMsg == BN_CLICKED)
	{
		switch (cmdID)
		{
		case BTN_SAVE:
		{
			switch ((EInpLineCam)lCam)
			{
			case EInpLineCam::LEFT_VISION:
			{
				SaveLeftParameter();
				break;
			}
			case EInpLineCam::RIGHT_VISION:
			{
				SaveRightParameter();
				break;
			}
			default:
				break;
			}
			break;
		}
		}
	}

	return CDialogEx::OnCommand(wParam, lParam);
}
