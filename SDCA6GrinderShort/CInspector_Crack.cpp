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
//#define T_PJT
////#define G_PJT
//#define  T_PJG

bool CInspector_Crack::InspectCrack_Main_Ori(Ravid::Algorithms::CRavidImage* pImgInfo, int nChannel, int nShot, CRACK_DATA* pData)
{

	bool bReturn = false;
	CRavidRect<double>rrDraw;

	RECT rFindAlign;
	CRavidQuadrangle<double>rFindAlign2;
	bool bFindAlign = false;
	int	 nTotalGrabCnt = 0;

	CImageViewCustom* pImgView = nullptr;

	// 작업 결과에 따라서 bReturn 값 true 설정 필요
	do
	{
				//model open 밑 레이어 클리어
		// 아래에 검사작업 코딩
		// 오류 발생 시 return 하지 말고 break 로 1회성 while문을 빠져 나올 것
		pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChannel));
		nTotalGrabCnt = theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetTotalShotCount();
		ZeroMemory(&rFindAlign, sizeof(rFindAlign));

		//Layer Clear
		if (nShot == 0)
		{
			pImgView->GetLayer(0)->Clear();
			pImgView->GetLayer(1)->Clear();
			pImgView->GetLayer(2)->Clear();

			pData->dblStartPos = 0.;
			pData->dblEndtPos = 0.;
		}

		//Find Glass Edge
		bFindAlign = Find_Align_Ori(pImgInfo, nChannel, nShot, &rFindAlign);

		if (abs(rFindAlign.right - rFindAlign.left) > 250)
		{
			//if Find Glass Edge
			if (bFindAlign)
			{
				GrabDrawShape(pImgView, 0, nShot, (int)pImgInfo->GetSizeY(), &rFindAlign, LIME, 1);

				//////////////////////////////////////////////////////////////////////////
				//ROI Draw
				//CString strRoi;
				//strRoi.Format(_T("Find Align Area Shot = %d"), sIL.nShotNo);
				//pLayerAdministrator->DrawString(rFindAlign.left, rFindAlign.top, strRoi, LIME, BLACK);
				//pLayerAdministrator->DrawRectangle(rFindAlign, 1, LIME);
				//////////////////////////////////////////////////////////////////////////

				//Ccut Top
				if ((nShot == 0) && 
					(false == Find_CcutTop_Ori(pImgInfo, nChannel, nShot, &rFindAlign)))
				{
					CLogManager::Write(0, _T("===== Inspect [Crack] : %s ===== Find_CcutTop Fail..."),
						GetObjectName(nChannel));
				}

				//Ccut Btm
				if ((nShot == (nTotalGrabCnt - 1)) &&
					 (false == Find_CcutBtm_Ori(pImgInfo, nChannel, nShot, &rFindAlign)))
				{
					CLogManager::Write(0, _T("===== Inspect [Crack] : %s ===== Find_CcutBtm Fail..."),
						GetObjectName(nChannel));
				}

				//Chipping
#if 0
				if (Find_Chipping_Ori(pImgInfo, nChannel, nShot, &rFindAlign))
#else
				if (false == Find_Chipping_New(pImgInfo, nChannel, nShot, &rFindAlign))
#endif
				{
					CLogManager::Write(0, _T("===== Inspect [Crack] : %s : Grab : %d ===== Find Chipping..."),
						GetObjectName(nChannel), nShot);
				}

				rFindAlign2 = rFindAlign;
#if 0
				if (Find_Crack3(pImgInfo, nChannel, nShot, &rFindAlign2))
#else
				if (Find_Crack3_new(pImgInfo, nChannel, nShot, &rFindAlign2))
#endif // 1
				{
					CLogManager::Write(0, _T("===== Inspect [Crack] : %s : Grab : %d ===== Find Crack..."),
						GetObjectName(nChannel), nShot);
				}
			}
			else
			{
				CLogManager::Write(0, _T("===== Inspect [Align] : %s ===== Find Fail..."),
					GetObjectName(nChannel));
			}
		}
		else
		{
			GrabDrawShape(pImgView, 0, nShot, (int)pImgInfo->GetSizeY(), &rFindAlign, LIGHTRED, 3);
			CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Find Aligh Wdith Over {%d / %d)"), _T(__FUNCTION__), __LINE__, abs(rFindAlign.right - rFindAlign.left), 250);
		}

		bReturn = true;
	} while (false);

	return bReturn;
}

bool CInspector_Crack::Find_Align_Ori(Ravid::Algorithms::CRavidImage* pImgInfo_Check, int nChannel, int nShot, const LPRECT pRect)
{

	CImageViewCustom* pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChannel));
	
	bool bFindTopFirstCcut = false;
	bool bFindBtmFirstCcut = false;
	bool bFindObjectTop = false;
	bool bFindObjectBtm = false;

	float fJudgeScore = 0.f;
	float fMeasureScore = 0.f;
	float fMeasureAngle = 0.f;
	unsigned long lNumSamples;
	unsigned long lNumValidSamples;
	SLine MeasureLine;

	CImageInfo pImgInfo_Org;
	CImageInfo pImgInfo;
	CAlgOevImage	pImg;
	RECT rRectROI;
	int nNgCnt = 0;
	int nDrawY = nShot * (int)pImgInfo.GetSizeY();
	int nCh = nChannel;
	CRACK_DATA*	pData = nullptr;

	AssignRavidImageToSherpaImage(pImgInfo_Check, &pImgInfo);
	AssignRavidImageToSherpaImage(pImgInfo_Check, &pImgInfo_Org);

	//pImg.Threshold(&pImgInfo_Org, 130, &pImgInfo);		// jjh. 파라메터 분리 처리

	pData = theApp.GetEvtMain()->GetCrackInspector()->GetCrackData(nCh);
	if (pData == nullptr)
		return false;

	switch (nCh)
	{
	case CRACK_LEFT:
	{
		//좌측 -> 1/3 영역 검사
		rRectROI.left = 1;
		rRectROI.right = (LONG)pImgInfo.GetSizeX() / 3;
	}
	break;
	case CRACK_RIGHT:
	{
		//우측 2/3 영역-> 우측 끝 검사
		rRectROI.left = (LONG)pImgInfo.GetSizeX() * 2 / 3;
		rRectROI.right = (int)pImgInfo.GetSizeX() - 1;
	}
	break;
	}

	rRectROI.top = 0;
	rRectROI.bottom = (LONG)pImgInfo.GetSizeY();

	//1차 검사 영역 Draw
#ifdef DRAW_TEST
	GrabDrawShape(pImgView, 0, nShot, pImgInfo.GetSizeY(), &rRectROI, YELLOW, 3);
#endif

	CRect rcObject;
	rcObject.left = 10;
	rcObject.top = rRectROI.top;
	rcObject.right = (LONG)pImgInfo.GetSizeX() - 10;
	rcObject.bottom = rRectROI.bottom;

	// Top / Btm / Etc 구분
	DPOINT	dpMeasuredCneter;
	CAlgOevLineGauge lineGaugeObj;
	std::vector<DPOINT> pVctPoints;
	{

		//상부 영역 검토
		{
			ProcessLineGauge(
				lineGaugeObj, fMeasureScore, fMeasureAngle, dpMeasuredCneter,
				lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
				&pImgInfo, 3.f, false, 0.f, 1.f, 3, 2, 2,
				(nCh == CRACK_LEFT) ? 10 : 10, ETransitionChoice_NthFromBegin,
				(float)pImgInfo.GetSizeX() / 2.f, 50, ((nCh == CRACK_LEFT) ? -90.0f : 90.f),
				ETransitionType_Bw, (float)pImgInfo.GetSizeX() / 2.f, (float)rcObject.top + 25.f);
			fJudgeScore = 30.f;
			if (fMeasureScore < fJudgeScore)
			{
				//CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Before Top LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
				ProcessLineGauge(
					lineGaugeObj, fMeasureScore, fMeasureAngle, dpMeasuredCneter,
					lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
					&pImgInfo, 3.f, false, 0.f, 1.f, 3, 2, 2,
					5, ETransitionChoice_NthFromBegin,
					(float)pImgInfo.GetSizeX() / 2.f, 50, ((nCh == CRACK_LEFT) ? -90.0f : 90.f),
					ETransitionType_Bw, (float)pImgInfo.GetSizeX() / 2.f, (float)rcObject.top + 25.f);
				//CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] After Top LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
			}
			else
			{
#ifdef DRAW_TEST
				GrabDrawShapePt(pImgView, 0, nShot, pImgInfo.GetSizeY(), &dpMeasuredCneter, DEEPPINK, 5);
#endif

				bFindObjectTop = true;

			}
		}

		//하부 영역 검토
		{
			ProcessLineGauge(
				lineGaugeObj, fMeasureScore, fMeasureAngle, dpMeasuredCneter,
				lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
				&pImgInfo, 3.f, false, 0.f, 1.f, 3, 2, 2,
				(nCh == CRACK_LEFT) ? 10 : 10, ETransitionChoice_NthFromBegin,
				(float)pImgInfo.GetSizeX() / 2.f, 50, ((nCh == CRACK_LEFT) ? -90.0f : 90.f),
				ETransitionType_Bw, (float)pImgInfo.GetSizeX() / 2.f, (float)rcObject.bottom - 25.f);

			fJudgeScore = 30.f;
			if (fMeasureScore < fJudgeScore)
			{
				//CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Before Btm LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);

				ProcessLineGauge(
					lineGaugeObj, fMeasureScore, fMeasureAngle, dpMeasuredCneter,
					lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
					&pImgInfo, 3.f, false, 0.f, 1.f, 3, 2, 2,
					5, ETransitionChoice_NthFromBegin,
					(float)pImgInfo.GetSizeX() / 2.f, 50, ((nCh == CRACK_LEFT) ? -90.0f : 90.f),
					ETransitionType_Bw, (float)pImgInfo.GetSizeX() / 2.f, (float)rcObject.bottom - 25.f);
				//CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] After Btm LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
			}
			else
			{
#ifdef DRAW_TEST
				GrabDrawShapePt(pImgView, 0, nShot, pImgInfo.GetSizeY(), &dpMeasuredCneter, DEEPPINK, 5);
#endif
				bFindObjectBtm = true;
			}
		}
	}

	if (!bFindObjectTop && bFindObjectBtm)
	{
		//상부 영역
		bFindTopFirstCcut = true;
		bFindBtmFirstCcut = false;
	}
	else if (bFindObjectTop && bFindObjectBtm)
	{
		//ETC
		bFindTopFirstCcut = false;
		bFindBtmFirstCcut = false;
	}
	else if (bFindObjectTop && !bFindObjectBtm)
	{
		//하부 영역
		bFindTopFirstCcut = false;
		bFindBtmFirstCcut = true;
	}
	else
	{
		return false;
	}

	//상면 처리
	if (!bFindObjectTop && bFindObjectBtm)
	{
		CString strInspectArea;
		//top
		CRect rRectTop;
		//영역 설정 (Horrizontal)
		{
			switch (nChannel)
			{
			case CRACK_LEFT:
			{
				//좌측 2/3 영역 -> 우측 끝
				rRectTop.left = (LONG)pImgInfo.GetSizeX() / 3;
				rRectTop.top = rRectROI.top;
				rRectTop.right = (LONG)pImgInfo.GetSizeX() - 1;
				rRectTop.bottom = rRectROI.bottom;
			}
			break;
			case CRACK_RIGHT:
			{
				rRectTop.left = 1;
				rRectTop.top = rRectROI.top;
				rRectTop.right = (LONG)pImgInfo.GetSizeX() / 3 * 2;
				rRectTop.bottom = rRectROI.bottom;
			}
			break;
			}
		}

		if (nShot == 0) {
			pData->dblStartPos = (double)(rRectROI.top);
			CLogManager::Write(0, _T("Find Top Pos (Shot : %d) : %.01f"), nShot, pData->dblStartPos);
		}
		//상부 Horizontal 측정
		DPOINT dptCenterTop;
		CAlgOevLineGauge lineGaugeTop;
		{

			ProcessLineGauge(
				lineGaugeTop, fMeasureScore, fMeasureAngle, dptCenterTop,
				lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
				&pImgInfo, 2.f, false, 2.f, 10.f, 3, 5, 2,
				(nCh == CRACK_LEFT) ? 10 : 10, ETransitionChoice_NthFromBegin,
				(float)rRectTop.Height(), (float)rRectTop.Width(), 0.f,
				ETransitionType_Bw,
				(float)rRectTop.left + (float)rRectTop.Width() / 2.f,
				(float)rRectTop.top + (float)rRectTop.Height() / 2.f);

			fJudgeScore = 30.f;
			if (fMeasureScore < fJudgeScore)
			{
				CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] After Top Horizontal LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
				return false;
			}
		}

		CRect rRectVer;
		//영역 설정 (Vertical)
		{
			rRectVer.left = 10;
			rRectVer.top = (LONG)dptCenterTop.y;
			rRectVer.right = (LONG)pImgInfo.GetSizeX() - 1;
			rRectVer.bottom = rRectROI.bottom;
		}

		//상부 Vertical 측정
		DPOINT dptCenterVer;
		CAlgOevLineGauge lineGaugeVer;
		{
			ProcessLineGauge(
				lineGaugeVer, fMeasureScore, fMeasureAngle, dptCenterVer,
				lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
				&pImgInfo, 2.f, false, 2.f, 10.f, 3, 5, 2,
				(nCh == CRACK_LEFT) ? 10 : 10, ETransitionChoice_NthFromBegin,
				(float)pImgInfo.GetSizeX() / 2.f, (float)rRectVer.Height(),
				((nCh == CRACK_LEFT) ? -90.0f : 90.0f),
				ETransitionType_Bw,
				((nCh == CRACK_LEFT) ? (float)rRectVer.left + (float)rRectVer.Width() / 2.f : (float)rRectVer.right - (float)rRectVer.Width() / 2.f),
				(float)rRectVer.top + (float)rRectVer.Height() / 2.f);

			fJudgeScore = 30.f;
			if (fMeasureScore < fJudgeScore)
			{
				CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Top Vertical LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
				return false;
			}

			switch (nCh)
			{
			case CRACK_LEFT:
			{
				if (RANGE_IN(dptCenterVer.x, 1, 20))
				{
					ProcessLineGauge(
						lineGaugeVer, fMeasureScore, fMeasureAngle, dptCenterVer,
						lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
						&pImgInfo, 2.f, false, 2.f, 10.f, 3, 5, 2,
						(nCh == CRACK_LEFT) ? 10 : 10, ETransitionChoice_NthFromBegin,
						(float)pImgInfo.GetSizeX() / 2.f, (float)rRectVer.Height(),
						((nCh == CRACK_LEFT) ? -90.0f : 90.0f),
						ETransitionType_Wb,
						((nCh == CRACK_LEFT) ? (float)rRectVer.left + (float)rRectVer.Width() / 2.f : (float)rRectVer.right - (float)rRectVer.Width() / 2.f),
						(float)rRectVer.top + (float)rRectVer.Height() / 2.f);

					fJudgeScore = 30.f;
					if (fMeasureScore < fJudgeScore)
					{
						CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Top Vertical LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
						return false;
					}
				}
				break;
			}
			case CRACK_RIGHT:
			{
				if (RANGE_IN(dptCenterVer.x, (pImgInfo.GetSizeX() - 20), (pImgInfo.GetSizeX())))
				{
					ProcessLineGauge(
						lineGaugeVer, fMeasureScore, fMeasureAngle, dptCenterVer,
						lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
						&pImgInfo, 2.f, false, 2.f, 10.f, 3, 5, 2,
						(nCh == CRACK_LEFT) ? 10 : 10, ETransitionChoice_NthFromBegin,
						(float)pImgInfo.GetSizeX() / 2.f, (float)rRectVer.Height(),
						((nCh == CRACK_LEFT) ? -90.0f : 90.0f),
						ETransitionType_Wb,
						((nCh == CRACK_LEFT) ? (float)rRectVer.left + (float)rRectVer.Width() / 2.f : (float)rRectVer.right - (float)rRectVer.Width() / 2.f),
						(float)rRectVer.top + (float)rRectVer.Height() / 2.f);

					fJudgeScore = 30.f;
					if (fMeasureScore < fJudgeScore)
					{
						CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Top Vertical LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
						return false;
					}
				}
				break;
			}
			}
		}

		switch (nCh)
		{
		case CRACK_LEFT:
		{
			pRect->left = (LONG)dptCenterVer.x;
			pRect->top = (LONG)dptCenterTop.y;
			pRect->right = (LONG)pImgInfo.GetSizeX() - 1;
			pRect->bottom = rRectROI.bottom;
		}
		break;
		case CRACK_RIGHT:
		{
			pRect->left = 0;
			pRect->top = (LONG)dptCenterTop.y;
			pRect->right = (LONG)dptCenterVer.x;
			pRect->bottom = rRectROI.bottom;
		}
		break;
		}
	}
	//중간 처리
	else if (bFindObjectTop && bFindObjectBtm)
	{
		//middle
		CRect rRectVer;
		rRectVer.left = 10;
		rRectVer.top = rRectROI.top;
		rRectVer.right = (LONG)pImgInfo.GetSizeX() - 10;
		rRectVer.bottom = rRectROI.bottom;

		DPOINT dptCenterVer;
		CAlgOevLineGauge lineGaugeVer;

		ProcessLineGauge(
			lineGaugeVer, fMeasureScore, fMeasureAngle, dptCenterVer,
			lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
			&pImgInfo, 2.f, false, 2.f, 10.f, 3, 5, 2,
			(nCh == CRACK_LEFT) ? 10 : 10, ETransitionChoice_NthFromBegin,
			(float)pImgInfo.GetSizeX() / 2.f, (float)rRectVer.Height(),
			((nCh == CRACK_LEFT) ? -90.0f : 90.0f),
			ETransitionType_Bw,
			((nCh == CRACK_LEFT) ? (float)rRectVer.left + (float)rRectVer.Width() / 2.f : (float)rRectVer.right - (float)rRectVer.Width() / 2.f),
			(float)rRectVer.top + (float)rRectVer.Height() / 2.f);

		fJudgeScore = 30.f;
		if (fMeasureScore < fJudgeScore)
		{
			CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Middle Vertical LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
			return false;
		}
		switch (nCh)
		{
		case CRACK_LEFT:
		{
			pRect->left = (LONG)lineGaugeVer.GetMeasuredCenter().x;
			pRect->top = rRectROI.top;
			pRect->right = (LONG)pImgInfo.GetSizeX() - 1;
			pRect->bottom = rRectROI.bottom;
		}
		break;
		case CRACK_RIGHT:
		{
			pRect->left = 0;
			pRect->top = rRectROI.top;
			pRect->right = (LONG)lineGaugeVer.GetMeasuredCenter().x;
			pRect->bottom = rRectROI.bottom;
		}
		break;
		}
	}
	//하면 처리
	else if (bFindObjectTop && !bFindObjectBtm)
	{
		//bottom
		CRect rRectBtm;
		switch (nCh)
		{
		case CRACK_LEFT:
		{
			rRectBtm.left = (LONG)pImgInfo.GetSizeX() * 2 / 3;
			rRectBtm.top = rRectROI.top;
			rRectBtm.right = (LONG)pImgInfo.GetSizeX() - 1;
			rRectBtm.bottom = rRectROI.bottom;
		}
		break;
		case CRACK_RIGHT:
		{
			rRectBtm.left = 0;
			rRectBtm.top = rRectROI.top;
			rRectBtm.right = (LONG)pImgInfo.GetSizeX() / 3;
			rRectBtm.bottom = rRectROI.bottom;
		}
		break;

		}

		if (nShot == theApp.GetEvtMain()->LineCam[(ELineCamSel)nCh]->GetTotalShotCount() - 1) {
			pData->dblEndtPos = (double)(rRectROI.bottom);
			CLogManager::Write(0, _T("Find Bottom Pos (Shot : %d) : %.01f"), nShot, pData->dblEndtPos);
		}

		//////////////////////////////////////////////////////////////////////////
		//Inspect Area
		CString strInspectArea;
		strInspectArea.Format(_T("Align Area Btm = %d"), nShot);
		//pLayerAdministrator->DrawString(rRectBtm.left, rRectBtm.top, strInspectArea, VIOLET, BLACK);
		//pLayerAdministrator->DrawRectangle(rRectBtm, 1, VIOLET);
		//////////////////////////////////////////////////////////////////////////

		DPOINT dptCenterBtm;
		CAlgOevLineGauge lineGaugeBtm;

		ProcessLineGauge(
			lineGaugeBtm, fMeasureScore, fMeasureAngle, dptCenterBtm,
			lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
			&pImgInfo, 2.f, false, 2.f, 10.f, 3, 5, 2,
			(nCh == CRACK_LEFT) ? 10 : 10, ETransitionChoice_NthFromBegin,
			(float)rRectBtm.Height(), (float)rRectBtm.Width(),
			180.0f,	ETransitionType_Bw,
			(float)rRectBtm.left + (float)rRectBtm.Width() / 2.f, (float)rRectBtm.top + (float)rRectBtm.Height() / 2.f);

		fJudgeScore = 30.f;
		if (fMeasureScore < fJudgeScore)
		{
			CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Before Btm LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
			ProcessLineGauge(
				lineGaugeBtm, fMeasureScore, fMeasureAngle, dptCenterBtm,
				lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
				&pImgInfo, 2.f, false, 2.f, 10.f, 3, 5, 2,
				5, ETransitionChoice_NthFromBegin,
				(float)rRectBtm.Height(), (float)rRectBtm.Width(),
				180.0f, ETransitionType_Bw,
				(float)rRectBtm.left + (float)rRectBtm.Width() / 2.f, (float)rRectBtm.top + (float)rRectBtm.Height() / 2.f);

			fJudgeScore = 15.f;
			if (fMeasureScore < fJudgeScore)
			{
				CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] After Btm LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
				return false;
			}
		}

		switch (nCh)
		{
		case CRACK_LEFT:
		{
			if (RANGE_IN(dptCenterBtm.y, (pImgInfo.GetSizeY() - 20), pImgInfo.GetSizeY()))
			{
				ProcessLineGauge(
					lineGaugeBtm, fMeasureScore, fMeasureAngle, dptCenterBtm,
					lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
					&pImgInfo, 2.f, false, 2.f, 10.f, 3, 5, 2,
					5, ETransitionChoice_NthFromBegin,
					(float)rRectBtm.Height(), (float)rRectBtm.Width(),
					180.0f, ETransitionType_Wb,
					(float)rRectBtm.left + (float)rRectBtm.Width() / 2.f, (float)rRectBtm.top + (float)rRectBtm.Height() / 2.f);

				fJudgeScore = 30.f;
				if (fMeasureScore < fJudgeScore)
				{
					CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Btm LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
					return false;
				}
			}
			break;
		}
		case CRACK_RIGHT:
		{
			if (RANGE_IN(dptCenterBtm.y, (pImgInfo.GetSizeY() - 20), (pImgInfo.GetSizeY())))
			{
				ProcessLineGauge(
					lineGaugeBtm, fMeasureScore, fMeasureAngle, dptCenterBtm,
					lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
					&pImgInfo, 2.f, false, 2.f, 10.f, 3, 5, 2,
					5, ETransitionChoice_NthFromBegin,
					(float)rRectBtm.Height(), (float)rRectBtm.Width(),
					180.0f, ETransitionType_Wb,
					(float)rRectBtm.left + (float)rRectBtm.Width() / 2.f, (float)rRectBtm.top + (float)rRectBtm.Height() / 2.f);

				fJudgeScore = 30.f;
				if (fMeasureScore < fJudgeScore)
				{
					CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Btm LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
					return false;
				}
			}
			break;
		}
		}

		std::vector<DPOINT> vctPointBtm;
		CRavidPoint<double> VPt;
		CRavidRect<double> VRt;
		vctPointBtm.clear();
		vctPointBtm.assign(pVctPoints.begin(), pVctPoints.end());

		VRt.left = (double)(pImgInfo.GetSizeX() * 2 / 3);
		VRt.top = (double)(rRectROI.top + (nShot * pImgInfo.GetSizeY()));
		VRt.right = (double)(pImgInfo.GetSizeX() - 1);
		VRt.bottom = (double)(rRectROI.bottom + (nShot * pImgInfo.GetSizeY()));

		for (size_t i = 0; i < vctPointBtm.size(); i++)
		{
			VPt.x = vctPointBtm.at(i).x;
			VPt.y = vctPointBtm.at(i).y + (nShot * pImgInfo.GetSizeY());
		}
		vctPointBtm.clear();
		/////////////////////////////////////////////////////////////////////////////

		//Ver
		/////////////////////////////////////////////////////////////////////////////
		CRect rRectVer;
		rRectVer.left = 10;
		rRectVer.top = rRectROI.top;//lineGaugeTop.GetCenterY();

		switch (nChannel)
		{
		case CRACK_LEFT:
		{
			rRectVer.right = ((LONG)pImgInfo.GetSizeX() - 1) * 3 / 4;
			break;
		}
		case CRACK_RIGHT:
		{
			rRectVer.right = ((LONG)pImgInfo.GetSizeX() - 1) / 4;
			break;
		}
		}

