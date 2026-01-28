#include "stdafx.h"
#include "CInspector_Crack.h"

#include "VAlgorithmCls/AlgBase.h"
#include "VAlgorithmCls/AlgOevBase.h"
#include "VAlgorithmCls/AlgOevFind.h"
#include "VAlgorithmCls/AlgOevBlobSingle.h"
#include "VAlgorithmCls/AlgOevCircleGauge.h"
#include "VAlgorithmCls/AlgOevImage.h"
#include "VAlgorithmCls/AlgOevInitializer.h"
#include "VAlgorithmCls/AlgOevInitializer.h"
#include "VAlgorithmCls/AlgOevLineGauge.h"

#include "VisionProcess.h"
#include "UtilClass\UtilCommon.h"


void CInspector_Crack::FillInspectCrackRect(OUT RECT** pCrackRect, OUT int& nDevision_Y, IN const int& nShot, IN const int nChNum, IN const SParameterModelParam& pModel, IN CRavidQuadrangle<double>* pRect)
{
	CRavidRect<double>rrTestREct;
	CRect crInspect;
	int nBlock = 0, lWidth = 0, lHeight = 0/*, nDevision_X = 0, nDevision_Y = 0*/;

	do
	{
		nBlock = pModel.lBlockSize;

		rrTestREct = pRect;
		crInspect = rrTestREct;
		if (nShot == 0)
		{
			if (nChNum == CRACK_LEFT)
			{
				crInspect.top = crInspect.top + (long)Real2Pixel(pModel.lInspect_Offset_TopY1);// +(long)Real2Pixel(2.1);
			}
			else
			{
				crInspect.top = crInspect.top + (long)Real2Pixel(pModel.lInspect_Offset_TopY2);
			}
		}

		if (nShot == theApp.GetEvtMain()->LineCam[(ELineCamSel)nChNum]->GetTotalShotCount() - 1)
		{
			if (nChNum == CRACK_LEFT)
			{
				crInspect.bottom = crInspect.bottom - (LONG)Real2Pixel(pModel.lInspect_Offset_BtmY1);
			}
			else
			{
				crInspect.bottom = crInspect.bottom - (LONG)Real2Pixel(pModel.lInspect_Offset_BtmY2);
			}
		}

		lWidth = crInspect.Width();
		lHeight = crInspect.Height();

		nDevision_Y = lHeight / (nBlock - pModel.lOverlap);

		if (lHeight <= nBlock)
			nDevision_Y = lHeight / (nBlock - pModel.lOverlap) + 1;


		*pCrackRect = new RECT[nDevision_Y];
		memset(*pCrackRect, 0x00, sizeof(RECT)*nDevision_Y);

		for (int Dev_y = 0; Dev_y < nDevision_Y; Dev_y++)
		{
			switch (nChNum)
			{
			case CRACK_LEFT:
			{
				(*pCrackRect)[Dev_y].left = crInspect.left;
				(*pCrackRect)[Dev_y].right = crInspect.left + 20;
				break;
			}
			case CRACK_RIGHT:
			{
				(*pCrackRect)[Dev_y].left = crInspect.right - 20;
				(*pCrackRect)[Dev_y].right = crInspect.right;
				break;
			}
			}

			if (Dev_y == nDevision_Y - 1)
			{
				(*pCrackRect)[Dev_y].bottom = crInspect.bottom;
				(*pCrackRect)[Dev_y].top = crInspect.bottom - nBlock;
			}
			else
			{
				if (Dev_y == 0)
				{
					(*pCrackRect)[Dev_y].top = crInspect.top + (nBlock * Dev_y) - (pModel.lOverlap * Dev_y);
					(*pCrackRect)[Dev_y].bottom = (*pCrackRect)[Dev_y].top + nBlock;
				}
				else
				{
					(*pCrackRect)[Dev_y].top = crInspect.top + (nBlock * Dev_y) - (pModel.lOverlap * Dev_y);
					(*pCrackRect)[Dev_y].bottom = (*pCrackRect)[Dev_y].top + nBlock;
				}

			}

			if ((*pCrackRect)[Dev_y].top < crInspect.top)
			{
				(*pCrackRect)[Dev_y].top = crInspect.top;
			}

			if ((*pCrackRect)[Dev_y].bottom > crInspect.bottom)
			{
				(*pCrackRect)[Dev_y].bottom = crInspect.bottom;
			}

		}
	} while (false);
}

