#include "stdafx.h"
#include "CImageViewCustom_Extern.h"

bool DrawRavidShape(IN CRavidImageView* pView, IN const int& nLayer, IN CRavidGeometry& refGeometry, IN const COLORREF& clr, IN const int& nWidth, IN bool bShow)
{
	bool bRet = false;

	do
	{
		if (pView == nullptr)
			break;

		pView->GetLayer(nLayer)->DrawShape(refGeometry, clr, nWidth);
		pView->GetLayer(nLayer)->Show(bShow);
		bRet = true;
	} while (false);
	return bRet;
}

bool DrawRavidPoint(CRavidImageView* pView, const int& nLayer, const int& nShot, const int& nSizeY, CRavidPoint<double>& rp, const COLORREF& clr, const int& nWidth, bool bShow)
{
	bool bRet = false;
	CRavidPoint<double>rpDraw;

	do
	{
		if (pView == nullptr)
			break;

		rpDraw = rp;
		rpDraw.Offset(0., (double)(nShot * nSizeY));
		bRet = DrawRavidShape(pView, nLayer, rpDraw, clr, nWidth, bShow);
	} while (false);

	return bRet;
}



bool DrawRavidRect(CRavidImageView* pView, const int& nLayer, const int& nShot, const int& nSizeY, CRavidRect<double>& rr, const COLORREF& clr, const int& nWidth, bool bShow)
{
	bool bRet = false;
	CRavidRect<double>rrDraw;
	do
	{
		if (pView == nullptr)
			break;

		rrDraw = rr;
		rrDraw.Offset(0., (double)(nShot * nSizeY));
		bRet = DrawRavidShape(pView, 0, rrDraw, clr, nWidth, bShow);
	} while (false);

	return bRet;
}

bool DrawRavidLine(CRavidImageView* pView, const int& nLayer, const int& nShot, const int& nSizeY, CRavidLine<double>& rl, const COLORREF& clr, const int& nWidth, bool bShow)
{
	bool bRet = false;
	CRavidLine<double>rlDraw;
	do
	{
		if (pView == nullptr)
			break;

		rlDraw = rl;
		rlDraw.Offset(0., (double)nShot * (double)nSizeY);
		bRet = DrawRavidShape(pView, nLayer, rlDraw, clr, nWidth, bShow);
	} while (false);

	return bRet;
}

bool DrawRavidText(CRavidImageView* pView, const int& nLayer, const int& nShot, const int& nSizeY, CRavidPoint<double>& rp, const COLORREF& clr, const int& nSize, const CString strText, bool bRealSize)
{
	bool bRet = false;
	CRavidPoint<double>rpDraw;

	do
	{
		if (pView == nullptr)
			break;

		rpDraw = rp;
		rpDraw.Offset(0., (double)(nShot * nSizeY));

		pView->GetLayer(nLayer)->DrawText(rpDraw, strText, clr, TRANSPARENCY, nSize, bRealSize);
		bRet = true;
	} while (false);

	return bRet;
}

bool DrawRavidPointCrossHair(CRavidImageView* pView, const int& nLayer, const int& nShot, const int& nSizeY, CRavidPoint<double>& rp, const COLORREF& clr, const int& nWidth, double dCrossLineLength/* = 1.0*/, bool bDiagonal /*= false*/, bool bShow /*= true*/)
{
	bool bRet = false;
	CRavidPoint<double>rpCrossHair;

	do
	{
		if (pView == nullptr)
			break;

		rpCrossHair = rp;
		rpCrossHair.Offset(0., (double)nShot * (double)nSizeY);
		bRet = DrawRavidShape(pView, nLayer, rpCrossHair.MakeCrossHair(dCrossLineLength, bDiagonal), clr, nWidth, bShow);
	} while (false);

	return bRet;
}


bool DrawVctRavidPoint(CRavidImageView* pView, const int& nLayer, const int& nShot, const int& nSizeY, std::vector<CRavidPoint<double>>& vecPt, const COLORREF& clr, const int& nWidth, bool bShow)
{
	bool bRet = true;

	do
	{
		if (pView == nullptr)
			break;

		for (std::vector<CRavidPoint<double>>::iterator it = vecPt.begin(); it != vecPt.end(); it++)
		{
			bRet = DrawRavidPoint(pView, nLayer, nShot, nSizeY, (*it), clr, nWidth, bShow);
			bRet &= bRet;
		}
	} while (false);

	return bRet;
}