#ifdef T_PJT
		rRectVer.bottom = (LONG)dptCenterBtm.y;
#endif
#ifdef G_PJT
		rRectVer.bottom = lineGaugeBtm.GetMeasuredCenter().y;
#endif

		//////////////////////////////////////////////////////////////////////////
		//Inspect Area
		strInspectArea.Format(_T("Align Area Ver = %d"), nShot);
		//pLayerAdministrator->DrawString(rRectVer.left, rRectVer.top, strInspectArea, VIOLET, BLACK);
		//pLayerAdministrator->DrawRectangle(rRectVer, 1, VIOLET);
		//////////////////////////////////////////////////////////////////////////

		DPOINT dptCenterVer;
		CAlgOevLineGauge lineGaugeVer;

		ProcessLineGauge(
			lineGaugeVer, fMeasureScore, fMeasureAngle, dptCenterVer,
			lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
			&pImgInfo, 2.f, false, 2.f, 10.f, 3, 5, 2,
			(nCh == CRACK_LEFT) ? 10 : 10, ETransitionChoice_NthFromBegin,
			(float)pImgInfo.GetSizeX() / 2.f, (float)rRectVer.Height(),
			(nCh == CRACK_LEFT) ? -90.0f : 90.0f, ETransitionType_Bw,
			(float)rRectVer.left + (float)rRectVer.Width() / 2.f, (float)rRectVer.top + (float)rRectVer.Height() / 2.f);

		fJudgeScore = 30.f;
		if (fMeasureScore < fJudgeScore)
		{
			CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Before Btm Vertical LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
			ProcessLineGauge(
				lineGaugeVer, fMeasureScore, fMeasureAngle, dptCenterVer,
				lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
				&pImgInfo, 2.f, false, 2.f, 10.f, 3, 5, 2,
				5, ETransitionChoice_NthFromBegin,
				(float)pImgInfo.GetSizeX() / 2.f, (float)rRectVer.Height(),
				(nCh == CRACK_LEFT) ? -90.0f : 90.0f, ETransitionType_Bw,
				(float)rRectVer.left + (float)rRectVer.Width() / 2.f, (float)rRectVer.top + (float)rRectVer.Height() / 2.f);
			
			fJudgeScore = 15.f;
			if (fMeasureScore < 15)
			{
				CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] After Btm Vertical LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
				return false;
			}
		}

		switch (nCh)
		{
		case CRACK_LEFT:
		{
			if (RANGE_IN(dptCenterVer.y, (pImgInfo.GetSizeY() - 20), pImgInfo.GetSizeY()))
			{
				ProcessLineGauge(
					lineGaugeVer, fMeasureScore, fMeasureAngle, dptCenterVer,
					lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
					&pImgInfo, 2.f, false, 2.f, 10.f, 3, 5, 2,
					5, ETransitionChoice_NthFromBegin,
					(float)pImgInfo.GetSizeX() / 2.f, (float)rRectVer.Height(),
					(nCh == CRACK_LEFT) ? -90.0f : 90.0f, ETransitionType_Wb,
					(float)rRectVer.left + (float)rRectVer.Width() / 2.f, (float)rRectVer.top + (float)rRectVer.Height() / 2.f);
			
				fJudgeScore = 30.f;
				if (fMeasureScore < fJudgeScore)
				{
					CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Btm Vertical LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
					return false;
				}
			}
			break;
		}
		case CRACK_RIGHT:
		{
			if (RANGE_IN(dptCenterVer.y, (pImgInfo.GetSizeY() - 20), (pImgInfo.GetSizeY())))
			{
				ProcessLineGauge(
					lineGaugeVer, fMeasureScore, fMeasureAngle, dptCenterVer,
					lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
					&pImgInfo, 2.f, false, 2.f, 10.f, 3, 5, 2,
					5, ETransitionChoice_NthFromBegin,
					(float)pImgInfo.GetSizeX() / 2.f, (float)rRectVer.Height(),
					(nCh == CRACK_LEFT) ? -90.0f : 90.0f, ETransitionType_Wb,
					(float)rRectVer.left + (float)rRectVer.Width() / 2.f, (float)rRectVer.top + (float)rRectVer.Height() / 2.f);
				
				fJudgeScore = 30.f;
				if (fMeasureScore < fJudgeScore)
				{
					CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Btm Vertical LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
					return false;
				}
			}
			break;
		}
		}

		switch (nCh)
		{
		case CRACK_LEFT:
		{
			pRect->left = (LONG)lineGaugeVer.GetMeasuredCenter().x;
			pRect->top = rRectROI.top;
			pRect->right = (LONG)pImgInfo.GetSizeX() - 1;
			pRect->bottom = (LONG)lineGaugeBtm.GetMeasuredCenter().y;
		}
		break;
		case CRACK_RIGHT:
		{
			pRect->left = 0;
			pRect->top = rRectROI.top;
			pRect->right = (LONG)lineGaugeVer.GetMeasuredCenter().x;
			pRect->bottom = (LONG)lineGaugeBtm.GetMeasuredCenter().y;
		}
		break;
		}
	}

	return true;
}