bool CInspector_Crack::DetectInspCrackVerticalEdge(OUT DPOINT& dptCenter, IN const int& nChNum, IN CImageInfo& ImgTemp, IN const RECT& pCrackRect, IN const SParameterModelParam& pModel)
{
	bool bRet = false;
	float fJudgeScore = 0.f;
	float fMeasureScore = 0.f;
	float fMeasureAngle = 0.f;
	unsigned long lNumSamples;
	unsigned long lNumValidSamples;
	SLine MeasureLine;

	std::vector<DPOINT> vctPointCrack;
	CAlgOevLineGauge lineCrack;

	do
	{
		ProcessLineGauge(
			lineCrack, fMeasureScore, fMeasureAngle, dptCenter,
			lNumSamples, lNumValidSamples, &vctPointCrack, MeasureLine,
			&ImgTemp, 3.f, false, 1.8f, (float)10, 2, 3, 2,
			(nChNum == CRACK_LEFT) ? pModel.lEdgeGv1 : pModel.lEdgeGv2, ETransitionChoice_LargestAmplitude,
			100.f, (float)(pCrackRect.bottom - pCrackRect.top), (nChNum == CRACK_LEFT ? -90.f : 90.f),
			ETransitionType_Bw,
			(float)pCrackRect.left, (float)(pCrackRect.top + (pCrackRect.bottom - pCrackRect.top) / 2));

		fJudgeScore = 30.f;
		if (fMeasureScore < fJudgeScore)
		{
			CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Run Crack LineGauge Score Match Under {%.2f / %.2f)"),
				_T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
			break;
		}

		if (dptCenter.x > 2000.)
		{
			CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Run Crack Center Point X Over {%.f / %.f)"),
				_T(__FUNCTION__), __LINE__, dptCenter.x, 2000.);
			break;
		}
		bRet = true;
	} while (false);

	return bRet;
}

bool CInspector_Crack::GetCrackRect(
	OUT RECT& rCrack, IN  const int& nShot, IN const int& nChNum,
	IN const int& Dev_y, IN const int& nDevision_Y, IN RECT* pCrackRect,
	IN DPOINT& dptCenter, IN SParameterModelParam& pModel)
{
	bool bRet = false;

	do
	{
		if (nShot == 0)
		{
			if (nChNum == CRACK_LEFT)
			{
				if (Dev_y == 0)
				{
					rCrack.top = pCrackRect[Dev_y].top;
					rCrack.bottom = pCrackRect[Dev_y].bottom;
				}
				else
				{
					rCrack.top = pCrackRect[Dev_y].top;
					rCrack.bottom = pCrackRect[Dev_y].bottom;
				}
			}
			if (nChNum == CRACK_RIGHT)
			{
				if (Dev_y == 0)
				{
					rCrack.top = pCrackRect[Dev_y].top;
					rCrack.bottom = pCrackRect[Dev_y].bottom;
				}
				else
				{
					rCrack.top = pCrackRect[Dev_y].top;
					rCrack.bottom = pCrackRect[Dev_y].bottom;
				}
			}

		}
		if (nShot == theApp.GetEvtMain()->LineCam[(ELineCamSel)nChNum]->GetTotalShotCount() - 1)
		{
			if (Dev_y == nDevision_Y - 1)
			{
				if (nChNum == CRACK_LEFT)
				{
					rCrack.top = pCrackRect[Dev_y].top;
					rCrack.bottom = pCrackRect[Dev_y].bottom;
				}
				else
				{
					rCrack.top = pCrackRect[Dev_y].top;
					rCrack.bottom = pCrackRect[Dev_y].bottom;
				}
			}
			else
			{
				rCrack.top = pCrackRect[Dev_y].top;
				rCrack.bottom = pCrackRect[Dev_y].bottom;
			}
		}
		else
		{
			rCrack.top = pCrackRect[Dev_y].top;
			rCrack.bottom = pCrackRect[Dev_y].bottom;
		}


		switch (nChNum)
		{
		case CRACK_LEFT:
		{
			rCrack.left = (LONG)(dptCenter.x + Real2Pixel(pModel.lInspect_Offset_X1));
			rCrack.right = rCrack.left + (LONG)Real2Pixel(pModel.lInspect_Width_X1);
		}
		break;
		case CRACK_RIGHT:
		{

			rCrack.right = (LONG)(dptCenter.x - Real2Pixel(pModel.lInspect_Offset_X2));
			rCrack.left = rCrack.right - (LONG)Real2Pixel(pModel.lInspect_Width_X2);
		}
		break;
		}
		bRet = true;
	} while (false);

	return bRet;
}

bool CInspector_Crack::CheckMeanGv(OUT int& nAvgGV, IN CRavidImage& rlmgTemp, IN RECT& rCrack)
{
	bool bRet = false;
	CMultipleVariable mvResult;
	CRavidRect<double> rrCrack;

	do
	{
		rrCrack = rCrack;
		rlmgTemp.GetMean(mvResult, &rrCrack);
		nAvgGV = (int)mvResult.GetAt(0);

		//////////////////////////////////////////////////////////////////////////
		if (nAvgGV < 30)
		{
			break;
		}
		bRet = true;
	} while (false);

	return bRet;
}