//bool DrawMeasureArea(OUT CRavidRect<double>& crFindGrind, IN CRavidImageView*	pView, IN const int& nShot)
//{
//	bool bRet = false;
//	CRavidRect<double>rrDraw;
//
//	do
//	{
//		if (pView == nullptr)
//			break;
//
//		crFindGrind.left = 10;
//		crFindGrind.top = 1;
//		crFindGrind.right = (double)AREA_IMAGESIZE_X - 10;
//		crFindGrind.bottom = (double)AREA_IMAGE_Y;
//		crFindGrind.Deflate(50, 50);
//
//		bRet = DrawRavidRect(pView, 0, nShot, AREA_IMAGE_Y, crFindGrind,LIGHTRED, 1, true);
//	} while (false);
//
//	return bRet;
//}

//bool DrawMeasureAreaText(IN CRavidImageView* pView, IN const int& nShot, IN const int& nSizeY)
//{
//	bool bRet = false;
//	CString strPosition = _T("");
//	CRavidPoint<double>rpDraw;
//
//	do
//	{
//		if (pView == nullptr)
//			break;
//
//		strPosition.Format(_T("%d"), nShot + 1);
//		rpDraw.SetPoint(-800, (nSizeY / 2));
//		bRet = DrawRavidText(pView, 0, nShot, nSizeY, rpDraw, BLACK, 15, strPosition);
//	} while (false);
//	return bRet;
//}

//bool DrawGrindPoint(int nID, map<double, FindPairPoint>& mapDrawData)
//{
//	bool bRet = false;
//	CImageViewCustom*	pView = nullptr;
//	CString	strGrind = _T("");
//	CString strPosition = _T("");
//	CRavidPoint<double>rpDraw;
//	CRavidRect<double> crFindGrind;
//	int nIndex = 0;
//	FindPairPoint fpp;
//	COLORREF		clr;
//
//	do
//	{
//		pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), eImgView_Graph_Top + (int)nID));
//		if (pView == nullptr)
//			break;
//
//		rpDraw.SetPoint(-800, (AREA_IMAGE_Y / 2));
//		for (map<double, FindPairPoint>::iterator it = mapDrawData.begin(); it != mapDrawData.end(); it++, nIndex++)
//		{
//			DrawMeasureArea(crFindGrind, pView, nIndex);
//
//			fpp = (*it).second;
//
//			//Index
//			strPosition.Format(_T("%d"), nIndex + 1);
//			DrawRavidText(pView, 0, nIndex, AREA_IMAGE_Y, rpDraw, BLACK, 15, strPosition);
//
//			//Outer Draw
//			DrawRavidPoint(pView, 0, 0, 0, fpp.rrOuter, LIGHTRED, 3);
//
//			//Innet Draw
//			DrawRavidPoint(pView, 0, 0, 0, fpp.rrInner, ORANGE, 3);
//
//			strGrind.Format(_T("Width : %.3f"), fpp.dDistance);
//
//			if (RANGE_IN(fpp.dDistance, 0.06, 0.23) == false)
//				clr = LIGHTRED;
//			else
//				clr = LIME;
//
//			DrawRavidText(pView, 0, 0, 0, fpp.rrOuter, clr, 20, strGrind);
//
//			if ((fpp.rlInner.rpPoints[0] != CRavidPoint<double>(0., 0.)) &&
//				(fpp.rlInner.rpPoints[1] != CRavidPoint<double>(0., 0.)))
//				DrawRavidLine(pView, 0, 0, 0, fpp.rlInner, LIME, 1);
//
//			if ((fpp.rlOuter.rpPoints[0] != CRavidPoint<double>(0., 0.)) &&
//				(fpp.rlOuter.rpPoints[1] != CRavidPoint<double>(0., 0.)))
//				DrawRavidLine(pView, 0, 0, 0, fpp.rlOuter, YELLOW, 1);
//		}
//
//		pView->Invalidate();
//		bRet = true;
//	} while (false);
//
//	return bRet;
//}