bool CInspector_Crack::Find_CcutTop_Ori(Ravid::Algorithms::CRavidImage* pImgInfo_Check, int nChannel, int nShot, const LPRECT pRect)
{
	CImageViewCustom* pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChannel));
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();
	CImageInfo pImgInfo;
	CRavidRect<double>rrDraw;
	CRavidPoint<double>rpDraw;
	int nCh = nChannel;
	int nStartGap = 350;
	int nThickness = 350;

	float fJudgeScore = 0.f;
	float fMeasureScore = 0.f;
	float fMeasureAngle = 0.f;
	//DPOINT	dpMeasuredCneter;
	unsigned long lNumSamples;
	unsigned long lNumValidSamples;
	std::vector<DPOINT> pVctPoints;
	SLine MeasureLine;

	AssignRavidImageToSherpaImage(pImgInfo_Check, &pImgInfo);

	//////////////////////////////////////////////////////////////////////////
	//CKCHOIADDED 20190326
	bool bPattern = false;
	long lEdgeGV = 0;

	lEdgeGV = (nCh == CRACK_LEFT) ? pModel.lEdgeGv1 : pModel.lEdgeGv2;
	//////////////////////////////////////////////////////////////////////////

	CRect rTopCcutHor;

	switch (nCh)
	{
	case CRACK_LEFT:
	{
		rTopCcutHor.left = pRect->left + nStartGap;
		rTopCcutHor.top = pRect->top;
		rTopCcutHor.right = rTopCcutHor.left + nThickness;
		rTopCcutHor.bottom = rTopCcutHor.top + nThickness;
	}
	break;
	case CRACK_RIGHT:
	{
		rTopCcutHor.right = pRect->right - nStartGap;
		rTopCcutHor.left = rTopCcutHor.right - nThickness;
		rTopCcutHor.top = pRect->top;
		rTopCcutHor.bottom = rTopCcutHor.top + nThickness;
	}
	break;
	}

	if (rTopCcutHor.left < 0) rTopCcutHor.left = 0;
	if (rTopCcutHor.right < 0) rTopCcutHor.right = 0;

	if (nShot == 0)
	{
		if (rTopCcutHor.top < 0) rTopCcutHor.top = 0;
		if (rTopCcutHor.bottom > pImgInfo_Check->GetSizeY()) rTopCcutHor.bottom = (LONG)pImgInfo_Check->GetSizeY();
	}


	//////////////////////////////////////////////////////////////////////////
	//CCut Top Area
	CString strCcutTopArea;
	strCcutTopArea.Format(_T("Ccut Top Hor = %d"), nShot);
	//pLayerAdministrator->DrawString(rTopCcutHor.left, rTopCcutHor.top, strCcutTopArea, LIGHTVIOLET, BLACK);

	rrDraw = rTopCcutHor;
	rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
	rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

	pImgView->GetLayer(0)->DrawShape(rrDraw, LIGHTVIOLET, 1);

	//////////////////////////////////////////////////////////////////////////
	DPOINT dptCenterHor;
	CAlgOevLineGauge lineGaugeHor;

	ProcessLineGauge(
		lineGaugeHor, fMeasureScore, fMeasureAngle, dptCenterHor,
		lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
		&pImgInfo, 2.f, false, 2.f, 1.f, 3, 5, 2,
		lEdgeGV, ETransitionChoice_NthFromBegin,
		200, (float)rTopCcutHor.Width(), 0.f,
		ETransitionType_Bw, (float)rTopCcutHor.left + (float)rTopCcutHor.Width() / 2.f, (float)rTopCcutHor.top);

	fJudgeScore = 10.f;
	if (fMeasureScore < 10)
	{
		if (fabs(fMeasureAngle) > 15.f)
		{
			CRect crChipping(rTopCcutHor);
			crChipping.top -= 100;
			crChipping.left -= 100;
			crChipping.right += 100;
			crChipping.bottom += 100;

			if (crChipping.left < 0)
				crChipping.left = 10;
			if (crChipping.right > pImgInfo_Check->GetSizeX())
				crChipping.right = (LONG)pImgInfo_Check->GetSizeX() - 10;
			if (crChipping.top < 0)
				crChipping.top = 10;

			rrDraw = crChipping;
			rrDraw.top += (double)(nShot * pImgInfo_Check->GetSizeY());
			rrDraw.bottom += (double)(nShot * pImgInfo_Check->GetSizeY());

			pImgView->GetLayer(0)->DrawShape(rrDraw, CORNFLOWERBLUE, 1);
		}
		//CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] LineGauge Score Match Under {%.1f / %.1f) Angle : (%.1f . %.1f)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore, fabs(fMeasureAngle), 15.f);

		return false;
	}

	if (abs(fMeasureAngle) > 15)
	{
		CRect crChipping(rTopCcutHor);
		crChipping.top -= 100;
		crChipping.left -= 100;
		crChipping.right += 100;
		crChipping.bottom += 100;

		if (crChipping.left < 0)
			crChipping.left = 10;
		if (crChipping.right > pImgInfo_Check->GetSizeX())
			crChipping.right = (LONG)pImgInfo_Check->GetSizeX() - 10;
		if (crChipping.top < 0)
			crChipping.top = 10;
	}

	rpDraw = dptCenterHor;
	rpDraw.y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

	pImgView->GetLayer(0)->DrawShape(rpDraw, LIGHTRED, 1);

	for (size_t i = 0; i < pVctPoints.size(); i++)
	{
		//pLayerOperator->DrawCrossLine(vctPointHor.at(i), 2, 2, true, LIGHTBLUE);
	}
	/////////////////////////////////////////////////////////////////////////////
	//Ver
	/////////////////////////////////////////////////////////////////////////////

	CRect rTopCcutVer;
	switch (nCh)
	{
	case CRACK_LEFT:
	{
		rTopCcutVer.left = pRect->left;
		rTopCcutVer.top = pRect->top + nStartGap;
		rTopCcutVer.right = rTopCcutVer.left + nThickness;
		rTopCcutVer.bottom = rTopCcutVer.top + nThickness;
	}
	break;
	case CRACK_RIGHT:
	{
		rTopCcutVer.right = pRect->right;
		rTopCcutVer.left = rTopCcutVer.right - nThickness;
		rTopCcutVer.top = pRect->top + nStartGap;
		rTopCcutVer.bottom = rTopCcutVer.top + nThickness;
	}
	break;
	}

	if (rTopCcutVer.left < 0) rTopCcutVer.left = 0;
	if (rTopCcutVer.right < 0) rTopCcutVer.right = 0;
	if (nShot == 0)
	{
		if (rTopCcutVer.top < 0) rTopCcutVer.top = 0;
		if (rTopCcutVer.bottom > pImgInfo_Check->GetSizeY()) rTopCcutVer.bottom = (LONG)pImgInfo_Check->GetSizeY();
	}

	//////////////////////////////////////////////////////////////////////////
	//CCut Top Area
	strCcutTopArea.Format(_T("Ccut Top Ver = %d"), nShot);
	//pLayerAdministrator->DrawString(rTopCcutVer.left, rTopCcutVer.top, strCcutTopArea, LIGHTVIOLET, BLACK);

	rrDraw = rTopCcutVer;
	rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
	rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

	pImgView->GetLayer(0)->DrawShape(rrDraw, LIGHTVIOLET, 1);

	DPOINT dptCenterVer;
	CAlgOevLineGauge lineGaugeVer;
	//////////////////////////////////////////////////////////////////////////
	ProcessLineGauge(
		lineGaugeVer, fMeasureScore, fMeasureAngle, dptCenterVer,
		lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
		&pImgInfo, 2.f, false, 2.f, 1.f, 3, 5, 2,
		lEdgeGV, ETransitionChoice_NthFromBegin,
		150, (float)rTopCcutHor.Height(),
		(nCh == CRACK_LEFT ? -90.f : 90.f),	ETransitionType_Bw, 
		(nCh == CRACK_LEFT ? (float)rTopCcutVer.left: (float)rTopCcutVer.right), (float)rTopCcutVer.top + (float)rTopCcutVer.Height() / 2.f);

	fJudgeScore = 10.f;
	if (fMeasureScore < fJudgeScore)
	{
		CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
		return false;
	}

	rpDraw = dptCenterVer;
	rpDraw.y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

	pImgView->GetLayer(0)->DrawShape(rpDraw, LIGHTRED, 1);

	DPOINT	dptCnt;
	dptCnt.x = (double)pImgInfo_Check->GetSizeX() / 2.;
	dptCnt.y = (double)pImgInfo_Check->GetSizeY() / 2.;

	DPOINT dptCross;
	GetCrossPointQurd(&dptCross, dptCnt, lineGaugeHor.GetMeasuredCenter(), (-1) * lineGaugeHor.GetMeasuredAngle(), lineGaugeVer.GetMeasuredCenter(), (-1) * lineGaugeVer.GetMeasuredAngle());

	double dblX = dptCross.x;
	double dblY = dptCross.y;

	dptCross.x = ceil(dblX);
	dptCross.y = ceil(dblY);

	rpDraw = dptCross;
	rpDraw.y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

	pImgView->GetLayer(0)->DrawShape(rpDraw, LIGHTRED, 1);

	//SubHor
	/////////////////////////////////////////////////////////////////////////////

	CRect rTopCcutSubVer;

	switch (nCh)
	{
	case CRACK_LEFT:
	{
		rTopCcutSubVer.left =   (LONG)dptCross.x;
		rTopCcutSubVer.top =    (LONG)dptCross.y;
		rTopCcutSubVer.right =  (LONG)dptCross.x + 500;
		rTopCcutSubVer.bottom = (LONG)dptCross.y + 30;
	}
	break;
	case CRACK_RIGHT:
	{
		rTopCcutSubVer.left		= (LONG)dptCross.x - 500;
		rTopCcutSubVer.top		= (LONG)dptCross.y;
		rTopCcutSubVer.right	= (LONG)dptCross.x;
		rTopCcutSubVer.bottom	= (LONG)dptCross.y + 30;
	}
	break;
	}

	if (rTopCcutSubVer.left < 0) rTopCcutSubVer.left = 0;
	if (rTopCcutSubVer.right < 0) rTopCcutSubVer.right = 0;
	if (nShot == 0)
	{
		if (rTopCcutSubVer.top < 0) rTopCcutSubVer.top = 0;
		if (rTopCcutSubVer.bottom > pImgInfo_Check->GetSizeY()) rTopCcutSubVer.bottom = (LONG)pImgInfo_Check->GetSizeY();
	}

	//////////////////////////////////////////////////////////////////////////
	//CCut Top Area
	strCcutTopArea.Format(_T("Ccut Top SubVer = %d"), nShot);
	//pLayerAdministrator->DrawString(rTopCcutSubVer.left, rTopCcutSubVer.top, strCcutTopArea, ORANGE, BLACK);

	rrDraw = rTopCcutSubVer;
	rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
	rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

	pImgView->GetLayer(0)->DrawShape(rrDraw, ORANGE, 1);

	//pLayerAdministrator->DrawRectangle(rTopCcutSubVer, 1, ORANGE);
	//////////////////////////////////////////////////////////////////////////
	DPOINT dptCenterSubVer;
	CAlgOevLineGauge lineGaugeSubVer;

	ProcessLineGauge(
		lineGaugeSubVer, fMeasureScore, fMeasureAngle, dptCenterSubVer,
		lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
		&pImgInfo, 2.f, false, 2.f, 1.f, 3, 5, 2,
		lEdgeGV, ETransitionChoice_NthFromBegin,
		500, (float)rTopCcutSubVer.Height(),
		(nCh == CRACK_LEFT ? -90.f : 45.f), ETransitionType_Bw,
		(nCh == CRACK_LEFT ? (float)rTopCcutSubVer.left : (float)rTopCcutSubVer.right), (float)rTopCcutSubVer.top + (float)rTopCcutSubVer.Height() / 2.f);

	fJudgeScore = 10.f;
	if (fMeasureScore < fJudgeScore)
	{
		//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_CcutTop ] ===== [CH %d] Not Find Top SubVer Edge %d"), pInspectionInfo->GetChannelNo(), nShot);
		CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
		return false;
	}

	rpDraw = dptCenterSubVer;
	rpDraw.y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
	pImgView->GetLayer(0)->DrawShape(rpDraw, LIME, 1);

	for (size_t i = 0; i < pVctPoints.size(); i++)
	{
		//pLayerOperator->DrawCrossLine(vctPointSubVer.at(i), 2, 2, true, ORANGE);
	}
	/////////////////////////////////////////////////////////////////////////////

	//SubHor
	/////////////////////////////////////////////////////////////////////////////

	CRect rTopCcutSubtHor;
	switch (nCh)
	{
	case CRACK_LEFT:
	{
		rTopCcutSubtHor.left	= (LONG)dptCross.x;
		rTopCcutSubtHor.top		= (LONG)dptCross.y;
		rTopCcutSubtHor.right	= (LONG)dptCross.x + 30;
		rTopCcutSubtHor.bottom	= (LONG)dptCross.y + 500;
	}
	break;
	case CRACK_RIGHT:
	{
		rTopCcutSubtHor.right	= (LONG)dptCross.x;
		rTopCcutSubtHor.left	= (LONG)dptCross.x - 30;
		rTopCcutSubtHor.top		= (LONG)dptCross.y;
		rTopCcutSubtHor.bottom	= (LONG)dptCross.y + 500;
	}
	break;
	}

	if (rTopCcutSubtHor.left < 0) rTopCcutSubtHor.left = 0;
	if (rTopCcutSubtHor.right < 0) rTopCcutSubtHor.right = 0;
	if (nShot == 0)
	{
		if (rTopCcutSubtHor.top < 0) rTopCcutSubtHor.top = 0;
		if (rTopCcutSubtHor.bottom > pImgInfo_Check->GetSizeY()) rTopCcutSubtHor.bottom = (LONG)pImgInfo_Check->GetSizeY();
	}

	//////////////////////////////////////////////////////////////////////////
	//CCut Top Area
	strCcutTopArea.Format(_T("Ccut Top SubHor = %d"), nShot);
	//pLayerAdministrator->DrawString(rTopCcutSubtHor.left, rTopCcutSubtHor.top, strCcutTopArea, LIGHTORANGE, BLACK);

	rrDraw = rTopCcutSubtHor;
	rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
	rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

	pImgView->GetLayer(0)->DrawShape(rrDraw, LIGHTORANGE, 1);

	//////////////////////////////////////////////////////////////////////////
	DPOINT dptCenterSubHor;
	CAlgOevLineGauge lineGaugeSubHor;

	ProcessLineGauge(
		lineGaugeSubHor, fMeasureScore, fMeasureAngle, dptCenterSubHor,
		lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
		&pImgInfo, 2.f, false, 2.f, 1.f, 3, 5, 2,
		lEdgeGV, ETransitionChoice_NthFromBegin,
		500, (nCh == CRACK_LEFT ? (float)rTopCcutSubtHor.Width() : 50.f),
		(nCh == CRACK_LEFT ? 0.f : 45.f), ETransitionType_Bw,
		(nCh == CRACK_LEFT ? (float)rTopCcutSubtHor.left + (float)rTopCcutSubtHor.Width() / 2.f : (float)rTopCcutSubtHor.right - (float)rTopCcutSubtHor.Width() / 2.f), (float)rTopCcutSubtHor.top);

	fJudgeScore = 10.f;
	if (fMeasureScore < fJudgeScore)
	{
		//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_CcutTop ] ===== [CH %d] Not Find Top SubVer Edge %d"), pInspectionInfo->GetChannelNo(), nShot);
		CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
		return false;
	}

	rpDraw = dptCenterSubHor;
	rpDraw.y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

	pImgView->GetLayer(0)->DrawShape(rpDraw, LIME, 1);

	for (size_t i = 0; i < pVctPoints.size(); i++)
	{
		//pLayerOperator->DrawCrossLine(vctPointSubtHor.at(i), 2, 2, true, LIGHTORANGE);
	}
	/////////////////////////////////////////////////////////////////////////////

	DPOINT dptCrossSubHor;

	GetCrossPointQurd(&dptCrossSubHor, dptCnt, lineGaugeHor.GetMeasuredCenter(), lineGaugeHor.GetMeasuredAngle() * -1, lineGaugeSubVer.GetMeasuredCenter(), lineGaugeSubVer.GetMeasuredAngle() * -1);

	double dblSubHorX = dptCrossSubHor.x;
	double dblSubHorY = dptCrossSubHor.y;

	dptCrossSubHor.x = ceil(dblSubHorX);
	dptCrossSubHor.y = ceil(dblSubHorY);

	rpDraw = dptCrossSubHor;
	rpDraw.y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
	pImgView->GetLayer(0)->DrawShape(rpDraw, LIGHTRED, 1);

	CString strCcutData = _T("");


	strCcutData.Format(_T("%.3lf mm"), Pixel2Real(abs(dptCrossSubHor.x - dptCross.x)));
	pImgView->GetLayer(0)->DrawText(rpDraw, strCcutData, LIGHTRED, TRANSPARENCY, 15, true);


	//pLayerOperator->DrawCrossLine(dptCrossSubHor, 20, 3, true, LIME);

	DPOINT dptCrossSubVer;
	GetCrossPointQurd(&dptCrossSubVer, dptCnt, lineGaugeVer.GetMeasuredCenter(), lineGaugeVer.GetMeasuredAngle(), lineGaugeSubHor.GetMeasuredCenter(), lineGaugeSubHor.GetMeasuredAngle() * -1);


	double dblSubVerX = dptCrossSubVer.x;
	double dblSubVerY = dptCrossSubVer.y;

	dptCrossSubVer.x = ceil(dblSubVerX);
	dptCrossSubVer.y = ceil(dblSubVerY);


	rpDraw = dptCrossSubVer;
	rpDraw.y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
	pImgView->GetLayer(0)->DrawShape(rpDraw, LIGHTRED, 1);

	strCcutData.Format(_T("%.3lf mm"), Pixel2Real(abs(dptCrossSubVer.y - dptCross.y)));
	pImgView->GetLayer(0)->DrawText(rpDraw, strCcutData, BLUE, TRANSPARENCY, 15, true);


	double dblCcutLengthX, dblCcutLengthY = 0.f;
	dblCcutLengthX = Pixel2Real(abs(dptCrossSubHor.x - dptCross.x));
	dblCcutLengthY = Pixel2Real(abs(dptCrossSubVer.y - dptCross.y));

	SetCcutLengthX(nChannel, (int)ECrackCamPos::ECrackCamPos_Top ,dblCcutLengthX);
	SetCcutLengthY(nChannel, (int)ECrackCamPos::ECrackCamPos_Top, dblCcutLengthY);

	CLogManager::Write(0, _T("Top %s : Ccut X (%.03f), Ccut Y (%.03f)"), (nChannel == CRACK_LEFT ? _T("Left") : _T("Right")), dblCcutLengthX, dblCcutLengthY);

	//////////////////////////////////////////////////////////////////////////
	RECT rChipping;
	rChipping.left = pRect->left;
	rChipping.top = (LONG)__max(dptCrossSubHor.y, dptCrossSubVer.y);
	rChipping.right = pRect->right;
	rChipping.bottom = pRect->bottom;

	memcpy(pRect, &rChipping, sizeof(RECT));

	////////////////////////////////////////////////////////////////////////////////////////////////
	//Ccut_Chipping Inspect Add
	CRect crCcut;
	crCcut.left		= (LONG)__min(dptCrossSubVer.x, dptCrossSubHor.x) - 10;
	crCcut.top		= (LONG)__min(dptCrossSubVer.y, dptCrossSubHor.y);
	crCcut.right	= (LONG)__max(dptCrossSubVer.x, dptCrossSubHor.x) + 10;
	crCcut.bottom	= (LONG)__max(dptCrossSubVer.y, dptCrossSubHor.y);


	rrDraw = crCcut;
	rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
	rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

	pImgView->GetLayer(0)->DrawShape(rrDraw, YELLOW, 2);

	//////////////////////////////////////////////////////////////////////////////////////

	//Chipping
	DPOINT dptLineChipping;
	CAlgOevLineGauge lineChipping;

	ProcessLineGauge(
		lineChipping, fMeasureScore, fMeasureAngle, dptLineChipping,
		lNumSamples, lNumValidSamples, &pVctPoints, MeasureLine,
		&pImgInfo, 3.f, false, 0.f, 1.f, 1, 1, 2,
		lEdgeGV, ETransitionChoice_NthFromEnd,
		(float)crCcut.Width() / 2.f, (float)crCcut.Height(),
		90.f, (nCh == CRACK_LEFT ? ETransitionType_Bw : ETransitionType_Wb),
		(float)crCcut.left + (float)crCcut.Width() / 2.f, (float)crCcut.top + (float)crCcut.Height() / 2.f);

	fJudgeScore = 70.f;
	if (fMeasureScore < fJudgeScore)
	{
		CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
		return false;
	}

	CRect rChippingCcut;
	bool IsCrackStart = false;

	rChippingCcut.left = 10000;
	rChippingCcut.right = 0;
	DPOINT	dRotPt;
	BOOL	bCrack;
	long nCntCrkHeight = 0;
	bool bRtnNG = false;
	bool IsCrack = false;

	for (int i = 0; i < crCcut.Height(); i++)
	{
		if ((size_t)i >= pVctPoints.size())
			continue;

		CRect rScanRect(crCcut);

		if (nCh == CRACK_LEFT)
		{
			dRotPt.x = dptLineChipping.x - (crCcut.Height() / 2 - i) / tan((fMeasureAngle) * (PI / 180));
			dRotPt.y = crCcut.top + i;
		}
		else
		{
			dRotPt.x = dptLineChipping.x - (crCcut.Height() / 2 - i) / tan((fMeasureAngle) * (PI / 180));
			dRotPt.y = crCcut.top + i;
		}

		float n_Limit_x = (float)Real2Pixel((nCh == CRACK_LEFT) ? pModel.lChippingSizeCcut_X1 : pModel.lChippingSizeCcut_X2);

		for (size_t k = 0; k < pVctPoints.size(); k++)
		{
			if (fabs(dRotPt.y - pVctPoints.at(k).y) < 1)
			{
				float n_Lenght_X = (float)fabs(dRotPt.x - pVctPoints.at(k).x);
				//pLayerAdministrator->DrawLine(dRotPt.x, dRotPt.y, vctPointChipping.at(k).x, vctPointChipping.at(k).y, 1, LIGHTRED);

				if (n_Lenght_X > n_Limit_x)
				{
					bCrack = true;
					nCntCrkHeight++;

					if (nCh == CRACK_LEFT)
					{
						rChippingCcut.right = (LONG)__max(pVctPoints.at(k).x, rChippingCcut.right);
						rChippingCcut.right = (LONG)__max(dRotPt.x, rChippingCcut.right);

						rChippingCcut.left = (LONG)__min(pVctPoints.at(k).x, rChippingCcut.left);
						rChippingCcut.left = (LONG)__min(dRotPt.x, rChippingCcut.left);
					}

					if (nCh == CRACK_RIGHT)
					{
						rChippingCcut.right = (LONG)__max(pVctPoints.at(k).x, rChippingCcut.right);
						rChippingCcut.right = (LONG)__max(dRotPt.x, rChippingCcut.right);

						rChippingCcut.left = (LONG)__min(pVctPoints.at(k).x, rChippingCcut.left);
						rChippingCcut.left = (LONG)__min(dRotPt.x, rChippingCcut.left);
					}

					rChippingCcut.bottom = (LONG)pVctPoints.at(k).y;


					if (!IsCrackStart)
					{
						IsCrackStart = true;
						rChippingCcut.left = (LONG)dRotPt.x;
						rChippingCcut.top = (LONG)pVctPoints.at(k).y;

						if (nCh == CRACK_LEFT)
							rChippingCcut.right = (LONG)dRotPt.x;

						if (nCh == CRACK_RIGHT)
							rChippingCcut.right = (LONG)dRotPt.x;


						rChippingCcut.bottom = (LONG)pVctPoints.at(k).y;
					}

					if (rChippingCcut.bottom <= pVctPoints.at(k).y + 0.5)
					{
						float nY = (float)Real2Pixel((nCh == CRACK_LEFT) ? pModel.lChippingSizeCcut_Y1 : pModel.lChippingSizeCcut_Y2);
						if (nCntCrkHeight > nY)
						{
							bRtnNG = true;
							IsCrack = false;
						}
					}
				}
				else
				{
					if (nCntCrkHeight > Real2Pixel((nCh == CRACK_LEFT) ? pModel.lChippingSizeCcut_Y1 : pModel.lChippingSizeCcut_Y2))
					{
						if (IsCrackStart)
						{
							bRtnNG = true;
							IsCrack = false;
							IsCrackStart = false;

							float fWidth =  (float)Real2Pixel((nCh == CRACK_LEFT) ? pModel.lChippingSizeCcut_X1 : pModel.lChippingSizeCcut_X2);
							float fHeight = (float)Real2Pixel((nCh == CRACK_LEFT) ? pModel.lChippingSizeCcut_Y1 : pModel.lChippingSizeCcut_Y2);


							if ((abs(rChippingCcut.right - rChippingCcut.left) > fWidth) && (abs(rChippingCcut.bottom - rChippingCcut.top) > fHeight))
							{
								rChippingCcut.top = rChippingCcut.top - 2;
								rChippingCcut.bottom = rChippingCcut.bottom + 2;

								rrDraw = rChippingCcut;
								rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
								rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

								pImgView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);
							}
						}
					}
					else
					{
						nCntCrkHeight = 0;
						IsCrack = false;
						IsCrackStart = false;
					}
				}
			}
		}
	}
	//////////////////////////////////////////////////////////////
	// 240605 Edit 이후 진행

	CRect crCrack;
	if (nCh == CRACK_LEFT)
	{
		crCrack.left	= (LONG)__min(dptCrossSubVer.x, dptCrossSubHor.x);
		crCrack.top		= (LONG)__min(dptCrossSubVer.y, dptCrossSubHor.y);
		crCrack.right	= (LONG)__max(dptCrossSubVer.x, dptCrossSubHor.x);
		crCrack.bottom	= (LONG)__max(dptCrossSubVer.y, dptCrossSubHor.y);
	}
	else
	{
		crCrack.left	= (LONG)__min(dptCrossSubVer.x, dptCrossSubHor.x);
		crCrack.top		= (LONG)__min(dptCrossSubVer.y, dptCrossSubHor.y);
		crCrack.right	= (LONG)__max(dptCrossSubVer.x, dptCrossSubHor.x);
		crCrack.bottom	= (LONG)__max(dptCrossSubVer.y, dptCrossSubHor.y);
	}

	if (crCrack.left < 0) crCrack.left = 0;
	if (crCrack.top < 0) crCrack.top = 0;
	if (crCrack.right > pImgInfo_Check->GetSizeX() - 1) crCrack.right = (LONG)pImgInfo_Check->GetSizeX() - 1;
	if (crCrack.bottom > pImgInfo_Check->GetSizeY() - 1) crCrack.bottom = (LONG)pImgInfo_Check->GetSizeY() - 1;


	rrDraw = crCrack;
	rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
	rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());


	pImgView->GetLayer(0)->DrawShape(rrDraw, LIME, 1);

	CImageInfo ImgTemp(pImgInfo);


	BYTE* pImgData = ImgTemp.GetBuffer();
	int nWidth = (int)ImgTemp.GetSizeX();

	CRgn sRgn;
	std::vector<DPOINT> vctPolygon;

	CRect crRegionPolygon;
	ZeroMemory(&crRegionPolygon, sizeof(crRegionPolygon));

	crRegionPolygon.left = 10000;
	crRegionPolygon.top = 10000;
	crRegionPolygon.right = -10000;
	crRegionPolygon.bottom = -10000;

	if (nCh == CRACK_LEFT)
	{
		DPOINT dptCenterCrack;
		std::vector<DPOINT> vctPointCrack;
		CAlgOevLineGauge lineCrack;

		ProcessLineGauge(
			lineCrack, fMeasureScore, fMeasureAngle, dptCenterCrack,
			lNumSamples, lNumValidSamples, &vctPointCrack, MeasureLine,
			&pImgInfo, 3.f, false, 0.f, 1.f, 0, 3, 2,
			lEdgeGV, ETransitionChoice_NthFromBegin,
			(float)crCcut.Width() / 2.f, (float)crCcut.Height(),
			(nCh == CRACK_LEFT ? -90.f : 90.f), ETransitionType_Bw,
			(float)crCcut.left + (float)crCcut.Width() / 2.f, (float)crCcut.top + (float)crCcut.Height() / 2.f);

		fJudgeScore = 10.f;
		if (fMeasureScore < fJudgeScore)
		{
			//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_CcutTop ] ===== [CH %d] Not Find LeftTop Ccut Outter %d"), pInspectionInfo->GetChannelNo(), nShot);
			//pLayerOperator->DrawRectangle(crCrack, 1, LIGHTRED);
			CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Crack LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
			return false;
		}

		///////////////////////////////////////////////////////////////////////////////
		double dblCcutDistance1, dblCcutDistance2;
		dblCcutDistance1 = abs(pModel.dblCcut_DefectArea_Offset1 / sin((lineCrack.GetMeasuredAngle()) * (PI / 180)));
		dblCcutDistance2 = abs(pModel.dblCcut_DefectArea_Offset2 / sin((lineCrack.GetMeasuredAngle()) * (PI / 180)));

		//////////////////////////////////////////////////////////////////////////
		DPOINT dptCcutMask[7];
		std::vector<DPOINT> vctMaskPoint;

		dptCcutMask[0].x = crCrack.left;
		dptCcutMask[0].y = crCrack.top;
		dptCcutMask[1].x = crCrack.left;
		dptCcutMask[1].y = dptCrossSubVer.y + Real2Pixel(pModel.dblCcut_LeftTop_GrindOffset);
		dptCcutMask[2].x = dptCcutMask[1].x + Real2Pixel(pModel.dblCcut_LeftTop_LeftGrind);
		dptCcutMask[2].y = dptCcutMask[1].y;
		dptCcutMask[3].x = dptCcutMask[2].x;
		dptCcutMask[3].y = dptCrossSubVer.y + Real2Pixel(pModel.dblCcut_LeftTop_GrindOffset) / 2;
		dptCcutMask[4].x = dptCrossSubHor.x + Real2Pixel(pModel.dblCcut_LeftTop_GrindOffset) / 2;
		dptCcutMask[4].y = dptCrossSubHor.y + Real2Pixel(pModel.dblCcut_LeftTop_TopGrind);
		dptCcutMask[5].x = dptCrossSubHor.x + Real2Pixel(pModel.dblCcut_LeftTop_GrindOffset);
		dptCcutMask[5].y = dptCcutMask[4].y;
		dptCcutMask[6].x = dptCcutMask[5].x;
		dptCcutMask[6].y = dptCrossSubHor.y;

		for (int i = 0; i < 7; ++i)
		{
			vctMaskPoint.push_back(dptCcutMask[i]);
		}

		if (vctMaskPoint.size())
		{
			//Cmt.MaskPolyline(&ImgTemp, &vctMaskPoint, 255);

		}
		if (vctMaskPoint.size())
		{
			POINT* pPt = new POINT[vctMaskPoint.size()];
			if (pPt)
			{
				for (size_t i = 0; i < vctMaskPoint.size(); ++i)
					pPt[i] = vctMaskPoint.at(i);

				sRgn.CreatePolygonRgn(pPt, (int)vctMaskPoint.size(), ALTERNATE);

				delete[] pPt;
				pPt = nullptr;
			}
		}
		///////////////////////////////////////////////////////////////////////////////
	}
	else
	{
		bool bCutGrind = false;
		std::vector<DPOINT> vctPointCrack;
		DPOINT dptCenterCrack;
		CAlgOevLineGauge lineCrack;

		ProcessLineGauge(
			lineCrack, fMeasureScore, fMeasureAngle, dptCenterCrack,
			lNumSamples, lNumValidSamples, &vctPointCrack, MeasureLine,
			&pImgInfo, 3.f, false, 0.f, 1.f, 2, 3, 2,
			lEdgeGV, ETransitionChoice_NthFromBegin,
			(float)crCcut.Width() / 2.f, (float)crCcut.Height(),
			(nCh == CRACK_LEFT ? -90.f : 90.f), ETransitionType_Bw,
			(float)crCcut.left + (float)crCcut.Width() / 2.f, (float)crCcut.top + (float)crCcut.Height() / 2.f);

		fJudgeScore = 10.f;
		if (fMeasureScore < fJudgeScore)
		{
			CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Crack LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
			return false;
		}

		///////////////////////////////////////////////////////////////////////////////
		double dblCcutDistance1, dblCcutDistance2;
		dblCcutDistance1 = abs(pModel.dblCcut_DefectArea_Offset1 / sin((lineCrack.GetMeasuredAngle()) * (PI / 180)));
		dblCcutDistance2 = abs(pModel.dblCcut_DefectArea_Offset2 / sin((lineCrack.GetMeasuredAngle()) * (PI / 180)));

		//////////////////////////////////////////////////////////////////////////
		DPOINT dptCcutMask[7];
		std::vector<DPOINT> vctMaskPoint;

		dptCcutMask[0].x = crCrack.right;
		dptCcutMask[0].y = crCrack.top;
		dptCcutMask[1].x = dptCcutMask[0].x;
		dptCcutMask[1].y = dptCcutMask[0].y + Real2Pixel(pModel.dblCcut_RightTop_GrindOffset + 0.500);//dptCrossSubVer.y + pModel.dblCcut_RightTop_GrindOffset/PXL_RESOLUTION;
		dptCcutMask[2].x = dptCcutMask[1].x - Real2Pixel(pModel.dblCcut_RightTop_RightGrind);
		dptCcutMask[2].y = dptCcutMask[1].y;
		dptCcutMask[3].x = dptCcutMask[2].x;
		dptCcutMask[3].y = dptCcutMask[2].y - Real2Pixel(pModel.dblCcut_RightTop_GrindOffset) / 2;
		dptCcutMask[6].x = dptCcutMask[0].x - Real2Pixel(pModel.dblCcut_RightTop_GrindOffset + 0.500);;
		dptCcutMask[6].y = dptCcutMask[0].y;
		dptCcutMask[5].x = dptCcutMask[6].x;
		dptCcutMask[5].y = dptCcutMask[6].y + Real2Pixel(pModel.dblCcut_RightTop_TopGrind);
		dptCcutMask[4].x = dptCcutMask[5].x + Real2Pixel(pModel.dblCcut_RightTop_GrindOffset) / 2;
		dptCcutMask[4].y = dptCcutMask[5].y;

		for (int i = 0; i < 7; ++i)
		{
			vctMaskPoint.push_back(dptCcutMask[i]);
		}

		if (vctMaskPoint.size())
		{
		}

		if (vctMaskPoint.size())
		{
			POINT* pPt = new POINT[vctMaskPoint.size()];
			if (pPt)
			{
				for (size_t i = 0; i < vctMaskPoint.size(); ++i)
					pPt[i] = vctMaskPoint.at(i);

				sRgn.CreatePolygonRgn(pPt, (int)vctMaskPoint.size(), ALTERNATE);

				delete[] pPt;
				pPt = nullptr;
			}
		}
		///////////////////////////////////////////////////////////////////////////////
	}


	CAlgOevImage oev;

	CRect crCrackArea;

	if (nCh == CRACK_LEFT)
	{
		crCrackArea.left = crCrack.left;
		crCrackArea.top = crCrack.top + 1;
		crCrackArea.right = crCrack.right + (LONG)Real2Pixel(pModel.dblCcut_LeftTop_GrindOffset) - 1;
		crCrackArea.bottom = crCrack.bottom + (LONG)Real2Pixel(pModel.dblCcut_LeftTop_GrindOffset) - 1;
	}
	else
	{
		crCrackArea.left = crCrack.left - (LONG)Real2Pixel(pModel.dblCcut_RightTop_GrindOffset) + 1;//dptCrossSubHor.x - pModel.dblCcut_RightTop_GrindOffset/PXL_RESOLUTION;
		crCrackArea.top = crCrack.top + 1;//dptCross.y;
		crCrackArea.right = crCrack.right;//dptCross.x;
		crCrackArea.bottom = crCrack.bottom + (LONG)Real2Pixel(pModel.dblCcut_RightTop_GrindOffset) - 1;//dptCrossSubVer.y + pModel.dblCcut_RightTop_GrindOffset/PXL_RESOLUTION;

		if (crCrackArea.left > crCrackArea.right)
			crCrackArea.left = crCrackArea.right - 250;
	}

	int pGV = 0;

	CAlgOevBlobSingle oevBlobDefect;
	switch (nCh)
	{
	case CRACK_LEFT: oevBlobDefect.SetAbsoluteThreshold(pGV - pModel.lDefectGv1); break;
	case CRACK_RIGHT: oevBlobDefect.SetAbsoluteThreshold(pGV - pModel.lDefectGv2); break;
	}

	oevBlobDefect.SetMode(EGrayscaleSingleThreshold_Absolute);
	oevBlobDefect.SetColorLayer(eBlobColorLayer_Black);

	if (oevBlobDefect.Encode(&ImgTemp, &crCrackArea))
	{
		switch (nCh)
		{
		case CRACK_LEFT:
		{
			oevBlobDefect.AddFilter(EFeature_FeretBoxWidth,  (float)Real2Pixel(pModel.lDefectSizeCcut_X1), ESingleThresholdMode_GreaterEqual);
			oevBlobDefect.AddFilter(EFeature_FeretBoxHeight, (float)Real2Pixel(pModel.lDefectSizeCcut_Y1), ESingleThresholdMode_GreaterEqual);
		}
		break;
		case CRACK_RIGHT:
		{
			oevBlobDefect.AddFilter(EFeature_FeretBoxWidth,  (float)Real2Pixel(pModel.lDefectSizeCcut_X2), ESingleThresholdMode_GreaterEqual);
			oevBlobDefect.AddFilter(EFeature_FeretBoxHeight, (float)Real2Pixel(pModel.lDefectSizeCcut_Y2), ESingleThresholdMode_GreaterEqual);
		}
		break;
		}

		std::vector<RECT> vctDefectBlack;
		vctDefectBlack.clear();
		vctDefectBlack = oevBlobDefect.GetPositionRect();
		CString strNG;
		if (vctDefectBlack.size())
		{
			for (auto iter = vctDefectBlack.begin(); iter != vctDefectBlack.end(); ++iter)
			{
				CRect crDefect(*iter);
				crDefect.top -= 2;
				crDefect.left -= 2;
				crDefect.right += 2;
				crDefect.bottom += 2;


				if (sRgn.PtInRegion(crDefect.left, crDefect.top) || sRgn.PtInRegion(crDefect.right, crDefect.top) || sRgn.PtInRegion(crDefect.left, crDefect.bottom) || sRgn.PtInRegion(crDefect.right, crDefect.bottom))
				{
					//pLayerOperator->DrawRectangle(crDefect, 1, LIGHTRED);
					strNG.Format(_T("<크렉>"));
					//	pLayerOperator->DrawString(crDefect.right, crDefect.top, strNG, LIGHTRED, VISION_LAYER_TRANSPARENCY_COLOR, 20);


						//pProj->SetCrackData(nCh, &crDefect);
				}
				else if (!sRgn.PtInRegion(crDefect.left, crDefect.top) && !sRgn.PtInRegion(crDefect.right, crDefect.top) && !sRgn.PtInRegion(crDefect.left, crDefect.bottom) && !sRgn.PtInRegion(crDefect.right, crDefect.bottom))
				{
					//	pLayerOperator->DrawRectangle(crDefect, 1, BLUE);
					strNG.Format(_T("<이물>"));
					//pLayerOperator->DrawString(crDefect.right, crDefect.top, strNG, BLUE, VISION_LAYER_TRANSPARENCY_COLOR, 20);

					//////////////////////////////////////////////////////////////////////////
					//CKCHOI ADDED 20191024
				//	pProj->SetCrackSubData(nCh, &crDefect);
					//////////////////////////////////////////////////////////////////////////
				}
			}
		}
	}
	return true;
}