bool CInspector_Crack::RunDetectCrackDefect(OUT std::vector<RECT>& vctDefectBlack,
	IN CImageInfo& ImgTemp, IN SParameterModelParam& pModel, IN const int& nChNum,
	IN const int& nAvgGV, IN RECT& rCrack)
{
	bool bRet = false;
	CAlgOevBlobSingle oevBlobDefect;

	do
	{
		switch (nChNum)
		{
			//확인해볼 필요 있음.
		case CRACK_LEFT: oevBlobDefect.SetAbsoluteThreshold(nAvgGV - pModel.lWhiteDefectGv1); break;
		case CRACK_RIGHT: oevBlobDefect.SetAbsoluteThreshold(nAvgGV - pModel.lWhiteDefectGv2); break;
		}

		oevBlobDefect.SetMode(EGrayscaleSingleThreshold_Absolute);
		oevBlobDefect.SetColorLayer(eBlobColorLayer_Black);

		//Test
		if (oevBlobDefect.Encode(&ImgTemp/*pImgInfo*/, &rCrack))
		{
			switch (nChNum)
			{
			case CRACK_LEFT:
			{
				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth, (float)Real2Pixel(pModel.lDefectSize_X1), ESingleThresholdMode_GreaterEqual);
				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight, (float)Real2Pixel(pModel.lDefectSize_Y1), ESingleThresholdMode_GreaterEqual);
			}
			break;
			case CRACK_RIGHT:
			{
				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth, (float)Real2Pixel(pModel.lDefectSize_X2), ESingleThresholdMode_GreaterEqual);
				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight, (float)Real2Pixel(pModel.lDefectSize_Y2), ESingleThresholdMode_GreaterEqual);
			}
			break;
			}

			vctDefectBlack.clear();
			vctDefectBlack = oevBlobDefect.GetPositionRect();
		}
		if (vctDefectBlack.size() > 0)
			bRet = true;
	} while (false);

	return bRet;
}

bool CInspector_Crack::RunDetectCrackSubDefect(OUT std::vector<RECT>& vctDefectBlackSub,
	IN CImageInfo& ImgTemp, IN SParameterModelParam& pModel, IN const int& nChNum,
	IN const int& nAvgGV, IN const CRect& crRectSub)
{
	bool bRet = false;
	CAlgOevBlobSingle oevBlobDefectSub;

	do
	{
		switch (nChNum)
		{
			//White GV
		case CRACK_LEFT: oevBlobDefectSub.SetAbsoluteThreshold(nAvgGV - pModel.lWhiteDefectGv1); break;
		case CRACK_RIGHT: oevBlobDefectSub.SetAbsoluteThreshold(nAvgGV - pModel.lWhiteDefectGv2); break;
		}

		oevBlobDefectSub.SetMode(EGrayscaleSingleThreshold_Absolute);
		oevBlobDefectSub.SetColorLayer(eBlobColorLayer_Black);

		//Test
		RECT rt = crRectSub;

		if (oevBlobDefectSub.Encode(&ImgTemp, &rt))
		{
			switch (nChNum)
			{
			case CRACK_LEFT:
			{
				oevBlobDefectSub.AddFilter(EFeature_EllipseWidth, 5/*pModel.lDefectSize_X1/ PXL_RESOLUTION*/, ESingleThresholdMode_GreaterEqual);
				oevBlobDefectSub.AddFilter(EFeature_EllipseHeight, 1/*pModel.lDefectSize_Y1/ PXL_RESOLUTION*/, ESingleThresholdMode_GreaterEqual);
			}
			break;
			case CRACK_RIGHT:
			{
				oevBlobDefectSub.AddFilter(EFeature_EllipseWidth, 5/*pModel.lDefectSize_X2/ PXL_RESOLUTION*/, ESingleThresholdMode_GreaterEqual);
				oevBlobDefectSub.AddFilter(EFeature_EllipseHeight, 1/*pModel.lDefectSize_Y2/ PXL_RESOLUTION*/, ESingleThresholdMode_GreaterEqual);
			}
			break;
			}

			vctDefectBlackSub.clear();
			vctDefectBlackSub = oevBlobDefectSub.GetPositionRect();
		}
		if (vctDefectBlackSub.size() > 0)
			bRet = true;
	} while (false);

	return bRet;
}