//bool DrawGrindCcutPoint(int nChannel, CcutPairPtInfo* Info)
//{
//	bool bRet = false;
//	CImageViewCustom*	pView = nullptr;
//	CString	strGrind = _T("");
//	CString strPosition = _T("");
//	CRavidPoint<double>rpDraw;
//	CRavidLine<double>rlResult;
//	int nIndex = 0;
//	CString strCcutLX, strCcutLY, strCcutCenter;
//	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();
//	CString	strCcutMsg = _T("Ccut Error");
//	int nShot = 0;
//
//	do
//	{
//		pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), eImgView_Graph_Top + (int)nChannel));
//
//		if (pView == nullptr)
//			break;
//
//		for (int i = 0; i < ePosition_MAX; i++)
//		{
//			nShot = 0;
//			if (Info[i].dHorizontalDist > 0. && (Info[i].dVerticalDist > 0.) && (Info[i].dCornerDist > 0.))
//			{
//				DrawRavidPoint(pView, 0, 0, 0, Info[i].rrHorizontalPt, LIGHTBLUE, 3);
//				DrawRavidPoint(pView, 0, 0, 0, Info[i].rrVerticalPt, LIGHTBLUE, 3);
//				DrawRavidPoint(pView, 0, 0, 0, Info[i].rrCornerPt, LIGHTBLUE, 3);
//				DrawRavidPoint(pView, 0, 0, 0, Info[i].rrCrossPt, BLUE, 3);
//
//				rlResult.SetLine(Info[i].rrCornerPt, Info[i].rrCrossPt);
//				DrawRavidLine(pView, 0, 0, 0, rlResult, BLUE, 1);
//
//				strCcutLX.Format(_T("Length : %.3f"), Info[i].dHorizontalDist);
//				strCcutLY.Format(_T("Length : %.3f"), Info[i].dVerticalDist);
//				strCcutCenter.Format(_T("Length : %.3f"), Info[i].dCornerDist);
//
//				DrawRavidText(pView, 0, 0, 0, Info[i].rrCrossPt, BLUE, 20, strCcutCenter);
//				DrawRavidText(pView, 0, 0, 0, Info[i].rrHorizontalPt, YELLOW, 20, strCcutLX);
//				DrawRavidText(pView, 0, 0, 0, Info[i].rrVerticalPt, YELLOW, 20, strCcutLY);
//
//				if (pModel.bUsedCcutLengthAlram)
//				{
//					if (pModel.bUsedCcutLengthAlram_Condition)
//					{
//						if (((Info[i].dHorizontalDist > (pModel.dblCcutLengthBase + pModel.dblCcutLengthOffSetP)) ||
//							(Info[i].dHorizontalDist < (pModel.dblCcutLengthBase - pModel.dblCcutLengthOffSetM))) &&
//							((Info[i].dVerticalDist >(pModel.dblCcutLengthBase + pModel.dblCcutLengthOffSetP)) ||
//							(Info[i].dVerticalDist < (pModel.dblCcutLengthBase - pModel.dblCcutLengthOffSetM))))
//						{
//							CRavidRect<double> rvRect;
//							if (i == ePosition_Top)
//							{
//								nShot = 0;
//								rvRect.left = (LONG)Info[i].rrCornerPt.x - 400;
//								rvRect.top = (LONG)Info[i].rrCornerPt.y - 50;
//								rvRect.right = (LONG)Info[i].rrCornerPt.x + 50;
//								rvRect.bottom = (LONG)Info[i].rrCornerPt.y + 400;
//							}
//							else if (i == ePosition_Btm)
//							{
//								nShot = theApp.GetGrindLastGrabNum();
//								rvRect.left = (LONG)Info[i].rrCornerPt.x - 400;
//								rvRect.top = (LONG)Info[i].rrCornerPt.y - 400;
//								rvRect.right = (LONG)Info[i].rrCornerPt.x + 50;
//								rvRect.bottom = (LONG)Info[i].rrCornerPt.y + 50;
//							}
//							else
//								break;
//
//							DrawRavidRect(pView, 0, nShot, AREA_IMAGE_Y, rvRect, ORANGE, 3);
//
//							rpDraw = Info[i].rrCornerPt;
//							rpDraw.x = rvRect.left;
//							rpDraw.y -= 100;
//
//							DrawRavidText(pView, 0, nShot, AREA_IMAGESIZE_Y, rpDraw, DARKVIOLET, 20, strCcutMsg);
//						}
//						else
//						{
//						}
//					}
//					else
//					{
//						if ((Info[i].dHorizontalDist > (pModel.dblCcutLengthBase + pModel.dblCcutLengthOffSetP)) ||
//							(Info[i].dHorizontalDist < (pModel.dblCcutLengthBase - pModel.dblCcutLengthOffSetM)) ||
//							(Info[i].dVerticalDist >(pModel.dblCcutLengthBase + pModel.dblCcutLengthOffSetP)) ||
//							(Info[i].dVerticalDist < (pModel.dblCcutLengthBase - pModel.dblCcutLengthOffSetM)))
//						{
//							CRavidRect<double> rvRect;
//							if (i == ePosition_Top)
//							{
//								nShot = 0;
//								rvRect.left = (LONG)Info[i].rrCornerPt.x - 400;
//								rvRect.top = (LONG)Info[i].rrCornerPt.y - 50;
//								rvRect.right = (LONG)Info[i].rrCornerPt.x + 50;
//								rvRect.bottom = (LONG)Info[i].rrCornerPt.y + 400;
//							}
//							else if (i == ePosition_Btm)
//							{
//								nShot = theApp.GetGrindLastGrabNum();
//								rvRect.left = (LONG)Info[i].rrCornerPt.x - 400;
//								rvRect.top = (LONG)Info[i].rrCornerPt.y - 400;
//								rvRect.right = (LONG)Info[i].rrCornerPt.x + 50;
//								rvRect.bottom = (LONG)Info[i].rrCornerPt.y + 50;
//							}
//							else
//								break;
//
//							DrawRavidRect(pView, 0, nShot, AREA_IMAGE_Y, rvRect, MAGENTA, 3);
//
//							rpDraw = Info[i].rrCornerPt;
//							rpDraw.x = rvRect.left;
//							rpDraw.y -= 100;
//
//							DrawRavidText(pView, 0, nShot, AREA_IMAGESIZE_Y, rpDraw, DARKVIOLET, 20, strCcutMsg);
//						}
//						else
//						{
//						}
//					}
//				}
//
//			}
//		}
//
//		pView->Invalidate();
//		bRet = true;
//	} while (false);
//
//	return bRet;
//}