bool CInspector_Crack::Find_CcutBtm_Ori(Ravid::Algorithms::CRavidImage * priImgInfo, int nChNum, int nShot, const LPRECT pRect)
{
	CImageViewCustom* pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChNum));
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();
	CImageInfo pImgInfo2;
	CImageInfo* pImgInfo = nullptr;
	CRavidRect<double>rrDraw;
	CRavidPoint<double>rpDraw;
	float fJudgeScore = 0.f;
	float fMeasureScore = 0.f;
	float fMeasureAngle = 0.f;
	unsigned long lNumSamples;
	unsigned long lNumValidSamples;
	SLine MeasureLine;
	bool bPattern = false;
	long lEdgeGV = 0;
	int nStartGap = 350;
	int nThickness = 350;

	AssignRavidImageToSherpaImage(priImgInfo, &pImgInfo2);
	pImgInfo = &pImgInfo2;

	if (!pImgInfo) 
		return false;

	//////////////////////////////////////////////////////////////////////////
	//CKCHOIADDED 20190326

	lEdgeGV = (nChNum == CRACK_LEFT) ? pModel.lEdgeGv1 : pModel.lEdgeGv2;
	//////////////////////////////////////////////////////////////////////////

	//////////////////////////////////////////////////////////////////////////
	//CCut Btm Area
	CString strCcutBtmArea;
	strCcutBtmArea.Format(_T("Ccut Brm Hor = %d"), nShot);
	//pLayerAdministrator->DrawString(rBtmCcutHor.left, rBtmCcutHor.top, strCcutBtmArea, LIGHTVIOLET, BLACK);

	CRect rBtmCcutHor;
	switch (nChNum)
	{
	case CRACK_LEFT:
	{
		rBtmCcutHor.left = pRect->left + nStartGap;
		rBtmCcutHor.bottom = pRect->bottom;
		rBtmCcutHor.top = pRect->bottom - nThickness;
		rBtmCcutHor.right = rBtmCcutHor.left + nThickness;
	}
	break;
	case CRACK_RIGHT:
	{
		rBtmCcutHor.right = pRect->right - nStartGap;
		rBtmCcutHor.left = rBtmCcutHor.right - nThickness;
		rBtmCcutHor.bottom = pRect->bottom;
		rBtmCcutHor.top = pRect->bottom - nThickness;

	}
	break;
	}

	if (rBtmCcutHor.left < 0) rBtmCcutHor.left = 0;
	if (rBtmCcutHor.right < 0) rBtmCcutHor.right = 0;

	rrDraw = rBtmCcutHor;
	rrDraw.top += (double)(nShot * priImgInfo->GetSizeY());
	rrDraw.bottom += (double)(nShot * priImgInfo->GetSizeY());

	pImgView->GetLayer(0)->DrawShape(rrDraw, LIGHTVIOLET, 1);
	//pLayerAdministrator->DrawRectangle(rBtmCcutHor, 1, LIGHTVIOLET);
	//////////////////////////////////////////////////////////////////////////

	
	DPOINT dptCenterHor;
	std::vector<DPOINT> vctPointHor;
	CAlgOevLineGauge lineGaugeHor;

	ProcessLineGauge(
		lineGaugeHor, fMeasureScore, fMeasureAngle, dptCenterHor,
		lNumSamples, lNumValidSamples, &vctPointHor, MeasureLine,
		&pImgInfo2, 2.f, false, 2.f, 1.f, 3, 5, 2,
		lEdgeGV, ETransitionChoice_NthFromBegin,
		30, (float)rBtmCcutHor.Width(), 180.f,
		ETransitionType_Wb, (float)(rBtmCcutHor.left + rBtmCcutHor.Width() / 2), (float)rBtmCcutHor.bottom);

	fJudgeScore = 10.f;
	if (fMeasureScore < fJudgeScore)
	{
		if (fabs(fMeasureAngle) > 165)
		{
			CRect crChipping(rBtmCcutHor);
			crChipping.top -= 100;
			crChipping.left -= 100;
			crChipping.right += 100;
			crChipping.bottom += 100;
			if (crChipping.left < 0)
				crChipping.left = 10;
			if (crChipping.right > pImgInfo->GetSizeX())
				crChipping.right = (LONG)pImgInfo->GetSizeX() - 10;
			if (crChipping.top < 0)
				crChipping.top = 10;

			//pProj->SetChippingData(nChNum, &crChipping);
			//pLayerOperator->DrawRectangle(crChipping, 1, LIGHTRED);
			rrDraw = crChipping;
			rrDraw.top += (double)(nShot * priImgInfo->GetSizeY());
			rrDraw.bottom += (double)(nShot * priImgInfo->GetSizeY());

			pImgView->GetLayer(0)->DrawShape(rrDraw, CORNFLOWERBLUE, 1);
		}
		//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_CcutBtm ] ===== [CH %d] Not Find Btm Hor Edge %d"), pInspectionInfo->GetChannelNo(), nShot);
		CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] LineGauge Score Match Under {%d / %d) Angle (%.1f / %.1f)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore, fabs(fMeasureAngle), 165.f);
		return false;
	}

	if (abs(fMeasureAngle) < 165)
	{
		CRect crChipping(rBtmCcutHor);
		crChipping.top -= 100;
		crChipping.left -= 100;
		crChipping.right += 100;
		crChipping.bottom += 100;
		if (crChipping.left < 0)
			crChipping.left = 10;
		if (crChipping.right > pImgInfo->GetSizeX())
			crChipping.right = (LONG)pImgInfo->GetSizeX() - 10;
		if (crChipping.top < 0)
			crChipping.top = 10;

		//pProj->SetChippingData(nChNum, &crChipping);
		//pLayerOperator->DrawRectangle(crChipping, 1, LIGHTRED);

		rrDraw = crChipping;
		rrDraw.top += (double)(nShot * priImgInfo->GetSizeY());
		rrDraw.bottom += (double)(nShot * priImgInfo->GetSizeY());

		pImgView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);

		//pLayerOperator->DrawString(crChipping.left + 200, crChipping.top, _T("<--Chipping"), LIGHTRED, VISION_LAYER_TRANSPARENCY_COLOR, 20);
	}

	rpDraw = dptCenterHor;
	rpDraw.y += (double)(nShot * priImgInfo->GetSizeY());

	pImgView->GetLayer(0)->DrawShape(rpDraw, LIGHTBLUE, 1);

	for (size_t i = 0; i < vctPointHor.size(); i++)
	{
		//pLayerOperator->DrawCrossLine(vctPointHor.at(i), 2, 2, true, LIGHTBLUE);
	}
	/////////////////////////////////////////////////////////////////////////////


	//Ver
	/////////////////////////////////////////////////////////////////////////////

	CRect rBtmCcutVer;

	switch (nChNum)
	{
	case CRACK_LEFT:
	{
		rBtmCcutVer.left = pRect->left;
		rBtmCcutVer.bottom = pRect->bottom - nStartGap;
		rBtmCcutVer.top = rBtmCcutVer.bottom - nThickness;
		rBtmCcutVer.right = rBtmCcutVer.left + nThickness;
	}
	break;
	case CRACK_RIGHT:
	{
		rBtmCcutVer.right = pRect->right;
		rBtmCcutVer.left = rBtmCcutVer.right - nThickness;
		rBtmCcutVer.bottom = pRect->bottom - nStartGap;
		rBtmCcutVer.top = rBtmCcutVer.bottom - nThickness;
	}
	break;
	}

	if (rBtmCcutVer.left < 0) rBtmCcutVer.left = 0;
	if (rBtmCcutVer.right < 0) rBtmCcutVer.right = 0;

	//////////////////////////////////////////////////////////////////////////
	//CCut Btm Area
	strCcutBtmArea.Format(_T("Ccut Brm Ver = %d"), nShot);
	//////////////////////////////////////////////////////////////////////////

	DPOINT dptCenterVer;
	std::vector<DPOINT> vctPointVer;
	CAlgOevLineGauge lineGaugeVer;

	ProcessLineGauge(
		lineGaugeVer, fMeasureScore, fMeasureAngle, dptCenterVer,
		lNumSamples, lNumValidSamples, &vctPointVer, MeasureLine,
		&pImgInfo2, 2.f, false, 2.f, 1.f, 3, 5, 2,
		lEdgeGV, ETransitionChoice_NthFromBegin,
		30, (float)rBtmCcutHor.Height(), (nChNum == CRACK_LEFT) ? -90.f : 90.f,
		ETransitionType_Wb, (float)rBtmCcutVer.left, (float)(rBtmCcutVer.top + rBtmCcutVer.Height() / 2));

	fJudgeScore = 10.f;
	if (fMeasureScore < fJudgeScore)
	{
		//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_CcutBtm ] ===== [CH %d] Not Find Btm Ver Edge %d"), pInspectionInfo->GetChannelNo(), nShot);
		CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
		return false;
	}

	rpDraw = dptCenterVer;
	rpDraw.y += (double)(nShot * priImgInfo->GetSizeY());

	pImgView->GetLayer(0)->DrawShape(rpDraw, LIGHTBLUE, 1);

	for (size_t i = 0; i < vctPointVer.size(); i++)
	{
		//pLayerOperator->DrawCrossLine(vctPointVer.at(i), 2, 2, true, LIGHTBLUE);
	}
	///////////////////////////////////////////////////////////////////////////////
	DPOINT	dptCnt;
	dptCnt.x = (double)priImgInfo->GetSizeX() / 2.;
	dptCnt.y = (double)priImgInfo->GetSizeY() / 2.;

	DPOINT dptCross;
	GetCrossPointQurd(&dptCross, dptCnt, lineGaugeHor.GetMeasuredCenter(), (-1) * lineGaugeHor.GetMeasuredAngle(), lineGaugeVer.GetMeasuredCenter(), (-1) * lineGaugeVer.GetMeasuredAngle());

	//pLayerOperator->DrawCrossLine(dptCross, 20, 3, true, LIGHTBLUE);

	rpDraw = dptCross;
	rpDraw.y += (double)(nShot * priImgInfo->GetSizeY());

	pImgView->GetLayer(0)->DrawShape(rpDraw, LIGHTBLUE, 1);
	//SubHor
	/////////////////////////////////////////////////////////////////////////////

	CRect rTopCcutSubVer;

	switch (nChNum)
	{
	case CRACK_LEFT:
	{
		rTopCcutSubVer.left		= (LONG)dptCross.x;
		rTopCcutSubVer.top		= (LONG)dptCross.y - 30;
		rTopCcutSubVer.right	= (LONG)dptCross.x + 500;
		rTopCcutSubVer.bottom	= (LONG)dptCross.y;
	}
	break;
	case CRACK_RIGHT:
	{
		rTopCcutSubVer.left		= (LONG)dptCross.x - 500;
		rTopCcutSubVer.top		= (LONG)dptCross.y - 30;
		rTopCcutSubVer.right	= (LONG)dptCross.x;
		rTopCcutSubVer.bottom	= (LONG)dptCross.y;
	}
	break;
	}

	if (rTopCcutSubVer.left < 0) rTopCcutSubVer.left = 0;
	if (rTopCcutSubVer.right < 0) rTopCcutSubVer.right = 0;


	//////////////////////////////////////////////////////////////////////////
	//CCut Btm Area
	strCcutBtmArea.Format(_T("Ccut Brm SubVer = %d"), nShot);
	//pLayerAdministrator->DrawString(rTopCcutSubVer.left, rTopCcutSubVer.top, strCcutBtmArea, LIGHTVIOLET, BLACK);
	//pLayerAdministrator->DrawRectangle(rTopCcutSubVer, 1, LIGHTVIOLET);

	rrDraw = rTopCcutSubVer;
	rrDraw.top += (double)(nShot * priImgInfo->GetSizeY());
	rrDraw.bottom += (double)(nShot * priImgInfo->GetSizeY());

	pImgView->GetLayer(0)->DrawShape(rrDraw, LIGHTVIOLET, 1);

	//////////////////////////////////////////////////////////////////////////
	DPOINT dptCenterSubVer;
	std::vector<DPOINT> vctPointSubVer;
	CAlgOevLineGauge lineGaugeSubVer;
	
	ProcessLineGauge(
		lineGaugeSubVer, fMeasureScore, fMeasureAngle, dptCenterSubVer,
		lNumSamples, lNumValidSamples, &vctPointSubVer, MeasureLine,
		&pImgInfo2, 2.f, false, 2.f, 1.f, 3, 5, 2,
		20, ETransitionChoice_NthFromBegin,
		500, (float)rBtmCcutHor.Height(), (nChNum == CRACK_LEFT) ? -90.f : 90.f,
		ETransitionType_Wb, (float)rTopCcutSubVer.left, (float)(rTopCcutSubVer.top + rTopCcutSubVer.Height() / 2));

	fJudgeScore = 10.f;
	if (fMeasureScore < fJudgeScore)
	{
		//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_CcutBtm ] ===== [CH %d] Not Find Btm SubtVer Edge %d"), pInspectionInfo->GetChannelNo(), nShot);
		CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
		return false;
	}

	rpDraw = dptCenterSubVer;
	rpDraw.y += (double)(nShot * priImgInfo->GetSizeY());
	pImgView->GetLayer(0)->DrawShape(rpDraw, ORANGE, 1);

	for (size_t i = 0; i < vctPointSubVer.size(); i++)
	{
		//pLayerOperator->DrawCrossLine(vctPointSubVer.at(i), 2, 2, true, ORANGE);
	}
	/////////////////////////////////////////////////////////////////////////////


	//SubHor
	/////////////////////////////////////////////////////////////////////////////

	CRect rTopCcutSubtHor;
	switch (nChNum)
	{
	case CRACK_LEFT:
	{
		rTopCcutSubtHor.left	= (LONG)dptCross.x;
		rTopCcutSubtHor.top		= (LONG)dptCross.y - 500;
		rTopCcutSubtHor.right	= (LONG)dptCross.x + 30;
		rTopCcutSubtHor.bottom	= (LONG)dptCross.y;
	}
	break;
	case CRACK_RIGHT:
	{
		rTopCcutSubtHor.right	= (LONG)dptCross.x;
		rTopCcutSubtHor.left	= (LONG)dptCross.x - 30;
		rTopCcutSubtHor.top		= (LONG)dptCross.y - 500;
		rTopCcutSubtHor.bottom	= (LONG)dptCross.y;
	}
	break;
	}

	if (rTopCcutSubtHor.left < 0) rTopCcutSubtHor.left = 0;
	if (rTopCcutSubtHor.right < 0) rTopCcutSubtHor.right = 0;


	//////////////////////////////////////////////////////////////////////////
	//CCut Btm Area
	strCcutBtmArea.Format(_T("Ccut Brm SubHor = %d"), nShot);
	//pLayerAdministrator->DrawString(rTopCcutSubtHor.left, rTopCcutSubtHor.top, strCcutBtmArea, LIGHTVIOLET, BLACK);
	//pLayerAdministrator->DrawRectangle(rTopCcutSubtHor, 1, LIGHTVIOLET);
	//////////////////////////////////////////////////////////////////////////

	DPOINT dptCenterSubHor;
	std::vector<DPOINT> vctPointSubtHor;
	CAlgOevLineGauge lineGaugeSubHor;

	ProcessLineGauge(
		lineGaugeSubHor, fMeasureScore, fMeasureAngle, dptCenterSubHor,
		lNumSamples, lNumValidSamples, &vctPointSubtHor, MeasureLine,
		&pImgInfo2, 2.f, false, 2.f, 1.f, 3, 3, 2,
		20, ETransitionChoice_NthFromBegin,
		500, (float)rBtmCcutHor.Width(), 180.f,
		ETransitionType_Wb, (float)(rTopCcutSubtHor.left + rTopCcutSubtHor.Width() / 2), (float)rTopCcutSubVer.bottom);

	fJudgeScore = 10.f;
	if (fMeasureScore < fJudgeScore)
	{
		//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_CcutBtm ] ===== [CH %d] Not Find Btm SubHor Edge %d"), pInspectionInfo->GetChannelNo(), nShot);
		CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
		return false;
	}

	rpDraw = dptCenterSubHor;
	rpDraw.y += (double)(nShot * priImgInfo->GetSizeY());

	pImgView->GetLayer(0)->DrawShape(rpDraw, LIGHTORANGE, 1);

	for (size_t i = 0; i < vctPointSubtHor.size(); i++)
	{
		//pLayerOperator->DrawCrossLine(vctPointSubtHor.at(i), 2, 2, true, LIGHTORANGE);
	}

	DPOINT dptCrossSubHor;
	GetCrossPointQurd(&dptCrossSubHor, dptCnt, lineGaugeHor.GetMeasuredCenter(), lineGaugeHor.GetMeasuredAngle() * -1, lineGaugeSubVer.GetMeasuredCenter(), lineGaugeSubVer.GetMeasuredAngle() * -1);
	//pLayerOperator->DrawCrossLine(dptCrossSubHor, 20, 3, true, ORANGE);

	rpDraw = dptCrossSubHor;
	rpDraw.y += (double)(nShot * priImgInfo->GetSizeY());

	pImgView->GetLayer(0)->DrawShape(rpDraw, ORANGE, 1);

	CString strCcutData = _T("");
	strCcutData.Format(_T("%.3lf mm"), Pixel2Real(abs(dptCrossSubHor.x - dptCross.x)));
	pImgView->GetLayer(0)->DrawText(rpDraw, strCcutData, LIGHTRED, TRANSPARENCY, 15, true);



	DPOINT dptCrossSubVer;
	GetCrossPointQurd(&dptCrossSubVer, dptCnt, lineGaugeVer.GetMeasuredCenter(), lineGaugeVer.GetMeasuredAngle(), lineGaugeSubHor.GetMeasuredCenter(), lineGaugeSubHor.GetMeasuredAngle() * -1);


	rpDraw = dptCrossSubVer;
	rpDraw.y += (double)(nShot * priImgInfo->GetSizeY());

	pImgView->GetLayer(0)->DrawShape(rpDraw, ORANGE, 1);

	strCcutData.Format(_T("%.3lf mm"), Pixel2Real(abs(dptCrossSubVer.y - dptCross.y)));
	pImgView->GetLayer(0)->DrawText(rpDraw, strCcutData, BLUE, TRANSPARENCY, 15, true);
	//////////////////////////////////////////////////////////////////////////
	double dblCcutLengthX, dblCcutLengthY = 0.f;
	dblCcutLengthX = Pixel2Real(abs(dptCrossSubHor.x - dptCross.x));
	dblCcutLengthY = Pixel2Real(abs(dptCrossSubVer.y - dptCross.y));

	SetCcutLengthX(nChNum, (int)ECrackCamPos::ECrackCamPos_Btm, dblCcutLengthX);
	SetCcutLengthY(nChNum, (int)ECrackCamPos::ECrackCamPos_Btm, dblCcutLengthY);

	CLogManager::Write(0, _T("Btm %s : Ccut X (%.03f), Ccut Y (%.03f)"), (nChNum == CRACK_LEFT ? _T("Left") : _T("Right")), dblCcutLengthX, dblCcutLengthY);

	RECT rChipping;
	rChipping.left = pRect->left;
	rChipping.top = pRect->top;
	rChipping.right = pRect->right;
	rChipping.bottom = (LONG)__min(dptCrossSubHor.y, dptCrossSubVer.y);

	memcpy(pRect, &rChipping, sizeof(RECT));

	////////////////////////////////////////////////////////////////////////////////////////
	//Ccut_Chipping Inspect Add
	CRect crCcut;
	crCcut.left		= (LONG)__min(dptCrossSubVer.x, dptCrossSubHor.x) - 10;
	crCcut.top		= (LONG)__min(dptCrossSubVer.y, dptCrossSubHor.y);
	crCcut.right	= (LONG)__max(dptCrossSubVer.x, dptCrossSubHor.x) + 10;
	crCcut.bottom	= (LONG)__max(dptCrossSubVer.y, dptCrossSubHor.y);

	//pLayerAdministrator->DrawRectangle(crCcut, 1, LIME);

	rrDraw = crCcut;
	rrDraw.top += (double)(nShot * priImgInfo->GetSizeY());
	rrDraw.bottom += (double)(nShot * priImgInfo->GetSizeY());

	pImgView->GetLayer(0)->DrawShape(rrDraw, LIME, 1);


	//Chipping
	DPOINT dptCenter;
	std::vector<DPOINT> vctPointChipping;
	CAlgOevLineGauge lineChipping;

	ProcessLineGauge(
		lineChipping, fMeasureScore, fMeasureAngle, dptCenter,
		lNumSamples, lNumValidSamples, &vctPointChipping, MeasureLine,
		&pImgInfo2, 3.f, false, 0.f, 1.f, 1, 1, 2,
		lEdgeGV, ETransitionChoice_NthFromEnd,
		(float)crCcut.Width() / 2.f, (float)crCcut.Height(), 90.f,
		ETransitionType_Bw, (float)(crCcut.left + crCcut.Width() / 2), (float)(crCcut.top + crCcut.Height() / 2));

	fJudgeScore = 70.f;
	if (fMeasureScore < fJudgeScore)
	{
		//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_CcutBtm ] ===== [CH %d] Not Find Btm Ccut %d"), pInspectionInfo->GetChannelNo(), nShot);
		//pLayerOperator->DrawRectangle(crCcut, 1, LIGHTRED);
		CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
		return false;
	}

	//	pLayerOperator->DrawString( dptCenter.x, dptCenter.y, strtemp, LIME, VISION_LAYER_TRANSPARENCY_COLOR, 300, true);

	CRect rChippingCcut;
	bool IsCrackStart = false;

	rChippingCcut.left = 10000;
	rChippingCcut.right = 0;
	DPOINT	dRotPt;
	BOOL	bCrack;
	long nCntCrkHeight = 0;
	bool bRtnNG = false;
	bool IsCrack = false;


	//DPOINT dptLineChipping = lineChipping.GetMeasuredCenter();
	//double dblAngle = lineChipping.GetMeasuredAngle();

	for (int i = 0; i < crCcut.Height(); i++)
	{
		if ((size_t)i >= vctPointChipping.size())
			continue;

		CRect rScanRect(crCcut);

		//pLayerAdministrator->DrawCrossLine(vctPointChipping.at(i), 2, 3, true, LIME);
		if (nChNum == CRACK_LEFT)
		{
			int nStep = (int)vctPointChipping.size() - i - 1;
			dRotPt.x = dptCenter.x - (crCcut.Height() / 2 - i) / tan((fMeasureAngle) * (PI / 180));
			dRotPt.y = crCcut.top + i;
		}
		else
		{
			int nStep = (int)vctPointChipping.size() - i - 1;
			dRotPt.x = dptCenter.x - (crCcut.Height() / 2 - i) / tan((fMeasureAngle) * (PI / 180));
			dRotPt.y = crCcut.top + i;
		}
		//pLayerAdministrator->DrawLine(dRotPt.x, dRotPt.y, vctPointChipping.at(i).x, vctPointChipping.at(i).y, 1, LIGHTRED);

		//pLayerAdministrator->DrawCrossLine(dRotPt.x, dRotPt.y, 2, 2, true, LIGHTRED);

		float n_Limit_x = (float)Real2Pixel((nChNum == CRACK_LEFT) ? pModel.lChippingSizeCcut_X1 : pModel.lChippingSizeCcut_X2);

		for (size_t k = 0; k < vctPointChipping.size(); k++)
		{
			if (fabs(dRotPt.y - vctPointChipping.at(k).y) < 2)
			{
				float n_Lenght_X = (float)fabs(dRotPt.x - vctPointChipping.at(i).x);
				//pLayerAdministrator->DrawLine(dRotPt.x, dRotPt.y, vctPointChipping.at(k).x, vctPointChipping.at(k).y, 1, LIGHTRED);

				if (n_Lenght_X > /*3*/ n_Limit_x)
				{
					bCrack = true;
					nCntCrkHeight++;

					if (nChNum == CRACK_LEFT)
					{
						rChippingCcut.right = (LONG)__max(vctPointChipping.at(k).x, rChippingCcut.right);
						rChippingCcut.right = (LONG)__max(dRotPt.x, rChippingCcut.right);

						rChippingCcut.left = (LONG)__min(vctPointChipping.at(k).x, rChippingCcut.left);
						rChippingCcut.left = (LONG)__min(dRotPt.x, rChippingCcut.left);
					}

					if (nChNum == CRACK_RIGHT)
					{
						rChippingCcut.right = (LONG)__max(vctPointChipping.at(k).x, rChippingCcut.right);
						rChippingCcut.right = (LONG)__max(dRotPt.x, rChippingCcut.right);

						rChippingCcut.left = (LONG)__min(vctPointChipping.at(k).x, rChippingCcut.left);
						rChippingCcut.left = (LONG)__min(dRotPt.x, rChippingCcut.left);
					}

					rChippingCcut.bottom = (LONG)vctPointChipping.at(k).y;


					if (!IsCrackStart)
					{
						IsCrackStart = true;
						rChippingCcut.left = (LONG)dRotPt.x;
						rChippingCcut.top = (LONG)vctPointChipping.at(k).y;

						if (nChNum == CRACK_LEFT)
							rChippingCcut.right = (LONG)dRotPt.x;

						if (nChNum == CRACK_RIGHT)
							rChippingCcut.right = (LONG)dRotPt.x;


						rChippingCcut.bottom = (LONG)vctPointChipping.at(k).y;
					}

					if (rChippingCcut.bottom <= vctPointChipping.at(k).y + 0.5)
					{
						float nY = (float)Real2Pixel((nChNum == CRACK_LEFT) ? pModel.lChippingSizeCcut_Y1 : pModel.lChippingSizeCcut_Y2);
						if (nCntCrkHeight > nY)
						{
							bRtnNG = true;
							IsCrack = false;
						}
					}
				}
				else
				{
					if (nCntCrkHeight > Real2Pixel((nChNum == CRACK_LEFT) ? pModel.lChippingSizeCcut_Y1 : pModel.lChippingSizeCcut_Y2))
					{
						if (IsCrackStart)
						{
							bRtnNG = true;
							IsCrack = false;
							IsCrackStart = false;

							float fWidth =  (float)Real2Pixel((nChNum == CRACK_LEFT) ? pModel.lChippingSizeCcut_X1 : pModel.lChippingSizeCcut_X2);
							float fHeight = (float)Real2Pixel((nChNum == CRACK_LEFT) ? pModel.lChippingSizeCcut_Y1 : pModel.lChippingSizeCcut_Y2);


							if ((abs(rChippingCcut.right - rChippingCcut.left) > fWidth) && (abs(rChippingCcut.bottom - rChippingCcut.top) > fHeight))
							{
								rChippingCcut.top--;
								rChippingCcut.bottom++;

								//pProj->SetChippingData(nChNum, &rChippingCcut);

								//pLayerOperator->DrawRectangle(rChippingCcut, 1, LIGHTRED);
								//pLayerOperator->DrawString(rChippingCcut.left + 200, rChippingCcut.top, _T("<--Chipping"), LIGHTRED, VISION_LAYER_TRANSPARENCY_COLOR, 20);
							}
						}
					}
					else
					{
						nCntCrkHeight = 0;
						IsCrack = false;
						IsCrackStart = false;
					}
				}
			}
		}
	}

	CRect crCrack;
	if (nChNum == CRACK_LEFT)
	{
		crCrack.left	= (LONG)__min(dptCrossSubVer.x, dptCrossSubHor.x);
		crCrack.top		= (LONG)__min(dptCrossSubVer.y, dptCrossSubHor.y);
		crCrack.right	= (LONG)__max(dptCrossSubVer.x, dptCrossSubHor.x);
		crCrack.bottom	= (LONG)__max(dptCrossSubVer.y, dptCrossSubHor.y);
	}
	else
	{
		crCrack.left	= (LONG)__min(dptCrossSubVer.x, dptCrossSubHor.x);
		crCrack.top		= (LONG)__min(dptCrossSubVer.y, dptCrossSubHor.y);
		crCrack.right	= (LONG)__max(dptCrossSubVer.x, dptCrossSubHor.x);
		crCrack.bottom	= (LONG)__max(dptCrossSubVer.y, dptCrossSubHor.y);
	}

	if (crCrack.left < 0) crCrack.left = 0;
	if (crCrack.top < 0) crCrack.top = 0;
	if (crCrack.right > pImgInfo->GetSizeX() - 1) crCrack.right = (LONG)pImgInfo->GetSizeX() - 1;
	if (crCrack.bottom > pImgInfo->GetSizeY() - 1) crCrack.bottom = (LONG)pImgInfo->GetSizeY() - 1;

	//pLayerOperator->DrawRectangle(crCrack, 1, LIME);


	CImageInfo ImgTemp(pImgInfo);


	BYTE* pImgData = ImgTemp.GetBuffer();
	int nWidth = (int)ImgTemp.GetSizeX();

	CRgn sRgn;
	std::vector<DPOINT> vctPolygon;
	//DPOINT dptPolygunTemp;

	CRect crRegionPolygon;
	ZeroMemory(&crRegionPolygon, sizeof(crRegionPolygon));

	crRegionPolygon.left = 10000;
	crRegionPolygon.top = 10000;
	crRegionPolygon.right = -10000;
	crRegionPolygon.bottom = -10000;

	if (nChNum == CRACK_LEFT)
	{
		DPOINT dptCenterCrack;
		std::vector<DPOINT> vctPointCrack;
		CAlgOevLineGauge lineCrack;

		ProcessLineGauge(
			lineCrack, fMeasureScore, fMeasureAngle, dptCenterCrack,
			lNumSamples, lNumValidSamples, &vctPointCrack, MeasureLine,
			&pImgInfo2, 3.f, false, 0.f, 1.f, 2, 3, 2,
			20, ETransitionChoice_NthFromBegin,
			(float)crCcut.Width() / 2.f, (float)crCcut.Height(), (nChNum == CRACK_LEFT ? -90.f : 90.f),
			ETransitionType_Wb, (float)(crCcut.left + crCcut.Width() / 2), (float)(crCcut.top + crCcut.Height() / 2));

		fJudgeScore = 10.f;
		if (fMeasureScore < fJudgeScore)
		{
			//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_CcutBtm ] ===== [CH %d] Not Find Btm Ccut %d"), pInspectionInfo->GetChannelNo(), nShot);
			//pLayerOperator->DrawRectangle(crCrack, 1, LIGHTRED);
			CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Crack LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
			return false;
		}

		///////////////////////////////////////////////////////////////////////////////
		double dblCcutDistance1, dblCcutDistance2;
		dblCcutDistance1 = abs(pModel.dblCcut_DefectArea_Offset1 / sin((lineCrack.GetMeasuredAngle()) * (PI / 180)));
		dblCcutDistance2 = abs(pModel.dblCcut_DefectArea_Offset2 / sin((lineCrack.GetMeasuredAngle()) * (PI / 180)));

		//////////////////////////////////////////////////////////////////////////
		DPOINT dptCcutMask[7];
		std::vector<DPOINT> vctMaskPoint;

		dptCcutMask[0] = dptCross;
		dptCcutMask[1].x = dptCross.x;
		dptCcutMask[1].y = dptCrossSubVer.y - Real2Pixel(pModel.dblCcut_LeftBtm_GrindOffset);
		dptCcutMask[2].x = dptCcutMask[1].x + Real2Pixel(pModel.dblCcut_LeftBtm_LeftGrind);
		dptCcutMask[2].y = dptCcutMask[1].y;
		dptCcutMask[3].x = dptCcutMask[2].x;
		dptCcutMask[3].y = dptCrossSubVer.y - Real2Pixel(pModel.dblCcut_LeftBtm_GrindOffset) / 2;
		dptCcutMask[4].x = dptCrossSubHor.x + Real2Pixel(pModel.dblCcut_LeftBtm_GrindOffset) / 2;
		dptCcutMask[4].y = dptCrossSubHor.y - Real2Pixel(pModel.dblCcut_LeftBtm_BtmGrind);
		dptCcutMask[5].x = dptCrossSubHor.x + Real2Pixel(pModel.dblCcut_LeftBtm_GrindOffset);
		dptCcutMask[5].y = dptCcutMask[4].y;
		dptCcutMask[6].x = dptCcutMask[5].x;
		dptCcutMask[6].y = dptCrossSubHor.y;

		for (int i = 0; i < 7; ++i)
		{
			//pLayerOperator->DrawCrossLine(dptCcutMask[i], 6, 3, true, LIGHTRED);
			vctMaskPoint.push_back(dptCcutMask[i]);
		}

		//CAlgMvtMask Cmt;
		//CAlgCvImage cvImage;
		if (vctMaskPoint.size())
		{
			//Cmt.MaskPolyline(&ImgTemp, &vctMaskPoint, 255);
			//cvImage.SaveImage(&ImgTemp, _T("C:\\Test.bmp"));
		}


		//pLayerOperator->DrawPolyline(&vctMaskPoint, 3, BLUE, true);

		if (vctMaskPoint.size())
		{
			POINT* pPt = new POINT[vctMaskPoint.size()];
			if (pPt)
			{
				for (size_t i = 0; i < vctMaskPoint.size(); ++i)
					pPt[i] = vctMaskPoint.at(i);

				sRgn.CreatePolygonRgn(pPt, (int)vctMaskPoint.size(), ALTERNATE);

				delete[] pPt;
				pPt = nullptr;
			}
		}
		///////////////////////////////////////////////////////////////////////////////
	}
	else
	{
		bool bCutGrind = false;
		DPOINT dptCenterCrack;
		std::vector<DPOINT> vctPointCrack;
		CAlgOevLineGauge lineCrack;

		ProcessLineGauge(
			lineCrack, fMeasureScore, fMeasureAngle, dptCenterCrack,
			lNumSamples, lNumValidSamples, &vctPointCrack, MeasureLine,
			&pImgInfo2, 2.f, false, 1.f, 1.f, 3, 3, 2,
			20, ETransitionChoice_NthFromBegin,
			(float)crCcut.Width() / 2.f, (float)crCcut.Height(), (nChNum == CRACK_LEFT ? -90.f : 90.f),
			ETransitionType_Wb, (float)(crCcut.left + crCcut.Width() / 2), (float)(crCcut.top + crCcut.Height() / 2));

		fJudgeScore = 10.f;
		if (fMeasureScore < fJudgeScore)
		{
			//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_CcutBtm ] ===== [CH %d] Not Find Btm Ccut %d"), pInspectionInfo->GetChannelNo(), nShot);
			//pLayerOperator->DrawRectangle(crCrack, 1, LIGHTRED);
			CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Crack LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);
			return false;
		}

		///////////////////////////////////////////////////////////////////////////////
		double dblCcutDistance1, dblCcutDistance2;
		dblCcutDistance1 = abs(pModel.dblCcut_DefectArea_Offset1 / sin((lineCrack.GetMeasuredAngle()) * (PI / 180)));
		dblCcutDistance2 = abs(pModel.dblCcut_DefectArea_Offset2 / sin((lineCrack.GetMeasuredAngle()) * (PI / 180)));

		//////////////////////////////////////////////////////////////////////////
		//////////////////////////////////////////////////////////////////////////
		DPOINT dptCcutMask[7];
		std::vector<DPOINT> vctMaskPoint;

		dptCcutMask[0] = (POINT)dptCross;
		dptCcutMask[1].x = (int)dptCross.x;
		dptCcutMask[1].y = (int)(dptCrossSubVer.y - Real2Pixel(pModel.dblCcut_RightBtm_GrindOffset));
		dptCcutMask[2].x = (int)(dptCcutMask[1].x - Real2Pixel(pModel.dblCcut_RightBtm_RightGrind));
		dptCcutMask[2].y = (int)dptCcutMask[1].y;
		dptCcutMask[3].x = (int)dptCcutMask[2].x;
		dptCcutMask[3].y = (int)(dptCrossSubVer.y - Real2Pixel(pModel.dblCcut_RightBtm_GrindOffset) / 2);
		dptCcutMask[4].x = (int)(dptCrossSubHor.x - Real2Pixel(pModel.dblCcut_RightBtm_GrindOffset) / 2);
		dptCcutMask[4].y = (int)(dptCrossSubHor.y - Real2Pixel(pModel.dblCcut_RightBtm_BtmGrind));
		dptCcutMask[5].x = (int)(dptCrossSubHor.x - Real2Pixel(pModel.dblCcut_RightBtm_GrindOffset));
		dptCcutMask[5].y = (int)dptCcutMask[4].y;
		dptCcutMask[6].x = (int)dptCcutMask[5].x;
		dptCcutMask[6].y = (int)dptCrossSubHor.y;

		for (int i = 0; i < 7; ++i)
		{
			//pLayerOperator->DrawCrossLine(dptCcutMask[i], 6, 3, true, LIGHTRED);
			vctMaskPoint.push_back(dptCcutMask[i]);
		}

		//CAlgMvtMask Cmt;
		//CAlgCvImage cvImage;
		if (vctMaskPoint.size())
		{
			//Cmt.MaskPolyline(&ImgTemp, &vctMaskPoint, 255);
			//cvImage.SaveImage(&ImgTemp, _T("C:\\Test.bmp"));
		}

		//pLayerOperator->DrawPolyline(&vctMaskPoint, 3, BLUE, true);

		if (vctMaskPoint.size())
		{
			POINT* pPt = new POINT[vctMaskPoint.size()];
			if (pPt)
			{
				for (size_t i = 0; i < vctMaskPoint.size(); ++i)
					pPt[i] = vctMaskPoint.at(i);

				sRgn.CreatePolygonRgn(pPt, (int)vctMaskPoint.size(), ALTERNATE);

				delete[] pPt;
				pPt = nullptr;
			}
		}
		///////////////////////////////////////////////////////////////////////////////
	}

	//CAlgMvtImage aMvt;
	CAlgOevImage oev;

	CRect crCrackArea;

	if (nChNum == CRACK_LEFT)
	{
		crCrackArea.left = crCrack.left + 1;
		crCrackArea.top = crCrack.top - (LONG)Real2Pixel(pModel.dblCcut_LeftBtm_GrindOffset) + 1;
		crCrackArea.right = crCrack.right + (LONG)Real2Pixel(pModel.dblCcut_LeftBtm_GrindOffset) - 1;
		crCrackArea.bottom = crCrack.bottom - 1;
	}
	else
	{
		crCrackArea.left = crCrack.left - (LONG)Real2Pixel(pModel.dblCcut_RightBtm_GrindOffset) + 1;
		crCrackArea.top = crCrack.top - (LONG)Real2Pixel(pModel.dblCcut_RightBtm_GrindOffset) + 1;
		crCrackArea.right = crCrack.right - 1;
		crCrackArea.bottom = crCrack.bottom - 1;
	}

	//pLayerOperator->DrawRectangle(crCrackArea, 2, YELLOW);

	int pGV = 0;
	//pGV = aMvt.GetAverageGVConstSkip(&ImgTemp, crCrackArea, 250, true);

	CAlgOevBlobSingle oevBlobDefect;
	switch (nChNum)
	{
	case CRACK_LEFT: oevBlobDefect.SetAbsoluteThreshold(pGV - pModel.lDefectGv1); break;
	case CRACK_RIGHT: oevBlobDefect.SetAbsoluteThreshold(pGV - pModel.lDefectGv2); break;
	}

	oevBlobDefect.SetMode(EGrayscaleSingleThreshold_Absolute);
	oevBlobDefect.SetColorLayer(eBlobColorLayer_Black);

	if (oevBlobDefect.Encode(&ImgTemp, &crCrackArea))
	{
		switch (nChNum)
		{
		case CRACK_LEFT:
		{
			oevBlobDefect.AddFilter(EFeature_FeretBoxWidth,  (float)Real2Pixel(pModel.lDefectSizeCcut_X1), ESingleThresholdMode_GreaterEqual);
			oevBlobDefect.AddFilter(EFeature_FeretBoxHeight, (float)Real2Pixel(pModel.lDefectSizeCcut_Y1), ESingleThresholdMode_GreaterEqual);

		}
		break;
		case CRACK_RIGHT:
		{
			oevBlobDefect.AddFilter(EFeature_FeretBoxWidth,  (float)Real2Pixel(pModel.lDefectSizeCcut_X2), ESingleThresholdMode_GreaterEqual);
			oevBlobDefect.AddFilter(EFeature_FeretBoxHeight, (float)Real2Pixel(pModel.lDefectSizeCcut_Y2), ESingleThresholdMode_GreaterEqual);
		}
		break;
		}

		std::vector<RECT> vctDefectBlack;
		vctDefectBlack.clear();
		vctDefectBlack = oevBlobDefect.GetPositionRect();
		CString strNG;

		for (auto iter = vctDefectBlack.begin(); iter != vctDefectBlack.end(); ++iter)
		{
			CRect crDefect(*iter);
			crDefect.top -= 2;
			crDefect.left -= 2;
			crDefect.right += 2;
			crDefect.bottom += 2;

			if (sRgn.PtInRegion(crDefect.left, crDefect.top) || sRgn.PtInRegion(crDefect.right, crDefect.top) || sRgn.PtInRegion(crDefect.left, crDefect.bottom) || sRgn.PtInRegion(crDefect.right, crDefect.bottom))
			{
				//pLayerOperator->DrawRectangle(crDefect, 1, LIGHTRED);

				strNG.Format(_T("<크렉>"));
				//pLayerOperator->DrawString(crDefect.right, crDefect.top, strNG, LIGHTRED, VISION_LAYER_TRANSPARENCY_COLOR, 20);

				//Set
				//m_vctDefectCrack.push_back(crDefect);
				//pProj->SetCrackData(nChNum, &crDefect);
			}
			else if (!sRgn.PtInRegion(crDefect.left, crDefect.top) && !sRgn.PtInRegion(crDefect.right, crDefect.top) && !sRgn.PtInRegion(crDefect.left, crDefect.bottom) && !sRgn.PtInRegion(crDefect.right, crDefect.bottom))
			{
				//pLayerOperator->DrawRectangle(crDefect, 1, BLUE);
				strNG.Format(_T("<이물>"));
				//pLayerOperator->DrawString(crDefect.right, crDefect.top, strNG, BLUE, VISION_LAYER_TRANSPARENCY_COLOR, 20);

				//////////////////////////////////////////////////////////////////////////
				//CKCHOI ADDED 20191024
				//pProj->SetCrackSubData(nChNum, &crDefect);
				//////////////////////////////////////////////////////////////////////////
			}
		}
	}



	return true;
}