bool CheckEdgeNearDefect(OUT vector<sDefectInfo_s>& vecDefect, IN CRavidImage& rlmgTemp, IN const int& nChNum, IN const int& nShot, IN const CRect& rRectNG, IN const RECT& rCrack)
{
	bool bRet = false;
	int nDiff = 0;

	do
	{
		nDiff = (nChNum == CRACK_LEFT ? (rRectNG.left - rCrack.left) : (rRectNG.right - rCrack.right));

		if (abs(nDiff) > 2)
		{
			int nSizeX = 0;
			int nSizeY = 0;

			nSizeX = (int)rlmgTemp.GetSizeX();
			nSizeY = (int)rlmgTemp.GetSizeY();
			CString stStepID = theApp.GetEvtMain()->GetStepID();
			/*if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||*/
			if (/*theApp.m_bTest == false &&*/ (
				(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
				((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)))//)
			{
				FillDefectInfo(vecDefect, nChNum, EDefectType_Particle, nShot, nSizeX, nSizeY, rRectNG);

				DBGPRINT(_T("Ln : %d, <이물(%d)> : LTRB : %d, %d, %d, %d, WH : %d, %d\r\n"),
					__LINE__, (int)vecDefect.size(),
					rRectNG.left, rRectNG.top + (nShot * rlmgTemp.GetSizeY()),
					rRectNG.right, rRectNG.bottom +
					(nShot * rlmgTemp.GetSizeY()), rRectNG.Width(), rRectNG.Height());
			}
			/*else
				bRet = true;*/
		}
		else
		{
			bRet = true;
		}
	} while (false);

	return bRet;
}

bool CInspector_Crack::CheckCrackSubAreaRect(OUT CRect& crRectSub, IN const int& nChNum, IN const int& nShot, IN const DPOINT& dptCenter, IN CRavidImage& rlmgTemp)
{
	bool bRet = false;
	CString strNG;
	CRavidRect<double>rrDraw;

	do
	{
		if (nChNum == CRACK_LEFT)
			crRectSub.left = (LONG)dptCenter.x - 2;
		else
			crRectSub.right = (LONG)dptCenter.x + 2;

		crRectSub.top -= 100;//pModel.lOverlap;//pModel.lOverlap/2;
		crRectSub.bottom += 100;//pModel.lOverlap;//pModel.lOverlap/2;

		if (crRectSub.top < 0)
			crRectSub.top = 0;
		if (crRectSub.bottom > rlmgTemp.GetSizeY())
			crRectSub.bottom = (LONG)rlmgTemp.GetSizeY();

		if (crRectSub.Width() <= 0 || crRectSub.Height() <= 0)
			bRet = false;
		else
			bRet = true;
	} while (false);

	return bRet;
}

void CInspector_Crack::FillDetectCrackSubDefect(
	OUT int& nObjGap1, OUT int& nObjGap2,
	OUT double& dblCrackSizeX1, OUT double& dblCrackSizeY1,
	OUT double& dblCrackSizeCareX1, OUT double& dblCrackSizeCareY1,
	IN const int& nChNum, IN const CRect& crRectCrack, IN const CRect& rRectNG,
	IN const DPOINT& dptCenter, IN SParameterModelParam& pModel)
{
	if (nChNum == CRACK_LEFT)
	{
		nObjGap1 = abs(crRectCrack.right - rRectNG.right);
		nObjGap2 = abs(crRectCrack.left - (int)dptCenter.x);
		dblCrackSizeX1 = Real2Pixel(pModel.lDefectSize_X1);
		dblCrackSizeY1 = Real2Pixel(pModel.lDefectSize_Y1);
		dblCrackSizeCareX1 = Real2Pixel(pModel.lDefectSize_Care_X1);
		dblCrackSizeCareY1 = Real2Pixel(pModel.lDefectSize_Care_Y1);
	}
	else
	{
		nObjGap1 = abs(crRectCrack.left - rRectNG.left);
		nObjGap2 = abs(crRectCrack.right - (int)dptCenter.x);
		dblCrackSizeX1 = Real2Pixel(pModel.lDefectSize_X2);
		dblCrackSizeY1 = Real2Pixel(pModel.lDefectSize_Y2);
		dblCrackSizeCareX1 = Real2Pixel(pModel.lDefectSize_Care_X2);
		dblCrackSizeCareY1 = Real2Pixel(pModel.lDefectSize_Care_Y2);
	}
}

void CInspector_Crack::DefectCrackJudge(OUT vector<sDefectInfo_s>& m_vecDefext, IN const int& nChNum, IN const int& nShot, IN const CRect& crRectCrack, IN const CRect& rRectNG,
	IN const DPOINT& dptCenter, IN SParameterModelParam& pModel, IN CImageInfo& ImgTemp, IN const int& nAvgGV, IN CRavidImageView* pView)
{
	int nObjGap1 = 0;
	int nObjGap2 = 0;
	double dblCrackSizeX1;
	double dblCrackSizeY1;
	double dblCrackSizeCareX1;
	double dblCrackSizeCareY1;

	COLORREF	clr;
	int			nLnWidth = 1;
	int nSizeX = 0;
	int nSizeY = 0;
	int nCrackTickness = 0;
	CRavidRect<double>rrDraw;
	CString	stDefectName = _T("");
	CString strTemp = _T("");
	bool bReverseCheck = false;
	CRavidImage* Rd = nullptr;
	bool bDraw = false;

	do
	{
		Rd = new CRavidImage;
		Rd->CreateImageBuffer(ImgTemp.GetSizeX(), ImgTemp.GetSizeY(), 255);
		AssignSherpaImageToRavidImage(&ImgTemp, Rd);

		nSizeX = (int)ImgTemp.GetSizeX();
		nSizeY = (int)ImgTemp.GetSizeY();
		bReverseCheck = (nChNum == CRACK_LEFT) ? true : false;
		FillDetectCrackSubDefect(nObjGap1, nObjGap2, dblCrackSizeX1, dblCrackSizeY1, dblCrackSizeCareX1, dblCrackSizeCareY1,
			nChNum, crRectCrack, rRectNG, dptCenter, pModel);

		if ((nObjGap1 < 3) && (nObjGap2 < 3))
		{
			if (pModel.lCheck_UsedCrackCare)
			{
				if ((rRectNG.Width() > dblCrackSizeX1) && (rRectNG.Height() > dblCrackSizeY1))
				{
					GetRavidDominantThicknessImproved(Rd, rRectNG, &nCrackTickness, bReverseCheck);
					rrDraw = crRectCrack;
					rrDraw.top += (double)(nShot * nSizeY);
					rrDraw.bottom += (double)(nShot * nSizeY);

					if (nCrackTickness > pModel.m_nCrackTickness)
					{
						clr = LIGHTRED;
						nLnWidth = 4;
						if (nCrackTickness > pModel.m_nCrackTickness)
						{
							CString stStepID = theApp.GetEvtMain()->GetStepID();
							if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
								(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
								((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
							{
								bDraw = true;
								FillDefectInfo(m_vecDefext, nChNum, EDefectType_Crack, nShot, nSizeX, nSizeY, rRectNG);
								stDefectName.Format(_T("<크랙(%d)>"), m_vecDefext.size());
							}
						}
						else
						{
							CString stStepID = theApp.GetEvtMain()->GetStepID();
							if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
								(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
								((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
							{
								bDraw = true;
								FillDefectInfo(m_vecDefext, nChNum, EDefectType_Screach, nShot, nSizeX, nSizeY, rRectNG);
								stDefectName.Format(_T("<스크래치(%d)>"), m_vecDefext.size());
								//GetRavidDominantThicknessImproved(Rd, rRectNG, &nCrackTickness, bReverseCheck);
							}
						}
						if (bDraw == true)
						{

							//GetCrackData(nChNum)->lCrackCnt++;
							GetCrackData(nChNum)->dptCrackPos[GetCrackData(nChNum)->lCrackCnt].x = rrDraw.GetCenter().x;
							GetCrackData(nChNum)->dptCrackPos[GetCrackData(nChNum)->lCrackCnt].y = rrDraw.GetCenter().y;
						}
					}
					else// if (nCrackTickness > 0)
					{
						clr = LIME;
						nLnWidth = 1;

						if (nCrackTickness > pModel.m_nCrackTickness)
							stDefectName.Format(_T("<크랙>"));
						else
							stDefectName.Format(_T("<스크래치>"));
					}

					strTemp.Format(_T("< %s , Thickness : %d px >"), stDefectName, nCrackTickness);
				}
				else
				{
					rrDraw = rRectNG;
					rrDraw.top += (double)(nShot * nSizeY);
					rrDraw.bottom += (double)(nShot * nSizeY);

					clr = YELLOW;
					nLnWidth = 1;
					strTemp.Format(_T("< 크랙 Care >"));
				}
			}
			else
			{
				clr = LIGHTRED;
				nLnWidth = 1;

				//GetDominantThicknessImproved(&ImgTemp, rRectNG, &nCrackTickness);
				GetRavidDominantThicknessImproved(Rd, rRectNG, &nCrackTickness, bReverseCheck);
				rrDraw = rRectNG;
				rrDraw.top += (double)(nShot * nSizeY);
				rrDraw.bottom += (double)(nShot * nSizeY);
				if (nCrackTickness > pModel.m_nCrackTickness)
				{
					CString stStepID = theApp.GetEvtMain()->GetStepID();
					if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
						(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
						((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
					{
						bDraw = true;
						FillDefectInfo(m_vecDefext, nChNum, EDefectType_Crack, nShot, nSizeX, nSizeY, rRectNG);
						stDefectName.Format(_T("<크랙(%d)>"), m_vecDefext.size());
					}
				}
				else //if(nCrackTickness > 0)
				{
					clr = LIME;
					nLnWidth = 1;
					CString stStepID = theApp.GetEvtMain()->GetStepID();
					if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
						(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
						((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
					{
						bDraw = true;
						FillDefectInfo(m_vecDefext, nChNum, EDefectType_Screach, nShot, nSizeX, nSizeY, rRectNG);
						stDefectName.Format(_T("<스크래치(%d)>"), m_vecDefext.size());

						//GetRavidDominantThicknessImproved(Rd, rRectNG, &nCrackTickness, bReverseCheck);
					}
				}
				strTemp.Format(_T("< %s , Thickness : %d px >"), stDefectName, nCrackTickness);
			}
			DBGPRINT(_T("Ln : %d, %s : LTRB : %d, %d, %d, %d, WH : %d, %d, Thickness : %d \r\n"), __LINE__, stDefectName,
				rrDraw.left, rrDraw.top, rrDraw.right, rrDraw.bottom, rrDraw.GetWidth(), rrDraw.GetHeight(), nCrackTickness);

		}
		else
		{
			clr = BLUE;
			nLnWidth = 1;

			rrDraw = crRectCrack;
			rrDraw.top += (double)(nShot * nSizeY);
			rrDraw.bottom += (double)(nShot * nSizeY);

			CString stStepID = theApp.GetEvtMain()->GetStepID();
			if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
				(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
				((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
			{
				bDraw = true;
				FillDefectInfo(m_vecDefext, nChNum, EDefectType_Particle, nShot, nSizeX, nSizeY, crRectCrack);
				stDefectName.Format(_T("<이물(%d)>"), m_vecDefext.size());

				DBGPRINT(_T("Ln : %d, %s : LTRB : %d, %d, %d, %d, WH : %d, %d\r\n"), __LINE__, stDefectName,
					crRectCrack.left, crRectCrack.top + (nShot * nSizeY), crRectCrack.right, crRectCrack.bottom + (nShot * nSizeY),
					crRectCrack.Width(), crRectCrack.Height());

				strTemp = stDefectName;
			}
		}
		if (bDraw == true)
		{
			pView->GetLayer(0)->DrawShape(rrDraw, clr, nLnWidth);
			pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strTemp, clr, TRANSPARENCY, 20);

		}

	} while (false);

	if (Rd != nullptr)
	{
		delete Rd;
		Rd = nullptr;
	}
}

bool CInspector_Crack::Find_Crack3_new(
	Ravid::Algorithms::CRavidImage * pImgInfoData, int nChNum, int nShot,
	CRavidQuadrangle<double>* pRect)
{
	bool bRet = false;
	CImageViewCustom* pView = nullptr;
	SParameterModelParam pModel;
	CRavidImage rlmgTemp;
	CImageInfo ImgTemp;
	CImageInfo ImgTemp2;
	DPOINT dptCenter;
	RECT* pCrackRect = nullptr;
	RECT rCrack;
	CRavidPoint<double>rpDraw;
	CRavidRect<double>rrDraw;
	std::vector<RECT> vctDefectBlack;
	std::vector<RECT> vctDefectBlackSub;
	CString strNG;
	CRect rRectNG;
	CRect crRectSub;
	CRect crRectCrack;
	CRavidRect<double> rr;

	int nDevision_Y = 0;
	int nAvgGv = 0;

	do
	{
		pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChNum));
		if (!pView)
			break;;

		//모델 정보 얻기
		pModel = theApp.GetEvtMain()->GetModelParam();

		//입력 이미지 백업 및 변환
		rlmgTemp.Copy(pImgInfoData);
		AssignRavidImageToSherpaImage(pImgInfoData, &ImgTemp);
		AssignRavidImageToSherpaImage(pImgInfoData, &ImgTemp2);

		//검사 영역 설정
		FillInspectCrackRect(&pCrackRect, nDevision_Y, nShot, nChNum, pModel, pRect);

		for (int Dev_y = 0; Dev_y < nDevision_Y; Dev_y++)
		{
			//Detect Line Edge
			if (DetectInspCrackVerticalEdge(dptCenter, nChNum, ImgTemp, pCrackRect[Dev_y], pModel) == false)
				break;

			{
				rpDraw = dptCenter;
				rpDraw.y += (double)(nShot * pImgInfoData->GetSizeY());
				pView->GetLayer(0)->DrawShape(rpDraw.MakeCrossHair(10, true), LIME, 3);
			}

			GetCrackData(nChNum)->dblCrackPos[GetCrackData(nChNum)->lCrackCurveStep] = dptCenter.x;
			GetCrackData(nChNum)->lCrackCurveStep++;

			GetCrackRect(rCrack, nShot, nChNum, Dev_y, nDevision_Y, pCrackRect, dptCenter, pModel);

			{
				rrDraw = rCrack;
				rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
				rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());

				//검사 영역 지정
				pView->GetLayer(0)->DrawShape(rrDraw, ORANGE, 1);
			}

			if (CheckMeanGv(nAvgGv, rlmgTemp, rCrack) == false)
				continue;

			if (RunDetectCrackDefect(vctDefectBlack, ImgTemp, pModel, nChNum, nAvgGv, rCrack) == true)
			{
				for (auto iter = vctDefectBlack.begin(); iter != vctDefectBlack.end(); ++iter)
				{
					{
						rRectNG = *iter;

						rrDraw = rRectNG;
						rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
						rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());

						pView->GetLayer(0)->DrawShape(rrDraw, BLACK, 1);

						if ((theApp.m_bTest == true))
						{
							if (CheckDefectMaskArea(nChNum, nShot, (int)rlmgTemp.GetSizeY(), rrDraw) == false)
							{
								if (CheckEdgeNearDefect(m_vecDefext[nChNum], rlmgTemp, nChNum, nShot, rRectNG, rCrack) == false)
								{
									strNG.Format(_T("<이물 (%d)>"), m_vecDefext[nChNum].size());
									pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strNG, BLUE, TRANSPARENCY, 20);
									continue;
								}
							}
							else
								continue;
						}
						else
						{
							if (CheckEdgeNearDefect(m_vecDefext[nChNum], rlmgTemp, nChNum, nShot, rRectNG, rCrack) == false)
							{
								strNG.Format(_T("<이물 (%d)>"), m_vecDefext[nChNum].size());
								pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strNG, BLUE, TRANSPARENCY, 20);
								continue;
							}
						}

					}


					crRectSub = rRectNG;

					if (CheckCrackSubAreaRect(crRectSub, nChNum, nShot, dptCenter, rlmgTemp) == false)
					{
						strNG.Format(_T("<333>"));
						rrDraw = rRectNG;
						rrDraw.top += (double)(nShot * rlmgTemp.GetSizeY());
						rrDraw.bottom += (double)(nShot * rlmgTemp.GetSizeY());

						pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strNG, BLUE, TRANSPARENCY, 20);
						continue;
					}

					rrDraw = crRectSub;
					rrDraw.top += (double)(nShot * rlmgTemp.GetSizeY());
					rrDraw.bottom += (double)(nShot * rlmgTemp.GetSizeY());

					if (RunDetectCrackSubDefect(vctDefectBlackSub, ImgTemp, pModel, nChNum, nAvgGv, crRectSub) == true)
					{
						for (auto iterSub = vctDefectBlackSub.begin(); iterSub != vctDefectBlackSub.end(); ++iterSub)
						{
							crRectCrack = *iterSub;
							rr = crRectCrack;
							DefectCrackJudge(m_vecDefext[nChNum], nChNum, nShot, crRectCrack, rRectNG, dptCenter, pModel, ImgTemp2, nAvgGv, pView);

						}
						vctDefectBlackSub.clear();
					}
				}
				vctDefectBlack.clear();
			}
		}
	} while (false);

	if (pCrackRect != nullptr)
	{
		delete pCrackRect;
		pCrackRect = nullptr;
	}

	return bRet;
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
bool CheckRegion(OUT CRavidRect<double>& rcRegion, IN const int& nSizeX, IN const int& nSizeY)
{
	bool bRet = false;

	do
	{
		if (rcRegion.left < 0)
			rcRegion.left = 0;
		if (rcRegion.top < 0)
			rcRegion.top = 0;
		if (rcRegion.right > nSizeX)
			rcRegion.right = (LONG)nSizeX;
		if (rcRegion.bottom > nSizeY)
			rcRegion.bottom = (LONG)nSizeY;

		if (rcRegion.left >= rcRegion.right || rcRegion.top >= rcRegion.bottom)
			break;
		bRet = true;
	} while (false);

	return bRet;
}

bool FillGrayValue(OUT std::vector<double>& vctDatas, IN CRavidImage* pImg, IN const CRavidRect<double>& rcRegion)
{
	bool bLoop = true;
	BYTE	bValue = 0;

	do
	{
		for (int y = (int)rcRegion.top; y < (int)rcRegion.bottom; ++y)
		{
			for (int x = (int)rcRegion.left; x < (int)rcRegion.right; ++x)
			{
				if (pImg->GetValueSafe((ptrdiff_t)x, (ptrdiff_t)y, &bValue) == EAlgorithmResult_OK)
					vctDatas.push_back(bValue);
				else
				{
					bLoop = false;
					break;
				}
			}
			if (bLoop == false)
				break;
		}
	} while (false);

	return bLoop;
}

bool ComputeGrayMean(OUT double& dblMean, IN const std::vector<double>& vctDatas)
{
	do
	{
		for (auto iter = vctDatas.begin(); iter != vctDatas.end(); ++iter)
			dblMean += *iter;

		dblMean /= vctDatas.size();
	} while (false);

	return true;
}

bool ComputeGrayStdev(OUT double& dblStdev, IN const std::vector<double>& vctDatas, IN const double& dblMean)
{
	do
	{
		for (auto iter = vctDatas.begin(); iter != vctDatas.end(); ++iter)
			dblStdev += (*iter - dblMean) * (*iter - dblMean);

		dblStdev = sqrt(dblStdev / (vctDatas.size() - 1));
	} while (false);

	return true;
}

bool GetOtsuThreshold(OUT int& nThreshold, IN CRavidImage* pImg, IN const CRavidRect<double>& rcRegion)
{
	CRavidRect<double> rrArea;
	CMultipleVariable mvThreshold;

	do
	{
		rrArea = rcRegion;
		mvThreshold = pImg->GetOtsuThreshold(&rrArea);

		nThreshold = (int)mvThreshold.GetAt(0);
	} while (false);

	return true;
}

bool FindWhiteGray(OUT std::vector<std::vector<int> >& vctResults, IN CRavidImage* pImg, IN const CRavidRect<double>& rcRegion, IN int& nThreshold, IN const bool& bReverse)
{
	BYTE	bValue = 0;
	bool bFindWhite = false;

	int nStart = 0;
	int nEnd = 0;
	int nInc = 0;
	int nX = 0;
	int cGV = 0;

	do
	{
		if (bReverse == true)
		{
			nStart = (int)rcRegion.right - 1;
			nEnd = (int)rcRegion.left;
			nInc = -1;
		}
		else
		{
			nStart = (int)rcRegion.left;
			nEnd = (int)rcRegion.right - 1;
			nInc = 1;
		}

		nX = nStart;
		do
		{
			vctResults.push_back(std::vector<int>());

			auto iter = vctResults.rbegin();
			bFindWhite = false;

			for (int y = (int)rcRegion.top; y < (int)rcRegion.bottom; ++y)
			{
				if (pImg->GetValueSafe((ptrdiff_t)nX, (ptrdiff_t)y, &bValue) == EAlgorithmResult_OK)
				{
					cGV = (int)bValue;
					if ((!bFindWhite && cGV <= nThreshold) ||
						(bFindWhite && cGV > nThreshold))
					{
						iter->push_back(y);
						bFindWhite = !bFindWhite;
					}
				}
			}

			if (bFindWhite && !iter->empty())
				iter->push_back((int)rcRegion.bottom);

			nX += nInc;

		} while (nX != nEnd);
	} while (false);

	return true;
}

bool FillCandidata(OUT std::map<int, int>& mapCandidate, IN const std::vector<std::vector<int> >& vctResults, IN const CRavidRect<double>& rcRegion)
{
	bool bRet = false;
	int nResult = 0;

	do
	{
		for (auto iter = vctResults.begin(); iter != vctResults.end(); ++iter)
		{
			for (int i = 0; i < (int(iter->size()) - 1); i += 2)
			{
				nResult = iter->at(i + 1) - iter->at(i);

				if (nResult <= (rcRegion.bottom - rcRegion.top))
				{
					auto iter2 = mapCandidate.find(nResult);

					if (iter2 != mapCandidate.end())
						++iter2->second;
					else
						mapCandidate.insert(std::make_pair(nResult, 1));
				}
			}
		}

		if (mapCandidate.size() == 0)
			break;
		bRet = true;
	} while (false);

	return bRet;
}

bool ChcekThickness(OUT int& nMaxIndex, IN std::map<int, int>& mapCandidate, IN const CRavidRect<double>& rcRegion)
{
	bool bRet = false;
	int nMaxCount = 0;
	int nAverage = 0;
	int nValue = 0;
	int nFilterCount = 0;
	int nFilterCount2 = 0;

	nMaxIndex = 0;

	do
	{
		for (auto iter = mapCandidate.begin(); iter != mapCandidate.end(); ++iter)
			nAverage += iter->second;

		nAverage /= (int)mapCandidate.size();

		nFilterCount = (int)(rcRegion.right - rcRegion.left) / 50;//25;
		nFilterCount2 = 5;

		for (auto iter = mapCandidate.rbegin(); iter != mapCandidate.rend(); ++iter)
		{
			nValue = (*iter).second;
			if ((nValue >= nAverage) && (nFilterCount <= nValue) /*&& (nFilterCount2 < nValue)*/)
			{
				nMaxIndex = (*iter).first;
				nMaxCount = (*iter).second;
				break;
			}
		}

		if (nMaxIndex == -1)
			break;
		bRet = true;
	} while (false);

	return bRet;
}

void DrawInspectChippingRect(CRavidImageView* pView, RECT* rect, const int& nDivision_Y, const int& nSizeY, const int& nShot, const COLORREF& clr, const int& nLnWidth)
{
	CRavidRect<double>rrDraw;

	for (int i = 0; i < nDivision_Y; i++)
	{
		rrDraw = rect[i];
		rrDraw.top += (double)(nShot * nSizeY);
		rrDraw.bottom += (double)(nShot * nSizeY);
		pView->GetLayer(0)->DrawShape(rrDraw, clr, nLnWidth);
	}
}

bool CInspector_Crack::GetRavidDominantThicknessImproved(CRavidImage* pImg, RECT rcRegion, int* pResultThickness, const bool& bReverse)
{
	bool bRet = false;
	BYTE		bValue = 0;
	int nThreshold;
	int nSizeX = 0, nSizeY = 0;
	std::vector<double> vctDatas;
	bool bLoopExt = false;
	double dblMean = 0.;
	double dblStdev = 0.;
	double dblAllowGVStdev = 20.;
	std::vector<std::vector<int> > vctResults;
	std::map<int, int> mapCandidate;
	int nMaxIndex = -1;

	CRavidRect<double> rrRect = rcRegion;

	do
	{
		nSizeX = (int)pImg->GetSizeX();
		nSizeY = (int)pImg->GetSizeY();

		if (CheckRegion(rrRect, nSizeX, nSizeY) == false)
			break;

		if (FillGrayValue(vctDatas, pImg, rrRect) == false)
			break;

		if (ComputeGrayMean(dblMean, vctDatas) == false)
			break;

		if (ComputeGrayStdev(dblStdev, vctDatas, dblMean) == false && dblStdev < dblAllowGVStdev)
			break;

		if (GetOtsuThreshold(nThreshold, pImg, rrRect) == false ||
			FindWhiteGray(vctResults, pImg, rrRect, nThreshold, bReverse) == false)
			break;

		if (FillCandidata(mapCandidate, vctResults, rrRect) == false)
			break;

		if (ChcekThickness(nMaxIndex, mapCandidate, rrRect) == false)
			break;

		*pResultThickness = nMaxIndex;
		bRet = true;

	} while (false);

	return bRet;
}

bool CheckDefectMaskArea(IN const int& nChNum, IN const int& nShot, IN const int& nSizeY, IN CRavidRect<double> rectArea)
{
	bool bRet = false;
	SParameterModelParam pModel;
	CRavidPoint<double> ptCenter;
	CRavidRect<double> pMaskRect;
	CString		stMaskArea;
	CUtilCommon uc;
	CString	stSepatator = _T("/");

	do
	{
		pModel = theApp.GetEvtMain()->GetModelParam();

		ptCenter = rectArea.GetCenter();

		for (int i = 0; i < DF_MASK_COUNT; i++)
		{
			if (nChNum == (int)ELineCamSel::LEFT_VISION)
			{
				stMaskArea = pModel.lpszRegionMask_Left[i];
			}
			else if (nChNum == (int)ELineCamSel::RIGHT_VISION)
			{
				stMaskArea = pModel.lpszRegionMask_Right[i];
			}
			uc.ConvertStringToRavidRect(stMaskArea, stSepatator, &pMaskRect);

			if (RANGE_IN(ptCenter.x, pMaskRect.left, pMaskRect.right) && 
				RANGE_IN(ptCenter.y, pMaskRect.top, pMaskRect.bottom))
			{
				bRet = true;
				break;
			}
		}

		if (bRet == true)
		{
			CLogManager::Write(0, _T("Defect Mask Process [L,T,R,B] : [%.0f, %.0f, %.0f, %.0f]"),
				rectArea.left, rectArea.top + (nShot * nSizeY), rectArea.right, rectArea.bottom + (nShot * nSizeY));

		}

	} while (false);


	return bRet;
}