//bool DrawLineGaugePoint(CRavidImageView* pView, const int& nLayer, const int& nShot, const int& nSizeY, std::vector<DPOINT>& vecPt, const COLORREF& clr)
//{
//	bool bRet = false;
//	CRavidPoint<double> rp;
//
//	do
//	{
//		if (pView == nullptr)
//			break;
//
//		for (size_t i = 0; i < vecPt.size(); i++)
//		{
//			rp = vecPt[i];
//			DrawRavidPoint(pView, nLayer, nShot, nSizeY, rp, clr, 1, false);
//		}
//		bRet = true;
//	} while (false);
//
//	return bRet;
//}

//void DrawSideResultPoint(sSideGapInfo*	sSideGapData)
//{
//	CImageViewCustom*	pView = nullptr;
//	CString strSide = _T("");
//
//	do
//	{
//		pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), eImgView_Graph_Side));
//
//		if (pView == nullptr)
//			break;
//
//		for (int i = 0; i < DF_SIDE_DATA_COUNT; i++)
//		{
//			//TopOuter
//			DrawRavidShape(pView, 0, sSideGapData[i].rpTopOuter.MakeCrossHair(5, true), ORANGE, 4);
//
//			//TopInner
//			DrawRavidShape(pView, 0, sSideGapData[i].rpTopInner.MakeCrossHair(5, true), LIME, 4);
//
//			//BtmInner
//			DrawRavidShape(pView, 0, sSideGapData[i].rpBtmInner.MakeCrossHair(5, true), DARKYELLOW, 4);
//
//			//BtmOuter
//			DrawRavidShape(pView, 0, sSideGapData[i].rpBtmOuter.MakeCrossHair(5, true), LIGHTBLUE, 4);
//
//			//String
//			strSide.Format(_T("%d-T:%.3f, G:%.3f, B:%.3f, W:%.3f"), i, sSideGapData[i].dTopDist, sSideGapData[i].dGapDist, sSideGapData[i].dBtmDist, sSideGapData[i].dGlsDist);
//			DrawRavidText(pView, 0, 0, 0, sSideGapData[i].rpBtmOuter.GetCenter(), LIME, 20, strSide, true);
//		}
//	} while (false);
//
//}