bool CInspector_Crack::Find_Chipping_Ori(Ravid::Algorithms::CRavidImage * priImgInfo, int nChNum, int nShot, LPRECT pRect)
{
	CImageViewCustom* pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChNum));
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();
	CImageInfo pImgInfo2;
	CImageInfo* pImgInfo = nullptr;
	CRavidRect<double>rrDraw;
	CRavidPoint<double>rpDraw;
	CRect crInspect(pRect);
	RECT* pChippingRect = nullptr;
	bool bPattern = false;
	long lEdgeGV = 0;
	int nBlock = 0;
	double dblChippingSizeX = 0., dblChippingSizeY = 0.;
	int lWidth = 0, lHeight = 0, nDevision_X = 0, nDevision_Y = 0;
	float fJudgeScore = 0.f;
	float fMeasureScore = 0.f;
	float fMeasureAngle = 0.f;
	unsigned long lNumSamples;
	unsigned long lNumValidSamples;
	SLine MeasureLine;


	AssignRavidImageToSherpaImage(priImgInfo, &pImgInfo2);
	pImgInfo = &pImgInfo2;
	if (!pImgInfo) return false;

	//////////////////////////////////////////////////////////////////////////
	//CKCHOIADDED 20190326
	lEdgeGV = (nChNum == CRACK_LEFT) ? pModel.lEdgeGv1 : pModel.lEdgeGv2;
	nBlock = pModel.lBlockSize;

	if (nChNum == CRACK_LEFT)
	{
		dblChippingSizeX = Real2Pixel(pModel.lChippingSize_X1);
		dblChippingSizeY = Real2Pixel(pModel.lChippingSize_Y1);
	}
	else
	{
		dblChippingSizeX = Real2Pixel(pModel.lChippingSize_X2);
		dblChippingSizeY = Real2Pixel(pModel.lChippingSize_Y2);
	}
	//////////////////////////////////////////////////////////////////////////

	lWidth = crInspect.Width();
	lHeight = crInspect.Height();
	nDevision_X = lWidth / (nBlock - pModel.lOverlap) + 1;
	nDevision_Y = lHeight / (nBlock - pModel.lOverlap) + 1;

	pChippingRect = new RECT[nDevision_Y];
	memset(pChippingRect, 0x00, sizeof(RECT) * nDevision_Y);

	for (int Dev_y = 0; Dev_y < nDevision_Y; Dev_y++)
	{
		switch (nChNum)
		{
		case CRACK_LEFT:
		{
			pChippingRect[Dev_y].left = crInspect.left - 50;
			pChippingRect[Dev_y].right = crInspect.left + 50;
		}
		break;
		case CRACK_RIGHT:
		{
			pChippingRect[Dev_y].left = crInspect.right - 50;
			pChippingRect[Dev_y].right = crInspect.right + 50;
		}
		break;
		}

		if (Dev_y == nDevision_Y - 1)
		{
			if (nShot == theApp.GetEvtMain()->LineCam[(ELineCamSel)nChNum]->GetTotalShotCount() - 1)
			{
				pChippingRect[Dev_y].bottom = crInspect.bottom - (LONG)Real2Pixel(pModel.lInspect_Offset_BtmY1);
				pChippingRect[Dev_y].top = crInspect.bottom - ((LONG)Real2Pixel(pModel.lInspect_Offset_BtmY1) + nBlock);
			}
			else
			{
				pChippingRect[Dev_y].bottom = crInspect.bottom;
				pChippingRect[Dev_y].top = crInspect.bottom - nBlock;
			}
		}
		else
		{
			pChippingRect[Dev_y].top = crInspect.top + (nBlock * Dev_y) - (pModel.lOverlap * Dev_y);
			pChippingRect[Dev_y].bottom = pChippingRect[Dev_y].top + nBlock;
		}

		if (pChippingRect[Dev_y].top < crInspect.top)
		{
			pChippingRect[Dev_y].top = crInspect.top;
		}

		if (pChippingRect[Dev_y].bottom > crInspect.bottom)
		{
			pChippingRect[Dev_y].bottom = crInspect.bottom;
		}

		rrDraw = pChippingRect[Dev_y];
		rrDraw.top += (double)(nShot * priImgInfo->GetSizeY());
		rrDraw.bottom += (double)(nShot * priImgInfo->GetSizeY());
		pImgView->GetLayer(0)->DrawShape(rrDraw, YELLOW, 1);
	}

	for (int Dev_y = 0; Dev_y < nDevision_Y; Dev_y++)
	{
		int nSampling = 1;
		DPOINT dptCenter;
		std::vector<DPOINT> vctPointChipping;
		CAlgOevLineGauge lineChipping;

		ProcessLineGauge(
			lineChipping, fMeasureScore, fMeasureAngle, dptCenter,
			lNumSamples, lNumValidSamples, &vctPointChipping, MeasureLine,
			&pImgInfo2, 2.f, false, 2.f, (float)nSampling, 1, 10, 2,
			lEdgeGV, ETransitionChoice_NthFromBegin,
			200.f, (float)(pChippingRect[Dev_y].bottom - pChippingRect[Dev_y].top), (nChNum == CRACK_LEFT ? -90.f : 90.f),
			ETransitionType_Wb, 
			(float)(pChippingRect[Dev_y].left + (pChippingRect[Dev_y].right - pChippingRect[Dev_y].left) / 2),
			(float)(pChippingRect[Dev_y].top + (pChippingRect[Dev_y].bottom - pChippingRect[Dev_y].top) / 2));

		fJudgeScore = 30.f;
		if (fMeasureScore < 30)
		{

			//pLayerOperator->DrawString(pChippingRect[Dev_y].left, pChippingRect[Dev_y].top, _T("<--Chipping"), LIGHTRED, VISION_LAYER_TRANSPARENCY_COLOR, 20);

			//rrDraw = pChippingRect[Dev_y];
			//rrDraw.top += (double)(nShot * priImgInfo->GetSizeY());
			//rrDraw.bottom += (double)(nShot * priImgInfo->GetSizeY());
			//pImgView->GetLayer(0)->DrawShape(rrDraw,LIGHTRED,1);
			//pImgView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.left,rrDraw.top),_T("<--Chipping"), LIGHTRED,TRANSPARENCY, 20);

			//20160215 seo
			//Set

			//pProj->SetChippingData(nChNum, &CRect(pChippingRect[Dev_y]));
			//CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] LineGauge Score Match Under {%d / %d), Shot %d, Div (%d, %d) "), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore, nShot, Dev_y, nDevision_Y);

			continue;

		}

		CRect rChipping;
		bool IsCrackStart = false;

		rChipping.left = 10000;
		rChipping.right = 0;
		DPOINT	dRotPt;
		BOOL	bCrack;
		long nCntCrkHeight = 0;
		bool bRtnNG = false;
		bool IsCrack = false;

		DPOINT dptLineChipping = lineChipping.GetMeasuredCenter();
		double dblAngle = lineChipping.GetMeasuredAngle();

		if (nChNum == CRACK_LEFT)
		{
			if (dblAngle > 89.0 && dblAngle < 89.80) //89.65 //-89.81, -89.92
				dblAngle = 89.922222222;

			if (dblAngle < -89.50 && dblAngle > -89.0)
				dblAngle = -89.922222222;
		}


		for (size_t i = 0; i < vctPointChipping.size(); i++)
		{
			if (vctPointChipping.at(i).y == 0) continue;

			if (nChNum == CRACK_LEFT)
				dRotPt.x = dptLineChipping.x - sin((dblAngle - 90) * (PI / 180)) * (dptLineChipping.y - vctPointChipping.at(i).y);
			else
				dRotPt.x = dptLineChipping.x - sin((dblAngle + 90) * (PI / 180)) * (dptLineChipping.y - vctPointChipping.at(i).y);

			rChipping.left =  (LONG)__min(vctPointChipping.at(i).x, rChipping.left);
			rChipping.right = (LONG)__max(vctPointChipping.at(i).x, rChipping.right);

			float fff = (float)vctPointChipping.at(i).x;
			if (fabs(dRotPt.x - vctPointChipping.at(i).x) > (dblChippingSizeX))
			{
				bCrack = true;
				nCntCrkHeight += nSampling;

				if (!IsCrackStart)
				{
					IsCrackStart = true;
					rChipping.top		= (LONG)vctPointChipping.at(i).y;
					rChipping.bottom	= (LONG)vctPointChipping.at(i).y;
				}

				rChipping.bottom = (LONG)vctPointChipping.at(i).y;

				if (pChippingRect[Dev_y].bottom <= vctPointChipping.at(i).y + 0.5)
				{
					if (nCntCrkHeight > dblChippingSizeY)
					{
						nCntCrkHeight = 0;
						bRtnNG = true;
						IsCrack = false;
						IsCrackStart = false;

						float fWidth =  (float)dblChippingSizeX;
						float fHeight = (float)dblChippingSizeY;


						if ((abs(rChipping.right - rChipping.left) > fWidth) && (abs(rChipping.bottom - rChipping.top) > fHeight))
						{
							rrDraw = rChipping;
							rrDraw.top += (double)(nShot * priImgInfo->GetSizeY());
							rrDraw.bottom += (double)(nShot * priImgInfo->GetSizeY());
							pImgView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);

							//pLayerOperator->DrawString(rChipping.left + 200, rChipping.top, _T("<--Chipping"), LIGHTRED, VISION_LAYER_TRANSPARENCY_COLOR, 20);
							pImgView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.left, rrDraw.top), _T("<--Chipping"), LIGHTRED, TRANSPARENCY, 10);
						}
					}
				}
			}
			else
			{
				if (nCntCrkHeight > dblChippingSizeY)
				{
					if (IsCrackStart)
					{
						nCntCrkHeight = 0;
						bRtnNG = true;
						IsCrack = false;
						IsCrackStart = false;

						float fWidth =  (float)dblChippingSizeX;
						float fHeight = (float)dblChippingSizeY;


						if ((abs(rChipping.right - rChipping.left) > fWidth) && (abs(rChipping.bottom - rChipping.top) > fHeight))
						{
							rrDraw = rChipping;
							rrDraw.top += (double)(nShot * priImgInfo->GetSizeY());
							rrDraw.bottom += (double)(nShot * priImgInfo->GetSizeY());
							pImgView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);
							pImgView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.left, rrDraw.top), _T("<--Chipping"), LIGHTRED, TRANSPARENCY, 10);
						}
					}
				}
				else
				{
					nCntCrkHeight = 0;
					IsCrack = false;
					IsCrackStart = false;
				}
			}
		}
	}

	if (pChippingRect != nullptr)
	{
		delete pChippingRect;
		pChippingRect = nullptr;
	}

	return true;
}

