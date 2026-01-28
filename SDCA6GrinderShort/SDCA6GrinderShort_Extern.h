#pragma once

#include "App_DefectManager.h"

extern double GetCrossPointQurd(OUT LPDPOINT ptRetVal, DPOINT dptCenter, DPOINT dpt1, double dbangle1, DPOINT dpt2, double dbangle2);



extern CString	GetCameraName(int nID);
extern CString	GetLightCtrlName(int nID);
extern CString	GetTcpIpName(int nID);

extern CString GetObjectName(int nObjID);
extern CString GetCrackSideName(const int& nObjID);

extern bool GrabDrawShape(CRavidImageView* pView, int nLayer, int nGrabShot, int nSizeY, const RECT* rgDraw, COLORREF clr, int nShapeSize);
extern bool GrabDrawShapePt(CRavidImageView* pView, int nLayer, int nGrabShot, int nSizeY, const DPOINT* rgPt, COLORREF clr, int nShapeSize);


extern int GetPartitialImageCnt(int nID);
extern bool GetInspectImageName(OUT CString& strImgFileName, int nID, const CString& strImgPath);
extern bool SaveInspectImage(int nID, CString& strImgPath, CString& strTime);
extern bool SavePartitialInspectImage(int nID, CString& strImgPath);

extern void GenPasteRect(OUT CRavidRect<int>& rrPast, IN const int& nWidth, IN const int& nGrabSize, IN const int& nShot);


extern void FillDefectInfo(OUT vector<sDefectInfo_s>& vecDefect, IN const  int& nCh, IN const EDefectType& eType, IN const int& nShot, int nSizeX, int nSizeY, CRavidRect<double> rrArae);
extern void TotalSaveCurveData(IN const int& nCh, IN const double& dblMin, IN const double& dblMax, IN const double& dblCurve);

extern void DefectImageSave(const int& nCh, CRavidRect<double> rrPast, CRavidImage* pImg, const CString& strImgPath, const CString& strDefectName, const int& nRow, const int& nDefectCnt);
extern bool DefectImageLoad(const int& nCh, OUT CRavidImage* vecImg, const CString& strImgPath, const CString& strDefectName, const int& nRow, const int& nDefectCnt);

extern void FillDefectString(CString& strLine, IN CRavidRect<double>& rr, IN int& nDftTypeCnt, IN int& nShot, IN CString& strDefectName);

extern void CropImageSave(const CString& strPathName, CRavidRect<double> rrPast, CRavidImage* pImg);

