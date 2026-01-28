#pragma once

#ifdef USE_SERVER
enum class ELineCamSel
{
	LEFT_VISION = 0,
	RIGHT_VISION,
	SIDE_VISION,

	LINE_LEFT,
	LINE_RIGHT,

	LINE_VISONCOUNT,

	NONE = -1,
};

static	CString strType[EChannel_SOCKET::EChannel_Count] =
{
	_T("Short"), _T("Long"),
};
#endif

#ifdef USE_LONG
enum eGrindNgType
{
	eTop_Distance_NG = 0,
	eBtm_Distance_NG,
	eTop_Ccut_NG,
	eBtm_Ccut_NG,
};

enum GrindCsvCol
{
	GrindCsvCol_Calue = 0,
	GrindCsvCol_InnerX,
	GrindCsvCol_InnerY,
	GrindCsvCol_OuterX,
	GrindCsvCol_OuterY,

	GrindCsvCol_MAX,

	GrindCsvCol_LineInnerX1 = GrindCsvCol_MAX,
	GrindCsvCol_LineInnerY1,
	GrindCsvCol_LineInnerX2,
	GrindCsvCol_LineInnerY2,
	GrindCsvCol_LineOuterX1,
	GrindCsvCol_LineOuterY1,
	GrindCsvCol_LineOuterX2,
	GrindCsvCol_LineOuterY2,
	GrindCsvCol_Empty,

	GrindCsvCol_MAX2,

	GrindCsvCol_Judge = GrindCsvCol_Empty,
	GrindCsvCol_Empty2,

	GrindCsvCol_MAX3,

};


#endif


typedef enum etagDefectTitle
{
	eDefectTitle_No = 0,
	eDefectTitle_Type,
	eDefectTitle_Type_Cnt,
	eDefectTitle_Grab_Cnt,
	eDefectTitle_Center_X,
	eDefectTitle_Center_Y,
	eDefectTitle_Rect_L,
	eDefectTitle_Rect_T,
	eDefectTitle_Rect_R,
	eDefectTitle_Rect_B,
	eDefectTitle_Rect_W,
	eDefectTitle_Rect_H,
	eDefectTitle_Defect_SizeX,
	eDefectTitle_Defect_SizeY,

	eDefectTitle_MAX_Count,

}eDefectTitle;

enum GrindCcutCsvCol
{
	GrindCcutCsvCol_HorPt_X = 0,
	GrindCcutCsvCol_HorPt_Y,
	GrindCcutCsvCol_VerPt_X,
	GrindCcutCsvCol_VerPt_Y,
	GrindCcutCsvCol_CornerPt_X,
	GrindCcutCsvCol_CornerPt_Y,
	GrindCcutCsvCol_CrossPt_X,
	GrindCcutCsvCol_CrossPt_Y,

	GrindCcutCsvCol_HorDist,
	GrindCcutCsvCol_VerDist,
	GrindCcutCsvCol_CornerDist,

	GrindCcutCsvCol_MAX,

	GrindCcutCsvCol_Judge = GrindCcutCsvCol_MAX,

	GrindCcutCsvCol_MAX2,

};

enum eSideGapCsvCol
{
	eSideGapCsvCol_TopOuter_X = 0,
	eSideGapCsvCol_TopOuter_Y,
	eSideGapCsvCol_TopInner_X,
	eSideGapCsvCol_TopInner_Y,
	eSideGapCsvCol_BtmInner_X,
	eSideGapCsvCol_BtmInner_Y,
	eSideGapCsvCol_BtmOuter_X,
	eSideGapCsvCol_BtmOuter_Y,

	eSideGapCsvCol_TopDist,
	eSideGapCsvCol_GapDist,
	eSideGapCsvCol_BtmDist,
	eSideGapCsvCol_GlsDist,

	eSideGapCsvCol_MAX,
};

static CString strDefectTitle[eDefectTitle_MAX_Count] =
{
	_T("No"),
	_T("Å¸ÀÔ"),
	_T("Å¸ÀÔ °¹¼ö"),
	_T("¿µ»óÈ¹µæ ¹øÈ£"),
	_T("CenterX(um)"),
	_T("CenterY(um)"),
	_T("Left(um)"),
	_T("Top(um)"),
	_T("Right(um)"),
	_T("Bottom(um)"),
	_T("Width(um)"),
	_T("Height(um)"),
	_T("Img_X"),
	_T("Img_Y")
};

//public function
extern double Pixel2Real(double dblPixel, double dblResolution = PXL_RESOLUTION_CRACK);
extern double Real2Pixel(double dblReal, double dblResolution = PXL_RESOLUTION_CRACK);
extern double Micro2Mili(double dMicro);
extern double Mili2Micro(double dMili);

extern CString	GetDefectName(IN const EDefectType& eType);
extern int	GetDefectNum(IN const CString& strName);
extern CString GetCrackSideName(const int& nObjID);

extern void Fill_DefectInfoData(OUT int& nDefectCnt, OUT CString& strDefectName, OUT sDefectInfo_s& sDefect, OUT int& nRow, VecString& vec_token);
extern bool DefectImageLoad(OUT CRavidImage* Img, IN const int& nCh, IN const CString& strImgPath, IN const CString& strDefectName, IN const int& nRow, IN const int& nDefectCnt);

extern CString MergeImgName(CString strFirstName, CString strSecondName);
extern bool FindLastFileName(CString& stFindPathName, const CString& stPathName);


#ifdef CLIENT_TYPE
	extern void GetFilePath_Data(OUT CString& stFilePath, OUT CString& stDate, OUT CString& stTime, IN const CString& stTitle);
	extern void	GetFilePath_Image(OUT CString& strImgPath);
	extern void	GetFilePath_DefectImage(OUT CString& strImgPath, IN const int& nCh);

	extern void SaveData_DefectInfo(IN const int& nCh, IN vector<sDefectInfo_s>& vecDefect, IN CRavidImage* pImg);

	extern void LoadData_DefectInfo(OUT vector<sDefectInfo_s>& vecDefect, OUT vector<CRavidImage*>& vecImg, IN const int& nCh);
#else
	extern void	GetFilePath_ClientRoot(OUT CString& strPath, IN const int& nClientID, IN const stUnitReport& stReport);
	extern void GetFilePath_ClientData(OUT CString& stFilePath, IN const int& nClientID, IN const stUnitReport& stReport, IN const CString& stTitle);
	extern void GetFilePath_ClientImage(OUT CString& strImgPath, IN const int& nClientID, IN const stUnitReport& stReport);
	extern void GetFilePath_ClientDefectImage(OUT CString& strImgPath, IN const int& nClientID, IN const int& nCh, IN const stUnitReport& stReport);
	
#endif

#ifdef USE_LONG
	extern void	GetFilePath_GrindNgImage(OUT CString& strImgPath, IN const CString& strRootPath, IN const int& nCh);
	extern void WriteCcutData(IN const CcutPairPtInfo* CcutInfo, IN const CString& strPath4);
	extern bool ReadCcutData(OUT CcutPairPtInfo* CcutInfo, IN const CString& strPath4);
	extern bool CcutImageLoad(OUT CRavidImage* Img, IN const int& nPos, IN const CString& strLoadImgPath);
	extern bool GrindDistImageLoad(OUT CRavidImage* Img, IN const double& dblIdx, IN const CString& strLoadImgPath);
	extern bool ReadGrindPairPointData(map<double, FindPairPoint>& mapElement, const CString& stPathName);

#endif