//Org
bool CInspector_Crack::Find_Crack3(
	Ravid::Algorithms::CRavidImage * pImgInfoData, int nChNum, int nShot,
	CRavidQuadrangle<double>* pRect)
{
	//Test View.....나중에 지우기
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();
	CImageViewCustom* pView = nullptr;
	CRavidRect<double>rrDraw;
	CRavidPoint<double>rpDraw;
	CImageInfo ImgTemp;;
	CRavidImage rlmgTemp;
	CRavidImage rlMask;
	CRect crInspect;
	CRavidRect<double>rrTestREct;
	RECT* pCrackRect = nullptr;
	int nBlock = 0,	lWidth = 0,	lHeight = 0, nDevision_X = 0, nDevision_Y = 0;
	float fJudgeScore = 0.f;
	float fMeasureScore = 0.f;
	float fMeasureAngle = 0.f;
	unsigned long lNumSamples;
	unsigned long lNumValidSamples;
	SLine MeasureLine;

	pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChNum));
	if (!pView)
		return false;

	//Start-----------------------------------------------

	rlmgTemp.Copy(pImgInfoData);
	AssignRavidImageToSherpaImage(pImgInfoData, &ImgTemp);

	nBlock = pModel.lBlockSize;

	rrTestREct = pRect;
	crInspect = rrTestREct;
	if (nShot == 0)
	{
		if (nChNum == CRACK_LEFT)
		{
			crInspect.top = crInspect.top + (long)Real2Pixel(pModel.lInspect_Offset_TopY1);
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

	lWidth  = crInspect.Width();
	lHeight = crInspect.Height();

	nDevision_X = lWidth / (nBlock - pModel.lOverlap) + 1;
	nDevision_Y = lHeight / (nBlock - pModel.lOverlap);

	if (lHeight <= nBlock)
		nDevision_Y = lHeight / (nBlock - pModel.lOverlap) + 1;


	pCrackRect = new RECT[nDevision_Y];
	memset(pCrackRect, 0x00, sizeof(RECT)*nDevision_Y);

	for (int Dev_y = 0; Dev_y < nDevision_Y; Dev_y++)
	{
		switch (nChNum)
		{
		case CRACK_LEFT:
		{
			pCrackRect[Dev_y].left = crInspect.left;
			pCrackRect[Dev_y].right = crInspect.left + 20;
		}
		break;
		case CRACK_RIGHT:
		{
			pCrackRect[Dev_y].left = crInspect.right - 20;
			pCrackRect[Dev_y].right = crInspect.right;
		}
		break;
		}

		if (Dev_y == nDevision_Y - 1)
		{
			pCrackRect[Dev_y].bottom = crInspect.bottom;
			pCrackRect[Dev_y].top = crInspect.bottom - nBlock;
		}
		else
		{
			if (Dev_y == 0)
			{
				pCrackRect[Dev_y].top = crInspect.top + (nBlock * Dev_y) - (pModel.lOverlap * Dev_y);
				pCrackRect[Dev_y].bottom = pCrackRect[Dev_y].top + nBlock;
			}
			else
			{
				pCrackRect[Dev_y].top = crInspect.top + (nBlock * Dev_y) - (pModel.lOverlap * Dev_y);
				pCrackRect[Dev_y].bottom = pCrackRect[Dev_y].top + nBlock;
			}

		}

		if (pCrackRect[Dev_y].top < crInspect.top)
		{
			pCrackRect[Dev_y].top = crInspect.top;
		}

		if (pCrackRect[Dev_y].bottom > crInspect.bottom)
		{
			pCrackRect[Dev_y].bottom = crInspect.bottom;
		}

		if (Dev_y == nDevision_Y - 1)
		{
			//pLayerOperator->DrawRectangle(pCrackRect[Dev_y], 1, YELLOW);
		}
	}


	CRect rAlign;
	rAlign.left = 0;
	rAlign.top = 0;
	rAlign.right = (int)rlmgTemp.GetSizeX();
	rAlign.bottom = (int)rlmgTemp.GetSizeY();

	for (int Dev_y = 0; Dev_y < nDevision_Y; Dev_y++)
	{
		DPOINT dptCenter;
		std::vector<DPOINT> vctPointCrack;
		CAlgOevLineGauge lineCrack;
		ProcessLineGauge(
			lineCrack, fMeasureScore, fMeasureAngle, dptCenter,
			lNumSamples, lNumValidSamples, &vctPointCrack, MeasureLine,
			&ImgTemp, 3.f, false, 1.8f, (float)10, 2, 3, 2,
			(nChNum == CRACK_LEFT) ? pModel.lEdgeGv1 : pModel.lEdgeGv2, ETransitionChoice_LargestAmplitude,
			100.f, (float)(pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top), (nChNum == CRACK_LEFT ? -90.f : 90.f),
			ETransitionType_Bw,
			(float)pCrackRect[Dev_y].left, (float)(pCrackRect[Dev_y].top + (pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top) / 2));

		fJudgeScore = 30.f;
		if (fMeasureScore < fJudgeScore)
		{
			if (pCrackRect != nullptr)
			{
				delete pCrackRect;
				pCrackRect = nullptr;
			}
			CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Run Crack LineGauge Score Match Under {%d / %d)"), _T(__FUNCTION__), __LINE__, fMeasureScore, fJudgeScore);

			return false;
		}

		if (dptCenter.x > 2000.)
		{
			if (pCrackRect != nullptr)
			{
				delete pCrackRect;
				pCrackRect = nullptr;
			}
			CLogManager::Write(0, _T("[Fn: %s] [Ln: %d] Run Crack Center Point X Over {%.f / %.f)"), _T(__FUNCTION__), __LINE__, dptCenter.x, 2000.);
			return false;

		}


		rpDraw = dptCenter;
		rpDraw.y += (double)(nShot * pImgInfoData->GetSizeY());
		pView->GetLayer(0)->DrawShape(rpDraw.MakeCrossHair(10, true), LIME, 3);
		//pLayerOperator->DrawCrossLine(dptCenter, 50, 3, true, LIME);
		GetCrackData(nChNum)->dblCrackPos[GetCrackData(nChNum)->lCrackCurveStep] = dptCenter.x;

		long lStep = GetCrackData(nChNum)->lCrackCurveStep;

		//CLogManager::Write(0, _T("[Insp_crack] [Ln : %d] Step : %d, Value : %.03f #########################################"),	__LINE__, lStep, dptCenter.x);
		//DBGPRINT(_T("[Insp_crack] [Ln : %d] Step : %d, Value : %.03f ######################################### \r\n"), __LINE__, lStep, dptCenter.x);
		GetCrackData(nChNum)->lCrackCurveStep++;

		CString strPos;

		//strPos.Format(_T("%d"), GetCrackData(nChannel)->m_lCrackCurveStep);

		//pView->GetLayer(0)->DrawText(rpDraw,strPos,BLUE,TRANSPARENCY,20);
		//pLayerAdministrator->DrawString(dptCenter.x, dptCenter.y, strPos, BLUE, VISION_LAYER_TRANSPARENCY_COLOR, 20);

		RECT rCrack;
		bool IsCrackStart = false;

		long nCntCrkHeight = 0;
		bool bRtnNG = false;
		bool IsCrack = false;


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

		rrDraw = rCrack;
		rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
		rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());

		//검사 영역 지정
		pView->GetLayer(0)->DrawShape(rrDraw, ORANGE, 1);

		if (nShot == theApp.GetEvtMain()->LineCam[(ELineCamSel)nChNum]->GetTotalShotCount() - 1)
		{
			if (Dev_y == nDevision_Y - 1)
			{
				if (nChNum == CRACK_LEFT)
				{
					// 					m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before Find Crack2 - rCrackArea Left : %d"), rCrack.left);
					// 					m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before Find Crack2 - rCrackArea Top : %d"), rCrack.top);
					// 					m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before Find Crack2 - rCrackArea Right	: %d"), rCrack.right);
					// 					m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before Find Crack2 - rCrackArea Bottom : %d"), rCrack.bottom);
				}
			}
		}


		CMultipleVariable mvResult;
		CRavidRect<double> rrCrack;
		rrCrack = rCrack;
		rlmgTemp.GetMean(mvResult, &rrCrack);

		int nAvgGV = (int)mvResult.GetAt(0);

		//return true;
		CAlgOevImage oev;

		//////////////////////////////////////////////////////////////////////////
		if (nAvgGV < 30)
		{
			continue;
		}

		///////////////////////////////////////////////////////////////
		// 여기부터 작업
		CAlgOevBlobSingle oevBlobDefect;
		switch (nChNum)
		{
			//확인해볼 필요 있음.
#ifdef T_PJG
		case CRACK_LEFT: oevBlobDefect.SetAbsoluteThreshold(nAvgGV - pModel.lWhiteDefectGv1); break;
		case CRACK_RIGHT: oevBlobDefect.SetAbsoluteThreshold(nAvgGV - pModel.lWhiteDefectGv2); break;
#endif
#ifdef G_PJT
		case CRACK_LEFT: oevBlobDefect.SetAbsoluteThreshold(nAvgGV - 35); break;
		case CRACK_RIGHT: oevBlobDefect.SetAbsoluteThreshold(nAvgGV - 35); break;
#endif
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
				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth,  (float)Real2Pixel(pModel.lDefectSize_X1), ESingleThresholdMode_GreaterEqual);
				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight, (float)Real2Pixel(pModel.lDefectSize_Y1), ESingleThresholdMode_GreaterEqual);
			}
			break;
			case CRACK_RIGHT:
			{
				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth,  (float)Real2Pixel(pModel.lDefectSize_X2), ESingleThresholdMode_GreaterEqual);
				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight, (float)Real2Pixel(pModel.lDefectSize_Y2), ESingleThresholdMode_GreaterEqual);
			}
			break;
			}

			std::vector<RECT> vctDefectBlack;
			vctDefectBlack.clear();
			vctDefectBlack = oevBlobDefect.GetPositionRect();
			//////////////////////////////////////////////////////////////////////////
			//DSKIM ADDED 20180114

			for (auto iter = vctDefectBlack.begin(); iter != vctDefectBlack.end(); ++iter)
			{
				CString strNG;

				CRect rRectNG;
				rRectNG = *iter;


				rrDraw = rRectNG;
				rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
				rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());

				pView->GetLayer(0)->DrawShape(rrDraw, BLACK, 1);


				if (nChNum == CRACK_LEFT)
				{
					if (abs(rRectNG.left - rCrack.left) > 2)
					{
						//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before Find Crack2 CH : 0Defect OK"));
						//pLayerOperator->DrawRectangle(*iter, 1, BLUE);

						rrDraw = rRectNG;
						rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
						rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());

						//pView->GetLayer(0)->DrawShape(rrDraw,BLUE,1);

						//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, BLUE, VISION_LAYER_TRANSPARENCY_COLOR, 20);
						int nSizeX = 0;
						int nSizeY = 0;

						nSizeX = (int)pImgInfoData->GetSizeX();
						nSizeY = (int)pImgInfoData->GetSizeY();

						CString stStepID = theApp.GetEvtMain()->GetStepID();

						if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
							(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
							((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
						{
							FillDefectInfo(m_vecDefext[nChNum], nChNum, EDefectType_Particle, nShot, nSizeX, nSizeY, rRectNG);

							DBGPRINT(_T("Ln : %d, <이물(%d)> : LTRB : %d, %d, %d, %d, WH : %d, %d\r\n"), __LINE__, (int)m_vecDefext[nChNum].size(), rRectNG.left, rRectNG.top + (nShot * pImgInfoData->GetSizeY()), rRectNG.right, rRectNG.bottom + +
								(nShot * pImgInfoData->GetSizeY()), rRectNG.Width(), rRectNG.Height());

							strNG.Format(_T("<이물 (%d)>"), m_vecDefext[nChNum].size());

							pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strNG, BLUE, TRANSPARENCY, 20);
						}
						continue;
					}

				}
				else
				{
					if (abs(rRectNG.right - rCrack.right) > 2)
					{
						//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before Find Crack2 CH : 1Defect OK"));
						//pLayerOperator->DrawRectangle(*iter, 1, BLUE);

						rrDraw = rRectNG;
						rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
						rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());
						//pView->GetLayer(0)->DrawShape(rrDraw,BLUE,1);


						//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, BLUE, VISION_LAYER_TRANSPARENCY_COLOR, 20);
						int nSizeX = 0;
						int nSizeY = 0;

						nSizeX = (int)pImgInfoData->GetSizeX();
						nSizeY = (int)pImgInfoData->GetSizeY();
						CString stStepID = theApp.GetEvtMain()->GetStepID();
						if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
							(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
							((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
						{
							FillDefectInfo(m_vecDefext[nChNum], nChNum, EDefectType_Particle, nShot, nSizeX, nSizeY, rRectNG);

							DBGPRINT(_T("Ln : %d, <이물(%d)> : LTRB : %d, %d, %d, %d, WH : %d, %d\r\n"), __LINE__, m_vecDefext[nChNum].size(), rRectNG.left, rRectNG.top + (nShot * pImgInfoData->GetSizeY()), rRectNG.right, rRectNG.bottom + +
								(nShot * pImgInfoData->GetSizeY()), rRectNG.Width(), rRectNG.Height());
							strNG.Format(_T("<이물 (%d)>"), m_vecDefext[nChNum].size());

							pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strNG, BLUE, TRANSPARENCY, 20);
						}
						continue;
					}

				}




				CRect crRectSub(rRectNG);
				if (nChNum == CRACK_LEFT)
				{
					crRectSub.left = (LONG)dptCenter.x - 2;
				}
				else
				{
					crRectSub.right = (LONG)dptCenter.x + 2;
				}

#ifdef T_PJG
				crRectSub.top -= 100;//pModel.lOverlap;//pModel.lOverlap/2;
				crRectSub.bottom += 100;//pModel.lOverlap;//pModel.lOverlap/2;

				if (crRectSub.top < 0)
					crRectSub.top = 0;
				if (crRectSub.bottom > ImgTemp.GetSizeY())
					crRectSub.bottom = (LONG)ImgTemp.GetSizeY();

				if (crRectSub.Width() <= 0 || crRectSub.Height() <= 0)
				{

					strNG.Format(_T("<333>"));
					rrDraw = rRectNG;
					rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
					rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());
					pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strNG, BLUE, TRANSPARENCY, 20);
					continue;
				}
