#pragma once

//#define DF_PG_SHORT

#pragma region Crack Parameter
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

#pragma endregion


////////////////////////////////////////////////////////////////////////////////////////
#pragma region Crack Parameter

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


typedef enum tvTitleIndex
{
	DPW_TITLE_Default = 0,
	DPW_TITLE_CamParam,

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

static	CString stLeftTitleLabelArray[DPW_TITLE_MAX] = {
	_T("Parameter"),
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
	_T("Parameter"),
	_T("Cam 2 Param (Right)"),

	_T("오른쪽 마스크 사용 여부"),

	_T("오른쪽 마스크 영역"),

	_T("Curved Limit"),

	_T("Ccut Parameter"),
	_T("Ccut RightTop"),

	_T("Ccut Right Btm"),

	_T("Ccut DefectOffset"),

	_T("Ccut Defect Size Cam"),
};
#pragma endregion

#ifndef DF_PG_SHORT

#pragma region Side Param
typedef enum tvSideCheckIndex
{
	DPW_SIDE_CHECK_ALRAM,

	DPW_SIDE_CHECK_SKIP_POS_00,
	DPW_SIDE_CHECK_SKIP_POS_01,
	DPW_SIDE_CHECK_SKIP_POS_02,
	DPW_SIDE_CHECK_SKIP_POS_03,
	DPW_SIDE_CHECK_SKIP_POS_04,
	DPW_SIDE_CHECK_SKIP_POS_05,
	DPW_SIDE_CHECK_SKIP_POS_06,
	DPW_SIDE_CHECK_SKIP_POS_07,
	DPW_SIDE_CHECK_SKIP_POS_08,
	DPW_SIDE_CHECK_SKIP_POS_09,
	DPW_SIDE_CHECK_SKIP_POS_10,
	DPW_SIDE_CHECK_SKIP_POS_11,
	DPW_SIDE_CHECK_SKIP_POS_12,
	DPW_SIDE_CHECK_SKIP_POS_13,
	DPW_SIDE_CHECK_SKIP_POS_14,
	DPW_SIDE_CHECK_SKIP_POS_15,
	DPW_SIDE_CHECK_SKIP_POS_16,
	DPW_SIDE_CHECK_SKIP_POS_17,
	DPW_SIDE_CHECK_SKIP_POS_18,
	DPW_SIDE_CHECK_SKIP_POS_19,

	DPW_SIDE_CHECK_CARE_CNT_ALRAM,

	DPW_SIDE_CHECK_MAX,

}tvSideCheckIndex_e;

static	CString stSideCheckLabelArray[DPW_SIDE_CHECK_MAX] = {
	_T("lCheck_Side_Alram"),

	_T("사이드 알람 [00]"),
	_T("사이드 알람 [01]"),
	_T("사이드 알람 [02]"),
	_T("사이드 알람 [03]"),
	_T("사이드 알람 [04]"),
	_T("사이드 알람 [05]"),
	_T("사이드 알람 [06]"),
	_T("사이드 알람 [07]"),
	_T("사이드 알람 [08]"),
	_T("사이드 알람 [09]"),
	_T("사이드 알람 [10]"),
	_T("사이드 알람 [11]"),
	_T("사이드 알람 [12]"),
	_T("사이드 알람 [13]"),
	_T("사이드 알람 [14]"),
	_T("사이드 알람 [15]"),
	_T("사이드 알람 [16]"),
	_T("사이드 알람 [17]"),
	_T("사이드 알람 [18]"),
	_T("사이드 알람 [19]"),

	_T("lCheck_SideCareCnt_Alram"),

};

typedef enum tvSideEditIndex
{
	DPW_SIDE_EDIT_OUTER_GV,
	DPW_SIDE_EDIT_INNER_GV,
	DPW_SIDE_EDIT_LIMIT_TOP_WIDTH,
	DPW_SIDE_EDIT_LIMIT_TOP_WIDTH_LIMIT,
	DPW_SIDE_EDIT_LIMIT_GAP_WIDTH,
	DPW_SIDE_EDIT_LIMIT_GAP_WIDTH_LIMIT,
	DPW_SIDE_EDIT_LIMIT_BTM_WIDTH,
	DPW_SIDE_EDIT_LIMIT_BTM_WIDTH_LIMIT,

	DPW_SIDE_EDIT_CHIPPING_SIZE_X_CCUT,
	DPW_SIDE_EDIT_CHIPPING_SIZE_Y_CCUT,
	DPW_SIDE_EDIT_CHIPPING_SIZE_X_CARE_CCUT,
	DPW_SIDE_EDIT_CHIPPING_SIZE_Y_CARE_CCUT,
	DPW_SIDE_EDIT_CHIPPING_GV_CCUT,

	DPW_SIDE_EDIT_CHIPPING_SIZE_X_RCUT,
	DPW_SIDE_EDIT_CHIPPING_SIZE_Y_RCUT,
	DPW_SIDE_EDIT_CHIPPING_SIZE_X_CARE_RCUT,
	DPW_SIDE_EDIT_CHIPPING_SIZE_Y_CARE_RCUT,
	DPW_SIDE_EDIT_CHIPPING_GV_RCUT,
	DPW_SIDE_EDIT_CHIPPING_OFS_TOP,
	DPW_SIDE_EDIT_CHIPPING_OFS_BTM,

	DPW_SIDE_EDIT_CHIPPING_CARE_BASE_CNT,

	DPW_SIDE_EDIT_CHIPPING_CARE_CARE_CNT,

	DPW_SIDE_EDIT_MAX,

}tvSideEditIndex_e;

static	CString stSideEditLabelArray[DPW_SIDE_EDIT_MAX] = {
	
	//"Side Param"
	_T("Outer GV"),
	_T("Inner GV"),
	_T("LimitSideTopWidth"),
	_T("LimitSideTopWidthLimit"),
	_T("LimitSideGapWidth"),
	_T("LimitSideGapWidthLimit"),
	_T("LimitSideBtmWidth"),
	_T("LimitSideBtmWidthLimit"),

	//"A Glass Param"
	_T("SideChipping_SizeX_Ccut"),
	_T("SideChipping_SizeY_Ccut"),
	_T("SideChipping_SizeX_Care_Ccut"),
	_T("SideChipping_SizeY_Care_Ccut"),
	_T("SideChippingGv_Ccut"),

	//("B Glass Param"
	_T("dblSideChipping_SizeX_Rcut"),
	_T("dblSideChipping_SizeY_Rcut"),
	_T("dblSideChipping_SizeX_Care_Rcut"),
	_T("dblSideChipping_SizeY_Care_Rcut"),
	_T("SideChippingGv_Rcut"),
	_T("dblSideChipping_OffsetTop"),
	_T("dblSideChipping_OffsetBtm"),

	//"Side Chipping Ng Count"
	_T("nChippingCareBaseCnt"),

	//"Side Chipping Care Count"
	_T("m_lSideChippingCareCount"),

};

typedef enum tvSideTitleIndex
{
	DPW_SIDE_TITLE_Default = 0,

	DPW_SIDE_TITLE_CamParam,

	DPW_SIDE_A_GLASS_PARAM,

	DPW_SIDE_B_GLASS_PARAM,

	DPW_SIDE_CAMERA_ALRAM_ONOFF,

	DPW_SIDE_CHIPPING_NG_COUNT,

	DPW_SIDE_CHIPPING_CARE_COUNT,

	DPW_SIDE_ADMINISTRATOR,

	DPW_SIDE_TITLE_MAX,

}tvSideTitleIndex_e;

static	CString stSideTitleLabelArray[DPW_SIDE_TITLE_MAX] = {
	_T("측면 면취 파라메터"),

	_T("Side Param"),

	_T("A Glass Param"),
	
	_T("B Glass Param"),

	_T("Camera Alram On / Off"),

	_T("Side Chipping Ng Count"),

	_T("Side Chipping Care Count"),
	
	_T("Administrator"),

};

#pragma endregion

#pragma region Grinder Param

typedef enum tvGrindEditIndex
{
	DPW_GRIND_EDIT_GRIND_NG_LIMIT_LEFT,
	DPW_GRIND_EDIT_GRIND_NG_LIMIT_RIGHT,
	
	DPW_GRIND_EDIT_GRIND_TOP_FIND_GV,
	DPW_GRIND_EDIT_GRIND_BTM_FIND_GV,
	
	DPW_GRIND_EDIT_MAX,

}tvGrindEditIndex_e;

static	CString stGrindEditLabelArray[DPW_GRIND_EDIT_MAX] =
{
	_T("m_lGrindNgLimitLeft"),
	_T("m_lGrindNgLimitRight"),

	_T("m_lTopFindGlassGV"),
	_T("m_lBtmFindGlassGV"),

};

typedef enum tvGrindTitleIndex
{
	DPW_GRIND_TITLE_Default = 0,
	DPW_GRIND_TITLE_GRIND_NG_CNT,
	DPW_GRIND_TITLE_GRIND_UPDN_GV,
		
	DPW_GRIND_TITLE_MAX,

}tvGrindTitleIndex_e;

static	CString stGrindTitleLabelArray[DPW_GRIND_TITLE_MAX] = {
	_T("면취 파라메타"),
	_T("면취량 Ng 수량 파라메타"),
	_T("면취량 글라스 Gv 상/하"),

};

#pragma endregion

#endif


#if 0
//    Side Param
ModelParam(long, lSideOuterGv);
ModelParam(long, lSideInnerGv);
ModelParam(double, dblLimitSideTopWidth);
ModelParam(double, dblLimitSideTopWidthLimit);
ModelParam(double, dblLimitSideGapWidth);
ModelParam(double, dblLimitSideGapWidthLimit);
ModelParam(double, dblLimitSideBtmWidth);
ModelParam(double, dblLimitSideBtmWidthLimit);
//    A Glass Param
ModelParam(double, dblSideChipping_SizeX_Ccut);
ModelParam(double, dblSideChipping_SizeY_Ccut);
ModelParam(double, dblSideChipping_SizeX_Care_Ccut);
ModelParam(double, dblSideChipping_SizeY_Care_Ccut);
ModelParam(long, lSideChippingGv_Ccut);
//    B Glass Param
ModelParam(double, dblSideChipping_SizeX_Rcut);
ModelParam(double, dblSideChipping_SizeY_Rcut);
ModelParam(double, dblSideChipping_SizeX_Care_Rcut);
ModelParam(double, dblSideChipping_SizeY_Care_Rcut);
ModelParam(long, lSideChippingGv_Rcut);
ModelParam(double, dblSideChipping_OffsetTop);
ModelParam(double, dblSideChipping_OffsetBtm);

#endif