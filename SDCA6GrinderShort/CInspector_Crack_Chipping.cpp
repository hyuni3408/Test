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


void CInspector_Crack::FillInspectChippingRect(OUT RECT** pChippingRect, OUT int& nDevision_Y, OUT double& dblChippingSizeX, OUT double& dblChippingSizeY, IN const int& nShot, IN const int nChNum, IN const SParameterModelParam& pModel, IN LPRECT pRect)
{
	CRavidRect<double>rrTestREct;
	CRect crInspect;

	int nBlock = 0;
	int lWidth = 0, lHeight = 0;

	do
	{
		rrTestREct = pRect;
		crInspect = rrTestREct;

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
		nDevision_Y = lHeight / (nBlock - pModel.lOverlap) + 1;

		*pChippingRect = new RECT[nDevision_Y];
		memset(*pChippingRect, 0x00, sizeof(RECT) * nDevision_Y);

		for (int Dev_y = 0; Dev_y < nDevision_Y; Dev_y++)
		{
			switch (nChNum)
			{
			case CRACK_LEFT:
			{
				(*pChippingRect)[Dev_y].left = crInspect.left - 50;
				(*pChippingRect)[Dev_y].right = crInspect.left + 50;
			}
			break;
			case CRACK_RIGHT:
			{
				(*pChippingRect)[Dev_y].left = crInspect.right - 50;
				(*pChippingRect)[Dev_y].right = crInspect.right + 50;
			}
			break;
			}

			if (Dev_y == nDevision_Y - 1)
			{
				if (nShot == theApp.GetEvtMain()->LineCam[(ELineCamSel)nChNum]->GetTotalShotCount() - 1)
				{
					(*pChippingRect)[Dev_y].bottom = crInspect.bottom - (LONG)Real2Pixel(pModel.lInspect_Offset_BtmY1);
					(*pChippingRect)[Dev_y].top = crInspect.bottom - ((LONG)Real2Pixel(pModel.lInspect_Offset_BtmY1) + nBlock);
				}
				else
				{
					(*pChippingRect)[Dev_y].bottom = crInspect.bottom;
					(*pChippingRect)[Dev_y].top = crInspect.bottom - nBlock;
				}
			}
			else
			{
				(*pChippingRect)[Dev_y].top = crInspect.top + (nBlock * Dev_y) - (pModel.lOverlap * Dev_y);
				(*pChippingRect)[Dev_y].bottom = (*pChippingRect)[Dev_y].top + nBlock;
			}

			if ((*pChippingRect)[Dev_y].top < crInspect.top)
			{
				(*pChippingRect)[Dev_y].top = crInspect.top;
			}

			if ((*pChippingRect)[Dev_y].bottom > crInspect.bottom)
			{
				(*pChippingRect)[Dev_y].bottom = crInspect.bottom;
			}
		}
	} while (false);
}

bool CInspector_Crack::DetectInspChippingVerticalEdge(
	OUT DPOINT& dptCenter, OUT std::vector<DPOINT>& vctPointChipping, OUT double& dblAngle, IN const int& nChNum, IN const int& nSampling,
	IN const long& lEdgeGV, IN CImageInfo& ImgTemp, IN const RECT& pChippingRect, IN const SParameterModelParam& pModel)
{
	bool bRet = false;
	float fJudgeScore = 0.f;
	float fMeasureScore = 0.f;
	float fMeasureAngle = 0.f;
	unsigned long lNumSamples;
	unsigned long lNumValidSamples;
	SLine MeasureLine;

	//int nSampling = 1;
	CAlgOevLineGauge lineChipping;

	do 
	{
		ProcessLineGauge(
			lineChipping, fMeasureScore, fMeasureAngle, dptCenter,
			lNumSamples, lNumValidSamples, &vctPointChipping, MeasureLine,
			&ImgTemp, 2.f, false, 2.f, (float)nSampling, 1, 10, 2,
			lEdgeGV, ETransitionChoice_NthFromBegin,
			200.f, (float)(pChippingRect.bottom - pChippingRect.top),
			(nChNum == CRACK_LEFT ? -90.f : 90.f),
			ETransitionType_Wb,
			(float)(pChippingRect.left + (pChippingRect.right - pChippingRect.left) / 2),
			(float)(pChippingRect.top + (pChippingRect.bottom - pChippingRect.top) / 2));

		fJudgeScore = 30.f;
		if (fMeasureScore < fJudgeScore)
		{
			break;;
		}
		dblAngle = (double)fMeasureAngle;
		bRet = true;
	} while (false);

	return bRet;
}