#endif
#ifdef G_PJT
				crRectSub.top -= 15 / 2;
				crRectSub.bottom += 15 / 2;
#endif


				rrDraw = crRectSub;
				rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
				rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());

				//pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 4);

				//pLayerOperator->DrawRectangle(crRectSub, 1, DARKBLUE);
				///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
				CAlgOevBlobSingle oevBlobDefectSub;

				switch (nChNum)
				{
#ifdef T_PJG
					//White GV
				case CRACK_LEFT: oevBlobDefectSub.SetAbsoluteThreshold(nAvgGV - pModel.lWhiteDefectGv1); break;
				case CRACK_RIGHT: oevBlobDefectSub.SetAbsoluteThreshold(nAvgGV - pModel.lWhiteDefectGv2); break;
#endif
#ifdef G_PJT
				case CRACK_LEFT: oevBlobDefectSub.SetAbsoluteThreshold(nAvgGV - pModel.lDefectGv1); break;
				case CRACK_RIGHT: oevBlobDefectSub.SetAbsoluteThreshold(nAvgGV - pModel.lDefectGv2); break;
#endif
				}

				oevBlobDefectSub.SetMode(EGrayscaleSingleThreshold_Absolute);
				oevBlobDefectSub.SetColorLayer(eBlobColorLayer_Black);


				//Test
				if (oevBlobDefectSub.Encode(&ImgTemp, &crRectSub))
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

					std::vector<RECT> vctDefectBlackSub;
					vctDefectBlackSub.clear();
					vctDefectBlackSub = oevBlobDefectSub.GetPositionRect();

					for (auto iterSub = vctDefectBlackSub.begin(); iterSub != vctDefectBlackSub.end(); ++iterSub)
					{
						CRect crRectCrack;
						crRectCrack = *iterSub;
						CRavidRect<double> rr = crRectCrack;
						pView->GetLayer(0)->DrawShape(rr, RED, 3);
						//pLayerOperator->DrawRectangle(*iterSub, 1, ORANGE);


						int nObjGap1 = 0;
						int nObjGap2 = 0;
						double dblCrackSizeX1;
						double dblCrackSizeY1;
						double dblCrackSizeCareX1;
						double dblCrackSizeCareY1;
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


						if ((nObjGap1 < 3) && (nObjGap2 < 3))
						{
							if (pModel.lCheck_UsedCrackCare)
							{
								//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== UsedCrackCare"));
								if ((rRectNG.Width() > dblCrackSizeX1) && (rRectNG.Height() > dblCrackSizeY1))
								{
#ifdef T_PJG
									int nCrackTickness = 0;

									GetDominantThicknessImproved(&ImgTemp, rRectNG, &nCrackTickness);
									if (nCrackTickness > pModel.m_nCrackTickness)
									{
										//pLayerOperator->DrawRectangle(rRectNG, 1, LIGHTRED);
										bool bDefect = false;
										rrDraw = crRectCrack;
										rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
										rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());

										pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 4);

										if (nCrackTickness > pModel.m_nCrackTickness)
										{
											int nSizeX = 0;
											int nSizeY = 0;

											nSizeX = (int)pImgInfoData->GetSizeX();
											nSizeY = (int)pImgInfoData->GetSizeY();
											CString stStepID = theApp.GetEvtMain()->GetStepID();
											if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
												(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
												((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
											{
												bDefect = true;
												FillDefectInfo(m_vecDefext[nChNum], nChNum, EDefectType_Crack, nShot, nSizeX, nSizeY, rRectNG);

												DBGPRINT(_T("Ln : %d, <크랙(%d)> : LTRB : %d, %d, %d, %d, WH : %d, %d, Thickness : %d \r\n"), __LINE__, m_vecDefext[nChNum].size(),
													rRectNG.left, rRectNG.top + (nShot * pImgInfoData->GetSizeY()), rRectNG.right, rRectNG.bottom + (nShot * pImgInfoData->GetSizeY()), rRectNG.Width(), rRectNG.Height(), nCrackTickness);
											}
										}
										else
										{
											int nSizeX = 0;
											int nSizeY = 0;

											nSizeX = (int)pImgInfoData->GetSizeX();
											nSizeY = (int)pImgInfoData->GetSizeY();
											CString stStepID = theApp.GetEvtMain()->GetStepID();
											if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
												(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
												((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
											{
												bDefect = true;
												FillDefectInfo(m_vecDefext[nChNum], nChNum, EDefectType_Screach, nShot, nSizeX, nSizeY, rRectNG);

												DBGPRINT(_T("Ln : %d, <스크래치(%d)> : LTRB : %d, %d, %d, %d, WH : %d, %d Thickness : %d \r\n"), __LINE__, m_vecDefext[nChNum].size(), rRectNG.left, rRectNG.top + (nShot * pImgInfoData->GetSizeY()), rRectNG.right, rRectNG.bottom + (nShot * pImgInfoData->GetSizeY()), rRectNG.Width(), rRectNG.Height(), nCrackTickness);
											}
										}

										if (bDefect == true)
										{
											CString strTemp;
											strTemp.Format(_T("< %s , Thickness : %d px >"), nCrackTickness > pModel.m_nCrackTickness ? _T("크랙") : _T("스크래치"), nCrackTickness);
											pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strTemp, LIGHTRED, TRANSPARENCY, 20);

											GetCrackData(nChNum)->lCrackCnt++;
											GetCrackData(nChNum)->dptCrackPos[GetCrackData(nChNum)->lCrackCnt].x = rrDraw.GetCenter().x;
											GetCrackData(nChNum)->dptCrackPos[GetCrackData(nChNum)->lCrackCnt].y = rrDraw.GetCenter().y;
										}

									}
									else if (nCrackTickness > 0)
									{
										//pLayerOperator->DrawRectangle(rRectNG, 1, LIME);
										bool bDefect = false;
										rrDraw = rRectNG;
										rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
										rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());

										pView->GetLayer(0)->DrawShape(rrDraw, LIME, 1);


										if (nCrackTickness > pModel.m_nCrackTickness)
										{
											int nSizeX = 0;
											int nSizeY = 0;

											nSizeX = (int)pImgInfoData->GetSizeX();
											nSizeY = (int)pImgInfoData->GetSizeY();
											CString stStepID = theApp.GetEvtMain()->GetStepID();
											if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
												(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
												((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
											{
												bDefect = true;
												FillDefectInfo(m_vecDefext[nChNum], nChNum, EDefectType_Crack, nShot, nSizeX, nSizeY, rRectNG);

												DBGPRINT(_T("Ln : %d, <크랙(%d)> : LTRB : %d, %d, %d, %d, WH : %d, %d, Thickness : %d \r\n"), __LINE__, m_vecDefext[nChNum].size(),
													rRectNG.left, rRectNG.top + (nShot * pImgInfoData->GetSizeY()), rRectNG.right, rRectNG.bottom + (nShot * pImgInfoData->GetSizeY()), rRectNG.Width(), rRectNG.Height(), nCrackTickness);
											}
										}
										else
										{
											int nSizeX = 0;
											int nSizeY = 0;

											nSizeX = (int)pImgInfoData->GetSizeX();
											nSizeY = (int)pImgInfoData->GetSizeY();
											CString stStepID = theApp.GetEvtMain()->GetStepID();
											if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
												(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
												((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
											{
												bDefect = true;
												FillDefectInfo(m_vecDefext[nChNum], nChNum, EDefectType_Screach, nShot, nSizeX, nSizeY, rRectNG);

												DBGPRINT(_T("Ln : %d, <스크래치(%d)> : LTRB : %d, %d, %d, %d, WH : %d, %d Thickness : %d \r\n"), __LINE__, m_vecDefext[nChNum].size(), rRectNG.left, rRectNG.top + (nShot * pImgInfoData->GetSizeY()), rRectNG.right, rRectNG.bottom + (nShot * pImgInfoData->GetSizeY()), rRectNG.Width(), rRectNG.Height(), nCrackTickness);
											}
										}

										if (bDefect == true)
										{
											CString strTemp;
											strTemp.Format(_T("< %s , Thickness : %d px >"), nCrackTickness > pModel.m_nCrackTickness ? _T("크랙") : _T("스크래치"), nCrackTickness);
											pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strTemp, LIME, TRANSPARENCY, 20);
										}

										//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strTemp, LIME, BLACK);
									}
#endif


								}
								else
								{
									//pProj->SetCrackCareData(nChNum, &rRectNG);
#ifdef T_PJG
									rrDraw = rRectNG;
									rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChNum]->GetPage_Ln());
									rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChNum]->GetPage_Ln());

									pView->GetLayer(0)->DrawShape(rrDraw, YELLOW, 1);
									CString strTemp;
									strTemp.Format(_T("< 크랙 Care >"));
									pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strTemp, YELLOW, TRANSPARENCY, 20);

									//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strTemp, YELLOW, BLACK);
#endif
#ifdef G_PJT
								   //pLayerOperator->DrawRectangle(rRectNG/**iterSub*/, 1, ORANGE);
									strNG.Format(_T("< 크렉 Care >"));
									//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, ORANGE, VISION_LAYER_TRANSPARENCY_COLOR,20);
#endif
								}
							}
							else
							{
								//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Un UsedCrackCare"));
#ifdef T_PJG
								int nCrackTickness = 0;

								//{
								//	rrDraw = rRectNG;
								//	rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChNum]->GetPage_Ln());
								//	rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChNum]->GetPage_Ln());

								//	pView->GetLayer(0)->DrawShape(rrDraw, MAGENTA, 5);
								//}

								GetDominantThicknessImproved(&ImgTemp, rRectNG, &nCrackTickness);
								//GetRavidDominantThicknessImproved(Rd, rRectNG, &nCrackTickness, bReverseCheck);
								if (nCrackTickness > pModel.m_nCrackTickness)
								{
									//pLayerOperator->DrawRectangle(rRectNG, 1, LIGHTRED);
									bool bDefect = false;
									rrDraw = rRectNG;
									rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
									rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());

									pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);


									if (nCrackTickness > pModel.m_nCrackTickness)
									{
										int nSizeX = 0;
										int nSizeY = 0;

										nSizeX = (int)pImgInfoData->GetSizeX();
										nSizeY = (int)pImgInfoData->GetSizeY();
										CString stStepID = theApp.GetEvtMain()->GetStepID();
										if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
											(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
											((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
										{
											bDefect = true;
											FillDefectInfo(m_vecDefext[nChNum], nChNum, EDefectType_Crack, nShot, nSizeX, nSizeY, rRectNG);

											DBGPRINT(_T("Ln : %d, <크랙(%d)> : LTRB : %d, %d, %d, %d, WH : %d, %d, Thickness : %d \r\n"), __LINE__, m_vecDefext[nChNum].size(),
												rRectNG.left, rRectNG.top + (nShot * pImgInfoData->GetSizeY()), rRectNG.right, rRectNG.bottom + (nShot * pImgInfoData->GetSizeY()), rRectNG.Width(), rRectNG.Height(), nCrackTickness);
										}
									}
									else
									{
										int nSizeX = 0;
										int nSizeY = 0;

										nSizeX = (int)pImgInfoData->GetSizeX();
										nSizeY = (int)pImgInfoData->GetSizeY();
										CString stStepID = theApp.GetEvtMain()->GetStepID();
										if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
											(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
											((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
										{
											bDefect = true;
											FillDefectInfo(m_vecDefext[nChNum], nChNum, EDefectType_Screach, nShot, nSizeX, nSizeY, rRectNG);

											DBGPRINT(_T("Ln : %d, <스크래치(%d)> : LTRB : %d, %d, %d, %d, WH : %d, %d Thickness : %d \r\n"), __LINE__, m_vecDefext[nChNum].size(), rRectNG.left, rRectNG.top + (nShot * pImgInfoData->GetSizeY()), rRectNG.right, rRectNG.bottom + (nShot * pImgInfoData->GetSizeY()), rRectNG.Width(), rRectNG.Height(), nCrackTickness);
										}
									}

									if (bDefect == true)
									{
										CString strTemp;
										strTemp.Format(_T("< %s(%d) , Thickness : %d px >"), nCrackTickness > pModel.m_nCrackTickness ? _T("크랙") : _T("스크래치"), m_vecDefext[nChNum].size(), nCrackTickness);
										pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strTemp, LIGHTRED, TRANSPARENCY, 20);
										//pProj->SetCrackData(nChNum, &rRectNG);
									}
								}
								else //if(nCrackTickness > 0)
								{
									//pLayerOperator->DrawRectangle(rRectNG, 1, LIME);
									bool bDefect = false;
									rrDraw = rRectNG;
									rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
									rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());

									//pView->GetLayer(0)->DrawShape(rrDraw, LIME, 1);


									if (nCrackTickness > pModel.m_nCrackTickness)
									{
										int nSizeX = 0;
										int nSizeY = 0;

										nSizeX = (int)pImgInfoData->GetSizeX();
										nSizeY = (int)pImgInfoData->GetSizeY();
										CString stStepID = theApp.GetEvtMain()->GetStepID();
										if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
											(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
											((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
										{
											bDefect = true;
											FillDefectInfo(m_vecDefext[nChNum], nChNum, EDefectType_Crack, nShot, nSizeX, nSizeY, rRectNG);

											DBGPRINT(_T("Ln : %d, <크랙(%d)> : LTRB : %d, %d, %d, %d, WH : %d, %d, Thickness : %d \r\n"), __LINE__, m_vecDefext[nChNum].size(),
												rRectNG.left, rRectNG.top + (nShot * pImgInfoData->GetSizeY()), rRectNG.right, rRectNG.bottom + (nShot * pImgInfoData->GetSizeY()), rRectNG.Width(), rRectNG.Height(), nCrackTickness);
										}
									}
									else
									{
										int nSizeX = 0;
										int nSizeY = 0;

										nSizeX = (int)pImgInfoData->GetSizeX();
										nSizeY = (int)pImgInfoData->GetSizeY();
										CString stStepID = theApp.GetEvtMain()->GetStepID();
										if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
											(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
											((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
										{
											bDefect = true;
											FillDefectInfo(m_vecDefext[nChNum], nChNum, EDefectType_Screach, nShot, nSizeX, nSizeY, rRectNG);

											DBGPRINT(_T("Ln : %d, <스크래치(%d)> : LTRB : %d, %d, %d, %d, WH : %d, %d Thickness : %d \r\n"), __LINE__, m_vecDefext[nChNum].size(), rRectNG.left, rRectNG.top + (nShot * pImgInfoData->GetSizeY()), rRectNG.right, rRectNG.bottom + (nShot * pImgInfoData->GetSizeY()), rRectNG.Width(), rRectNG.Height(), nCrackTickness);
										}
									}

									if (bDefect == true)
									{
										CString strTemp;
										strTemp.Format(_T("< %s(%d) , Thickness : %d px >"), nCrackTickness > pModel.m_nCrackTickness ? _T("크랙") : _T("스크래치"), m_vecDefext[nChNum].size(), nCrackTickness);
										pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strTemp, LIME, TRANSPARENCY, 20);
									}


								}
#endif

							}
						}
						else
						{
							//pLayerOperator->DrawRectangle(*iter, 1, BLUE);
							rrDraw = crRectCrack;
							rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
							rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());

							pView->GetLayer(0)->DrawShape(rrDraw, BLUE, 1);


							int nSizeX = 0;
							int nSizeY = 0;

							nSizeX = (int)pImgInfoData->GetSizeX();
							nSizeY = (int)pImgInfoData->GetSizeY();
							CString stStepID = theApp.GetEvtMain()->GetStepID();
							if (((theApp.m_bTest == true) && (CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false)) ||
								(stStepID.Right(3).Compare(DF_PTN_GLS_SEP) != 0) ||
								((stStepID.Right(3).Compare(DF_PTN_GLS_SEP) == 0) && CheckDefectMaskArea(nChNum, nShot, nSizeY, rRectNG) == false))
							{
								FillDefectInfo(m_vecDefext[nChNum], nChNum, EDefectType_Particle, nShot, nSizeX, nSizeY, crRectCrack);

								DBGPRINT(_T("Ln : %d, <이물(%d)> : LTRB : %d, %d, %d, %d, WH : %d, %d\r\n"), __LINE__, m_vecDefext[nChNum].size(),
									crRectCrack.left, crRectCrack.top + (nShot * nSizeY), crRectCrack.right, crRectCrack.bottom + (nShot * nSizeY),
									crRectCrack.Width(), crRectCrack.Height());

								strNG.Format(_T("< 이물 (%d)>"), m_vecDefext[nChNum].size());
								pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strNG, BLUE, TRANSPARENCY, 20);
							}
						}
					}
				}

				///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

			}

			vctDefectBlack.clear();

		}

		//////////////////////////////////////////////////////////////////////////
		//////////////////////////////////////////////////////////////////////////
		//////////////////////////////////////////////////////////////////////////



	}
	if (pCrackRect != nullptr)
	{
		delete pCrackRect;
		pCrackRect = nullptr;
	}



	return true;
}

void CInspector_Crack::Update_CurveInfo(IN const int& nCh, IN const double& dbl_Curve)
{
	CFormViewMain* pFormMain = nullptr;
	CString strCurved = _T("");

	do
	{
		pFormMain = dynamic_cast<CFormViewMain*>(CUIManager::FindView(typeid(CFormViewMain)));
		if (!pFormMain)
			break;
		strCurved.Format(_T("Curved : %.3f"), dbl_Curve);
		pFormMain->SetDisplayCrack_Curved((EInpLineCam)nCh, strCurved);
	} while (false);
}

void CInspector_Crack::Report_Crack_Curve(int nCh, const bool& bAuto)
{
	double dbl_Max = -1;
	double dbl_Min = 100000;
	double dbl_Curve = 0.;
	
	do
	{
		ComputerMinMaxCurve(dbl_Min, dbl_Max, dbl_Curve, nCh);
		Update_CurveInfo(nCh, dbl_Curve);

		if (bAuto == true)
		{
			SaveReport(nCh, GetCrackData(nCh), dbl_Min, dbl_Max, dbl_Curve);
			TotalSaveCurveData(nCh, dbl_Min, dbl_Max, dbl_Curve);
		}
	} while (false);
}

void CInspector_Crack::ComputerMinMaxCurve(OUT double& dbl_Min, OUT double& dbl_Max, OUT double& dbl_Curve, IN const int& nCh)
{
	do
	{
		for (int i = 0; i < GetCrackData(nCh)->lCrackCurveStep; i++)
		{
			if (Pixel2Real(GetCrackData(nCh)->dblCrackPos[i]) > 0)
			{
				dbl_Max = __max(dbl_Max, Pixel2Real(GetCrackData(nCh)->dblCrackPos[i]));
				dbl_Min = __min(dbl_Min, Pixel2Real(GetCrackData(nCh)->dblCrackPos[i]));
			}
		}

		dbl_Curve = dbl_Max - dbl_Min;
	} while (false);
}

void CInspector_Crack::SaveReport(IN const int& nCh, IN CRACK_DATA* pData, IN const double& dbl_Min, IN const double& dbl_Max, IN const double& dbl_Curve)
{
	CString	strPath = _T(""), strImgPath = _T(""), strDate = _T(""), strTime = _T(""), strFileName = _T(""), strTitle = _T("");
	std::string filename;
	CString	strLine = _T("");

	do
	{
		GetFilePath_Data(strPath, strDate, strTime, _T("CurvedData"));
		GetFilePath_Image(strImgPath);
		strFileName.Format(_T("%s\\CrackCurve_%s.csv"), strPath, GetCrackSideName(nCh));

		filename = CT2A(strFileName);
		CMVCsvWrite	csvWrite(strFileName);

		for (int i = 0; i < pData->lCrackCurveStep; i++)
		{
			strLine.Format(_T("%.03f"), Pixel2Real(pData->dblCrackPos[i]));
			csvWrite.SetLine(strLine);
		}
		pData->dblCurveValue = dbl_Curve;
		strLine.Format(_T("min:%.03f\tmax:%.03f\tdiff:%.03f"), dbl_Min, dbl_Max, dbl_Curve);
		csvWrite.SetLine(strLine);

		//SaveInspectImage(nCh, strImgPath, strTime);
		SavePartitialInspectImage(nCh, strImgPath);
	} while (false);
}

