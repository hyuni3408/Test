#pragma once

extern bool DrawRavidShape(IN CRavidImageView* pView, IN const int& nLayer, IN CRavidGeometry& refGeometry, IN const COLORREF& clr, IN const int& nWidth, IN bool bShow = true);

extern bool DrawRavidPoint(CRavidImageView* pView, const int& nLayer, const int& nShot, const int& nSizeY, CRavidPoint<double>& rp, const COLORREF& clr, const int& nWidth,  bool bShow = true);
extern bool DrawRavidRect(CRavidImageView* pView, const int& nLayer, const int& nShot, const int& nSizeY, CRavidRect<double>& rr, const COLORREF& clr, const int& nWidth, bool Show = true);
extern bool DrawRavidLine(CRavidImageView* pView, const int& nLayer, const int& nShot, const int& nSizeY, CRavidLine<double>& rl, const COLORREF& clr, const int& nWidth, bool bShow = true);
extern bool DrawRavidText(CRavidImageView* pView, const int& nLayer, const int& nShot, const int& nSizeY, CRavidPoint<double>& rp, const COLORREF& clr, const int& nSize, const CString strText, bool bRealSize = false);

extern bool DrawRavidPointCrossHair(CRavidImageView* pView, const int& nLayer, const int& nShot, const int& nSizeY, CRavidPoint<double>& rp, const COLORREF& clr, const int& nWidth, double dCrossLineLength = 1.0, bool bDiagonal = false, bool bShow = true );

extern bool DrawVctRavidPoint(CRavidImageView* pView, const int& nLayer, const int& nShot, const int& nSizeY, std::vector<CRavidPoint<double>>& vecPt, const COLORREF& clr, const int& nWidth, bool bShow = false);


//extern bool DrawGrindPoint(int nID, map<double, FindPairPoint>& mapDrawData);
//extern bool DrawMeasureArea(OUT CRavidRect<double>& crFindGrind, IN CRavidImageView*	pView, IN const int& nIndex);
//extern bool DrawMeasureAreaText(IN CRavidImageView* pView, IN const int& nShot, IN const int& nSizeY);
//extern bool DrawGrindCcutPoint(int nChannel, CcutPairPtInfo* Info);
//extern bool DrawLineGaugePoint(CRavidImageView* pView, const int& nLayer, const int& nShot, const int& nSizeY, std::vector<DPOINT>& vecPt, const COLORREF& clr);
//extern void DrawSideResultPoint(sSideGapInfo*	sSideGapData);