bool CInspector_Crack::DefectChippingJudge(IN CRavidImageView* pView,
	IN const int& nChNum, IN const int& nShot, IN const int& nSizeY, IN const int& nSampling, IN const double& dblAngle, IN const double& dblChippingSizeX, IN const double& dblChippingSizeY,
	IN const DPOINT& dptCenter, IN const std::vector<DPOINT>& vctPointChipping, IN const RECT& pChippingRect)
{
	bool bFind = false;
	CRect rChipping;
	bool IsCrackStart = false;

	rChipping.left = 10000;
	rChipping.right = 0;
	DPOINT	dRotPt;
	BOOL	bCrack;
	long nCntCrkHeight = 0;
	bool bRtnNG = false;
	bool IsCrack = false;


	for (size_t i = 0; i < vctPointChipping.size(); i++)
	{
		if (vctPointChipping.at(i).y == 0) continue;

		if (nChNum == CRACK_LEFT)
			dRotPt.x = dptCenter.x - sin((dblAngle - 90) * (PI / 180)) * (dptCenter.y - vctPointChipping.at(i).y);
		else
			dRotPt.x = dptCenter.x - sin((dblAngle + 90) * (PI / 180)) * (dptCenter.y - vctPointChipping.at(i).y);

		rChipping.left = (LONG)__min(vctPointChipping.at(i).x, rChipping.left);
		rChipping.right = (LONG)__max(vctPointChipping.at(i).x, rChipping.right);

		float fff = (float)vctPointChipping.at(i).x;
		if (fabs(dRotPt.x - vctPointChipping.at(i).x) > (dblChippingSizeX))
		{
			bCrack = true;
			nCntCrkHeight += nSampling;

			if (!IsCrackStart)
			{
				IsCrackStart = true;
				rChipping.top = (LONG)vctPointChipping.at(i).y;
				rChipping.bottom = (LONG)vctPointChipping.at(i).y;
			}

			rChipping.bottom = (LONG)vctPointChipping.at(i).y;

			if (pChippingRect.bottom <= vctPointChipping.at(i).y + 0.5)
			{
				if (nCntCrkHeight > dblChippingSizeY)
				{
					nCntCrkHeight = 0;
					bRtnNG = true;
					IsCrack = false;
					IsCrackStart = false;

					float fWidth = (float)dblChippingSizeX;
					float fHeight = (float)dblChippingSizeY;


					if ((abs(rChipping.right - rChipping.left) > fWidth) && (abs(rChipping.bottom - rChipping.top) > fHeight))
					{
						DrawChippingRect(pView, rChipping, nShot, nSizeY, fWidth, fHeight);
						FillDefectInfo(m_vecDefext[nChNum], nChNum, EDefectType_Chipping, nShot, CAM_SIZE_X, nSizeY, rChipping);

						bFind = true;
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

					float fWidth = (float)dblChippingSizeX;
					float fHeight = (float)dblChippingSizeY;


					if ((abs(rChipping.right - rChipping.left) > fWidth) && (abs(rChipping.bottom - rChipping.top) > fHeight))
					{
						DrawChippingRect(pView, rChipping, nShot, nSizeY, fWidth, fHeight);
						FillDefectInfo(m_vecDefext[nChNum], nChNum, EDefectType_Chipping, nShot, CAM_SIZE_X, nSizeY, rChipping);
						bFind = true;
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

	if (bFind == true)
	{
		CString strNG = _T("");
//		GetCrackData(nChNum)->lChippingCnt++;
		GetCrackData(nChNum)->dptChippingPos[GetCrackData(nChNum)->lChippingCnt].x = (rChipping.right + rChipping.left) / 2;
		GetCrackData(nChNum)->dptChippingPos[GetCrackData(nChNum)->lChippingCnt].y = ((rChipping.bottom + rChipping.top) / 2) + (nShot * nSizeY);

		strNG.Format(_T("<Chipping (%d)>"), m_vecDefext[nChNum].size());

		pView->GetLayer(0)->DrawText(CRavidPoint<double>(rChipping.right, rChipping.top + (nShot * nSizeY)), strNG, LIGHTRED, TRANSPARENCY, 20);
	}

	return bFind;
}

void CInspector_Crack::DrawChippingRect(IN CRavidImageView* pView,
	IN const CRect& rChipping, IN const int& nShot, IN const int& nSizeY, IN const float& fWidth, IN const float& fHeight)
{
	CRavidRect<double> rrDraw;

	do
	{
		if ((abs(rChipping.right - rChipping.left) > fWidth) && (abs(rChipping.bottom - rChipping.top) > fHeight))
		{
			rrDraw = rChipping;
			rrDraw.top += (double)(nShot * nSizeY);
			rrDraw.bottom += (double)(nShot * nSizeY);
			pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);
			pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.left, rrDraw.top), _T("<--Chipping"), LIGHTRED, TRANSPARENCY, 10);
		}
	} while (false);
}


bool CInspector_Crack::Find_Chipping_New(Ravid::Algorithms::CRavidImage * priImgInfo, int nChNum, int nShot, LPRECT pRect)
{
	bool bFind = false;
	CImageViewCustom* pImgView = nullptr;
	CImageInfo pImgInfo2;
	CImageInfo* pImgInfo = nullptr;
	RECT* pChippingRect = nullptr;
	SParameterModelParam pModel;
	int nDevision_Y = 0;
	int nSizeX = 0, nSizeY = 0;
	DPOINT dptCenter;
	std::vector<DPOINT> vctPointChipping;
	long lEdgeGV = 0;
	double dblAngle = 0.f;
	double dblChippingSizeX = 0., dblChippingSizeY = 0.;
	int nSampling = 1;

	do
	{
		pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChNum));
		if (pImgView == nullptr)
			break;
		pModel = theApp.GetEvtMain()->GetModelParam();

		AssignRavidImageToSherpaImage(priImgInfo, &pImgInfo2);
		pImgInfo = &pImgInfo2;
		if (pImgInfo == nullptr)
			break;

		lEdgeGV = (nChNum == CRACK_LEFT) ? pModel.lEdgeGv1 : pModel.lEdgeGv2;


		nSizeX = (int)priImgInfo->GetSizeX();
		nSizeY = (int)priImgInfo->GetSizeY();

		FillInspectChippingRect(&pChippingRect, nDevision_Y, dblChippingSizeX, dblChippingSizeY,
			nShot, nChNum, pModel, pRect);
		DrawInspectChippingRect(pImgView, pChippingRect, nDevision_Y, nSizeY, nShot, YELLOW, 1);

		for (int Dev_y = 0; Dev_y < nDevision_Y; Dev_y++)
		{
			if(DetectInspChippingVerticalEdge(
				dptCenter, vctPointChipping, dblAngle,
				nChNum, nSampling, lEdgeGV, pImgInfo2, pChippingRect[Dev_y], pModel) == false)
				continue;

			if (nChNum == CRACK_LEFT)
			{
				if (dblAngle > 89.0 && dblAngle < 89.80) //89.65 //-89.81, -89.92
					dblAngle = 89.922222222;

				if (dblAngle < -89.50 && dblAngle > -89.0)
					dblAngle = -89.922222222;
			}

			bFind |= DefectChippingJudge(pImgView, nChNum, nShot, nSizeY, nSampling, dblAngle, dblChippingSizeX, dblChippingSizeY, 
				dptCenter, vctPointChipping, pChippingRect[Dev_y]);
		}

	} while (false);

	if (pChippingRect != nullptr)
	{
		delete pChippingRect;
		pChippingRect = nullptr;
	}

	return true;
}

