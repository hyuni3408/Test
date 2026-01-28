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
#define T_PJT
//#define G_PJT
#define  T_PJG



CInspector_Crack::CInspector_Crack()
{
	for(int i = 0; i < (int)EInpLineCam::COUNT; ++i)
	{
		for(auto& item : m_deqCrackInfo[i])
		{
			delete item;
		}
		m_deqCrackInfo[i].clear();
	}
	

	for (int nData = 0; nData < (int)EInpLineCam::COUNT; ++nData)
		m_ResultData[nData] = NULL;
		
	
	for(int nData = 0; nData < (int)EInpLineCam::COUNT; ++nData)
		m_ResultData[nData] = new CRACK_DATA ;


}

CInspector_Crack::~CInspector_Crack()
{
	for(int i = 0; i < (int)EInpLineCam::COUNT; ++i)
	{
		for(auto& item : m_deqCrackInfo[i])
		{
			delete item;
		}
		m_deqCrackInfo[i].clear();
	}

	for(int nData = 0; nData < (int)EInpLineCam::COUNT; ++nData)
	{
		if(m_ResultData[nData] != NULL)
		{
			delete m_ResultData[nData];
			m_ResultData[nData] = NULL;
		}

	}
		
}

void CInspector_Crack::ResetNGCnt()
{
	m_lNgCnt = 0;
}


//Camera CallBack에서Que 채워주는데...??


bool CInspector_Crack::Find_Align(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRavidQuadrangle<double>* pRect)
{
	bool bResult = false;
	do 
	{
		//Test View.....나중에 지우기
		CImageViewCustom* pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChannel));
		if(!pView)
			break;



		CRavidRect<double>rrDraw;
		CRavidPoint<double>rpDraw;


		CRavidImage riInspectImage;
		riInspectImage.Copy(pImgInfo);

		//블러 처리
		riInspectImage.Convolution(CRavidImage::EConvolutionPreset_Uniform3x3, nullptr);

		//Step.1 Blob   -> Top, Middle, Bottom Jubge

		CMultipleVariable rmvThreshold;
		rmvThreshold.AddValue(150.000); //>>modelparam

		CConnectedComponent cc;

		cc.SetSingleThreshold(rmvThreshold);
		cc.SetLogicalCondition(ELogicalCondition_Greater);
		cc.SetMultipleChannelCondition(CConnectedComponent::EMultipleChannelCondition_1);

		if (cc.Encode(&riInspectImage) != EAlgorithmResult_OK)
		{
			CLogManager::Write(0, _T("ROI Bolb Ng"));
			break;
		}
		

		std::vector<CRavidRect<int>>vecRoiRect;

		if (cc.GetBoundary(vecRoiRect) != EAlgorithmResult_OK)
		{
			CLogManager::Write(0,_T("ROI Bolb Ng"));
			break;
		}
		

		if (vecRoiRect.size()==0)
		{
			CLogManager::Write(0, _T("ROI Bolb Count Ng"));
			break;
		}
		

		//검출된 ROI 합치기


// 		if(vecRoiRect.size() > 2)
// 		{
// 			rrDraw = vecRoiRect.at(0);
// 			rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
// 			rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
// 
// 			pView->GetLayer(0)->DrawShape(rrDraw, BLUE, 2);
// 
// 			for(int i = 0; i < (int)vecRoiRect.size() - 1; ++i)
// 			{
// 				for(int j = i + 1; j < (int)vecRoiRect.size(); ++j)
// 				{
// 					
// 					vecRoiRect.at(i).left = __min(vecRoiRect.at(i).left, vecRoiRect.at(j).left);
// 					vecRoiRect.at(i).top = __min(vecRoiRect.at(i).top, vecRoiRect.at(j).top);
// 					vecRoiRect.at(i).right = __max(vecRoiRect.at(i).right, vecRoiRect.at(j).right);
// 					vecRoiRect.at(i).bottom = __max(vecRoiRect.at(i).bottom, vecRoiRect.at(j).bottom);
// 					vecRoiRect.erase(vecRoiRect.begin() + j);
// 					--j;
// 					
// 				}
// 			}
// 		}

		if(vecRoiRect.size() > 1)
		{
// 새로운 벡터에 결과를 저장할 예정이므로 새로운 벡터 생성
			std::vector<CRavidRect<int>> mergedRects;

			// 첫 번째 사각형을 기준으로 합쳐진 사각형을 초기화
			CRavidRect<int> mergedRect = vecRoiRect[0];

			// 다른 모든 사각형들과의 겹침을 확인하고 합침
			for(size_t i = 1; i < vecRoiRect.size(); ++i)
			{
// 현재 사각형과 합쳐진 사각형의 겹침 여부 확인
// 				if(mergedRect.DoesIntersect(vecRoiRect[i]))
// 				{
// // 겹치는 사각형이 있으면, 합쳐진 사각형을 확장하여 겹치는 영역을 포함하도록 함
					mergedRect.left = __min(vecRoiRect.at(i).left, mergedRect.left);
 					mergedRect.top = __min(vecRoiRect.at(i).top, mergedRect.top);
 					mergedRect.right = __max(vecRoiRect.at(i).right, mergedRect.right);
 					mergedRect.bottom = __max(vecRoiRect.at(i).bottom, mergedRect.bottom);
					
				//}
// 				else
// 				{
// 					 // 겹치지 않으면, 합쳐진 사각형을 결과 벡터에 추가하고 새로운 합쳐진 사각형으로 초기화
// 					mergedRects.push_back(mergedRect);
// 					mergedRect = vecRoiRect[i];
// 				}
			}

			// 마지막으로 합쳐진 사각형을 결과 벡터에 추가
			mergedRects.push_back(mergedRect);

			// 결과 벡터를 기존 벡터로 대체
			vecRoiRect = mergedRects;
		}

		CRavidRect<int>rrROI;
		rrROI = vecRoiRect.at(0);


		
		//Shot 으로 구분하지말고 Bolb으로 구분한다.
		bool bMiddle = true;
		bool bTop = false;


		if (rrROI.GetHeight() < theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()-500)
			bMiddle  = false;
		
		if (!bMiddle)
			if (rrROI.GetCenter().y > theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()/2 )
				bTop = true;
			
		

		CString strLog;

	//	pView->GetLayer(0)->DrawShape(rrDraw, LIGHTGRAY, 1);





		//더 정확하게 찾기

		CLineGauge lg;
		lg.SetTransitionType(CLineGauge::ETransitionType_BW);
		lg.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//
		lg.SetThreshold(15);
		lg.SetMinimumAmplitude(2);
		lg.SetThickness(20);
		lg.SetSamplingStep(1.000);
		lg.SetOutLiersThreshold(1.000);
		lg.SetNumOfPass(4);


		CRavidLine<double> rlMeasuredObject;
		std::vector<CRavidPoint<double> > vctMeasuredValidPoints;
		std::vector<CRavidPoint<double> > vctMeasuredInvalidPoints;

		CRavidRect<double>rrdbROI(rrROI);
		
		
		CRavidLine<double>rlTop;
		CRavidPoint<double>rptop[2];

		
	
		
		nChannel == CRACK_LEFT ? rrdbROI.left -= 500 : rrdbROI.left += 500;
		nChannel == CRACK_LEFT ? rrdbROI.right -= 500 : rrdbROI.right += 500;

		rrdbROI.Deflate(0,100);
		lg.SetMeasurementRegion(&rrdbROI, nChannel == CRACK_LEFT ? CLineGauge::EDirectionType::EDirectionType_LtoR : CLineGauge::EDirectionType::EDirectionType_RtoL);



		double dbScore = 0;

		rrDraw = rrdbROI;
		rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
		rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
		//pView->GetLayer(0)->DrawShape(rrDraw, LIGHTGRAY, 3);
		if(lg.Measure(pImgInfo, &rrdbROI) != EAlgorithmResult_OK)
		{
			pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);
			break;
		}

		lg.GetMeasuredObject(rlMeasuredObject);
		rlMeasuredObject = rlMeasuredObject.GetInfiniteLine();




		nChannel == CRACK_LEFT ? rrdbROI.left += 500 : rrdbROI.left -= 500;
		nChannel == CRACK_LEFT ? rrdbROI.right += 500 : rrdbROI.right -= 500;

		CRavidLine<double>rlDraw;
		if(!bMiddle)
		{
			bTop ? rrdbROI.top -= 500 : rrdbROI.top += 500;
			bTop ? rrdbROI.bottom -= 500 : rrdbROI.bottom += 500;
			rrdbROI.Deflate(200, 0);

			rrDraw = rrdbROI;
			rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
			rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

			pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 3);


			lg.SetMeasurementRegion(&rrdbROI, bTop ? CLineGauge::EDirectionType::EDirectionType_TtoB : CLineGauge::EDirectionType::EDirectionType_BtoT);

			if(lg.Measure(pImgInfo, &rrdbROI) != EAlgorithmResult_OK)
			{
				pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);
				break;
			}

			lg.GetMeasuredObject(rlTop);

			rlDraw = rlTop;
			rlDraw.rpPoints[0].y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
			rlDraw.rpPoints[1].y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
			//pView->GetLayer(0)->DrawShape(rlDraw, LIGHTRED, 3);


			rlTop = rlTop.GetInfiniteLine();


			


			
			rptop[0] = rlTop.GetIntersection(rlMeasuredObject);

			rpDraw = rptop[0];
			rpDraw.y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
			
			//pView->GetLayer(0)->DrawShape(rpDraw, LIGHTRED, 3);

			bTop ? rrdbROI.top += 500 : rrdbROI.top -= 500;
			bTop ? rrdbROI.bottom += 500 : rrdbROI.bottom -= 500;
			rrdbROI.Inflate(200, 0);

			CRavidLine<double>rrTest;
			CRavidPoint<double>rprp[2];

			if (nChannel == CRACK_LEFT)
			{
			
				rprp[0].SetPoint(rrdbROI.right, rrdbROI.top);
				rprp[1].SetPoint(rrdbROI.right, rrdbROI.bottom);
				
			}
			else
			{
				rprp[0].SetPoint(rrdbROI.left, rrdbROI.top);
				rprp[1].SetPoint(rrdbROI.left, rrdbROI.bottom);
			}
			
			rrTest.SetLine(rprp[0],rprp[1]);
			rrTest = rrTest.GetInfiniteLine();
			rptop[1] = rlTop.GetIntersection(rrTest);

			rpDraw = rptop[1];
			rpDraw.y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());


			//pView->GetLayer(0)->DrawShape(rpDraw, LIGHTRED, 3);
		}









		CRavidPoint<double>rp1,rp2;
		
		CRavidLine<double>rlRoi;
		rlRoi.SetLine(CRavidPoint<double>(rrROI.left, rrROI.top),CRavidPoint<double>(rrROI.right, rrROI.top));
		rlRoi = rlRoi.GetInfiniteLine();
		rp1 = rlMeasuredObject.GetIntersection(rlRoi);

		rlRoi.SetLine(CRavidPoint<double>(rrROI.left, rrROI.bottom),CRavidPoint<double>(rrROI.right, rrROI.bottom));
		rlRoi = rlRoi.GetInfiniteLine();
		rp2 = rlMeasuredObject.GetIntersection(rlRoi);
		
		

		CRavidQuadrangle<double>rqROI;
		CRavidGeometryArray refExclusiveRegion;
		if (nChannel == CRACK_LEFT)
		{
			if (!bMiddle)
			{
				if (bTop)
				{
					rqROI.rpPoints[0] = rptop[0];
					rqROI.rpPoints[1] = rptop[1];
					rqROI.rpPoints[2] = CRavidPoint<double>(rrROI.right, rrROI.bottom);
					rqROI.rpPoints[3] = rp2;
				}
				else
				{
					rqROI.rpPoints[0] = rp1;
					rqROI.rpPoints[1] = CRavidPoint<double>(rrROI.right, rrROI.top);
					rqROI.rpPoints[2] = rptop[1];
					rqROI.rpPoints[3] = rptop[0];

				}
			}
			else
			{

				rqROI.rpPoints[0] = rp1;
				rqROI.rpPoints[1] = CRavidPoint<double>(rrROI.right, rrROI.top);
				rqROI.rpPoints[2] = CRavidPoint<double>(rrROI.right, rrROI.bottom);
				rqROI.rpPoints[3] = rp2;
			}
			

		}
		else
		{
			if(!bMiddle)
			{

				
				if(bTop)
				{
					rqROI.rpPoints[0] = rptop[1];
					rqROI.rpPoints[1] = rptop[0];
					rqROI.rpPoints[2] = rp2;
					rqROI.rpPoints[3] = CRavidPoint<double>(rrROI.left, rrROI.bottom);

				}
				else
				{

					rqROI.rpPoints[0] = CRavidPoint<double>(rrROI.left, rrROI.top);
					rqROI.rpPoints[1] = rp1;
					rqROI.rpPoints[2] = rptop[0];
					rqROI.rpPoints[3] =rptop[1];

				}
			}
			else
			{
				rqROI.rpPoints[0] = CRavidPoint<double>(rrROI.left, rrROI.top);
				rqROI.rpPoints[1] = rp1;
				rqROI.rpPoints[2] = rp2;
				rqROI.rpPoints[3] = CRavidPoint<double>(rrROI.left, rrROI.bottom);
			}
			

		}
		
		
		CRavidQuadrangle<double>rqDraw;
		rqDraw = rqROI;
		rqDraw.rpPoints[0].y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
		rqDraw.rpPoints[1].y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
		rqDraw.rpPoints[2].y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
		rqDraw.rpPoints[3].y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
		
		pView->GetLayer(0)->DrawShape(rqDraw, LIGHTGRAY, 1);

		CString str;
		str.Format(_T("%d"),nShot);
		pView->GetLayer(0)->DrawText(rrDraw.GetCenter(),str, LIGHTRED,TRANSPARENCY, 10);

 		*pRect = rqROI;


		bResult = true;

	} while (false);
	return bResult;
}

bool CInspector_Crack::Find_Curved(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRavidQuadrangle<double>* pRect)
{
	bool bResult = false;
	do 
	{

		//Test View.....나중에 지우기
		CImageViewCustom* pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChannel));
		if(!pView)
			break;

		CRavidImage image;
		image.Copy(pImgInfo);
		image.Convolution(CRavidImage::EConvolutionPreset_Uniform3x3, nullptr);

		CRavidRect<double>rrDraw;
		CRavidPoint<double>rpDraw;

		if (nShot ==0 || nShot == theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetTotalShotCount()-1)
		{
			
			
			
			double dbOffset = nChannel ==0 ? (pRect->rpPoints[3].y - pRect->rpPoints[0].y)/4 : (pRect->rpPoints[2].y - pRect->rpPoints[1].y)/4;

			for (int i = 1 ; i < 4; i+=2)
			{
				CRavidLine<double> rlMeasurement;
				
				rlMeasurement.SetLine(CRavidPoint<double>(pRect->rpPoints[0].x, pRect->rpPoints[0].y + (dbOffset * i)),
										  CRavidPoint<double>(pRect->rpPoints[1].x, pRect->rpPoints[0].y + (dbOffset * i)));
				
				
				rlMeasurement = rlMeasurement.GetInfiniteLine();

				CRavidLine<double> rl;

				nChannel == CRACK_LEFT ? rl.SetLine(pRect->rpPoints[0],pRect->rpPoints[3]) :  rl.SetLine(pRect->rpPoints[1],pRect->rpPoints[2]);
			
				

				CRavidPoint<double>  rpMeasuredPoints;

				rpMeasuredPoints = rlMeasurement.GetIntersection(rl);
				rpDraw = rpMeasuredPoints;
				rpDraw.y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
				pView->GetLayer(0)->DrawShape(rpDraw.MakeCrossHair(10,true), LIGHTRED, 1);

				if (nChannel !=0  )
				{
					rpMeasuredPoints.x = pImgInfo->GetSizeX()-rpMeasuredPoints.x; 
				}
				
				long lStep = GetCrackData(nChannel)->lCrackCurveStep;
				GetCrackData(nChannel)->dblCrackPos[GetCrackData(nChannel)->lCrackCurveStep] = rpMeasuredPoints.x;
				//CLogManager::Write(0, _T("[Insp_crack] [Ln : &d] Step : %d, Value : %.03f #########################################"),
				//	__LINE__, );


				GetCrackData(nChannel)->lCrackCurveStep++;
			}
			
		}
		else
		{

		
			double dbOffset = nChannel ==0 ? (pRect->rpPoints[3].y - pRect->rpPoints[0].y)/6 : (pRect->rpPoints[2].y - pRect->rpPoints[1].y)/6;
			CRavidLine<double> rlMeasurement;

			for(int i = 1; i < 6; i+=2)
			{
				CRavidLine<double> rlMeasurement;

				rlMeasurement.SetLine(CRavidPoint<double>(pRect->rpPoints[0].x, pRect->rpPoints[0].y + (dbOffset * i)),
									  CRavidPoint<double>(pRect->rpPoints[1].x, pRect->rpPoints[0].y + (dbOffset * i)));


				rlMeasurement = rlMeasurement.GetInfiniteLine();

				CRavidLine<double> rl;

				nChannel == CRACK_LEFT ? rl.SetLine(pRect->rpPoints[0], pRect->rpPoints[3]) : rl.SetLine(pRect->rpPoints[1], pRect->rpPoints[2]);



				CRavidPoint<double>  rpMeasuredPoints;

				rpMeasuredPoints = rlMeasurement.GetIntersection(rl);
				rpDraw = rpMeasuredPoints;
				rpDraw.y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
				pView->GetLayer(0)->DrawShape(rpDraw.MakeCrossHair(10,true), LIGHTRED, 1);
				
				if(nChannel != CRACK_LEFT)
				{
					rpMeasuredPoints.x = pImgInfo->GetSizeX() - rpMeasuredPoints.x;
				}
				GetCrackData(nChannel)->dblCrackPos[GetCrackData(nChannel)->lCrackCurveStep] = rpMeasuredPoints.x;


				GetCrackData(nChannel)->lCrackCurveStep++;
			}
		}




		bResult = true;


	} while (false);
	return bResult;
}

bool CInspector_Crack::Find_Align_2(Ravid::Algorithms::CRavidImage * pImgInfo,int nChannel, int nShot, CRavidRect<double>* pRect)
{
	bool bResult = false;
	
	do 
	{
		CImageViewCustom* pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChannel));
		if (!pView)
			break;
		
		CRavidPoint<double>rpDraw;
		CRavidRect<double>rrDraw;


		
		CString strLog;
		//open model


		m_bFindTopFirstCcut = false;
		m_bFindBtmFirstCcut = false;


		CRavidRect<double> rRectROI;


		rRectROI.SetRect(0,0,0,0);

		rRectROI.top = 0;
		rRectROI.bottom = theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln();

		int nNgCnt = 0;

	
		rRectROI.left = 150;
		rRectROI.right = (int)pImgInfo->GetSizeX() - 150;


		
		rrDraw = rRectROI;
		rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
		rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

		//pView->GetLayer(0)->DrawShape(rrDraw,BLUE,1);
	
		
		

		bool bFindObjectTop = false;
		bool bFindObjectBtm = false;

		CLineGauge lineGaugeObj;

		CLineGauge lg;
		lg.SetTransitionType(CLineGauge::ETransitionType_BW);
		lg.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//
		lg.SetThreshold(20);
		lg.SetMinimumAmplitude(5);
		lg.SetThickness(4);
		lg.SetSamplingStep(1.000);
		lg.SetOutLiersThreshold(1.000);
		lg.SetNumOfPass(2);


		CRavidLine<double> rlMeasuredObject;
		std::vector<CRavidPoint<double> > vctMeasuredValidPoints;
		std::vector<CRavidPoint<double> > vctMeasuredInvalidPoints;

		CRavidRect<double>rrTop(rRectROI);
		rrTop.top;
		rrTop.bottom -= 2500;


		//rrTop.Deflate(0,2000);
		CRavidRect<double>rrbottom(rRectROI);

// 		if(nShot == 16)
// 			rrbottom.top+= 3000;

		rrbottom.top	 += 2500;
		rrbottom.bottom ;

		//rrbottom.Deflate(0,2000);
		
		lg.SetMeasurementRegion(&rrTop,nChannel == CRACK_LEFT ? CLineGauge::EDirectionType::EDirectionType_LtoR : CLineGauge::EDirectionType::EDirectionType_RtoL);
			
		

		double dbScore = 0;

		rrDraw = rrTop;
		rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
		rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

		if(lg.Measure(pImgInfo,&rrTop) != EAlgorithmResult_OK )
		{
	
			

			pView->GetLayer(0)->DrawShape(rrDraw,LIGHTRED,1);
			

		}
		else
		{
			//pView->GetLayer(0)->DrawShape(rrDraw, LIME, 1);


			lg.GetMeasuredObject(rlMeasuredObject);
			lg.GetMeasuredValidPoints(vctMeasuredValidPoints);
			lg.GetMeasuredInvalidPoints(vctMeasuredInvalidPoints);

			
			//pView->GetLayer(0)->DrawShape(rlMeasuredObject,SKYBLUE,1);
			dbScore = (double)vctMeasuredValidPoints.size() / 10000 * 100;
			bFindObjectTop = true;
			if(dbScore > 30)
			{
				bFindObjectTop = true;
			}

		}


		rpDraw = rlMeasuredObject.GetCenter();
		rpDraw.y += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
		

		pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIME, 1, true);






		lg.SetMeasurementRegion(&rrbottom,nChannel == CRACK_LEFT ? CLineGauge::EDirectionType::EDirectionType_LtoR : CLineGauge::EDirectionType::EDirectionType_RtoL);

		
		//pView->GetLayer(0)->DrawShape(rrbottom,YELLOW,1);

		rrDraw = rrbottom;
		rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
		rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

		if(lg.Measure(pImgInfo,&rrbottom) != EAlgorithmResult_OK)
		{
			
			

			pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);
			

		}
		else
		{
			//pView->GetLayer(0)->DrawShape(rrDraw, ORANGE, 1);


			lg.GetMeasuredObject(rlMeasuredObject);
			lg.GetMeasuredValidPoints(vctMeasuredValidPoints);
			lg.GetMeasuredInvalidPoints(vctMeasuredInvalidPoints);
			bFindObjectBtm = true;
			dbScore = (double)vctMeasuredValidPoints.size() / pImgInfo->GetSizeY() * 100;
			if(dbScore > 15)
			{
				bFindObjectBtm = true;
			}
		}
		
		rpDraw = rlMeasuredObject.GetCenter();
		rpDraw.y += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());


 		pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIGHTRED,1,true);

		if(!bFindObjectTop && bFindObjectBtm)
		{
			m_bFindTopFirstCcut = true;
			m_bFindBtmFirstCcut = false;

		}
		else if(bFindObjectTop && bFindObjectBtm)
		{
			m_bFindTopFirstCcut = false;
			m_bFindBtmFirstCcut = false;

		}
		else if(bFindObjectTop && !bFindObjectBtm)
		{
			m_bFindTopFirstCcut = false;
			m_bFindBtmFirstCcut = true;

		}
	

		if(!bFindObjectTop && bFindObjectBtm)
		{
			//top

			CRavidRect<double> rRectTop;
			switch(nChannel)
			{
			case CRACK_LEFT:
			{
				rRectTop.left = (int)pImgInfo->GetSizeX() / 1.5;
				rRectTop.top = rRectROI.top;
				rRectTop.right = (int)pImgInfo->GetSizeX() - 1;
				rRectTop.bottom = rRectROI.bottom;
			}
			break;
			case CRACK_RIGHT:
			{
				rRectTop.left = 0;
				rRectTop.top = rRectROI.top;
				rRectTop.right = (int)pImgInfo->GetSizeX() / 3;
				rRectTop.bottom = rRectROI.bottom;
			}
			break;
			}


			CRavidPoint<double> dptCenterTop;
			


			lg.SetTransitionType(CLineGauge::ETransitionType_BW);
			lg.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//
			lg.SetThreshold(10);
			lg.SetMinimumAmplitude(3);
			lg.SetThickness(2);
			lg.SetSamplingStep(1.000);
			lg.SetOutLiersThreshold(1.000);
			lg.SetNumOfPass(2);

			lg.SetMeasurementRegion(&rRectTop, CLineGauge::EDirectionType::EDirectionType_TtoB);
			
			//pView->GetLayer(0)->DrawShape(rRectTop, LIGHTRED, 1);

			//lineGaugeVer.SetTolerance(pImgInfo->GetSizeX() / 2);
			//lineGaugeVer.SetLength(rRectVer.Height());

			if(lg.Measure(pImgInfo,&rRectTop) != EAlgorithmResult_OK)
			{
				
				return false;
			}
			lg.GetMeasuredObject(rlMeasuredObject);

			rpDraw = rlMeasuredObject.GetCenter();
			rpDraw.y += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
			pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(),LIGHTRED,2,true);
			
			CRavidRect<double>rRectVer;
			rRectVer.left = 10;
			rRectVer.top = rlMeasuredObject.GetCenter().y;
			rRectVer.right = (int)pImgInfo->GetSizeX() - 1;
			rRectVer.bottom = rRectROI.bottom;

			

			switch(nChannel)
			{
			case CRACK_LEFT:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_LtoR);

			}
			break;
			case CRACK_RIGHT:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_RtoL);
			}
			break;

			}

			
			if(lg.Measure(pImgInfo,&rRectVer) != EAlgorithmResult_OK )
			{
				//Ng
				return false;
			}
			lg.GetMeasuredObject(rlMeasuredObject);
			//pView->GetLayer(0)->DrawShape(rlMeasuredObject, LIGHTRED, 10);


			rpDraw = rlMeasuredObject.GetCenter();
			rpDraw.y += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
			pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(),LIGHTRED,2,true);

			strLog.Format(_T("Inspect top %d"), nShot);
			CLogManager::Write(0,strLog);


			switch(nChannel)
			{
			case CRACK_LEFT:
			{
				pRect->left = rlMeasuredObject.GetCenter().x;
				pRect->top = rlMeasuredObject.GetCenter().y;
				pRect->right = (int)pImgInfo->GetSizeX() - 1;
				pRect->bottom = rRectROI.bottom;
			}
			break;
			case CRACK_RIGHT:
			{
				pRect->left = 0;
				pRect->top = rlMeasuredObject.GetCenter().y;
				pRect->right =  rlMeasuredObject.GetCenter().x;
				pRect->bottom = rRectROI.bottom;
			}
			break;
			}


		}
		else if(bFindObjectTop && bFindObjectBtm)
		{
			//middle
			CRavidRect<double> rRectVer;
			rRectVer.left = 10;
			rRectVer.top = rRectROI.top;
			rRectVer.right = (int)pImgInfo->GetSizeX() - 1;
			rRectVer.bottom = rRectROI.bottom;

			CLineGauge lg;

		


			lg.SetTransitionType(CLineGauge::ETransitionType_BW);
			lg.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//
			lg.SetThreshold(10);
			lg.SetMinimumAmplitude(10);
			lg.SetThickness(4);
			lg.SetSamplingStep(1.000);
			lg.SetOutLiersThreshold(1.000);
			lg.SetNumOfPass(2);


			switch(nChannel)
			{
			case CRACK_LEFT:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_LtoR);

			}
			break;
			case CRACK_RIGHT:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_RtoL);
			}
			break;
			}

			
			if(lg.Measure(pImgInfo,&rRectVer) != EAlgorithmResult_OK)
			{
				//Ng
				return false;
			}

			CRavidLine<double> rlMeasuredObject;
			std::vector<CRavidPoint<double> > vctMeasuredValidPoints;
			std::vector<CRavidPoint<double> > vctMeasuredInvalidPoints;

			lg.GetMeasuredObject(rlMeasuredObject);
			lg.GetMeasuredValidPoints(vctMeasuredValidPoints);
			lg.GetMeasuredInvalidPoints(vctMeasuredInvalidPoints);


			rpDraw = rlMeasuredObject.GetCenter();
			rpDraw.y += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
			pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(),LIGHTRED,10,true);
			
			strLog.Format(_T("Inspect top %d"), nShot);
			CLogManager::Write(0,strLog);



			switch(nChannel)
			{
			case CRACK_LEFT:
			{
				pRect->left = rlMeasuredObject.GetCenter().x;
				pRect->top = rRectROI.top;
				pRect->right = (int)pImgInfo->GetSizeX() - 1;
				pRect->bottom = rRectROI.bottom;
			}
			break;
			case CRACK_RIGHT:
			{
				pRect->left = 0;
				pRect->top = rRectROI.top;
				pRect->right = rlMeasuredObject.GetCenter().x;
				pRect->bottom = rRectROI.bottom;
			}
			break;
			}

		}
		else if(bFindObjectTop && !bFindObjectBtm)
		{

			//bottom
			CRavidRect<double> rRectBtm;
			switch(nChannel)
			{
			case CRACK_LEFT:
			{
				rRectBtm.left = (int)pImgInfo->GetSizeX() * 2 / 3;
				rRectBtm.top = rRectROI.top;
				rRectBtm.right = (int)pImgInfo->GetSizeX() - 1;
				rRectBtm.bottom = rRectROI.bottom;
			}
			break;
			case CRACK_RIGHT:
			{
				rRectBtm.left = 0;
				rRectBtm.top = rRectROI.top;
				rRectBtm.right = (int)pImgInfo->GetSizeX() / 3;
				rRectBtm.bottom = rRectROI.bottom;
			}
			break;

			}


		
			CLineGauge lineGaugeBtm;

			lg.SetTransitionType(CLineGauge::ETransitionType_BW);
			lg.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//
			lg.SetThreshold(10);
			lg.SetMinimumAmplitude(10);
			lg.SetThickness(4);
			lg.SetSamplingStep(1.000);
			lg.SetOutLiersThreshold(1.000);
			lg.SetNumOfPass(2);
// 			lg.SetTolerance(rRectBtm.Height());
// 			lg.SetLength(rRectBtm.Width());

			
			lg.SetMeasurementRegion(&rRectBtm, CLineGauge::EDirectionType::EDirectionType_BtoT);

	
			//pView->GetLayer(0)->DrawShape(rRectBtm, YELLOW, 1);
			if(lg.Measure(pImgInfo,&rRectBtm) != EAlgorithmResult_OK)
			{
				return false;
			}
			
			CRavidLine<double> rlMeasuredObject;
			std::vector<CRavidPoint<double> > vctMeasuredValidPoints;
			std::vector<CRavidPoint<double> > vctMeasuredInvalidPoints;

			lg.GetMeasuredObject(rlMeasuredObject);
			lg.GetMeasuredValidPoints(vctMeasuredValidPoints);
			lg.GetMeasuredInvalidPoints(vctMeasuredInvalidPoints);

			rpDraw = rlMeasuredObject.GetCenter();
			rpDraw.y += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
			pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(),LIGHTRED,2,true);


// 			for(int i = 0; i < vctMeasuredValidPoints.size(); i++)
// 				pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(),LIGHTBLUE, 5,  true);
	
		
			/////////////////////////////////////////////////////////////////////////////

			//Ver
			/////////////////////////////////////////////////////////////////////////////
			CRavidRect<double> rRectVer;
			rRectVer.left = 10;
			rRectVer.top = rRectROI.top;
			rRectVer.right = (int)pImgInfo->GetSizeX() - 1;
			rRectVer.bottom = rlMeasuredObject.GetCenter().y;

			
			

			lg.SetTransitionType(CLineGauge::ETransitionType_BW);
			lg.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//
			lg.SetThreshold(10);
			lg.SetMinimumAmplitude(10);
			lg.SetThickness(4);
			lg.SetSamplingStep(1.000);
			lg.SetOutLiersThreshold(1.000);
			lg.SetNumOfPass(2);
			//lineGaugeVer.SetTolerance(pImgInfo->GetSizeX() / 2);
			//lineGaugeVer.SetLength(rRectVer.Height());

			switch(nChannel)
			{
			case CRACK_LEFT:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_LtoR);

			}
			break;
			case CRACK_RIGHT:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_RtoL);

			}
			break;

			}

			
			if(lg.Measure(pImgInfo,&rRectVer) != EAlgorithmResult_OK)
			{
				//Ng
				return false;
			}
			lg.GetMeasuredObject(rlMeasuredObject);

			//pView->GetLayer(0)->DrawShape(rRectVer, LIGHTRED, 5);

			rpDraw = rlMeasuredObject.GetCenter();
			rpDraw.y += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
			pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIGHTRED, 2, true);

			strLog.Format(_T("Inspect top %d"), nShot);
			CLogManager::Write(0,strLog);



			switch(nChannel)
			{
			case CRACK_LEFT:
			{
				pRect->left = rlMeasuredObject.GetCenter().x;
				pRect->top = rRectROI.top;
				pRect->right = (int)pImgInfo->GetSizeX() - 1;
				pRect->bottom = rlMeasuredObject.GetCenter().y;
			}
			break;
			case CRACK_RIGHT:
			{
				pRect->left = 0;
				pRect->top = rRectROI.top;
				pRect->right = rlMeasuredObject.GetCenter().x;
				pRect->bottom = rlMeasuredObject.GetCenter().y;

			}
			break;
			}
		}


		bResult = true;
	} while (false);

	return bResult;
}

bool CInspector_Crack::Find_CcutTop(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRavidRect<double>* pRect)
{
	CImageViewCustom* pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChannel));
	if(!pView)
		return false;

	int nChNum = nChannel;

	//model open

	
	int nStartGap;
	int nThickness;

	if(nChNum == CRACK_RIGHT)
	{
		nStartGap = 150; //pModel.lInspectPosition;;
		nThickness = 200; //pModel.lInspectArea;
	}
	else
	{
		nStartGap = 200;
		nThickness = 200;
	}

	
	CLineGauge lineGauge;

	CRavidLine<double> lineGaugeHor;
	CRavidLine<double> lineGaugeVer;

	std::vector<CRavidPoint<double> > vctMeasuredValidPoints;
	std::vector<CRavidPoint<double> > vctMeasuredInvalidPoints;

	CRavidRect<double> rTopCcutHor;

	switch(nChNum)
	{
	case CRACK_LEFT:
		{
			rTopCcutHor.left	 = pRect->left + nStartGap;
			rTopCcutHor.top	 = pRect->top;
			rTopCcutHor.right  = rTopCcutHor.left + nThickness;
			rTopCcutHor.bottom = rTopCcutHor.top + nThickness;

			
		
		}
		break;
	case CRACK_RIGHT:
		{
			rTopCcutHor.right  = pRect->right - nStartGap;
			rTopCcutHor.left	 = rTopCcutHor.right - nThickness;
			rTopCcutHor.top	 = pRect->top;
			rTopCcutHor.bottom = rTopCcutHor.top + nThickness;
			
		}
		break;
	}

	pView->GetLayer(0)->DrawShape(rTopCcutHor,YELLOW,2);

	if(rTopCcutHor.left < 0) rTopCcutHor.left = 0;
	if(rTopCcutHor.right < 0) rTopCcutHor.right = 0;
	if(nShot == 0)	
	{
		if(rTopCcutHor.top < nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln() ) rTopCcutHor.top = nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln();
		if(rTopCcutHor.bottom > (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()) rTopCcutHor.bottom = (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln();
	}
	else
	{
		if(rTopCcutHor.top < nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln() - 15/*pModel.lOverlap*/ ) rTopCcutHor.top = nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()-15/*pModel.lOverlap*/;
		if(rTopCcutHor.bottom > (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()) rTopCcutHor.bottom = (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln();
	}


	lineGauge.SetTransitionType(CLineGauge::ETransitionType_WB);
	lineGauge.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//
	lineGauge.SetThreshold(10);
	lineGauge.SetMinimumAmplitude(10);
	lineGauge.SetThickness(4);
	lineGauge.SetSamplingStep(1.000);
	lineGauge.SetOutLiersThreshold(1.000);
	lineGauge.SetNumOfPass(2);

	lineGauge.SetMeasurementRegion(rTopCcutHor, CLineGauge::EDirectionType::EDirectionType_TtoB);

	//lineGaugeHor.SetTolerance(200);
	//lineGaugeHor.SetLength(rTopCcutHor.Width());

	// left top
	if (lineGauge.Measure(pImgInfo) != EAlgorithmResult_OK)
	{
		return false;
	}
	lineGauge.GetMeasuredObject(lineGaugeHor);
	lineGauge.GetMeasuredValidPoints(vctMeasuredValidPoints);
	lineGauge.GetMeasuredInvalidPoints(vctMeasuredInvalidPoints);

	
	pView->GetLayer(0)->DrawShape(lineGaugeHor.GetCenter().MakeCrossHair(), LIGHTRED, 5, true);

	
	

	for(size_t i=0; i<vctMeasuredValidPoints.size(); i++)
	{
		pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(),LIGHTBLUE, 2, true);
	}
	/////////////////////////////////////////////////////////////////////////////


	//Ver
	/////////////////////////////////////////////////////////////////////////////

	CRavidRect<double> rTopCcutVer;

	switch(nChNum)
	{
	case CRACK_LEFT:
		{
			rTopCcutVer.left = pRect->left;
			rTopCcutVer.top	= pRect->top + nStartGap;
			rTopCcutVer.right  = rTopCcutVer.left + nThickness;
			rTopCcutVer.bottom = rTopCcutVer.top + nThickness;
			
		}
		break;
	case CRACK_RIGHT:
		{
			rTopCcutVer.right  = pRect->right;
			rTopCcutVer.left	 = rTopCcutVer.right - nThickness;
			rTopCcutVer.top	 = pRect->top + nStartGap;
			rTopCcutVer.bottom = rTopCcutVer.top + nThickness;
		
		}
		break;
	}

	
	pView->GetLayer(0)->DrawShape(rTopCcutVer,YELLOW,2);

	if(rTopCcutVer.left < 0) rTopCcutVer.left = 0;
	if(rTopCcutVer.right < 0) rTopCcutVer.right = 0;
	if(nShot == 0)	
	{
		if(rTopCcutVer.top < nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln() ) rTopCcutVer.top = nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln();
		if(rTopCcutVer.bottom > (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()) rTopCcutVer.bottom = (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln();
	}
	else
	{
		if(rTopCcutVer.top < nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()-15/**/ ) rTopCcutVer.top = nShot *theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()-15;
		if(rTopCcutVer.bottom > (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()) rTopCcutVer.bottom = (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln();
	}


	lineGauge.SetTransitionType(CLineGauge::ETransitionType_WB);
	lineGauge.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//
	lineGauge.SetThreshold(10);
	lineGauge.SetMinimumAmplitude(10);
	lineGauge.SetThickness(4);
	lineGauge.SetSamplingStep(1.000);
	lineGauge.SetOutLiersThreshold(1.000);
	lineGauge.SetNumOfPass(2);

	lineGauge.SetMeasurementRegion(rTopCcutHor, CLineGauge::EDirectionType::EDirectionType_TtoB);
	
	//lineGaugeVer.SetTolerance(150);
	//lineGaugeVer.SetLength(rTopCcutVer.Height());


	switch(nChNum)
	{
	case CRACK_LEFT:
		{
			lineGauge.SetMeasurementRegion(rTopCcutHor, CLineGauge::EDirectionType::EDirectionType_LtoR);

		}
		break;
	case CRACK_RIGHT:
		{
			lineGauge.SetMeasurementRegion(rTopCcutHor, CLineGauge::EDirectionType::EDirectionType_RtoL);
		}
		break;

	}

	
	if(lineGauge.Measure(pImgInfo) != EAlgorithmResult_OK)
	{
		
		return false;
	}
	vctMeasuredValidPoints.clear();
	vctMeasuredInvalidPoints.clear();
	lineGauge.GetMeasuredObject(lineGaugeVer);
	lineGauge.GetMeasuredValidPoints(vctMeasuredValidPoints);
	lineGauge.GetMeasuredInvalidPoints(vctMeasuredInvalidPoints);
	
	pView->GetLayer(0)->DrawShape(lineGaugeVer.GetCenter().MakeCrossHair(),LIGHTRED,5,true);
	
	for(size_t i=0; i<vctMeasuredValidPoints.size(); i++)
	{
		pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(),LIGHTBLUE, 2, true);
	}
	///////////////////////////////////////////////////////////////////////////////


	CRavidPoint<double>	dptCnt;
	dptCnt.x = (int)pImgInfo->GetSizeX()/2;// ->GetSizeX()/2;
	dptCnt.y = (int)pImgInfo->GetSizeY()/2;//pImgInfo->GetSizeY()/2;
	//	dptCnt.y = nShot*pCamera->GetCameraParamStruct()->nGrabBufferSizeY;


	CRavidPoint<double> dptCross;
	dptCross = lineGaugeVer.GetInfiniteLine().GetIntersection(lineGaugeHor.GetInfiniteLine());
	
	pView->GetLayer(0)->DrawShape(dptCross.MakeCrossHair(),RED,20,true);
	
	m_dptCcut[nChNum] = dptCross;


	//SubHor
	/////////////////////////////////////////////////////////////////////////////
	CRavidPoint<double> dptCenterSubVer;
	CRavidLine<double>lineGaugeSubVer;

	CRavidRect<double> rTopCcutSubVer;

	switch(nChNum)
	{
	case CRACK_LEFT:
		{
			rTopCcutSubVer.left = dptCross.x;
			rTopCcutSubVer.top	= dptCross.y;
			rTopCcutSubVer.right  = dptCross.x + 500;
			rTopCcutSubVer.bottom = dptCross.y + 30;
		}
		break;
	case CRACK_RIGHT:
		{
			rTopCcutSubVer.left   = dptCross.x - 500;
			rTopCcutSubVer.top	 = dptCross.y;
			rTopCcutSubVer.right  = dptCross.x;			
			rTopCcutSubVer.bottom = dptCross.y + 30;
		}
		break;
	}

	if(rTopCcutSubVer.left < 0) rTopCcutSubVer.left = 0;
	if(rTopCcutSubVer.right < 0) rTopCcutSubVer.right = 0;
	if(nShot == 0)	
	{
		if(rTopCcutSubVer.top < nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln() ) rTopCcutSubVer.top = nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln();
		if(rTopCcutSubVer.bottom > (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()) rTopCcutSubVer.bottom = (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln();
	}
	else
	{
		if(rTopCcutSubVer.top < nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()-15 ) rTopCcutSubVer.top = nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()-15;
		if(rTopCcutSubVer.bottom > (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()) rTopCcutSubVer.bottom = (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln();
	}

	lineGauge.SetTransitionType(CLineGauge::ETransitionType_WB);
	lineGauge.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//
	lineGauge.SetThreshold(10);
	lineGauge.SetMinimumAmplitude(10);
	lineGauge.SetThickness(4);
	lineGauge.SetSamplingStep(1.000);
	lineGauge.SetOutLiersThreshold(1.000);
	lineGauge.SetNumOfPass(2);

	
	//lineGaugeSubVer.SetTolerance(500/*150*/);
	//lineGaugeSubVer.SetLength(rTopCcutSubVer.Height());

	pView->GetLayer(0)->DrawShape(rTopCcutSubVer,VIOLET,2);
	
	switch(nChNum)
	{
	case CRACK_LEFT:
		{
			//lineGaugeSubVer.SetAngle(-90.0f/*-45.0f*//*lineGaugeHor.GetMeasuredAngle()-90.0f*/);
			//lineGaugeSubVer.SetTransitionType(ETransitionType_Wb);
			//lineGaugeSubVer.SetCenterXY(rTopCcutSubVer.left, rTopCcutSubVer.top + rTopCcutSubVer.Height()/2);

		}
		break;
	case CRACK_RIGHT:
		{
			//lineGaugeSubVer.SetLength(50);
			//lineGaugeSubVer.SetAngle(45.0f/*45.0f*//*lineGaugeHor.GetMeasuredAngle()+90.0f*/);
			//lineGaugeSubVer.SetTransitionType(ETransitionType_Wb);
			//lineGaugeSubVer.SetCenterXY(dptCross.x/*rTopCcutSubVer.right*/, dptCross.y/*rTopCcutSubVer.top + rTopCcutSubVer.Height()/2*/);
		}
		break;

	}

	
	if(lineGauge.Measure(pImgInfo) != EAlgorithmResult_OK)
	{
		
		return false;
	}

	vctMeasuredValidPoints.clear();
	vctMeasuredInvalidPoints.clear();
	lineGauge.GetMeasuredObject(lineGaugeSubVer);
	lineGauge.GetMeasuredValidPoints(vctMeasuredValidPoints);
	lineGauge.GetMeasuredInvalidPoints(vctMeasuredInvalidPoints);
	
	pView->GetLayer(0)->DrawShape(lineGaugeSubVer.GetCenter().MakeCrossHair(),ORANGE,5,true);


	

	for(size_t i=0; i<vctMeasuredValidPoints.size(); i++)
	{
		pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(),ORANGE,2,true);
	}
	/////////////////////////////////////////////////////////////////////////////

	//SubHor
	/////////////////////////////////////////////////////////////////////////////
	CRavidPoint<double> dptCenterSubHor;
	CRavidLine<double> lineGaugeSubHor;

	CRavidRect<double> rTopCcutSubtHor;
	switch(nChNum)
	{
	case CRACK_LEFT:
		{
			rTopCcutSubtHor.left = dptCross.x;
			rTopCcutSubtHor.top	 = dptCross.y;
			rTopCcutSubtHor.right  = dptCross.x + 30;
			rTopCcutSubtHor.bottom = dptCross.y + 500;
		}
		break;
	case CRACK_RIGHT:
		{
			rTopCcutSubtHor.right  = dptCross.x;
			rTopCcutSubtHor.left = dptCross.x - 30;
			rTopCcutSubtHor.top	 = dptCross.y;
			rTopCcutSubtHor.bottom = dptCross.y + 500;
		}
		break;
	}

	if(rTopCcutSubtHor.left < 0) rTopCcutSubtHor.left = 0;
	if(rTopCcutSubtHor.right < 0) rTopCcutSubtHor.right = 0;
	if(nShot == 0)	
	{
		if(rTopCcutSubtHor.top < nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln() ) rTopCcutSubtHor.top = nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln();
		if(rTopCcutSubtHor.bottom > (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()) rTopCcutSubtHor.bottom = (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln();
	}
	else
	{
		if(rTopCcutSubtHor.top < nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()-15 ) rTopCcutSubtHor.top = nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()-15;
		if(rTopCcutSubtHor.bottom > (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln()) rTopCcutSubtHor.bottom = (nShot+1) * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln();
	}
	pView->GetLayer(0)->DrawShape(rTopCcutSubtHor,VIOLET,2);

	lineGauge.SetTransitionType(CLineGauge::ETransitionType_WB);
	lineGauge.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//
	lineGauge.SetThreshold(10);
	lineGauge.SetMinimumAmplitude(10);
	lineGauge.SetThickness(4);
	lineGauge.SetSamplingStep(1.000);
	lineGauge.SetOutLiersThreshold(1.000);
	lineGauge.SetNumOfPass(2);

	//lineGauge.SetTolerance(500/*200*/);
	//lineGauge.SetLength(rTopCcutSubtHor.Width());

	if(nChNum == CRACK_LEFT)
	{
		//lineGaugeSubHor.SetCenterXY(rTopCcutSubtHor.left + rTopCcutSubtHor.Width()/2, rTopCcutSubtHor.top);
		//lineGaugeSubHor.SetAngle(0/*-45.0f*//*lineGaugeHor.GetMeasuredAngle()/ *0.0f* /*/);
	}
	else
	{
		//lineGaugeSubHor.SetLength(50);
		//lineGaugeSubHor.SetAngle(45.0f/*45.0f*//*lineGaugeHor.GetMeasuredAngle()+90.0f*/);
		//lineGaugeSubHor.SetTransitionType(ETransitionType_Wb);
		//lineGaugeSubHor.SetCenterXY(dptCross.x/*rTopCcutSubVer.right*/, dptCross.y/*rTopCcutSubVer.top + rTopCcutSubVer.Height()/2*/);
		
	}

	if(lineGauge.Measure(pImgInfo) != EAlgorithmResult_OK)
	{
		return false;
	}



	vctMeasuredValidPoints.clear();
	vctMeasuredInvalidPoints.clear();
	lineGauge.GetMeasuredObject(lineGaugeSubHor);
	lineGauge.GetMeasuredValidPoints(vctMeasuredValidPoints);
	lineGauge.GetMeasuredInvalidPoints(vctMeasuredInvalidPoints);


	dptCenterSubHor = lineGaugeSubHor.GetCenter();
	pView->GetLayer(0)->DrawShape(dptCenterSubHor.MakeCrossHair(),LIME,5,true);
	

	for(size_t i=0; i<vctMeasuredValidPoints.size(); i++)
	{
		pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(),LIME,2,true);
	}
	/////////////////////////////////////////////////////////////////////////////

	CRavidPoint<double> dptCrossSubHor;
	
	dptCrossSubHor = lineGaugeHor.GetInfiniteLine().GetIntersection(lineGaugeSubVer.GetInfiniteLine());

	pView->GetLayer(0)->DrawShape(dptCrossSubHor.MakeCrossHair(),ORANGE,5,true);
	
	CRavidPoint<double> dptCrossSubVer;
	dptCrossSubVer = lineGaugeVer.GetInfiniteLine().GetIntersection(lineGaugeSubHor.GetInfiniteLine());
	
	pView->GetLayer(0)->DrawShape(dptCrossSubVer.MakeCrossHair(),LIME,5,true);


	//////////////////////////////////////////////////////////////////////////
	if(nChNum == CRACK_RIGHT)
	{
		//////////////////////////////////////////////////////////////////////////
		m_CrossCcutLength_RX = 0;
		m_CrossCcutLength_RY = 0;
		CString strCcutRX, strCcutRY;

		m_CrossCcutLength_RX = Pixel2Real(sqrt(pow((dptCross.x - dptCrossSubHor.x),2) + pow((dptCross.y - dptCrossSubHor.y),2)));
		m_CrossCcutLength_RY = Pixel2Real(sqrt(pow((dptCross.x - dptCrossSubVer.x),2) + pow((dptCross.y - dptCrossSubVer.y),2)));
		strCcutRX.Format(_T("Length : %.3f"), m_CrossCcutLength_RX);
		strCcutRY.Format(_T("Length : %.3f"), m_CrossCcutLength_RY);

		//Data Set
		//sClientData.m_dblCcutLengthRX = m_CrossCcutLength_RX;
		//sClientData.m_dblCcutLengthRY = m_CrossCcutLength_RY;


		//CCut Alram Skip
// 		if(0/*Check Box*/)
// 		{
// 			if(pModel.bUsedCcutLengthAlram_ConditionOR)
// 			{
// 				if((m_CrossCcutLength_RX > (pModel.dblCcutLengthBase +pModel.dblCcutLengthOffSetP)) || (m_CrossCcutLength_RX < (pModel.dblCcutLengthBase -pModel.dblCcutLengthOffSetM)) && (m_CrossCcutLength_RY > (pModel.dblCcutLengthBase +pModel.dblCcutLengthOffSetP)) || (m_CrossCcutLength_RY < (pModel.dblCcutLengthBase -pModel.dblCcutLengthOffSetM)))
// 				{
// 					pLayerOperator->DrawString(dptCrossSubHor, strCcutRX, LIGHTRED, VISION_LAYER_TRANSPARENCY_COLOR, 20);
// 					pLayerOperator->DrawString(dptCrossSubVer, strCcutRY, LIGHTRED, VISION_LAYER_TRANSPARENCY_COLOR, 20);
// 					sClientData.m_bCcutLengthErrorR = false;
// 
// 					CRect crTempNg;
// 					crTempNg.left = dptCross.x - 100; 
// 					crTempNg.top = dptCross.y - 100;
// 					crTempNg.right = dptCross.x + 100;
// 					crTempNg.bottom = dptCross.y + 100;
// 
// 					m_vctDefectCcutLength[pInspectionInfo->GetChannelNo()].push_back(&crTempNg);
// 					m_pVision->WriteLogUser(_T("== Ccut Length NG == Ccut Length NG %d"), pInspectionInfo->GetChannelNo());
// 				}
// 				else
// 				{
// 					pLayerOperator->DrawString(dptCrossSubHor, strCcutRX, LIME, VISION_LAYER_TRANSPARENCY_COLOR, 20);
// 					pLayerOperator->DrawString(dptCrossSubVer, strCcutRY, LIME, VISION_LAYER_TRANSPARENCY_COLOR, 20);
// 					sClientData.m_bCcutLengthErrorR = true;
// 				}
// 			}
// 			else
// 			{
// 				if((m_CrossCcutLength_RX > (pModel.dblCcutLengthBase +pModel.dblCcutLengthOffSetP)) || (m_CrossCcutLength_RX < (pModel.dblCcutLengthBase -pModel.dblCcutLengthOffSetM)) || (m_CrossCcutLength_RY > (pModel.dblCcutLengthBase +pModel.dblCcutLengthOffSetP)) || (m_CrossCcutLength_RY < (pModel.dblCcutLengthBase -pModel.dblCcutLengthOffSetM)))
// 				{
// 					pLayerOperator->DrawString(dptCrossSubHor, strCcutRX, LIGHTRED, VISION_LAYER_TRANSPARENCY_COLOR, 20);
// 					pLayerOperator->DrawString(dptCrossSubVer, strCcutRY, LIGHTRED, VISION_LAYER_TRANSPARENCY_COLOR, 20);
// 					sClientData.m_bCcutLengthErrorR = false;
// 
// 					CRect crTempNg;
// 					crTempNg.left = dptCross.x - 100; 
// 					crTempNg.top = dptCross.y - 100;
// 					crTempNg.right = dptCross.x + 100;
// 					crTempNg.bottom = dptCross.y + 100;
// 
// 					m_vctDefectCcutLength[pInspectionInfo->GetChannelNo()].push_back(&crTempNg);
// 					m_pVision->WriteLogUser(_T("== Ccut Length NG == Ccut Length NG %d"), pInspectionInfo->GetChannelNo());
// 				}
// 				else
// 				{
// 					pLayerOperator->DrawString(dptCrossSubHor, strCcutRX, LIME, VISION_LAYER_TRANSPARENCY_COLOR, 20);
// 					pLayerOperator->DrawString(dptCrossSubVer, strCcutRY, LIME, VISION_LAYER_TRANSPARENCY_COLOR, 20);
// 					sClientData.m_bCcutLengthErrorR = true;
// 				}
// 			}
// 		}
// 		else
// 		{
// 			pLayerOperator->DrawString(dptCrossSubHor, strCcutRX, LIME, VISION_LAYER_TRANSPARENCY_COLOR, 20);
// 			pLayerOperator->DrawString(dptCrossSubVer, strCcutRY, LIME, VISION_LAYER_TRANSPARENCY_COLOR, 20);
// 			sClientData.m_bCcutLengthErrorR = true;
// 		}

		//////////////////////////////////////////////////////////////////////////
	}
	//////////////////////////////////////////////////////////////////////////

	CRavidRect<double> rChipping;
	rChipping.left = pRect->left;
	rChipping.top = __max(dptCrossSubHor.y, dptCrossSubVer.y);
	rChipping.right = pRect->right;
	rChipping.bottom = pRect->bottom;
	*pRect = rChipping;
	//memcpy(pRect, &rChipping, sizeof(RECT));

	////////////////////////////////////////////////////////////////////////////////////////////////
	//Ccut_Chipping Inspect Add
	CRavidRect<double> crCcut;
	crCcut.left = __min(dptCrossSubVer.x,dptCrossSubHor.x)-10;
	crCcut.top = __min(dptCrossSubVer.y,dptCrossSubHor.y);
	crCcut.right = __max(dptCrossSubVer.x,dptCrossSubHor.x)+10;
	crCcut.bottom = __max(dptCrossSubVer.y,dptCrossSubHor.y);

	pView->GetLayer(0)->DrawShape(crCcut,YELLOW,2);

	//////////////////////////////////////////////////////////////////////////////////////



	//Chipping
	CRavidPoint<double> dptCenter;
	CRavidLine<double> lineChipping;
	
	
	lineGauge.SetThreshold(10);
	lineGauge.SetMinimumAmplitude(10);
	lineGauge.SetThickness(4);
	lineGauge.SetSamplingStep(1.000);
	lineGauge.SetOutLiersThreshold(1.000);
	lineGauge.SetNumOfPass(2);

	//lineGauge.SetTolerance(crCcut.Width()/2);
	//lineGauge.SetLength(crCcut.Height());

	//	lineChipping.SetTransitionType(ETransitionType_Wb);
	//	lineChipping.SetTransitionChoice(ETransitionChoice_NthFromEnd/*ETransitionChoice_LargestAmplitude*/);

	if(nChNum == CRACK_LEFT)
	{
		//	lineChipping.SetAngle(45.0f);
		lineGauge.SetTransitionType(CLineGauge::ETransitionType_BW);
		lineGauge.SetTransitionChoice(CLineGauge::ETransitionChoice_End);//
		lineGauge.SetMeasurementRegion(crCcut, CLineGauge::EDirectionType::EDirectionType_RtoL);
	
	}
	else
	{
		lineGauge.SetTransitionType(CLineGauge::ETransitionType_WB);
		lineGauge.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//
		lineGauge.SetMeasurementRegion(crCcut, CLineGauge::EDirectionType::EDirectionType_RtoL);

		
	}



	if(lineGauge.Measure(pImgInfo)!= EAlgorithmResult_OK)
	{
		pView->GetLayer(0)->DrawShape(crCcut,LIGHTRED,1);
		return false;
	}

	vctMeasuredValidPoints.clear();
	vctMeasuredInvalidPoints.clear();
	lineGauge.GetMeasuredObject(lineChipping);
	lineGauge.GetMeasuredValidPoints(vctMeasuredValidPoints);
	lineGauge.GetMeasuredInvalidPoints(vctMeasuredInvalidPoints);


	dptCenter = lineChipping.GetCenter();
	// 		pLayerOperator->DrawString( dptCenter.x, dptCenter.y, strtemp, LIME, VISION_LAYER_TRANSPARENCY_COLOR, 300, true);

	for(size_t i=0; i<vctMeasuredValidPoints.size(); i++)
		pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(),LIME,2,true);


	CRavidRect<double> rChippingCcut;
	bool IsCrackStart = false;

	rChippingCcut.left = 10000;
	rChippingCcut.right = 0;
	CRavidPoint<double>	dRotPt;
	BOOL	bCrack;
	long nCntCrkHeight = 0;
	bool bRtnNG = false;
	bool IsCrack = false;


	CRavidPoint<double> dptLineChipping = lineChipping.GetCenter();
	double dblAngle = lineChipping.GetAngle();

	for(int i=0; i<(int)crCcut.GetHeight(); i++)
	{
		if((size_t)i >= vctMeasuredValidPoints.size())
			continue;

		CRavidRect<double> rScanRect(crCcut);

		//pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i))
		//pLayerAdministrator->DrawCrossLine(vctPointChipping.at(i), 2, 3, true, LIME);
		if(nChNum == CRACK_LEFT)
		{
			dRotPt.x = dptLineChipping.x - ((int)crCcut.GetHeight()/2- i)/tan((dblAngle)*(PI/180));
			dRotPt.y = crCcut.top + i;
		}
		else
		{
			dRotPt.x = dptLineChipping.x - ((int)crCcut.GetHeight()/2- i)/tan((dblAngle)*(PI/180));
			dRotPt.y = crCcut.top + i;
		}

		pView->GetLayer(0)->DrawShape(dRotPt.MakeCrossHair(),LIGHTRED,2,true);
		//pLayerAdministrator->DrawCrossLine(dRotPt.x,dRotPt.y, 2, 2, true, LIGHTRED);


		//	float n_Lenght_X = fabs(dRotPt.x - vctPointChipping.at(i).x);
		float n_Limit_x = (float)Real2Pixel((nChNum == CRACK_LEFT) ? 0.55f: 0.55f) ;

		for(size_t k=0; k<vctMeasuredValidPoints.size();k++)
		{
			if(fabs(dRotPt.y - vctMeasuredValidPoints.at(k).y) < 1)
			{
				float n_Lenght_X = (float)fabs(dRotPt.x - vctMeasuredValidPoints.at(k).x);
				pView->GetLayer(0)->DrawShape(CRavidLine<double>(dRotPt,vctMeasuredValidPoints.at(i)),LIGHTRED,1);
				//pLayerAdministrator->DrawLine(dRotPt.x,dRotPt.y,vctPointChipping.at(k).x,vctPointChipping.at(k).y, 1,LIGHTRED);

				if(n_Lenght_X > /*3*/n_Limit_x)
				{
					bCrack = true;
					nCntCrkHeight ++;

					if(nChNum == CRACK_LEFT)
					{
						rChippingCcut.right = __max(vctMeasuredValidPoints.at(k).x, rChippingCcut.right);
						rChippingCcut.right = __max(dRotPt.x, rChippingCcut.right);

						rChippingCcut.left = __min(vctMeasuredValidPoints.at(k).x, rChippingCcut.left);
						rChippingCcut.left = __min(dRotPt.x, rChippingCcut.left);
					}

					if(nChNum == CRACK_RIGHT)
					{
						rChippingCcut.right = __max(vctMeasuredValidPoints.at(k).x, rChippingCcut.right);
						rChippingCcut.right = __max(dRotPt.x, rChippingCcut.right);

						rChippingCcut.left = __min(vctMeasuredValidPoints.at(k).x, rChippingCcut.left);
						rChippingCcut.left = __min(dRotPt.x, rChippingCcut.left);
					}

					rChippingCcut.bottom = vctMeasuredValidPoints.at(k).y;


					if(!IsCrackStart)
					{
						IsCrackStart = true;
						rChippingCcut.left = dRotPt.x;
						rChippingCcut.top = vctMeasuredValidPoints.at(k).y;

						if(nChNum == CRACK_LEFT)
							rChippingCcut.right = dRotPt.x;

						if(nChNum == CRACK_RIGHT)
							rChippingCcut.right = dRotPt.x;


						rChippingCcut.bottom = vctMeasuredValidPoints.at(k).y;
					}

					if( rChippingCcut.bottom <= vctMeasuredValidPoints.at(k).y + 0.5 )
					{
						float nY = (float)Real2Pixel((nChNum == CRACK_LEFT)?0.55f:0.552f);
						if(nCntCrkHeight > nY)
						{
							bRtnNG = true;
							IsCrack = false;

						}
					}


				}
				else 
				{					
					if( nCntCrkHeight > Pixel2Real((nChNum == CRACK_LEFT)?0.55:0.55))
					{
						if(IsCrackStart)
						{
							bRtnNG = true;
							IsCrack = false;
							IsCrackStart = false;

							float fWidth =  (float)Real2Pixel((nChNum == CRACK_LEFT)?0.55f:0.55f);
							float fHeight = (float)Real2Pixel((nChNum == CRACK_LEFT)?0.55f:0.55f);


							if( (abs(rChippingCcut.right - rChippingCcut.left) > fWidth) &&  (abs(rChippingCcut.bottom - rChippingCcut.top) > fHeight) )
							{

								rChippingCcut.top = rChippingCcut.top-2;
								rChippingCcut.bottom = rChippingCcut.bottom + 2;
								m_vctDefectChipping[nChNum].push_back(rChippingCcut);
								//m_pVision->WriteLogUser(_T("==========Project========== Top - m_vctDefectChipping[0] Cnt : [%d]"), m_vctDefectChipping[0].size());
								//m_pVision->WriteLogUser(_T("==========Project========== Top - m_vctDefectChipping[1] Cnt : [%d]"), m_vctDefectChipping[1].size());

								//m_pVision->WriteLogUser(_T("==========Project========== Ccut Top Chipping - Area Left : %d"), rChippingCcut.left);
								//m_pVision->WriteLogUser(_T("==========Project========== Ccut Top Chipping - Area Right : %d"), rChippingCcut.right);
								//m_pVision->WriteLogUser(_T("==========Project========== Ccut Top Chipping - Area Top : %d"), rChippingCcut.top);
								//m_pVision->WriteLogUser(_T("==========Project========== Ccut Top Chipping - Area Bottom : %d"), rChippingCcut.bottom);

								pView->GetLayer(0)->DrawShape(rChippingCcut,LIGHTRED,1);
								CString strDaga;
								strDaga.Format(_T(""));
								CRavidPoint<double>rpDrawPoint(rChippingCcut.left,rChippingCcut.top);
								rpDrawPoint.x += 200;
								pView->GetLayer(0)->DrawText(rpDrawPoint, _T("<--Chipping"),LIGHTRED,TRANSPARENCY, 20);

								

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

	CRavidRect<double> crCrack;
	if(nChNum == CRACK_LEFT)
	{
		
		crCrack.left = __min(dptCrossSubVer.x,dptCrossSubHor.x);
		crCrack.top = __min(dptCrossSubVer.y,dptCrossSubHor.y);
		crCrack.right = __max(dptCrossSubVer.x,dptCrossSubHor.x);
		crCrack.bottom = __max(dptCrossSubVer.y,dptCrossSubHor.y);
	}
	else
	{
		
		crCrack.left = __min(dptCrossSubVer.x,dptCrossSubHor.x);
		crCrack.top = __min(dptCrossSubVer.y,dptCrossSubHor.y);
		crCrack.right = __max(dptCrossSubVer.x,dptCrossSubHor.x);
		crCrack.bottom = __max(dptCrossSubVer.y,dptCrossSubHor.y);
	}

	if(crCrack.left < 0) crCrack.left = 0;
	if(crCrack.top < 0) crCrack.top = 0;
	if(crCrack.right > (int)pImgInfo->GetSizeX()-1) crCrack.right = (int)pImgInfo->GetSizeX()-1;
	if(crCrack.bottom > (int)pImgInfo->GetSizeY()-1) crCrack.bottom = (int)pImgInfo->GetSizeY()-1;

	pView->GetLayer(0)->DrawShape(crCrack,LIME,1);

	CRavidImage ImgTemp(pImgInfo);
	BYTE* pImgData = ImgTemp.GetBuffer();
	int nWidth = (int)ImgTemp.GetSizeX();

	CRgn sRgn;
	std::vector<CRavidPoint<double>> vctPolygon;
	//	DPOINT dptPolygunTemp;

	CRavidRect<double> crRegionPolygon;
	

	crRegionPolygon.left = 10000;
	crRegionPolygon.top = 10000;
	crRegionPolygon.right = -10000;
	crRegionPolygon.bottom = -10000;

	if(nChNum == CRACK_LEFT)
	{
		CLineGauge lineCrack_Gauge;

		CRavidPoint<double> dptCenterCrack;
		CRavidLine<double> lineCrack;

		std::vector<CRavidPoint<double> > vctMeasuredValidPoints;
		std::vector<CRavidPoint<double> > vctMeasuredInvalidPoints;

		lineCrack_Gauge.SetThreshold(10);
		lineCrack_Gauge.SetMinimumAmplitude(10);
		lineCrack_Gauge.SetThickness(4);
		lineCrack_Gauge.SetSamplingStep(1.000);
		lineCrack_Gauge.SetOutLiersThreshold(1.000);
		lineCrack_Gauge.SetNumOfPass(2);

		//lineCrack_Gauge.SetTolerance(crCcut.Width()/2);
		//lineCrack_Gauge.SetLength(crCcut.Height());

		//	lineChipping.SetTransitionType(ETransitionType_Wb);

		lineCrack_Gauge.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//

		

		if(nChNum == CRACK_LEFT)
		{
			//lineCrack.SetAngle(-90.0f);
			lineCrack_Gauge.SetMeasurementRegion(crCcut, CLineGauge::EDirectionType::EDirectionType_LtoR);

			//lineCrack.SetTransitionType(ETransitionType_Wb/*ETransitionType_Bw*/);
			lineCrack_Gauge.SetTransitionType(CLineGauge::ETransitionType_WB);
		}
		else
		{
			//lineCrack.SetAngle(90.0f);
			lineCrack_Gauge.SetMeasurementRegion(crCcut, CLineGauge::EDirectionType::EDirectionType_RtoL);

			//lineCrack.SetTransitionType(ETransitionType_Wb);
			lineCrack_Gauge.SetTransitionType(CLineGauge::ETransitionType_WB);
		}


	

		
		if(lineCrack_Gauge.Measure(pImgInfo) != EAlgorithmResult_OK)
		{
			
			//pLayerOperator->DrawRectangle(crCrack, 1, LIGHTRED);
			pView->GetLayer(0)->DrawShape(crCrack,LIGHTRED,1);

			return false;
		}

		vctMeasuredValidPoints.clear();
		vctMeasuredInvalidPoints.clear();
		lineCrack_Gauge.GetMeasuredObject(lineCrack);
		lineCrack_Gauge.GetMeasuredValidPoints(vctMeasuredValidPoints);

		
		dptCenterCrack = lineCrack.GetCenter();

		

		for(size_t i=0; i<vctMeasuredValidPoints.size(); i++)
			pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(),  LIGHTBLUE, 3, true);

		pView->GetLayer(0)->DrawShape(lineCrack.GetCenter(),LIGHTRED, 5,true );
		//pView->GetLayer(0)->DrawShape(crCrack.left + crCrack.Width()/2,crCrack.top + crCrack.Height()/2, 5, 5, true, LIME);


		///////////////////////////////////////////////////////////////////////////////
		double dblCcutDistance1, dblCcutDistance2;
		dblCcutDistance1 = abs(0.6 / sin((lineCrack.GetAngle())*(PI/180)));
		dblCcutDistance2 = abs(0.6 / sin((lineCrack.GetAngle())*(PI/180)));

		double dblMinPointY = 0;

		for(auto iter = vctMeasuredValidPoints.begin(); iter != vctMeasuredValidPoints.end(); ++iter)
			dblMinPointY = __max(dblMinPointY, iter->y);

		if(crCrack.bottom >= dblMinPointY)
			crCrack.bottom = dblMinPointY + Real2Pixel(0.55);
		else if(crCrack.bottom <= dblMinPointY)
			crCrack.bottom = crCrack.bottom + Real2Pixel(0.55);

		///////////////////////////////////////////////////////////////////////////////
		double dblMinPointX = 0;
		//double dblMaxPointX = 0;

		for(auto iter = vctMeasuredValidPoints.begin(); iter != vctMeasuredValidPoints.end(); ++iter)
			dblMinPointX = __max(dblMinPointX, iter->x);


		if(crCrack.right >= dblMinPointX)
			crCrack.right = dblMinPointX + Real2Pixel(0.55);
		else if(crCrack.right < dblMinPointX)
			crCrack.right = crCrack.right + Real2Pixel(0.55);
		////////////////////////////////////////////////////////////////////////////////

		pView->GetLayer(0)->DrawShape(crCrack,SKYBLUE,2);
		
		std::vector<CRavidPoint<double>> vctPointMask;
		vctPointMask.clear();

		////////////////////////////////////////////////////////////////////////////////////
		dblAngle = lineCrack.GetAngle();
		CRavidPoint<double> dptLineCrack = lineCrack.GetCenter();

		for(int i=0; i<crCrack.GetHeight(); i++)
		{
			int nGap_x = (int)(crCrack.GetWidth()/2 - dptLineCrack.x);
			int nGap_y = (int)(crCrack.GetHeight()/2 - dptLineCrack.y);

			dRotPt.x = dptLineCrack.x - (dptLineCrack.y - crCrack.top - i)/tan((dblAngle)*(PI/180));
			dRotPt.y = crCrack.top + i;

			pView->GetLayer(0)->DrawShape(dRotPt.MakeCrossHair(),LIGHTRED,2,true);
			//pLayerAdministrator->DrawCrossLine(dRotPt.x,dRotPt.y, 2, 2, true, LIGHTRED);

			if(crCrack.left <= dRotPt.x+ Real2Pixel(dblCcutDistance1))
			{
				for(int x= (int)crCrack.left; x< (int)(dRotPt.x+ Real2Pixel(dblCcutDistance1)); x++)
				{
					pView->GetLayer(0)->DrawShape(CRavidPoint<double>(x,dRotPt.y),LIME,2,true);
					//pLayerAdministrator->DrawCrossLine((double)x,dRotPt.y, 2, 2, true, LIME);
					pImgData[(int)(nWidth * dRotPt.y + x)] = 255;
				}
			}
			///////////////////////////////////////////////////////////////////////////////
			for(int subX=(int)crCrack.left; subX<(int)(crCrack.left + Real2Pixel(0.55)); ++subX)
			{
				pView->GetLayer(0)->DrawShape(CRavidPoint<double>(subX,dRotPt.y),LIME,2,true);
				//pLayerAdministrator->DrawCrossLine((double)subX,dRotPt.y, 2, 2, true, LIME);
				pImgData[(int)(nWidth * dRotPt.y + subX)] = 255;
			}
			///////////////////////////////////////////////////////////////////////////////

			///////////////////////////////////////////////////////////////////////////////
			if(i <= Real2Pixel(0.55))
			{
				for(int subY = (int)(crCrack.left + Real2Pixel(0.55)); subY <= crCrack.right; ++subY)
				{
					pView->GetLayer(0)->DrawShape(CRavidPoint<double>(subY,dRotPt.y),LIME,2,true);
					//pLayerAdministrator->DrawCrossLine((double)subY,dRotPt.y, 2, 2, true, LIME);
					pImgData[(int)(nWidth * dRotPt.y + subY)] = 255;
				}
			}
			///////////////////////////////////////////////////////////////////////////////
		}
		///////////////////////////////////////////////////////////////////////////////
		CRavidPoint<double> ptTemp;

		//		dRotPt.x = lineCrack.GetMeasuredCenter().x - (lineCrack.GetMeasuredCenter().y - crCrack.top - i)/tan((lineCrack.GetMeasuredAngle())*(PI/180));

		//ptTemp = crCrack.TopLeft();
		ptTemp.x = crCrack.left;
		ptTemp.y = crCrack.top;

		vctPointMask.push_back(ptTemp);

		//////////////////////////////////////////////////////////////////////////
		ptTemp.x = crCrack.right;
		ptTemp.y = crCrack.top;
		vctPointMask.push_back(ptTemp);
		//////////////////////////////////////////////////////////////////////////

		//////////////////////////////////////////////////////////////////////////
		ptTemp.x = crCrack.right;
		ptTemp.y = crCrack.top + Real2Pixel(0.55);
		vctPointMask.push_back(ptTemp);
		//////////////////////////////////////////////////////////////////////////

		///////////////////////////////////////////////////////////////////////////////
		dRotPt.x = dptLineCrack.x - (dptLineCrack.y - crCrack.top - (Real2Pixel(0.55)))/tan((dblAngle)*(PI/180));
		ptTemp.x = (dRotPt.x + Real2Pixel(dblCcutDistance1));
		ptTemp.y = crCrack.top + Real2Pixel(0.55);
		vctPointMask.push_back(ptTemp);
		///////////////////////////////////////////////////////////////////////////////

		///////////////////////////////////////////////////////////////////////////////
		ptTemp.x = crCrack.left + Real2Pixel(0.55);
		//ptTemp.y = crCrack.top + Real2Pixel(pModel.dblCcut_LeftBtm_Left);
		for(int i=0; i<crCrack.GetHeight(); ++i)
		{
			dRotPt.x = dptLineCrack.x - (dptLineCrack.y - crCrack.top - i)/tan((dblAngle)*(PI/180));
			if(dRotPt.x + Real2Pixel(dblCcutDistance1) <= crCrack.left + Real2Pixel(0.55))
			{
				ptTemp.y = crCrack.top + i;
				break;
			}
		}
		vctPointMask.push_back(ptTemp);
		///////////////////////////////////////////////////////////////////////////////

		///////////////////////////////////////////////////////////////////////////////
		ptTemp.x = crCrack.left + Real2Pixel(0.55);
		ptTemp.y = crCrack.bottom;
		vctPointMask.push_back(ptTemp);
		///////////////////////////////////////////////////////////////////////////////

		///////////////////////////////////////////////////////////////////////////////
		ptTemp.x = crCrack.left;
		ptTemp.y = crCrack.bottom;
		vctPointMask.push_back(ptTemp);
		///////////////////////////////////////////////////////////////////////////////

		//pView->GetLayer(0)->DrawShape(&vctPointMask,BLUE,3,true);
		//폴리라인...
		//pLayerOperator->DrawPolyline(&vctPointMask, 3, BLUE, true);

		m_csCcut.Lock();
		POINT* pPt = new POINT[vctPointMask.size()];
		m_csCcut.Unlock();
		if(pPt)
		{
			for(size_t i = 0; i < vctPointMask.size(); ++i)
				pPt[i] = vctPointMask.at(i);

			sRgn.CreatePolygonRgn(pPt, (int)vctPointMask.size(), ALTERNATE);

			m_csCcut.Lock();
			delete [] pPt;
			pPt = nullptr;
			m_csCcut.Unlock();
		}
		///////////////////////////////////////////////////////////////////////////////
	}
	else
	{
		bool bCutGrind = false;
		CRavidPoint<double> dptCenterCrack;
		CRavidLine<double> lineCrack;

		CLineGauge lineCrack_Gauge;



		std::vector<CRavidPoint<double> > vctMeasuredValidPoints;
		std::vector<CRavidPoint<double> > vctMeasuredInvalidPoints;



		
		lineCrack_Gauge.SetThreshold(10);
		lineCrack_Gauge.SetMinimumAmplitude(10);
		lineCrack_Gauge.SetThickness(4);
		lineCrack_Gauge.SetSamplingStep(1.000);
		lineCrack_Gauge.SetOutLiersThreshold(1.000);
		lineCrack_Gauge.SetNumOfPass(2);
		//lineCrack.SetTolerance(crCcut.Width()/2);
		//lineCrack.SetLength(crCcut.Height());
		
		//////////////////////////////////////////////////////////////////////////


		//	lineChipping.SetTransitionType(ETransitionType_Wb);
		lineCrack_Gauge.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);

		if(nChNum == CRACK_LEFT)
		{
			lineCrack_Gauge.SetTransitionType(CLineGauge::ETransitionType_WB);
			lineCrack_Gauge.SetMeasurementRegion(crCcut, CLineGauge::EDirectionType::EDirectionType_LtoR);
			//lineCrack.SetAngle(-90.0f);
			//lineCrack.SetTransitionType(ETransitionType_Wb/*ETransitionType_Bw*/);
		}
		else
		{
			lineCrack_Gauge.SetTransitionType(CLineGauge::ETransitionType_WB);
			lineCrack_Gauge.SetMeasurementRegion(crCcut, CLineGauge::EDirectionType::EDirectionType_RtoL);
			//lineCrack.SetAngle(90.0f);
		//	lineCrack.SetTransitionType(ETransitionType_Wb);
		}

	

		
		
		if(lineCrack_Gauge.Measure(pImgInfo) != EAlgorithmResult_OK)
		{
			
			return false;
		}

		vctMeasuredValidPoints.clear();
		vctMeasuredInvalidPoints.clear();
		lineCrack_Gauge.GetMeasuredObject(lineChipping);
		lineCrack_Gauge.GetMeasuredValidPoints(vctMeasuredValidPoints);
		lineCrack_Gauge.GetMeasuredInvalidPoints(vctMeasuredInvalidPoints);

		dptCenterCrack = lineCrack.GetCenter();

	
		for(size_t i=0; i<vctMeasuredValidPoints.size(); i++)
			pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(),LIME,3,true);
		//	pLayerAdministrator->DrawCrossLine(vctPointCrack.at(i), 2, 3, true, LIME);

// 		pLayerOperator->DrawCrossLine(lineCrack.GetMeasuredCenter(), 5, 5, true, LIGHTRED);
// 		pLayerOperator->DrawCrossLine(crCrack.left + crCrack.Width()/2,crCrack.top + crCrack.Height()/2, 5, 5, true, LIME);


		///////////////////////////////////////////////////////////////////////////////
		double dblCcutDistance1, dblCcutDistance2;
		dblCcutDistance1 = abs(0.6 / sin((lineCrack.GetAngle())*(PI/180)));
		dblCcutDistance2 = abs(0.6 / sin((lineCrack.GetAngle())*(PI/180)));

		if(vctMeasuredValidPoints.size())
		{
			double dblMinPointY = 0;

			for(auto iter = vctMeasuredValidPoints.begin(); iter != vctMeasuredValidPoints.end(); ++iter)
				dblMinPointY = __max(dblMinPointY, iter->y);

			if(crCrack.bottom >= dblMinPointY)
				crCrack.bottom = dblMinPointY + Real2Pixel(0.55);
			else if(crCrack.bottom < dblMinPointY)
				crCrack.bottom = crCrack.bottom - Real2Pixel(0.55);
		}
		///////////////////////////////////////////////////////////////////////////////
		if(vctMeasuredValidPoints.size())
		{
			double dblMinPointX = INT_MAX;
			double dblMaxPointX = 0;

			for(auto iter = vctMeasuredValidPoints.begin(); iter != vctMeasuredValidPoints.end(); ++iter)
			{
				dblMinPointX = __min(dblMinPointX, iter->x);
				dblMaxPointX = __max(dblMaxPointX, iter->x);
			}

			if(crCrack.right <= dblMaxPointX)
				crCrack.right = dblMaxPointX;
			else if(crCrack.right > dblMaxPointX)
				crCrack.right = crCrack.right;


			if(crCrack.left <= dblMinPointX)
				crCrack.left = dblMinPointX - Real2Pixel(0.55);
			else if(crCrack.left > dblMinPointX)
				crCrack.left = crCrack.left - Real2Pixel(0.55);
		}
		pView->GetLayer(0)->DrawShape(crCrack,BLUE,1);

		std::vector<CRavidPoint<double>> vctPointMask;
		vctPointMask.clear();

		dblAngle = lineCrack.GetAngle();
		CRavidPoint<double> dptLineCrack = lineCrack.GetCenter();
		///////////////////////////////////////////////////////////////////////////////
		for(int i=0; i<crCrack.GetHeight()+1; i++)
		{
			int nGap_x = (int)(crCrack.GetWidth()/2 - dptLineCrack.x);
			int nGap_y = (int)(crCrack.GetHeight()/2 - dptLineCrack.y);

			if(bCutGrind)
			{
				dRotPt.x = dptLineCrack.x - (dptLineCrack.y - crCrack.top - i)/tan(45*(PI/180));
			}
			else
			{
				dRotPt.x = dptLineCrack.x - (dptLineCrack.y - crCrack.top - i)/tan((dblAngle)*(PI/180));
			}

			dRotPt.y = crCrack.top + i;

			
			for(int x=(int)crCrack.right; x>dRotPt.x- Real2Pixel(dblCcutDistance2); x--)
			{
				if(x >= crCrack.left)
				{
					pView->GetLayer(0)->DrawShape(CRavidPoint<double>(x,dRotPt.y),LIME,2,true);
					//pLayerAdministrator->DrawCrossLine((double)x,dRotPt.y, 2, 2, true, LIME);
					pImgData[(int)(nWidth * dRotPt.y + x)] = 255;
				}
			}
			
			for(int subX=(int)crCrack.right; subX>crCrack.right - Real2Pixel(0.55); --subX)
			{
				pView->GetLayer(0)->DrawShape(CRavidPoint<double>(subX,dRotPt.y),LIME,2,true);
				//pLayerAdministrator->DrawCrossLine((double)subX,dRotPt.y, 2, 2, true, LIME);
				pImgData[(int)(nWidth * dRotPt.y + subX)] = 255;
			}
			
			if(i <= (Real2Pixel(0.55)))
			{
				for(int subY = (int)(crCrack.right - Real2Pixel(0.55)); subY >= crCrack.left; --subY)
				{
					pView->GetLayer(0)->DrawShape(CRavidPoint<double>(subY,dRotPt.y),LIME,2,true);
					//pLayerAdministrator->DrawCrossLine((double)subY,dRotPt.y, 2, 2, true, LIME);
					pImgData[(int)(nWidth * dRotPt.y + subY)] = 255;
				}
			}
			
		}
		///////////////////////////////////////////////////////////////////////////////
		CRavidPoint<double> ptTemp;

		

		//ptTemp = crCrack.TopLeft();
		ptTemp.x = crCrack.left;
		ptTemp.y = crCrack.top;

		vctPointMask.push_back(ptTemp);

		//////////////////////////////////////////////////////////////////////////
		ptTemp.x = crCrack.right;
		ptTemp.y = crCrack.top;
		vctPointMask.push_back(ptTemp);
		//////////////////////////////////////////////////////////////////////////

		//////////////////////////////////////////////////////////////////////////
		ptTemp.x = crCrack.right;
		ptTemp.y = crCrack.bottom;
		
		vctPointMask.push_back(ptTemp);
		//////////////////////////////////////////////////////////////////////////

		///////////////////////////////////////////////////////////////////////////////
		ptTemp.x = crCrack.right - Real2Pixel(0.55)+1;
		ptTemp.y = crCrack.bottom;
		
		vctPointMask.push_back(ptTemp);
		///////////////////////////////////////////////////////////////////////////////

		///////////////////////////////////////////////////////////////////////////////
		ptTemp.x = crCrack.right - Real2Pixel(0.55)+1;
		//ptTemp.y = crCrack.top + Real2Pixel(pModel.dblCcut_LeftBtm_Left);
		for(int i=0; i<crCrack.GetHeight(); ++i)
		{
			dRotPt.x = dptLineCrack.x - (dptLineCrack.y - crCrack.top - i)/tan((dblAngle)*(PI/180));
			if(dRotPt.x - Real2Pixel(dblCcutDistance2) >= crCrack.right - Real2Pixel(0.55))
			{
				ptTemp.y = crCrack.top + i -2;
				break;
			}
		}
		vctPointMask.push_back(ptTemp);
		///////////////////////////////////////////////////////////////////////////////

		///////////////////////////////////////////////////////////////////////////////
		dRotPt.x = dptLineCrack.x - (dptLineCrack.y - crCrack.top - (Real2Pixel(0.55)))/tan((dblAngle)*(PI/180));
		ptTemp.x = (dRotPt.x - Real2Pixel(dblCcutDistance2));
		ptTemp.y = crCrack.top + Real2Pixel(0.55);
		vctPointMask.push_back(ptTemp);
		///////////////////////////////////////////////////////////////////////////////

		///////////////////////////////////////////////////////////////////////////////
		ptTemp.x = crCrack.left;
		ptTemp.y = crCrack.top + Real2Pixel(0.55);
		vctPointMask.push_back(ptTemp);
		///////////////////////////////////////////////////////////////////////////////

		//폴리라인..
		//pLayerOperator->DrawPolyline(&vctPointMask, 3, BLUE, true);

		m_csCcut.Lock();
		POINT* pPt = new POINT[vctPointMask.size()];
		m_csCcut.Unlock();
		if(pPt)
		{
			for(size_t i = 0; i < vctPointMask.size(); ++i)
				pPt[i] = vctPointMask.at(i);

			sRgn.CreatePolygonRgn(pPt, (int)vctPointMask.size(), ALTERNATE);

			m_csCcut.Lock();
			delete [] pPt;
			pPt = nullptr;
			m_csCcut.Unlock();
		}
		///////////////////////////////////////////////////////////////////////////////
	}

// 	CAlgMvtImage aMvt;
// 	CAlgOevImage oev;
// 
// 	int pGV = 0;
// 	aMvt.GetAverageGV(&ImgTemp, crCrack, &pGV);
// 
// 	CAlgOevBlobSingle oevBlobDefect;
// 	switch(nChNum)
// 	{
// 	case 0: oevBlobDefect.SetAbsoluteThreshold(pGV -pModel.lDefectGv1); break;
// 	case 1: oevBlobDefect.SetAbsoluteThreshold(pGV -pModel.lDefectGv2); break;
// 	}
// 
// 	oevBlobDefect.SetMode(EGrayscaleSingleThreshold_Absolute);
// 	oevBlobDefect.SetColorLayer(eBlobColorLayer_Black);
// 
// 	if(oevBlobDefect.Encode(&ImgTemp/*pImgInfo*/, &crCrack))
// 	{
// 		switch(nChNum)
// 		{
// 		case 0:
// 			{
// 				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth/*EFeature_EllipseWidth*/,Real2Pixel(pModel.lDefectSizeCcut_X1), ESingleThresholdMode_GreaterEqual);
// 				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight/*EFeature_EllipseHeight*/,Real2Pixel(pModel.lDefectSizeCcut_Y1), ESingleThresholdMode_GreaterEqual);
// 			}
// 			break;
// 		case 1:
// 			{
// 				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth/*EFeature_EllipseWidth*/,Real2Pixel(pModel.lDefectSizeCcut_X2), ESingleThresholdMode_GreaterEqual);
// 				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight/*EFeature_EllipseHeight*/,Real2Pixel(pModel.lDefectSizeCcut_Y2), ESingleThresholdMode_GreaterEqual);
// 			}
// 			break;
// 		}
// 
// 		std::vector<RECT> vctDefectBlack;
// 		vctDefectBlack.clear();
// 		vctDefectBlack = oevBlobDefect.GetPositionRect();
// 		CString strNG;
// 
// 		for(auto iter = vctDefectBlack.begin(); iter != vctDefectBlack.end(); ++iter)
// 		{
// 			CRect crDefect(*iter/*crCrack*/);
// 			crDefect.top -= 2;
// 			crDefect.left -= 2;
// 			crDefect.right += 2;
// 			crDefect.bottom += 2;
// 			
// 			if(sRgn.PtInRegion(crDefect.left, crDefect.top) || sRgn.PtInRegion(crDefect.right, crDefect.top) || sRgn.PtInRegion(crDefect.left, crDefect.bottom) || sRgn.PtInRegion(crDefect.right, crDefect.bottom))
// 			{
// 				pLayerOperator->DrawRectangle(crDefect, 1, LIGHTRED);
// 
// 				
// 				strNG.Format(_T("<크렉>"));
// 				pLayerOperator->DrawString(crDefect.right, crDefect.top,strNG,LIGHTRED,VISION_LAYER_TRANSPARENCY_COLOR,20);
// 
// 				m_vctDefectCrack[nChNum].push_back(crDefect/*crRectCrack*/);
// 				
// 			}
// 			else if(!sRgn.PtInRegion(crDefect.left, crDefect.top) && !sRgn.PtInRegion(crDefect.right, crDefect.top) && !sRgn.PtInRegion(crDefect.left, crDefect.bottom) && !sRgn.PtInRegion(crDefect.right, crDefect.bottom))
// 			{
// 				pLayerOperator->DrawRectangle(crDefect, 1, BLUE);
// 				strNG.Format(_T("<이물>"));
// 				pLayerOperator->DrawString(crDefect.right, crDefect.top,strNG,BLUE,VISION_LAYER_TRANSPARENCY_COLOR,20);
// 			}
// 		}
// 	}

	

	return true;
}

bool CInspector_Crack::Find_CcutBtm(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRavidRect<double>* pRect)
{
	return false;
}

bool CInspector_Crack::Find_Crack2(Ravid::Algorithms::CRavidImage * pImgInfoData, int nChannel, int nShot, CRavidRect<double>* pRect)
{
	bool bResult = false;

	do 
	{
		CRavidPoint<double>rpDraw;
		CRavidRect<double>rrDraw;

		CImageViewCustom* pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChannel));
		if(!pView)
			break;

		CRavidImage pImgInfo(pImgInfoData);

		//model open

		CRavidImage ImgTemp(pImgInfoData);
		CRavidImage ImgTemp2(pImgInfoData);




		//CAlgMvtMask algMask;
		int nChNum = nChannel;
		int nBlock = 2500;//2000;
		CRavidRect<double> crInspect(pRect);
		if(nShot == 0)
		{
			if(nChNum == CRACK_LEFT)
			{
				crInspect.top = pRect->top + Real2Pixel(0.5);
			}
			else
			{
				crInspect.top = pRect->top + Real2Pixel(0.5);
			}
		}

		if(nShot ==  theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetTotalShotCount() - 1)
		{
			if(nChNum == CRACK_LEFT)
			{
				crInspect.bottom = pRect->bottom - Real2Pixel(0.5);
			}
			else
			{
				crInspect.bottom = pRect->bottom - Real2Pixel(0.5);
			}
		}

		int lWidth = (int)crInspect.GetWidth();
		int lHeight = (int)crInspect.GetHeight();

		int nDevision_X = lWidth / (nBlock - 15) + 1;
		int nDevision_Y = lHeight / (nBlock - 15) + 1;

		LPRECT pCrackRect = new RECT[nDevision_Y];
		ZeroMemory(pCrackRect, sizeof(RECT) * nDevision_Y);
		
		//memset(pCrackRect, 0x00, sizeof(LPRECT)*nDevision_Y);

		CRavidRect<int>rr;
		CRavidRect<double>rrTemp;

		for(int Dev_y = 0; Dev_y < nDevision_Y; Dev_y++)
		{
			

			switch(nChNum)
			{
			case CRACK_LEFT:
			{
				pCrackRect[Dev_y].left = (int)crInspect.left;// +pModel.lInspect_Offset_X;
				pCrackRect[Dev_y].right = (int)crInspect.left + 20;
			}
			break;
			case CRACK_RIGHT:
			{
				pCrackRect[Dev_y].left = (int)crInspect.right - 20;
				pCrackRect[Dev_y].right = (int)crInspect.right;
			}
			break;
			}

			if(nShot == 39 && Dev_y == nDevision_Y - 1)
			{
				int z = 0;
			}

			if(Dev_y == nDevision_Y - 1)
			{
				pCrackRect[Dev_y].bottom = (int)crInspect.bottom;// -pModel.lInspect_Offset_BtmY;;
				pCrackRect[Dev_y].top = (int)crInspect.bottom - nBlock;
			}
			else
			{
				if(Dev_y == 0)
				{
					pCrackRect[Dev_y].top = (int)crInspect.top + (nBlock*Dev_y) - (15*Dev_y);// +pModel.lInspect_Offset_TopY;										
					pCrackRect[Dev_y].bottom = pCrackRect[Dev_y].top + nBlock;
				}
				else
				{
					pCrackRect[Dev_y].top = (int)crInspect.top + (nBlock*Dev_y) - (15*Dev_y);
					pCrackRect[Dev_y].bottom = pCrackRect[Dev_y].top + nBlock;
				}

			}

			if(pCrackRect[Dev_y].top < crInspect.top)
			{
				pCrackRect[Dev_y].top = (int)crInspect.top;
			}

			if(pCrackRect[Dev_y].bottom > crInspect.bottom)
			{
				pCrackRect[Dev_y].bottom = (int)crInspect.bottom;
			}
			//확인
			
			rr.left = pCrackRect[Dev_y].left;
			rr.top = pCrackRect[Dev_y].top;
			rr.right = pCrackRect[Dev_y].right;
			rr.bottom = pCrackRect[Dev_y].bottom;

			rrDraw = rr;
			rrDraw.top += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
			rrDraw.bottom += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

			pView->GetLayer(0)->DrawShape(rrDraw,SKYBLUE,4);
			//pLayerAdministrator->DrawRectangle(pCrackRect[Dev_y], 4, YELLOW);

			if(Dev_y == nDevision_Y - 1)
			{
				//확인
				//pLayerOperator->DrawRectangle(pCrackRect[Dev_y], 1, YELLOW);
				pView->GetLayer(0)->DrawShape(rrDraw,YELLOW,1);
			}
		}


		CRavidRect<double> rAlign;
		rAlign.left = 0;
		rAlign.top = /*nShot * */(int)pImgInfo.GetSizeY();
		rAlign.right = (int)pImgInfo.GetSizeX();
		rAlign.bottom = /*(nShot + 1)**/(int)pImgInfo.GetSizeY();

// 		for(int nMask = 0; nMask < 10; nMask++)
// 		{
// 			RECT rRect;
// 
// 			rRect = pModel->ConvertRectStringToRectStructure(pModel.lpszRegionMask[nChNum][nMask]);
// 
// 			RECT rOffset(rRect);
// 
// 			rOffset.left -= 100;
// 			rOffset.top -= 100;
// 			rOffset.right += 100;
// 			rOffset.bottom += 100;
// 
// 			std::vector<SOevFoundPattern> vecFindRect;
// 			vecFindRect.clear();
// 			if((rRect.top > rAlign.top) && (rRect.top < rAlign.bottom) && (rRect.bottom > rAlign.top) && (rRect.bottom < rAlign.bottom))
// 			{
// 				if(pModel.lMaskUsed[nChNum][nMask] == 1)
// 				{
// 					//	vecFindRect = m_OevMaskFind[nChNum][nMask].Find(/*&imgTemp*/pImgInfo, &rOffset);
// 					vecFindRect = m_OevMaskFind[nChNum][nMask].Find(&ImgTemp/*pImgInfo*/, &rOffset);
// 
// 
// 					for(int q = 0; q < (int)vecFindRect.size(); q++)
// 					{
// 						pLayerOperator->DrawRectangle(vecFindRect[q].drcBoundingBox, 1, ORANGE);
// 						CString strMask;
// 						strMask.Format(_T("Mask %d"), nMask + 1);
// 						pLayerOperator->DrawString(vecFindRect[q].drcBoundingBox.right, vecFindRect[q].drcBoundingBox.top, strMask, ORANGE, VISION_LAYER_TRANSPARENCY_COLOR, 20);
// 
// 						algMask.MaskRectangle(&ImgTemp, vecFindRect[q].drcBoundingBox, 255);
// 
// 					}
// 				}
// 			}
// 
// 		}

		for(int Dev_y = 0; Dev_y < nDevision_Y; Dev_y++)
		{

			CRavidPoint<double> dptCenterCrack;
			CRavidLine<double> lineCrack;

			CLineGauge lineCrack_Gauge;

			std::vector<CRavidPoint<double> > vctMeasuredValidPoints;
			std::vector<CRavidPoint<double> > vctMeasuredInvalidPoints;

			CRavidPoint<double> dptCenter;
		

			lineCrack_Gauge.SetTransitionType(CLineGauge::ETransitionType_BW);
			lineCrack_Gauge.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);
			lineCrack_Gauge.SetThreshold(15);
			lineCrack_Gauge.SetMinimumAmplitude(2);
			lineCrack_Gauge.SetThickness(50);
			lineCrack_Gauge.SetSamplingStep(1);
			lineCrack_Gauge.SetOutLiersThreshold(1.000);
			lineCrack_Gauge.SetNumOfPass(2);
			

			
			rrTemp.left		=	(double)pCrackRect[Dev_y].left ;
			rrTemp.top		=	(double)pCrackRect[Dev_y].top;
			rrTemp.right	=	(double)pCrackRect[Dev_y].right;
			rrTemp.bottom	=	(double)pCrackRect[Dev_y].bottom;

			switch(nChNum)
			{
			case CRACK_LEFT:
			{
				lineCrack_Gauge.SetMeasurementRegion(&rrTemp,CLineGauge::EDirectionType::EDirectionType_LtoR);

				//lineCrack.SetAngle(-90.0f);
				//lineCrack.SetCenterXY(pCrackRect[Dev_y].left, pCrackRect[Dev_y].top + (pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top) / 2);
			}
			break;
			case CRACK_RIGHT:
			{
				lineCrack_Gauge.SetMeasurementRegion(&rrTemp, CLineGauge::EDirectionType::EDirectionType_RtoL);

				//lineCrack.SetAngle(90.0f);
				//lineCrack.SetCenterXY(pCrackRect[Dev_y].right, pCrackRect[Dev_y].top + (pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top) / 2);
			}
			break;
			}


			rrDraw = rrTemp;
			rrDraw.top += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
			rrDraw.bottom += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

			
			if(lineCrack_Gauge.Measure(pImgInfo,&rrTemp) != EAlgorithmResult_OK)
			{
				//m_pVision->WriteLogUser(_T("Not Find Top Edge %d_%d"), nShot, Dev_y);
				pView->GetLayer(0)->DrawShape(&rrDraw,LIGHTRED,1);
				//pLayerOperator->DrawRectangle(pCrackRect[Dev_y], 1, LIGHTRED);

				if(pCrackRect != nullptr)
				{
					delete pCrackRect;
					pCrackRect = nullptr;

				}

				return false;
			}

			vctMeasuredValidPoints.clear();
			vctMeasuredInvalidPoints.clear();
			lineCrack_Gauge.GetMeasuredObject(lineCrack);
			lineCrack_Gauge.GetMeasuredValidPoints(vctMeasuredValidPoints);
			lineCrack_Gauge.GetMeasuredInvalidPoints(vctMeasuredInvalidPoints);

			dptCenter = lineCrack.GetCenter();

			rpDraw = dptCenter;
			rpDraw.y += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

			pView->GetLayer(0)->DrawShape(rpDraw.MakeCrossHair(),BLACK,5,true);
			//pLayerOperator->DrawCrossLine(dptCenter, 50, 3, true, LIME);

			
			GetCrackData(nChannel)->dblCrackPos[GetCrackData(nChannel)->lCrackCurveStep] = dptCenter.x;
			

			GetCrackData(nChannel)->lCrackCurveStep++;

			CString strPos;
			strPos.Format(_T("%d"), GetCrackData(nChannel)->lCrackCurveStep);
			//pView->GetLayer(0)->DrawText(rpDraw,strPos,BLUE,TRANSPARENCY,20);
			//pLayerAdministrator->DrawString(dptCenter.x, dptCenter.y, strPos, BLUE, VISION_LAYER_TRANSPARENCY_COLOR, 20);

			

			CRavidRect<double> rCrack;
			bool IsCrackStart = false;

			long nCntCrkHeight = 0;
			bool bRtnNG = false;
			bool IsCrack = false;

			for(size_t i = 0; i <vctMeasuredValidPoints.size(); i++)
			{
				//pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(),YELLOW,2,true);
				//pLayerAdministrator->DrawCrossLine(vctPointCrack.at(i), 2, 2, true, YELLOW);
			}

			if(nShot == 0)
			{
				if(nChNum == CRACK_LEFT)
				{
					if(Dev_y == 0)
					{
						rCrack.top = pCrackRect[Dev_y].top;// +pModel.lInspect_Offset_TopY1/PXL_RESOLUTION;
						rCrack.bottom = pCrackRect[Dev_y].bottom;
					}
					else
					{
						rCrack.top = pCrackRect[Dev_y].top;
						rCrack.bottom = pCrackRect[Dev_y].bottom;
					}
				}
				if(nChNum == CRACK_RIGHT)
				{
					if(Dev_y == 0)
					{
						rCrack.top = pCrackRect[Dev_y].top;// +pModel.lInspect_Offset_TopY2/PXL_RESOLUTION;
						rCrack.bottom = pCrackRect[Dev_y].bottom;
					}
					else
					{
						rCrack.top = pCrackRect[Dev_y].top;
						rCrack.bottom = pCrackRect[Dev_y].bottom;
					}
				}

			}
			if(nShot == theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetTotalShotCount() - 1)
			{
				if(Dev_y == nDevision_Y - 1)
				{
					if(nChNum == CRACK_LEFT)
					{
						rCrack.top = pCrackRect[Dev_y].top;
						rCrack.bottom = pCrackRect[Dev_y].bottom;// -pModel.lInspect_Offset_BtmY1/PXL_RESOLUTION;
					}
					else
					{
						rCrack.top = pCrackRect[Dev_y].top;
						rCrack.bottom = pCrackRect[Dev_y].bottom;// -pModel.lInspect_Offset_BtmY2/PXL_RESOLUTION;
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


			switch(nChNum)
			{
			case CRACK_LEFT:
			{
				rCrack.left = dptCenter.x + Real2Pixel(0.6);
				rCrack.right = rCrack.left + Real2Pixel(2);
			}
			break;
			case CRACK_RIGHT:
			{

				rCrack.right = dptCenter.x - Real2Pixel(0.6);
				rCrack.left = rCrack.right - Real2Pixel(2);;
			}
			break;
			}

			//pView->GetLayer(0)->DrawShape(rCrack,LIME,3);
			//pLayerOperator->DrawRectangle(rCrack, 3, LIME);

			if(nShot == theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetTotalShotCount() - 1)
			{
				if(Dev_y == nDevision_Y - 1)
				{
					if(nChNum == CRACK_LEFT)
					{
						rrDraw = rCrack;
						rrDraw.top += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
						rrDraw.bottom += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

						pView->GetLayer(0)->DrawShape(rrDraw,DARKGREEN,3);

						//pLayerOperator->DrawRectangle(rCrack, 2, DARKGREEN);
						//m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - rCrack Area Left : %d"), rCrack.left);
						//m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - rCrack Area Top : %d"), rCrack.top);
						//m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - rCrack Area Right	: %d"), rCrack.right);
						//m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - rCrack Area Bottom : %d"), rCrack.bottom);
					}
				}
			}
			rrDraw = rCrack;
			rrDraw.top += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
			rrDraw.bottom += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

			pView->GetLayer(0)->DrawShape(rrDraw,LIME,1);
			//	continue;
			//CAlgMvtImage aMvt;
			//CAlgOevImage oev;
//
			CMultipleVariable mvResult;
			pImgInfo.GetMean(mvResult,&rCrack);

			int nAvgGV = (int)mvResult.GetAt(0);
			if(nAvgGV < 30)
			{
				// 추후확인...						
				continue;
			}

			//////////////////////////////////////////////////////////////////////////
			//New Inspect Grind Error
			//DSKIM ADDED 20171218
			//////////////////////////////////////////////////////////////////////////
			//방법2
			if(nChNum == CRACK_RIGHT)
			{
				std::vector<CRavidPoint<double>> vctPointMaskGrindError;
				vctPointMaskGrindError.clear();

				double dblLeft, dblRight;

				CLineGauge oevLineGrindErrorIn, oevLineGrindErrorOut;


				oevLineGrindErrorIn.SetTransitionType(CLineGauge::ETransitionType_WB);
				oevLineGrindErrorIn.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);
				oevLineGrindErrorIn.SetThreshold(15);
				oevLineGrindErrorIn.SetMinimumAmplitude(2);
				oevLineGrindErrorIn.SetThickness(3);
				oevLineGrindErrorIn.SetSamplingStep(1);
				oevLineGrindErrorIn.SetOutLiersThreshold(1.000);
				oevLineGrindErrorIn.SetNumOfPass(2);
// 				oevLineGrindErrorIn.SetTolerance(100);
// 				oevLineGrindErrorIn.SetLength(pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top);
				


				oevLineGrindErrorOut.SetTransitionType(CLineGauge::ETransitionType_WB);
				oevLineGrindErrorOut.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);
				oevLineGrindErrorOut.SetThreshold(15);
				oevLineGrindErrorOut.SetMinimumAmplitude(2);
				oevLineGrindErrorOut.SetThickness(3);
				oevLineGrindErrorOut.SetSamplingStep(1);
				oevLineGrindErrorOut.SetOutLiersThreshold(1.000);
				oevLineGrindErrorOut.SetNumOfPass(2);
// 				oevLineGrindErrorOut.SetLength(pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top);
// 				oevLineGrindErrorOut.SetTransitionType(ETransitionType_Wb);
	


			


				//////////////////////////////////////////////////////////////////////////
				//안쪽 라인
				oevLineGrindErrorIn.SetMeasurementRegion(&rrTemp,CLineGauge::EDirectionType::EDirectionType_RtoL);
// 				oevLineGrindErrorIn.SetAngle(-90.0f);
// 				oevLineGrindErrorIn.SetCenterXY(pCrackRect[Dev_y].left, pCrackRect[Dev_y].top + (pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top) / 2);

				oevLineGrindErrorIn.Measure(pImgInfo,&rrTemp);

				std::vector<CRavidPoint<double>> vctPointGrindErrorInner;
				vctPointGrindErrorInner.clear();
				oevLineGrindErrorIn.GetMeasuredValidPoints(&vctPointGrindErrorInner);

				dblLeft = 10000;

				for(size_t i = 0; i < vctPointGrindErrorInner.size(); i++)
				{
					//pView->GetLayer(0)->DrawShape(vctPointGrindErrorInner.at(i).MakeCrossHair(),LIGHTRED,5);
					//pLayerOperator->DrawCrossLine(vctPointGrindErrorInner.at(i), 2, 2, true, LIGHTRED);
					vctPointGrindErrorInner[i].x = vctPointGrindErrorInner[i].x + 2;

					int nMax = 10000;
					int nMin = 0;

					dblLeft = __min(dblLeft, vctPointGrindErrorInner[i].x);
					vctPointMaskGrindError.push_back(vctPointGrindErrorInner[i]);
				}

				//////////////////////////////////////////////////////////////////////////
				//바깥쪽 라인
				oevLineGrindErrorOut.SetMeasurementRegion(&rrTemp,CLineGauge::EDirectionType::EDirectionType_LtoR);
				//oevLineGrindErrorOut.SetCenterXY(pCrackRect[Dev_y].left, pCrackRect[Dev_y].top + (pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top) / 2);

				oevLineGrindErrorOut.Measure(pImgInfo,&rrTemp);

				std::vector<CRavidPoint<double>> vctPointGrindErrorOutter;
				vctPointGrindErrorOutter.clear();
				oevLineGrindErrorOut.GetMeasuredValidPoints(&vctPointGrindErrorOutter);

				dblRight = 0;

				for(size_t i = 0; i < vctPointGrindErrorOutter.size(); i++)
				{
					//pView->GetLayer(0)->DrawShape(vctPointGrindErrorOutter.at(i).MakeCrossHair(), ORANGE, 5);

					
					int nMax = 10000;
					int nMin = 0;

					dblRight = __max(dblRight, vctPointGrindErrorOutter[i].x);
					vctPointMaskGrindError.push_back(vctPointGrindErrorOutter[i]);
				}
				//////////////////////////////////////////////////////////////////////////
				//최종 Area
				
				//pLayerOperator->DrawPolyline(&vctPointMaskGrindError, 2, LIME, true);
// 				CAlgMvtMask mvtMask;
// 				mvtMask.MaskPolyline(&ImgTemp2, &vctPointMaskGrindError, 0, false);


				CRavidRect<double> rcInnerGrind;
				rcInnerGrind.left = dblLeft;
				rcInnerGrind.top = pCrackRect[Dev_y].top;
				rcInnerGrind.right = dblRight;
				rcInnerGrind.bottom = pCrackRect[Dev_y].bottom;

				rrDraw = rcInnerGrind;
				rrDraw.top += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
				rrDraw.bottom += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
				pView->GetLayer(0)->DrawShape(rrDraw,BLUE,4);
				//pLayerOperator->DrawRectangle(rcInnerGrind, 4, BLUE);

				//////////////////////////////////////////////////////////////////////////
				//검사 시작
// 				CAlgOevBlobSingle oevBlobDefectGrindError;
// 
// 				switch(nChNum)
// 				{
// 				case 0: oevBlobDefectGrindError.SetAbsoluteThreshold(200); break;
// 				case 1: oevBlobDefectGrindError.SetAbsoluteThreshold(200); break;
// 				}
// 
// 				oevBlobDefectGrindError.SetMode(EGrayscaleSingleThreshold_Absolute);
// 				oevBlobDefectGrindError.SetColorLayer(eBlobColorLayer_White);
// 
// 				if(oevBlobDefectGrindError.Encode(&ImgTemp2, &rcInnerGrind))
// 				{
// 					switch(nChNum)
// 					{
// 					case 0:
// 					{
// 						oevBlobDefectGrindError.AddFilter(EFeature_FeretBoxWidth, /*pModel.lDefectSize_X1*/0.02 / PXL_RESOLUTION, ESingleThresholdMode_GreaterEqual);
// 						oevBlobDefectGrindError.AddFilter(EFeature_FeretBoxHeight, /*pModel.lDefectSize_Y1*/0.07 / PXL_RESOLUTION, ESingleThresholdMode_GreaterEqual);
// 					}
// 					break;
// 					case 1:
// 					{
// 						oevBlobDefectGrindError.AddFilter(EFeature_FeretBoxWidth, /*pModel.lDefectSize_X1*/0.02 / PXL_RESOLUTION, ESingleThresholdMode_GreaterEqual);
// 						oevBlobDefectGrindError.AddFilter(EFeature_FeretBoxHeight, /*pModel.lDefectSize_Y1*/0.07 / PXL_RESOLUTION, ESingleThresholdMode_GreaterEqual);
// 					}
// 					break;
// 					}
// 
// 					std::vector<RECT> vctDefectGrindError;
// 					vctDefectGrindError.clear();
// 					vctDefectGrindError = oevBlobDefectGrindError.GetPositionRect();
// 
// 					for(auto iter = vctDefectGrindError.begin(); iter != vctDefectGrindError.end(); ++iter)
// 					{
// 						CString strNG;
// 						CRect rRectNG;
// 						rRectNG = *iter;
// 
// 						pLayerOperator->DrawRectangle(*iter, 2, LIGHTRED);
// 						strNG.Format(_T("<면취찍힘>"));
// 						pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, BLUE, VISION_LAYER_TRANSPARENCY_COLOR, 20);
// 						continue;
// 					}
// 				}
			}
// 
			CConnectedComponent  oevBlobDefect;
			switch(nChNum)
			{
				//확인해볼 필요 있음.
			case CRACK_LEFT: oevBlobDefect.SetSingleThreshold(nAvgGV - 35); break;
			case CRACK_RIGHT: oevBlobDefect.SetSingleThreshold(nAvgGV - 35); break;
			}

			oevBlobDefect.SetLogicalCondition(ELogicalCondition_Less);
			oevBlobDefect.SetMultipleChannelCondition(CConnectedComponent::EMultipleChannelCondition_1);
			if(oevBlobDefect.Encode(&ImgTemp/*pImgInfo*/, &rCrack) == EAlgorithmResult_OK)
			{
				switch(nChNum)
				{
				case CRACK_LEFT:
				{
					
					oevBlobDefect.Filter(CConnectedComponent::EFilterItem_BoundingBoxWidth, Real2Pixel(0.3), ELogicalCondition_LessEqual);
					oevBlobDefect.Filter(CConnectedComponent::EFilterItem_BoundingBoxHeight, Real2Pixel(0.035), ELogicalCondition_LessEqual);

				}
				break;
				case CRACK_RIGHT:
				{
					
					oevBlobDefect.Filter(CConnectedComponent::EFilterItem_BoundingBoxWidth, Real2Pixel(0.3), ELogicalCondition_LessEqual);
					oevBlobDefect.Filter(CConnectedComponent::EFilterItem_BoundingBoxHeight, Real2Pixel(0.035), ELogicalCondition_LessEqual);
				}
				break;
				}


				std::vector<CRavidRect<int>> vctDefectBlack;
				vctDefectBlack.clear();
				oevBlobDefect.GetBoundary(vctDefectBlack);
		
				
// 				if(vctDefectBlack.size() > 2)
// 				{
// 					for(int i = 0; i < (int)vctDefectBlack.size() - 1; ++i)
// 					{
// 						for(int j = i + 1; j < (int)vctDefectBlack.size(); ++j)
// 						{
// 							if(vctDefectBlack.at(i).DoesIntersect(vctDefectBlack.at(j)) || GetRectDistance(vctDefectBlack.at(i), vctDefectBlack.at(j)) < 5)
// 							{
// 								vctDefectBlack.at(i).left = __min(vctDefectBlack.at(i).left, vctDefectBlack.at(j).left);
// 								vctDefectBlack.at(i).top = __min(vctDefectBlack.at(i).top, vctDefectBlack.at(j).top);
// 								vctDefectBlack.at(i).right = __max(vctDefectBlack.at(i).right, vctDefectBlack.at(j).right);
// 								vctDefectBlack.at(i).bottom = __max(vctDefectBlack.at(i).bottom, vctDefectBlack.at(j).bottom);
// 								vctDefectBlack.erase(vctDefectBlack.begin() + j);
// 								--j;
// 							}
// 						}
// 					}
// 				}

				for(auto iter = vctDefectBlack.begin(); iter != vctDefectBlack.end(); ++iter)
				{


					CString strNG;

					CRavidRect<int> rRectNG;
					rRectNG = *iter;


					CString asd = __T("Century Gothic");

					if(nChNum == CRACK_LEFT)
					{
						if(abs(rRectNG.left - rCrack.left) > 2)
						{
							rrDraw = rRectNG;
							rrDraw.top += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
							rrDraw.bottom += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

// 							m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 CH : 0 Defect OK"));
// 							pLayerOperator->DrawRectangle(*iter, 1, BLUE);
							pView->GetLayer(0)->DrawShape(rrDraw,BLUE,1);
							strNG.Format(_T("<이물>"));
							pView->GetLayer(0)->DrawText(rrDraw.GetCenter(),strNG,BLUE,TRANSPARENCY,20,false,0,0,&asd,2,1);
							//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, BLUE, VISION_LAYER_TRANSPARENCY_COLOR, 20);
							continue;
						}
					}
					else
					{
						if(abs(rRectNG.right - rCrack.right) > 2)
						{
							rrDraw = rRectNG;
							rrDraw.top += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
							rrDraw.bottom += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
							pView->GetLayer(0)->DrawShape(rrDraw,BLUE,1);
// 							m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 CH : 1 Defect OK"));
// 							pLayerOperator->DrawRectangle(*iter, 1, BLUE);
							strNG.Format(_T("<이물>"));
							pView->GetLayer(0)->DrawText(rrDraw.GetCenter(),strNG,BLUE,TRANSPARENCY,20,false,0,0,&asd,2,1);
							//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, BLUE, VISION_LAYER_TRANSPARENCY_COLOR, 20);
							continue;
						}
					}

// 					m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 NotCrack Area"));
// 					m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - rRectNG Area Left : %d"), rRectNG.left);
// 					m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - rRectNG Area Top : %d"), rRectNG.top);
// 					m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - rRectNG Area Right	: %d"), rRectNG.right);
// 					m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - rRectNG Area Bottom : %d"), rRectNG.bottom);

					CRavidRect<int> crRectSub(rRectNG);
					if(nChNum == CRACK_LEFT)
					{
						crRectSub.left = (int)dptCenter.x - 2;
// 						m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - CH : 0 lineCrack GetMeasuredCenter x : %.3f"), dptCenter.x);
// 						m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - CH : 0 crRectSub left : %d"), crRectSub.left);
					}
					else
					{
						crRectSub.right = (int)dptCenter.x + 2;
// 						m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - CH : 1 lineCrack GetMeasuredCenter x : %.3f"), dptCenter.x);
// 						m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - CH : 1 crRectSub right : %d"), crRectSub.right);
					}

					crRectSub.top -= (15 / 2);
					crRectSub.bottom += (15 / 2);

// 					m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 NotCrack Area 2"));
// 
// 					m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - lineCrack GetMeasuredCenter x : %.3f"), dptCenter.x);
// 
// 					m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - crRectSub Area Left : %d"), crRectSub.left);
// 					m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - crRectSub Area Top : %d"), crRectSub.top);
// 					m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - crRectSub Area Right	: %d"), crRectSub.right);
// 					m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - crRectSub Area Bottom : %d"), crRectSub.bottom);

					//pLayerOperator->DrawRectangle(crRectSub, 1, DARKBLUE);
					CConnectedComponent oevBlobDefectSub;
					switch(nChNum)
					{
					case CRACK_LEFT: oevBlobDefectSub.SetSingleThreshold(nAvgGV - 35); break;
					case CRACK_RIGHT: oevBlobDefectSub.SetSingleThreshold(nAvgGV - 35); break;
					}

					oevBlobDefectSub.SetLogicalCondition(ELogicalCondition_Less);
					oevBlobDefectSub.SetMultipleChannelCondition(CConnectedComponent::EMultipleChannelCondition_1);

					if(oevBlobDefectSub.Encode(&ImgTemp, &crRectSub) == EAlgorithmResult_OK)
					{
						switch(nChNum)
						{
						case CRACK_LEFT:
						{
							oevBlobDefectSub.Filter(CConnectedComponent::EFilterItem_BoundingBoxWidth, 1, ELogicalCondition_LessEqual);
							oevBlobDefectSub.Filter(CConnectedComponent::EFilterItem_BoundingBoxHeight, 1, ELogicalCondition_LessEqual);

						}
						break;
						case CRACK_RIGHT:
						{
							oevBlobDefectSub.Filter(CConnectedComponent::EFilterItem_BoundingBoxWidth, 1, ELogicalCondition_LessEqual);
							oevBlobDefectSub.Filter(CConnectedComponent::EFilterItem_BoundingBoxHeight, 1, ELogicalCondition_LessEqual);
						}
						break;
						}

						std::vector<CRavidRect<int>> vctDefectBlackSub;
						vctDefectBlackSub.clear();
						
						oevBlobDefectSub.GetBoundary(vctDefectBlackSub);


// 						if(vctDefectBlackSub.size() > 2)
// 						{
// 							for(int i = 0; i < (int)vctDefectBlackSub.size() - 1; ++i)
// 							{
// 								for(int j = i + 1; j < (int)vctDefectBlackSub.size(); ++j)
// 								{
// 									if(vctDefectBlackSub.at(i).DoesIntersect(vctDefectBlackSub.at(j)) || GetRectDistance(vctDefectBlackSub.at(i), vctDefectBlackSub.at(j)) < 5)
// 									{
// 										vctDefectBlackSub.at(i).left = __min(vctDefectBlackSub.at(i).left, vctDefectBlackSub.at(j).left);
// 										vctDefectBlackSub.at(i).top = __min(vctDefectBlackSub.at(i).top, vctDefectBlackSub.at(j).top);
// 										vctDefectBlackSub.at(i).right = __max(vctDefectBlackSub.at(i).right, vctDefectBlackSub.at(j).right);
// 										vctDefectBlackSub.at(i).bottom = __max(vctDefectBlackSub.at(i).bottom, vctDefectBlackSub.at(j).bottom);
// 										vctDefectBlackSub.erase(vctDefectBlackSub.begin() + j);
// 										--j;
// 									}
// 								}
// 							}
// 						}


						for(auto iterSub = vctDefectBlackSub.begin(); iterSub != vctDefectBlackSub.end(); ++iterSub)
						{
							CRavidRect<int> crRectCrack;
							crRectCrack = *iterSub;


							rrDraw = crRectCrack;
							rrDraw.top += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
							rrDraw.bottom += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

							pView->GetLayer(0)->DrawShape(rrDraw,ORANGE,1);
							
							
							int nObjGap1 = 0;
							int nObjGap2 = 0;
							double dblCrackSizeX1 = 0.f;
							double dblCrackSizeY1 = 0.f;
							double dblCrackSizeCareX1 = 0.f;
							double dblCrackSizeCareY1 = 0.f;
							if(nChNum == CRACK_LEFT)
							{
								nObjGap1 = abs(crRectCrack.right - rRectNG.right);
								nObjGap2 = abs(crRectCrack.left - (int)dptCenter.x);
								dblCrackSizeX1 = Real2Pixel(0.3);
								dblCrackSizeY1 = Real2Pixel(0.035);
								dblCrackSizeCareX1 = Real2Pixel(1);
								dblCrackSizeCareY1 = Real2Pixel(0.035);
							}
							else
							{
								nObjGap1 = abs(crRectCrack.left - rRectNG.left);
								nObjGap2 = abs(crRectCrack.right - (int)dptCenter.x);
								dblCrackSizeX1 = Real2Pixel(0.3);
								dblCrackSizeY1 = Real2Pixel(0.035);
								dblCrackSizeCareX1 = Real2Pixel(1);
								dblCrackSizeCareY1 = Real2Pixel(0.035);
							}


							if(/*(vctDefectBlackSub.size() <= 1) &&*/ (nObjGap1 < 3) && (nObjGap2 < 3))
							{
								// 							if(((double)nBetween / (rRectNG.Height() * rRectNG.Width())) * 100.0 <pModel.dblGvPercentage)
								// 							{
								m_lNgCnt++;

								if(1)
								{
									//sClientData.m_bUsedCrackCare = true;
									//m_bUsedCrackCare = true;
									if((crRectCrack.GetWidth() > dblCrackSizeCareX1) && (crRectCrack.GetHeight() > dblCrackSizeCareY1))
									{
										//m_vctDefectCrackCare[nChNum].push_back(rRectNG/*crRectCrack*/);
										rrDraw = crRectCrack;
										rrDraw.top += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
										rrDraw.bottom += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
										pView->GetLayer(0)->DrawShape(rrDraw,LIGHTRED,1);
										
										strNG.Format(_T("<크렉>"));
										pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right,rrDraw.top),strNG,LIGHTRED,TRANSPARENCY,20,false,0,0,&asd,2,1);
										
									}
									else
									{
										//m_vctDefectCrack[nChNum].push_back(rRectNG);
										rrDraw = crRectCrack;
										rrDraw.top += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
										rrDraw.bottom += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
										pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);

										strNG.Format(_T("<크렉Care>"));
										pView->GetLayer(0)->DrawText(rrDraw.GetCenter(),strNG,LIGHTRED,TRANSPARENCY,20,false,0,0,&asd,2,1);
										
									}
								}
								else
								{
									//m_pVision->WriteLogUser(_T("==========Project========== Un UsedCrackCare"));
									//sClientData.m_bUsedCrackCare = false;
									//m_bUsedCrackCare = false;

									m_vctDefectCrack[nChNum].push_back(crRectCrack/*crRectCrack*/);

									rrDraw = crRectCrack;
									rrDraw.top += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
									rrDraw.bottom += (nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

									pView->GetLayer(0)->DrawShape(rrDraw,LIGHTRED,1);
									
									strNG.Format(_T("<크렉>"));
									pView->GetLayer(0)->DrawText(rrDraw.GetCenter(),strNG,LIGHTRED,TRANSPARENCY,20,false,0,0,&asd,2,1);
									

								}
					
							}
							else
							{
								
								pView->GetLayer(0)->DrawShape(rrDraw, BLUE, 1);

								
								strNG.Format(_T("<이물>"));
							
								pView->GetLayer(0)->DrawText(rrDraw.GetCenter(), strNG, BLUE, TRANSPARENCY, 20,false,0,0,&asd,2,1);

							
							}
						}
					}
			
				}
				vctDefectBlack.clear();
			}

		}


		if(pCrackRect != nullptr)
		{
			delete pCrackRect;
			pCrackRect = nullptr;

		}




		bResult = true;
	} while (false);
	return bResult;
}


bool CInspector_Crack::Find_Crack(Ravid::Algorithms::CRavidImage * pImgInfoData, int nChannel, int nShot, CRavidQuadrangle<double>* pRect)
{

	//Test View.....나중에 지우기
	CImageViewCustom* pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChannel));
	if(!pView)
		return false;



	CRavidRect<double>rrDraw;

	CRavidPoint<double>rpDraw;
	CRavidLine<double>rlDraw;
	
	
// 	 cv::Mat image;
// 	 cv::Mat gray;
// 	AssignRavidImageToOpenCVImage(pImgInfoData,&gray);
// 	
// 
// 	 // 가우시안 블러 적용
// 	Mat blurred;
// 	GaussianBlur(gray, blurred, cv::Size(5, 5), 0);
// 
// 	// 라플라시안 엣지 검출
// 	Mat laplacian;
// 	Laplacian(blurred, laplacian, CV_8UC1);
// 
// 	// 엣지를 이진화하여 크랙 검출
// 	Mat edges;
// 	double minVal, maxVal;
// 	minMaxLoc(laplacian, &minVal, &maxVal); // 최솟값과 최댓값 구하기
// 	threshold(laplacian, edges, 0.1 * maxVal, 255, THRESH_BINARY); // 임계값 설정
// 
// 	// 컨투어 찾기
// 	vector<vector<cv::Point>> contours;
// 	vector<Vec4i> hierarchy;
// 	findContours(edges, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
// 
// 	// 초록색으로 크랙 그리기
// 	Scalar color(0, 255, 0);  // 초록색\
// 
// 
// 	CRavidQuadrangle<double> rrrRect;
// 	for(size_t i = 0; i < contours.size(); i++)
// 	{
//  		cv::Rect boundingRect = cv::boundingRect(contours[i]);
//  		rectangle(gray, boundingRect, color, 2);
// 
// 		rrDraw.left = boundingRect.x;
// 		rrDraw.top = boundingRect.y;
// 		rrDraw.right = boundingRect.x + boundingRect.width;
// 		rrDraw.bottom = boundingRect.y + boundingRect.height;
// 
// 		pView->GetLayer(0)->DrawShape(rrDraw,LIME,1);
// 	}

	
	/*

	 // 가우시안 블러 적용
	Mat blurred;
	GaussianBlur(gray, blurred, cv::Size(5, 5), 0);

	// 라플라시안 엣지 검출
	Mat laplacian;
	Laplacian(blurred, laplacian, CV_64F);

	// 엣지를 이진화하여 크랙 검출
	Mat crackEdges;
	double minVal, maxVal;
	minMaxLoc(laplacian, &minVal, &maxVal);
	threshold(laplacian, crackEdges, 100, 255, THRESH_BINARY);

	// 캐니 에지 검출
	Mat cannyEdges;
	Canny(blurred, cannyEdges, 50, 150);

	// 스크레치와 크랙 감지 여부 확인
	bool isCrackDetected = false;
	bool isScratchDetected = false;
	for(int i = 0; i < crackEdges.rows; ++i)
	{
		for(int j = 0; j < crackEdges.cols; ++j)
		{
			if(crackEdges.at<uchar>(i, j) == 255)
			{
				isCrackDetected = true;
				break;
			}
		}
	}
	for(int i = 0; i < cannyEdges.rows; ++i)
	{
		for(int j = 0; j < cannyEdges.cols; ++j)
		{
			if(cannyEdges.at<uchar>(i, j) == 255)
			{
				isScratchDetected = true;
				break;
			}
		}
	}

	// 얼룩 여부 확인
	Mat thresholded;
	threshold(blurred, thresholded, 100, 255, THRESH_BINARY);
	vector<vector<cv::Point>> contours;
	findContours(thresholded, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
	bool isStainDetected = false;
	for(size_t i = 0; i < contours.size(); ++i)
	{
		double area = contourArea(contours[i]);
		if(area > 1000)
		{
			isStainDetected = true;
			break;
		}
	}

	// 크랙, 스크레치, 얼룩의 검출 결과 출력
	if(isCrackDetected && !isScratchDetected && !isStainDetected)
		cout << "Detected as Crack" << endl;
	else if(isScratchDetected && !isCrackDetected && !isStainDetected)
		cout << "Detected as Scratch" << endl;
	else if(isStainDetected && !isCrackDetected && !isScratchDetected)
		cout << "Detected as Stain" << endl;
	else if(isCrackDetected && isScratchDetected && !isStainDetected)
		cout << "Detected as Both Crack and Scratch" << endl;
	else if(isCrackDetected && isStainDetected && !isScratchDetected)
		cout << "Detected as Both Crack and Stain" << endl;
	else if(isScratchDetected && isStainDetected && !isCrackDetected)
		cout << "Detected as Both Scratch and Stain" << endl;
	else if(isCrackDetected && isScratchDetected && isStainDetected)
		cout << "Detected as Crack, Scratch, and Stain" << endl;
	else
		cout << "No Crack, Scratch, or Stain Detected" << endl;


		*/

	

	// 크랙, 스크레치, 얼룩의 검출 결과 출력
// 	if(isCrackDetected && !isScratchDetected)
// 		cout << "Detected as Crack" << endl;
// 	else if(isScratchDetected && !isCrackDetected)
// 		cout << "Detected as Scratch" << endl;
// 	else if(isCrackDetected && isScratchDetected)
// 		cout << "Detected as Both Crack and Scratch" << endl;
// 	else
// 		cout << "No Crack or Scratch Detected" << endl;

	return false;
}

// bool CInspector_Crack::AssignRavidImageToOpenCVImage(CRavidImage *riSrc, cv::Mat *pDst)
// {
// 	bool bReturn = false;
// 	do 
// 	{
// 		int nImageWidth = (int)riSrc->GetSizeX();
// 		int nImageHeight = (int)riSrc->GetSizeY();
// 		int nChannel = riSrc->GetChannels();
// 
// 		if(nChannel == 1)
// 			pDst->create(nImageWidth, nImageHeight, CV_8UC1);
// 		else if(nChannel == 3)
// 			pDst->create(nImageWidth, nImageHeight, CV_8UC3);
// 		else
// 			break;
// 
// 		int nSrcImageWidthInByte = riSrc->GetWidthStep();
// 		int nDstImageWidthInByte = pDst->cols * nChannel;
// 		int nCopyLineWidthInByte = __min(nSrcImageWidthInByte, nDstImageWidthInByte);
// 
// 		PBYTE pSrcBuf = riSrc->GetBuffer();
// 		PBYTE pDstBuf = (PBYTE)(pDst->data);
// 
// 		for(int row = 0; row < nImageHeight; row++)
// 		{
// 			memcpy(pDstBuf + (row * nSrcImageWidthInByte), pSrcBuf + (row * nSrcImageWidthInByte), nCopyLineWidthInByte);
// 		}
// 
// 
// 		bReturn = true;
// 	} while (false);
// 
// 	return bReturn;
// }
// bool CInspector_Crack::AssignOpenCVImageToRavidImage(cv::Mat &matSrc, CRavidImage *pDst)
// {
// 	bool bReturn = false;
// 	do
// 	{
// 		int nImageWidth = matSrc.cols;
// 		int nImageHeight = matSrc.rows;
// 		int nChannel = matSrc.channels();
// 
// 		if(nChannel == 1)
// 			pDst->CreateImageBuffer(nImageWidth, nImageHeight, CRavidImage::EValueFormat_1C_U8);
// 		else if(nChannel == 3)
// 			pDst->CreateImageBuffer(nImageWidth, nImageHeight, CRavidImage::EValueFormat_3C_U8);
// 		else
// 			break;
// 
// 		int nSrcImageWidthInByte = matSrc.cols * nChannel;
// 		int nDstImageWidthInByte = pDst->GetWidthStep();
// 		int nCopyLineWidthInByte = __min(nSrcImageWidthInByte, nDstImageWidthInByte);
// 
// 		PBYTE pSrcBuf = matSrc.data;
// 		PBYTE pDstBuf = pDst->GetBuffer();
// 
// 		for(int row = 0; row < nImageHeight; row++)
// 		{
// 			memcpy(pDstBuf + (row * nDstImageWidthInByte), pSrcBuf + (row * nSrcImageWidthInByte), nCopyLineWidthInByte);
// 		}
// 
// 
// 		bReturn = true;
// 	}
// 	while(false);
// 
// 	return bReturn;
// 
// }


bool CInspector_Crack::Find_Crack4(Ravid::Algorithms::CRavidImage* pImgInfoData, int nChannel, int nShot, CRavidQuadrangle<double>* pRRect)
{


	CImageViewCustom* pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChannel));
	if(!pView)
		return false;




	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();

	CRavidRect<double>rrDraw;
	CRavidPoint<double>rpDraw;



	CImageInfo ImgTemp2;;
	CRavidImage rlmgTemp;
	rlmgTemp.Copy(pImgInfoData);
	AssignRavidImageToSherpaImage(pImgInfoData, &ImgTemp2);



	CImageInfo pImgInfo;
	AssignRavidImageToSherpaImage(pImgInfoData, &pImgInfo);
	

	//////////////////////////////////////////////////////////////////////////
	//CKCHOIADDED 20190326
	int nChNum = nChannel;

	bool bPattern = true;
	long lEdgeGV = 0;

	if(/*pProj->GetPatternGlass()*/0)
		bPattern = true;
	else
		bPattern = false;

	//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Align ] ===== Find_Crack Pattern [%s]"), bPattern ? _T("True") : _T("False"));

	if(bPattern)
		lEdgeGV = (nChNum == CRACK_LEFT) ? 10 : 10;
	else
		lEdgeGV = (nChNum == CRACK_LEFT) ? pModel.lEdgeGv1 : pModel.lEdgeGv2;

	double dblCrackSizeX1;
	double dblCrackSizeY1;
	double dblCrackSizeCareX1;
	double dblCrackSizeCareY1;
	if(nChNum == CRACK_LEFT)
	{
		dblCrackSizeX1 = Real2Pixel(bPattern ? 1 : pModel.lDefectSize_X1);
		dblCrackSizeY1 = Real2Pixel(bPattern ? 1 : pModel.lDefectSize_Y1);
		dblCrackSizeCareX1 = Real2Pixel(bPattern ? 1 : pModel.lDefectSize_Care_X1);
		dblCrackSizeCareY1 = Real2Pixel(bPattern ? 1 : pModel.lDefectSize_Care_Y1);
	}
	else
	{
		dblCrackSizeX1 = Real2Pixel(bPattern ? 1 : pModel.lDefectSize_X2);
		dblCrackSizeY1 = Real2Pixel(bPattern ? 1 : pModel.lDefectSize_Y2);
		dblCrackSizeCareX1 = Real2Pixel(bPattern ? 1 : pModel.lDefectSize_Care_X2);
		dblCrackSizeCareY1 = Real2Pixel(bPattern ? 1 : pModel.lDefectSize_Care_Y2);
	}
	//////////////////////////////////////////////////////////////////////////

	
	CImageInfo ImgTemp(pImgInfo);
	

	
	int nBlock = pModel.lBlockSize;
	CRavidRect<double>rrTestREct;
	rrTestREct = pRRect;
	CRect crInspect;
	crInspect = rrTestREct;

	if(nShot == 0)
	{
		if(nChNum == CRACK_LEFT)
		{
			crInspect.top = (LONG)(rrTestREct.top + Real2Pixel(pModel.lInspect_Offset_TopY1));
		}
		else
		{
			crInspect.top = (LONG)(rrTestREct.top + Real2Pixel(pModel.lInspect_Offset_TopY2));
		}
	}

	if(nShot == theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetTotalShotCount() - 1)
	{
		if(nChNum == CRACK_LEFT)
		{
			crInspect.bottom = (LONG)(rrTestREct.bottom - Real2Pixel(pModel.lInspect_Offset_BtmY1));
		}
		else
		{
			crInspect.bottom = (LONG)(rrTestREct.bottom - Real2Pixel(pModel.lInspect_Offset_BtmY2));
		}
	}

	int lWidth = crInspect.Width();
	int lHeight = crInspect.Height();

	int nDevision_X = lWidth / (nBlock - pModel.lOverlap) + 1;
	int nDevision_Y = lHeight / (nBlock - pModel.lOverlap) + 1;

	RECT* pCrackRect = new RECT[nDevision_Y];
	memset(pCrackRect, 0x00, sizeof(RECT) * nDevision_Y);

	for(int Dev_y = 0; Dev_y < nDevision_Y; Dev_y++)
	{
		switch(nChNum)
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

		// 		if(nShot == 39 && Dev_y == nDevision_Y-1)
		// 		{
		// 			int z=0;
		// 		}

		if(Dev_y == nDevision_Y - 1)
		{
			pCrackRect[Dev_y].bottom = crInspect.bottom;
			pCrackRect[Dev_y].top = crInspect.bottom - nBlock;
		}
		else
		{
			if(Dev_y == 0)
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

		if(pCrackRect[Dev_y].top < crInspect.top)
		{
			pCrackRect[Dev_y].top = crInspect.top;
		}

		if(pCrackRect[Dev_y].bottom > crInspect.bottom)
		{
			pCrackRect[Dev_y].bottom = crInspect.bottom;
		}

		//pLayerAdministrator->DrawRectangle(pCrackRect[Dev_y], 3, ORANGE);

		if(Dev_y == nDevision_Y - 1)
		{
			//pLayerOperator->DrawRectangle(pCrackRect[Dev_y], 1, YELLOW);
		}
	}


	CRect rAlign;
	rAlign.left = 0;
	rAlign.top = 0;
	rAlign.right =  (LONG)pImgInfoData->GetSizeX();
	rAlign.bottom = (LONG)pImgInfoData->GetSizeY();

// 	for(int nMask = 0; nMask < 10; nMask++)
// 	{
// 		RECT rRect;
// 
// 		rRect = pModel->ConvertRectStringToRectStructure(pModel.lpszRegionMask[nChNum][nMask]);
// 
// 		RECT rOffset(rRect);
// 
// 		rOffset.left -= 100;
// 		rOffset.top -= 100;
// 		rOffset.right += 100;
// 		rOffset.bottom += 100;
// 
// 		std::vector<SOevFoundPattern> vecFindRect;
// 		vecFindRect.clear();
// 
// 		if((rRect.top > rAlign.top) && (rRect.top < rAlign.bottom) && (rRect.bottom > rAlign.top) && (rRect.bottom < rAlign.bottom))
// 		{
// 			if(pModel.lMaskUsed[nChNum][nMask] == 1)
// 			{
// 				vecFindRect = pProj->GetOevFindObject(&ImgTemp, nChNum, nMask, &rOffset);
// 
// 				for(int q = 0; q < (int)vecFindRect.size(); q++)
// 				{
// 					pLayerOperator->DrawRectangle(vecFindRect[q].drcBoundingBox, 1, ORANGE);
// 					CString strMask;
// 					strMask.Format(_T("Mask %d"), nMask + 1);
// 					pLayerOperator->DrawString(vecFindRect[q].drcBoundingBox.right, vecFindRect[q].drcBoundingBox.top, strMask, ORANGE, VISION_LAYER_TRANSPARENCY_COLOR, 20);
// 
// 					algMask.MaskRectangle(&ImgTemp, vecFindRect[q].drcBoundingBox, 255);
// 
// 					CAlgCvImage cvImage;
// 					cvImage.SaveImage(&ImgTemp, _T("C:\\TempImage.bmp"));
// 
// 				}
// 			}
// 		}
// 
// 	}

	for(int Dev_y = 0; Dev_y < nDevision_Y; Dev_y++)
	{
		DPOINT dptCenter;
		CAlgOevLineGauge lineCrack;
		lineCrack.SetFilteringThreshold(3.f);
		lineCrack.SetKnownAngle(false);
		lineCrack.SetNumFilteringPasses((unsigned long)1.8);
		lineCrack.SetSamplingStep(10);
		lineCrack.SetSmoothing(2);
		lineCrack.SetThickness(3);
		lineCrack.SetMinAmplitude(2);
		lineCrack.SetThreshold(lEdgeGV);
		lineCrack.SetTransitionChoice(ETransitionChoice_LargestAmplitude);
		lineCrack.SetTolerance(100);
		lineCrack.SetLength((float)pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top);
#ifdef T_PJG
		lineCrack.SetTransitionType(ETransitionType_Bw);
#endif
#ifdef G_PJT
		lineCrack.SetTransitionType(ETransitionType_Wb);
#endif
		lineCrack.SetMinAmplitude(2);

		switch(nChNum)
		{
		case CRACK_LEFT:
		{
			lineCrack.SetAngle(-90.0f);
			lineCrack.SetCenterXY((float)pCrackRect[Dev_y].left, (float)(pCrackRect[Dev_y].top + (pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top) / 2));
		}
		break;
		case CRACK_RIGHT:
		{
			lineCrack.SetAngle(90.0f);
			lineCrack.SetCenterXY((float)pCrackRect[Dev_y].right, (float)(pCrackRect[Dev_y].top + (pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top) / 2));
		}
		break;
		}



		lineCrack.Measure(&pImgInfo);
		if(lineCrack.GetScore() < 30)
		{
// 			m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== [CH %d] Not Find Top Edge %d_%d"), pInspectionInfo->GetChannelNo(), nShot, Dev_y);
// 			pLayerOperator->DrawRectangle(pCrackRect[Dev_y], 1, LIGHTRED);

			if(pCrackRect != nullptr)
			{
				delete pCrackRect;
				pCrackRect = nullptr;
			}

			return false;
		}

		dptCenter = lineCrack.GetMeasuredCenter();
		//pLayerOperator->DrawCrossLine(dptCenter, 50, 3, true, LIME);

		rpDraw = dptCenter;
		rpDraw.y += (double)(nShot * pImgInfoData->GetSizeY());
		pView->GetLayer(0)->DrawShape(rpDraw.MakeCrossHair(10, true), LIME, 1);
		//pLayerOperator->DrawCrossLine(dptCenter, 50, 3, true, LIME);




		GetCrackData(nChannel)->dblCrackPos[GetCrackData(nChannel)->lCrackCurveStep] = dptCenter.x;


		GetCrackData(nChannel)->lCrackCurveStep++;


		CString strPos;

		//strPos.Format(_T("%d"), nShot * nDevision_Y + Dev_y);
		//pLayerAdministrator->DrawString(dptCenter.x, dptCenter.y, strPos, BLUE, VISION_LAYER_TRANSPARENCY_COLOR, 20);

		std::vector<DPOINT> vctPointCrack;
		vctPointCrack.clear();
		lineCrack.GetMeasuredValidPoints(&vctPointCrack);

		RECT rCrack;
		bool IsCrackStart = false;

		long nCntCrkHeight = 0;
		bool bRtnNG = false;
		bool IsCrack = false;

		for(size_t i = 0; i < vctPointCrack.size(); i++)
		{
			//pLayerAdministrator->DrawCrossLine(vctPointCrack.at(i), 2, 2, true, YELLOW);
		}

		if(nShot == 0)
		{
			if(nChNum == CRACK_LEFT)
			{
				if(Dev_y == 0)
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
			if(nChNum == CRACK_RIGHT)
			{
				if(Dev_y == 0)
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
		if(nShot == theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetTotalShotCount() - 1)
		{
			if(Dev_y == nDevision_Y - 1)
			{
				if(nChNum == CRACK_LEFT)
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


		switch(nChNum)
		{
		case CRACK_LEFT:
		{
			rCrack.left = (LONG)(dptCenter.x +  Real2Pixel(pModel.lInspect_Offset_X1));
			rCrack.right = rCrack.left + (LONG)Real2Pixel(pModel.lInspect_Width_X1);
		}
		break;
		case CRACK_RIGHT:
		{

			rCrack.right = (LONG)(dptCenter.x - Real2Pixel(pModel.lInspect_Offset_X2));
			rCrack.left = rCrack.right - (LONG)Real2Pixel(pModel.lInspect_Width_X2);;
		}
		break;
		}

		//pLayerOperator->DrawRectangle(rCrack, 1, LIME);

		if(nShot == theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetTotalShotCount() - 1)
		{
			if(Dev_y == nDevision_Y - 1)
			{
				if(nChNum == CRACK_LEFT)
				{
					//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before Find Crack2 - rCrack Area Left : %d"), rCrack.left);
					//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before Find Crack2 - rCrack Area Top : %d"), rCrack.top);
					//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before Find Crack2 - rCrack Area Right	: %d"), rCrack.right);
					//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before Find Crack2 - rCrack Area Bottom : %d"), rCrack.bottom);
				}
			}
		}

		//	continue;
		//CAlgMvtImage aMvt;
		CAlgOevImage oev;
		CMultipleVariable mvResult;
		CRavidRect<double> rrCrack;
		rrCrack = rCrack;
		rlmgTemp.GetMean(mvResult, &rrCrack);

		int nAvgGV = (int)mvResult.GetAt(0);

		
		//////////////////////////////////////////////////////////////////////////

		

		//////////////////////////////////////////////////////////////////////////
		if(nAvgGV < 30)
		{
			continue;
		}

		//////////////////////////////////////////////////////////////////////////
		//////////////////////////////////////////////////////////////////////////
		//////////////////////////////////////////////////////////////////////////

		CAlgOevBlobSingle oevBlobDefect;
		switch(nChNum)
		{
			//확인해볼 필요 있음.
#ifdef T_PJT
		case CRACK_LEFT: oevBlobDefect.SetAbsoluteThreshold(nAvgGV - pModel.lWhiteDefectGv1); break;
		case CRACK_RIGHT: oevBlobDefect.SetAbsoluteThreshold(nAvgGV - pModel.lWhiteDefectGv2); break;
#endif
#ifdef G_PJT
		case CRACK_LEFT: oevBlobDefect.SetAbsoluteThreshold(nAvgGV - pModel.lDefectGv1); break;
		case CRACK_RIGHT: oevBlobDefect.SetAbsoluteThreshold(nAvgGV - pModel.lDefectGv2); break;
#endif
		}

		oevBlobDefect.SetMode(EGrayscaleSingleThreshold_Absolute);
		oevBlobDefect.SetColorLayer(eBlobColorLayer_Black);

		//Test
		if(oevBlobDefect.Encode(&ImgTemp/*pImgInfo*/, &rCrack))
		{
			switch(nChNum)
			{
			case CRACK_LEFT:
			{
				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth,  (float)dblCrackSizeX1, ESingleThresholdMode_GreaterEqual);
				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight, (float)dblCrackSizeY1, ESingleThresholdMode_GreaterEqual);

			}
			break;
			case CRACK_RIGHT:
			{
				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth,  (float)dblCrackSizeX1, ESingleThresholdMode_GreaterEqual);
				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight, (float)dblCrackSizeY1, ESingleThresholdMode_GreaterEqual);
			}
			break;
			}

			std::vector<RECT> vctDefectBlack;
			vctDefectBlack.clear();
			vctDefectBlack = oevBlobDefect.GetPositionRect();

			for(auto iter = vctDefectBlack.begin(); iter != vctDefectBlack.end(); ++iter)
			{
				CString strNG;

				CRect rRectNG;
				rRectNG = *iter;

				//////////////////////////////////////////////////////////////////////////
				//DSKIM Test
				//pLayerOperator->DrawRectangle(rRectNG, 5, LIGHTRED);
				//////////////////////////////////////////////////////////////////////////

				if(nChNum == CRACK_LEFT)
				{
					if(abs(rRectNG.left - rCrack.left) > 2)
					{
						//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before Find Crack2 CH : 0 Defect OK"));

						rrDraw = *iter;
						rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
						rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());
						pView->GetLayer(0)->DrawShape(rrDraw, BLUE, 1);


						strNG.Format(_T("<이물>"));
						pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right,rrDraw.top),strNG,BLUE,TRANSPARENCY,20);

						//////////////////////////////////////////////////////////////////////////
						//CKCHOI ADDED 20191024
						//pProj->SetCrackSubData(nChNum, &rRectNG);
						//////////////////////////////////////////////////////////////////////////
						continue;
					}
				}
				else
				{
					if(abs(rRectNG.right - rCrack.right) > 2)
					{
						//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before Find Crack2 CH : 1 Defect OK"));
						
						rrDraw = *iter;
						rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
						rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());
						pView->GetLayer(0)->DrawShape(rrDraw, BLUE, 1);

					
						strNG.Format(_T("<이물>"));
						
						pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right,rrDraw.top),strNG,BLUE,TRANSPARENCY,20);
						//////////////////////////////////////////////////////////////////////////
						//CKCHOI ADDED 20191024
						//pProj->SetCrackSubData(nChNum, &rRectNG);
						//////////////////////////////////////////////////////////////////////////
						continue;
					}
				}

				CRect crRectSub(rRectNG);
				if(nChNum == CRACK_LEFT)
				{
					crRectSub.left = (LONG)dptCenter.x - 2;
				}
				else
				{
					crRectSub.right = (LONG)dptCenter.x + 2;
				}

#ifdef T_PJT
				crRectSub.top -= 100;//pModel.lOverlap;//pModel.lOverlap/2;
				crRectSub.bottom += 100;//pModel.lOverlap;//pModel.lOverlap/2;

				if(crRectSub.top < 0)
					crRectSub.top = 0;
				if(crRectSub.bottom > 5000)
					crRectSub.bottom = 5000;
#endif
#ifdef G_PJT
				crRectSub.top -= pModel.lOverlap / 2;
				crRectSub.bottom += pModel.lOverlap / 2;
#endif
				//pLayerDeveloper->DrawRectangle(crRectSub, 3, YELLOW);
				///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
				CAlgOevBlobSingle oevBlobDefectSub;

				switch(nChNum)
				{
#ifdef T_PJT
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
				if(oevBlobDefectSub.Encode(&ImgTemp, &crRectSub))
				{
					
					switch(nChNum)
					{
					case CRACK_LEFT:
					{
						oevBlobDefectSub.AddFilter(EFeature_EllipseWidth, 5, ESingleThresholdMode_GreaterEqual);
						oevBlobDefectSub.AddFilter(EFeature_EllipseHeight, 1, ESingleThresholdMode_GreaterEqual);

					}
					break;
					case CRACK_RIGHT:
					{
						oevBlobDefectSub.AddFilter(EFeature_EllipseWidth, 5, ESingleThresholdMode_GreaterEqual);
						oevBlobDefectSub.AddFilter(EFeature_EllipseHeight, 1, ESingleThresholdMode_GreaterEqual);
					}
					break;
					}

					std::vector<RECT> vctDefectBlackSub;
					vctDefectBlackSub.clear();
					vctDefectBlackSub = oevBlobDefectSub.GetPositionRect();


					for(auto iterSub = vctDefectBlackSub.begin(); iterSub != vctDefectBlackSub.end(); ++iterSub)
					{
						CRect crRectCrack;
						crRectCrack = *iterSub;


						rrDraw = crRectCrack;
						rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
						rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());
						pView->GetLayer(0)->DrawShape(rrDraw, MAGENTA, 2);


						int nObjGap1 = 0;
						int nObjGap2 = 0;

						if(nChNum == CRACK_LEFT)
						{
							nObjGap1 = abs(crRectCrack.right - rRectNG.right);
							nObjGap2 = abs(crRectCrack.left - (int)dptCenter.x);
			
						}
						else
						{
							nObjGap1 = abs(crRectCrack.left - rRectNG.left);
							nObjGap2 = abs(crRectCrack.right - (int)dptCenter.x);

						}


						if((nObjGap1 < 3) && (nObjGap2 < 3))
						{
							if(pModel.lCheck_UsedCrackCare)
							{
								//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== UsedCrackCare"));
								if((rRectNG.Width() > dblCrackSizeX1) && (rRectNG.Height() > dblCrackSizeY1))
								{
#ifdef T_PJT
									int nCrackTickness = 0;
									int nInspGV = nAvgGV - ((nChNum == CRACK_LEFT) ? pModel.lDefectGv1 : pModel.lDefectGv2);

									GetDominantThicknessImproved(&ImgTemp, rRectNG, &nCrackTickness);
									if(nCrackTickness > pModel.m_nCrackTickness)
									{
										rrDraw = rRectNG;
										rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
										rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());
										pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);

										CString strTemp;
										strTemp.Format(_T("< %s , Thickness : %d px >"), nCrackTickness > pModel.m_nCrackTickness ? _T("크랙") : _T("스크래치"), nCrackTickness);

										pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right,rrDraw.top),strTemp,LIGHTRED,TRANSPARENCY,20);
										
										//pProj->SetCrackData(nChNum, &rRectNG);
									}
									else
									{

										rrDraw = rRectNG;
										rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
										rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());
										pView->GetLayer(0)->DrawShape(rrDraw, LIME, 1);

										

										CString strTemp;
										strTemp.Format(_T("< %s , Thickness : %d px >"), nCrackTickness > pModel.m_nCrackTickness ? _T("크랙") : _T("스크래치"), nCrackTickness);
										pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right,rrDraw.top),strTemp,LIME,TRANSPARENCY,20);

										

										//pProj->SetScrechData(nChNum, &rRectNG);
									}
#endif
#ifdef G_PJT
									pProj->SetCrackData(nChNum, &rRectNG);

									pLayerOperator->DrawRectangle(rRectNG/**iterSub*/, 1, LIGHTRED);
									strNG.Format(_T("<크렉>"));
									pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, LIGHTRED, VISION_LAYER_TRANSPARENCY_COLOR, 20);
#endif
								}
								else
								{
									//pProj->SetCrackCareData(nChNum, &rRectNG);
#ifdef T_PJT
									CString strTemp;
									strTemp.Format(_T("< 크랙 Care >"));

									rrDraw = rRectNG;
									rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
									rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());

									pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right,rrDraw.top),strTemp,YELLOW,TRANSPARENCY, 20);

#endif
#ifdef G_PJT
									pLayerOperator->DrawRectangle(rRectNG/**iterSub*/, 1, ORANGE);
									strNG.Format(_T("<크렉Care>"));
									pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, ORANGE, VISION_LAYER_TRANSPARENCY_COLOR, 20);
#endif
								}
							}
							else
							{
								//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Un UsedCrackCare"));
#ifdef T_PJT
								int nCrackTickness = 0;
								int nInspGV = nAvgGV - ((nChNum == CRACK_LEFT) ? pModel.lDefectGv1 : pModel.lDefectGv2);

								GetDominantThicknessImproved(&ImgTemp, rRectNG, &nCrackTickness);
								if(nCrackTickness > pModel.m_nCrackTickness)
								{

									rrDraw = rRectNG;
									rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
									rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());

									pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);
									
									CString strTemp;
									strTemp.Format(_T("< %s , Thickness : %d px >"), nCrackTickness > pModel.m_nCrackTickness ? _T("크랙") : _T("스크래치"), nCrackTickness);

									pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strTemp, LIGHTRED, TRANSPARENCY, 20);


									//pProj->SetCrackData(nChNum, &rRectNG);
								}
								else
								{
									rrDraw = rRectNG;
									rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
									rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());

									pView->GetLayer(0)->DrawShape(rrDraw, LIME, 1);

									

									CString strTemp;
									strTemp.Format(_T("< %s , Thickness : %d px >"), nCrackTickness > pModel.m_nCrackTickness ? _T("크랙") : _T("스크래치"), nCrackTickness);
									
									pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right,rrDraw.top),strTemp, LIME,TRANSPARENCY, 20);

									//pProj->SetScrechData(nChNum, &rRectNG);
								}
#endif
#ifdef G_PJT
								pProj->SetCrackData(nChNum, &rRectNG);

								pLayerOperator->DrawRectangle(rRectNG/**iterSub*/, 1, LIGHTRED);
								strNG.Format(_T("<크렉>"));
								pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, LIGHTRED, VISION_LAYER_TRANSPARENCY_COLOR, 20);
#endif
							}
						}
						else
						{
							rrDraw = crRectCrack;
							rrDraw.top += (double)(nShot * pImgInfoData->GetSizeY());
							rrDraw.bottom += (double)(nShot * pImgInfoData->GetSizeY());

							pView->GetLayer(0)->DrawShape(rrDraw, BLUE, 1);

							strNG.Format(_T("< 이물 >"));
							pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strNG, BLUE, TRANSPARENCY, 20);

						

							//////////////////////////////////////////////////////////////////////////
							//CKCHOI ADDED 20191024
							//pProj->SetCrackSubData(nChNum, &rRectNG);
							//////////////////////////////////////////////////////////////////////////
						}
					}
				}
				///////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
			}
			vctDefectBlack.clear();
		}


	}
	if(pCrackRect != nullptr)
	{
		delete pCrackRect;
		pCrackRect = nullptr;
	}

	
	return true;
}


CInspector_Crack::eCCutDirection CInspector_Crack::Jubge_CCut_Direction(Ravid::Algorithms::CRavidImage* pImgInfoData, int nChannel, int nShot, CRavidQuadrangle<double>* pRect)
{

	CInspector_Crack::eCCutDirection eDirType = eCCutDirection::eLB_DIR; 

	if (1)
	{
		eDirType = eCCutDirection::eLT_DIR;
	}
	else if (0)
	{
		eDirType = eCCutDirection::eLB_DIR;

	}
	else if(0)
	{
		eDirType = eCCutDirection::eRT_DIR;

	}
	else if(0)
	{
		eDirType = eCCutDirection::eRB_DIR;

	}
	else if(0)
	{
		eDirType = eCCutDirection::eNONE_CCUT;

	}

	return eDirType;
}

bool CInspector_Crack::Find_CCut_Dev(Ravid::Algorithms::CRavidImage* pImgInfoData, int nChannel, int nShot,eCCutDirection eType, CRavidQuadrangle<double>* pRect)
{
	bool bResult = false;
	do 
	{

		//Ccut 유무 판단

		//삼각형으로 만들고 유 무 판단.....

		//model param width,height 만들어서 판단.. 최소...??



		//대각으로 라인 찾은 후 실제 Point Ccut Row,Col



		//Chipping 은 다음 함수에서 찾는다.....

		bResult = true;

	} while (false);
	
	return bResult;
}

bool CInspector_Crack::Find_Chipping_Dev(Ravid::Algorithms::CRavidImage* pImgInfoData, int nChannel, int nShot, CRavidQuadrangle<double>* pRect)
{
	bool bResult = false;
	do 
	{

		bResult = true;
	} while (false);
	return bResult;
}












 bool CInspector_Crack::Find_Crack_Ori(Ravid::Algorithms::CRavidImage * priImgInfo, int nChannel, int nShot,LPRECT pRect)
 {
 

	CImageViewCustom* pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nChannel));


 	CImageInfo pImgInfo;

	AssignRavidImageToSherpaImage(priImgInfo,&pImgInfo);

 
	SParameterModelParam pModel = theApp.GetEvtMain()->GetModelParam();
 	
 
 	CImageInfo ImgTemp(pImgInfo);
 	
 	// 	pImgInfo->Lock();
 	// 	CImageInfo ImgTemp(pImgInfo);
 	// 	pImgInfo->Unlock();
 
 	
	CRavidRect<double>rrDraw;
	CRavidPoint<double>rpDraw;


 	int nChNum = nChannel;
 	int nBlock = pModel.lBlockSize;
 	CRect crInspect(pRect);
 
 	if(nShot == 0)
 	{
 		if(nChNum == CRACK_LEFT)
 		{
 			crInspect.top = pRect->top + (LONG)Real2Pixel(pModel.lInspect_Offset_TopY1);
 		}
 		else
 		{
 			crInspect.top = pRect->top + (LONG)Real2Pixel(pModel.lInspect_Offset_TopY2);
 		}
 	}
 
 	if(nShot == theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetTotalShotCount() - 1)
 	{
 		if(nChNum == CRACK_LEFT)
 		{
 			crInspect.bottom = pRect->bottom - (LONG)Real2Pixel(pModel.lInspect_Offset_BtmY1);
 		}
 		else
 		{
 			crInspect.bottom = pRect->bottom - (LONG)Real2Pixel(pModel.lInspect_Offset_BtmY2);
 		}
 	}
 
 	int lWidth = crInspect.Width();
 	int lHeight = crInspect.Height();
 
 	int nDevision_X = lWidth / (nBlock - pModel.lOverlap) + 1;
 	int nDevision_Y = lHeight / (nBlock - pModel.lOverlap) + 1;
 
 	RECT* pCrackRect = new RECT[nDevision_Y];
 	memset(pCrackRect, 0x00, sizeof(RECT) * nDevision_Y);
 
 	for(int Dev_y = 0; Dev_y < nDevision_Y; Dev_y++)
 	{
 		switch(nChNum)
 		{
 		case CRACK_LEFT:
 		{
 			pCrackRect[Dev_y].left = crInspect.left;
 			pCrackRect[Dev_y].right = crInspect.left + 100;
 		}
 		break;
 		case CRACK_RIGHT:
 		{
 			pCrackRect[Dev_y].left = crInspect.right - 100;
 			pCrackRect[Dev_y].right = crInspect.right;
 		}
 		break;
 		}
 
 		// 		if(nShot == 39 && Dev_y == nDevision_Y-1)
 		// 		{
 		// 			int z=0;
 		// 		}
 
 		if(Dev_y == nDevision_Y - 1)
 		{
 			pCrackRect[Dev_y].bottom = crInspect.bottom;
 			pCrackRect[Dev_y].top = crInspect.bottom - nBlock;
 		}
 		else
 		{
 			if(Dev_y == 0)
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
 
 		if(pCrackRect[Dev_y].top < crInspect.top)
 		{
 			pCrackRect[Dev_y].top = crInspect.top;
 		}
 
 		if(pCrackRect[Dev_y].bottom > crInspect.bottom)
 		{
 			pCrackRect[Dev_y].bottom = crInspect.bottom;
 		}
 
		rrDraw = pCrackRect[Dev_y];
		rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
		rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

		pImgView->GetLayer(0)->DrawShape(rrDraw,ORANGE,1);
 		//pLayerAdministrator->DrawRectangle(pCrackRect[Dev_y], 3, ORANGE);
 
 		if(Dev_y == nDevision_Y - 1)
 		{
 			//pLayerOperator->DrawRectangle(pCrackRect[Dev_y], 1, YELLOW);
			rrDraw = pCrackRect[Dev_y];
			rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
			rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

			pImgView->GetLayer(0)->DrawShape(rrDraw, YELLOW, 1);
 		}
 	}
 
 
 	CRect rAlign;
 	rAlign.left = 0;
 	rAlign.top = 0;
 	rAlign.right =   (LONG)priImgInfo->GetSizeX();
 	rAlign.bottom =  (LONG)priImgInfo->GetSizeY();
 
//  	for(int nMask = 0; nMask < 10; nMask++)
//  	{
//  		RECT rRect;
//  
//  		rRect = pModel->ConvertRectStringToRectStructure(pModel.lpszRegionMask[nChNum][nMask]);
//  
//  		RECT rOffset(rRect);
//  
//  		rOffset.left -= 100;
//  		rOffset.top -= 100;
//  		rOffset.right += 100;
//  		rOffset.bottom += 100;
//  
//  		std::vector<SOevFoundPattern> vecFindRect;
//  		vecFindRect.clear();
//  
//  		if((rRect.top > rAlign.top) && (rRect.top < rAlign.bottom) && (rRect.bottom > rAlign.top) && (rRect.bottom <rAlign.bottom))
//  		{
//  			if(pModel.lMaskUsed[nChNum][nMask] == 1)
//  			{
//  				vecFindRect = pProj->GetOevFindObject(&ImgTemp, nChNum, nMask, &rOffset);
//  
//  				for(int q = 0; q < (int)vecFindRect.size(); q++)
//  				{
//  					pLayerOperator->DrawRectangle(vecFindRect[q].drcBoundingBox, 1, ORANGE);
//  					CString strMask;
//  					strMask.Format(_T("Mask %d"), nMask + 1);
//  					pLayerOperator->DrawString(vecFindRect[q].drcBoundingBox.right, vecFindRect[q].drcBoundingBox.top,strMask, ORANGE, VISION_LAYER_TRANSPARENCY_COLOR, 20);
//  
//  					algMask.MaskRectangle(&ImgTemp, vecFindRect[q].drcBoundingBox, 255);
//  
//  					CAlgCvImage cvImage;
//  					cvImage.SaveImage(&ImgTemp, _T("C:\\TempImage.bmp"));
//  
//  				}
//  			}
//  		}
//  
//  	}
 
 	for(int Dev_y = 0; Dev_y < nDevision_Y; Dev_y++)
 	{
 		DPOINT dptCenter;
 		CAlgOevLineGauge lineCrack;
 		lineCrack.SetFilteringThreshold(3.f);
 		lineCrack.SetKnownAngle(false);
 		lineCrack.SetNumFilteringPasses((unsigned long)1.8);
 		lineCrack.SetSamplingStep(10);
 		lineCrack.SetSmoothing(2);
 		lineCrack.SetThickness(3);
 		lineCrack.SetMinAmplitude(2);
 		lineCrack.SetThreshold((nChNum == CRACK_LEFT) ? pModel.lEdgeGv1 : pModel.lEdgeGv2);
 		lineCrack.SetTransitionChoice(ETransitionChoice_LargestAmplitude);
 		lineCrack.SetTolerance(100);
 		lineCrack.SetLength((float)(pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top));
 #ifdef T_PJG
 		lineCrack.SetTransitionType(ETransitionType_Bw);
 #endif
 #ifdef G_PJT
 		lineCrack.SetTransitionType(ETransitionType_Wb);
 #endif
 		lineCrack.SetMinAmplitude(2);
 
 		switch(nChNum)
 		{
 		case CRACK_LEFT:
 		{
 			lineCrack.SetAngle(-90.0f);
 			lineCrack.SetCenterXY((float)pCrackRect[Dev_y].left, (float)(pCrackRect[Dev_y].top + (pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top) / 2));
 		}
 		break;
 		case CRACK_RIGHT:
 		{
 			lineCrack.SetAngle(90.0f);
 			lineCrack.SetCenterXY((float)pCrackRect[Dev_y].right, (float)(pCrackRect[Dev_y].top + (pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top) / 2));
 		}
 		break;
 		}
 
 
 
 		lineCrack.Measure(&pImgInfo);
 		if(lineCrack.GetScore() < 30)
 		{
//  			m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== [CH %d] Not Find TopEdge %d_%d"), pInspectionInfo->GetChannelNo(), nShot, Dev_y);
//  			pLayerOperator->DrawRectangle(pCrackRect[Dev_y], 1, LIGHTRED);
 
			rrDraw = pCrackRect[Dev_y];
			rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
			rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

			pImgView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);
 			if(pCrackRect != nullptr)
 			{
 				delete pCrackRect;
 				pCrackRect = nullptr;
 			}
 
 			return false;
 		}
 
 		dptCenter = lineCrack.GetMeasuredCenter();


		rpDraw = dptCenter;
		rpDraw.y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
		
		pImgView->GetLayer(0)->DrawShape(rpDraw, LIME, 3);

 		//pLayerOperator->DrawCrossLine(dptCenter, 50, 3, true, LIME);
 

		GetCrackData(nChannel)->dblCrackPos[GetCrackData(nChannel)->lCrackCurveStep] = dptCenter.x;


		GetCrackData(nChannel)->lCrackCurveStep++;

		
//  		if(nChNum == 0)
//  			pProj->SetCrackPos(nChNum, nShot, dptCenter.x);
//  		
//  		else
//  			pProj->SetCrackPos(nChNum, nShot, dptCenter.x);
 		
 
 		CString strPos;
 
 		strPos.Format(_T("%d"), nShot * nDevision_Y + Dev_y);

		rpDraw = dptCenter;
		rpDraw.y += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

		//pImgView->GetLayer(0)->DrawText(rpDraw,strPos, BLUE,TRANSPARENCY, 20);
 		//pLayerAdministrator->DrawString(dptCenter.x, dptCenter.y, strPos, BLUE, VISION_LAYER_TRANSPARENCY_COLOR, 20);
 
 		std::vector<DPOINT> vctPointCrack;
 		vctPointCrack.clear();
 		lineCrack.GetMeasuredValidPoints(&vctPointCrack);
 
 		RECT rCrack;
 		bool IsCrackStart = false;
 
 		long nCntCrkHeight = 0;
 		bool bRtnNG = false;
 		bool IsCrack = false;
 
 		for(size_t i = 0; i < vctPointCrack.size(); i++)
 		{
 			//pLayerAdministrator->DrawCrossLine(vctPointCrack.at(i), 2, 2, true, YELLOW);
 		}
 
 		if(nShot == 0)
 		{
 			if(nChNum == CRACK_LEFT)
 			{
 				if(Dev_y == 0)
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
 			if(nChNum == CRACK_RIGHT)
 			{
 				if(Dev_y == 0)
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
 		if(nShot == theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetTotalShotCount() - 1)
 		{
 			if(Dev_y == nDevision_Y - 1)
 			{
 				if(nChNum == CRACK_LEFT)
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
 
 
 		switch(nChNum)
 		{
 		case CRACK_LEFT:
 		{
			rCrack.left = (LONG)dptCenter.x + (LONG)Real2Pixel(pModel.lInspect_Offset_X1);
			rCrack.right = rCrack.left + (LONG)Real2Pixel(pModel.lInspect_Width_X1 );
 		}
 		break;
 		case CRACK_RIGHT:
 		{
 
			rCrack.right = (LONG)dptCenter.x - (LONG)Real2Pixel(pModel.lInspect_Offset_X2);
			rCrack.left = rCrack.right - (LONG)Real2Pixel(pModel.lInspect_Width_X2 );
 		}
 		break;
 		}
 
 		//pLayerOperator->DrawRectangle(rCrack, 1, LIME);
 
 		if(nShot == theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetTotalShotCount()  - 1)
 		{
 			if(Dev_y == nDevision_Y - 1)
 			{
 				if(nChNum == CRACK_LEFT)
 				{
//  					m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before FindCrack2 - rCrack Area Left : %d"), rCrack.left);
//  					m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before FindCrack2 - rCrack Area Top : %d"), rCrack.top);
//  					m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before FindCrack2 - rCrack Area Right	: %d"), rCrack.right);
//  					m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Before FindCrack2 - rCrack Area Bottom : %d"), rCrack.bottom);
 				}
 			}
 		}
 
 		//	continue;
 		//CAlgMvtImage aMvt;
 		CAlgOevImage oev;
 

		CRavidImage riImageView0_Right;

		CMultipleVariable mvResult;


		priImgInfo->GetMean(mvResult);


 		//int nAvgGV = aMvt.GetAverageGVConstSkip(&ImgTemp/*pImgInfo*/, rCrack, 250, true);
		int nAvgGV = (int)mvResult.GetAt(0);

 		//////////////////////////////////////////////////////////////////////////
 
 		//DSKIM Test
 		// 		int nMaxEntropy;
 		// 		oev.GetThresholdValue_MaxEntropy(&ImgTemp, &nMaxEntropy, &rCrack);
 		// 
 		// 
 		// 		CImageInfo sImage2(&ImgTemp);
 		// 		oev.Threshold(&ImgTemp, nMaxEntropy, &sImage2);
 		// 		CString strPath;
 		// 		strPath.Format(_T("C:\\DB\\TestImage_%d.bmp"), nShot);
 		// 		oev.SaveImage(&sImage2, strPath, EImageFileType_Bmp);
 
 		//////////////////////////////////////////////////////////////////////////
 		if(nAvgGV < 30)
 		{
 			continue;
 		}
 
 #ifdef G_PJT
 		//////////////////////////////////////////////////////////////////////////
 		//////////////////////////////////////////////////////////////////////////
 		//New Inspect Grind Error
 		//DSKIM ADDED 20171218
 		//////////////////////////////////////////////////////////////////////////
 		//방법2
 		if(pModel.lUsedGrindErrorMode)
 		{
 			if(nChNum == CRACK_RIGHT)
 			{
 				std::vector<DPOINT> vctPointMaskGrindError;
 				vctPointMaskGrindError.clear();
 
 				double dblLeft, dblRight;
 
 				CAlgOevLineGauge oevLineGrindErrorIn, oevLineGrindErrorOut;
 
 				oevLineGrindErrorIn.SetFilteringThreshold(3.f);
 				oevLineGrindErrorIn.SetKnownAngle(false);
 				oevLineGrindErrorIn.SetNumFilteringPasses(1.8);
 				oevLineGrindErrorIn.SetSamplingStep(20);
 				oevLineGrindErrorIn.SetSmoothing(2);
 				oevLineGrindErrorIn.SetThickness(3);
 				oevLineGrindErrorIn.SetThreshold((nChNum == CRACK_LEFT) ?pModel.lEdgeGv1 :pModel.lEdgeGv2);
 				oevLineGrindErrorIn.SetTransitionChoice(ETransitionChoice_NthFromBegin);
 				oevLineGrindErrorIn.SetTolerance(100);
 				oevLineGrindErrorIn.SetLength(pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top);
 				oevLineGrindErrorIn.SetTransitionType(ETransitionType_Wb);
 				oevLineGrindErrorIn.SetMinAmplitude(2);
 
 				oevLineGrindErrorOut.SetFilteringThreshold(3.f);
 				oevLineGrindErrorOut.SetKnownAngle(false);
 				oevLineGrindErrorOut.SetNumFilteringPasses(1.8);
 				oevLineGrindErrorOut.SetSamplingStep(20);
 				oevLineGrindErrorOut.SetSmoothing(2);
 				oevLineGrindErrorOut.SetThickness(3);
 				oevLineGrindErrorOut.SetThreshold((nChNum == CRACK_LEFT) ?pModel.lEdgeGv1 :pModel.lEdgeGv2);
 				oevLineGrindErrorOut.SetTransitionChoice(ETransitionChoice_NthFromBegin);
 				oevLineGrindErrorOut.SetTolerance(100);
 				oevLineGrindErrorOut.SetLength(pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top);
 				oevLineGrindErrorOut.SetTransitionType(ETransitionType_Wb);
 				oevLineGrindErrorOut.SetMinAmplitude(2);
 
 				//////////////////////////////////////////////////////////////////////////
 				//안쪽 라인
 				oevLineGrindErrorIn.SetAngle(-90.0f);
 				oevLineGrindErrorIn.SetCenterXY(pCrackRect[Dev_y].left, pCrackRect[Dev_y].top + (pCrackRect[Dev_y].botto - pCrackRect[Dev_y].top) / 2);
 
 				oevLineGrindErrorIn.Measure(pImgInfo);
 
 				std::vector<DPOINT> vctPointGrindErrorInner;
 				vctPointGrindErrorInner.clear();
 				oevLineGrindErrorIn.GetMeasuredValidPoints(&vctPointGrindErrorInner);
 
 				dblLeft = 10000;
 
 				for(size_t i = 0; i < vctPointGrindErrorInner.size(); i++)
 				{
 					pLayerAdministrator->DrawCrossLine(vctPointGrindErrorInner.at(i), 2, 2, true, LIGHTRED);
 					vctPointGrindErrorInner[i].x = vctPointGrindErrorInner[i].x + 2;
 
 					int nMax = 10000;
 					int nMin = 0;
 
 					dblLeft = __min(dblLeft, vctPointGrindErrorInner[i].x);
 					vctPointMaskGrindError.push_back(vctPointGrindErrorInner[i]);
 				}
 
 				//////////////////////////////////////////////////////////////////////////
 				//바깥쪽 라인
 				oevLineGrindErrorOut.SetAngle(90.0f);
 				oevLineGrindErrorOut.SetCenterXY(pCrackRect[Dev_y].left, pCrackRect[Dev_y].top + (pCrackRec[Dev_y].bottom - pCrackRect[Dev_y].top) / 2);
 
 				oevLineGrindErrorOut.Measure(pImgInfo);
 
 				std::vector<DPOINT> vctPointGrindErrorOutter;
 				vctPointGrindErrorOutter.clear();
 				oevLineGrindErrorOut.GetMeasuredValidPoints(&vctPointGrindErrorOutter);
 
 				dblRight = 0;
 
 				for(size_t i = 0; i < vctPointGrindErrorOutter.size(); i++)
 				{
 					pLayerAdministrator->DrawCrossLine(vctPointGrindErrorOutter.at(i), 2, 2, true, ORANGE);
 
 					int nMax = 10000;
 					int nMin = 0;
 
 					dblRight = __max(dblRight, vctPointGrindErrorOutter[i].x);
 					vctPointMaskGrindError.push_back(vctPointGrindErrorOutter[i]);
 				}
 				//////////////////////////////////////////////////////////////////////////
 				//최종 Area
 				pLayerOperator->DrawPolyline(&vctPointMaskGrindError, 2, LIME, true);
 				CAlgMvtMask mvtMask;
 				mvtMask.MaskPolyline(&ImgTemp2, &vctPointMaskGrindError, 0, false);
 
 				// 		CAlgOevImage oevImageSa;
 				// 		CString strTemp;
 				// 		strTemp.Format(_T("C:\\TestImage\\TestImageMask_%d.png"), nShot);
 				// 		oevImageSa.SaveImage(&ImgTemp2, strTemp, EImageFileType_Png);
 
 
 				RECT rcInnerGrind;
 				rcInnerGrind.left = dblLeft;
 				rcInnerGrind.top = pCrackRect[Dev_y].top;
 				rcInnerGrind.right = dblRight;
 				rcInnerGrind.bottom = pCrackRect[Dev_y].bottom;
 
 				pLayerAdministrator->DrawRectangle(rcInnerGrind, 1, BLUE);
 
 				//////////////////////////////////////////////////////////////////////////
 				//검사 시작
 				CAlgOevBlobSingle oevBlobDefectGrindError;
 
 				switch(nChNum)
 				{
 				case CRACK_LEFT: oevBlobDefectGrindError.SetAbsoluteThreshold(pModel.lGrindErrorFindGV); break;
 				case CRACK_RIGHT: oevBlobDefectGrindError.SetAbsoluteThreshold(pModel.lGrindErrorFindGV); break;
 				}
 
 				oevBlobDefectGrindError.SetMode(EGrayscaleSingleThreshold_Absolute);
 				oevBlobDefectGrindError.SetColorLayer(eBlobColorLayer_White);
 
 				if(oevBlobDefectGrindError.Encode(&ImgTemp2, &rcInnerGrind))
 				{
 					switch(nChNum)
 					{
 					case CRACK_LEFT:
 					{
 						oevBlobDefectGrindError.AddFilter(EFeature_FeretBoxWidth,pModel.lGrindErrorWidth/*0.02/PXL_RESOLUTION*/, ESingleThresholdMode_GreaterEqual);
 						oevBlobDefectGrindError.AddFilter(EFeature_FeretBoxHeight,pModel.lGrindErrorHeight/*0.07/PXL_RESOLUTION*/, ESingleThresholdMode_GreaterEqual);
 					}
 					break;
 					case CRACK_RIGHT:
 					{
 						oevBlobDefectGrindError.AddFilter(EFeature_FeretBoxWidth,pModel.lGrindErrorWidth/*0.02/PXL_RESOLUTION*/, ESingleThresholdMode_GreaterEqual);
 						oevBlobDefectGrindError.AddFilter(EFeature_FeretBoxHeight,pModel.lGrindErrorHeight/*0.07/PXL_RESOLUTION*/, ESingleThresholdMode_GreaterEqual);
 					}
 					break;
 					}
 
 					std::vector<RECT> vctDefectGrindError;
 					vctDefectGrindError.clear();
 					vctDefectGrindError = oevBlobDefectGrindError.GetPositionRect();
 
 					for(auto iter = vctDefectGrindError.begin(); iter != vctDefectGrindError.end(); ++iter)
 					{
 						CString strNG;
 						CRect rRectNG;
 						rRectNG = *iter;
 
 						pLayerOperator->DrawRectangle(*iter, 2, LIGHTRED);
 						strNG.Format(_T("<면취찍힘>"));
 						pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, LIGHTRED,VISION_LAYER_TRANSPARENCY_COLOR, 20);
 						pProj->SetCrackData(nChNum, &rRectNG);
 						continue;
 					}
 				}
 			}
 		}
 		//////////////////////////////////////////////////////////////////////////
 		//////////////////////////////////////////////////////////////////////////
 		//////////////////////////////////////////////////////////////////////////
 #endif
 
 		CAlgOevBlobSingle oevBlobDefect;
 		switch(nChNum)
 		{
 			//확인해볼 필요 있음.
 #ifdef T_PJT
 		case CRACK_LEFT: oevBlobDefect.SetAbsoluteThreshold(nAvgGV - pModel.lWhiteDefectGv1); break;
 		case CRACK_RIGHT: oevBlobDefect.SetAbsoluteThreshold(nAvgGV - pModel.lWhiteDefectGv2); break;
 #endif
 #ifdef G_PJT
 		case CRACK_LEFT: oevBlobDefect.SetAbsoluteThreshold(nAvgGV - pModel.lDefectGv1); break;
 		case CRACK_RIGHT: oevBlobDefect.SetAbsoluteThreshold(nAvgGV - pModel.lDefectGv2); break;
 #endif
 		}
 
 		oevBlobDefect.SetMode(EGrayscaleSingleThreshold_Absolute);
 		oevBlobDefect.SetColorLayer(eBlobColorLayer_Black);
 
 		//Test
 		if(oevBlobDefect.Encode(&ImgTemp/*pImgInfo*/, &rCrack))
 		{
 			switch(nChNum)
 			{
 			case CRACK_LEFT:
 			{
 				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth,  (float)Real2Pixel(pModel.lDefectSize_X1), ESingleThresholdMode_GreaterEqual);
 				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight, (float)Real2Pixel(pModel.lDefectSize_Y1), ESingleThresholdMode_GreaterEqual);
 
 			}
 			break;
 			case CRACK_RIGHT:
 			{
 				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth, (float)Real2Pixel(pModel.lDefectSize_X2), ESingleThresholdMode_GreaterEqual);
 				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight,(float)Real2Pixel(pModel.lDefectSize_Y2), ESingleThresholdMode_GreaterEqual);
 			}
 			break;
 			}
 
 			std::vector<RECT> vctDefectBlack;
 			vctDefectBlack.clear();
 			vctDefectBlack = oevBlobDefect.GetPositionRect();
 
 #ifdef G_PJT
 			//////////////////////////////////////////////////////////////////////////
 			//DSKIM ADDED 20180115
 			oevBlobDefect.ClearFilter();
 			switch(pInspectionInfo->GetChannelNo())
 			{
 			case CRACK_LEFT:
 			{
 				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth/*EFeature_EllipseWidth*/,pModel.lDefectSize_Chip_X1 /PXL_RESOLUTION, ESingleThresholdMode_GreaterEqual);
 				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight/*EFeature_EllipseHeight*/,pModel.lDefectSize_Chip_Y1 /PXL_RESOLUTION, ESingleThresholdMode_GreaterEqual);
 
 			}
 			break;
 			case CRACK_RIGHT:
 			{
 				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth/*EFeature_EllipseWidth*/,pModel.lDefectSize_Chip_X2 /PXL_RESOLUTION, ESingleThresholdMode_GreaterEqual);
 				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight/*EFeature_EllipseHeight*/,pModel.lDefectSize_Chip_Y2 /PXL_RESOLUTION, ESingleThresholdMode_GreaterEqual);
 			}
 			break;
 			}
 
 			for(size_t i = 0; i < oevBlobDefect.GetPositionRect().size(); ++i)
 			{
 				vctDefectBlack.push_back(oevBlobDefect.GetPositionRect().at(i));
 			}
 			//////////////////////////////////////////////////////////////////////////
 #endif
 
 			for(auto iter = vctDefectBlack.begin(); iter != vctDefectBlack.end(); ++iter)
 			{
 				CString strNG;
 
 				CRect rRectNG;
 				rRectNG = *iter;
 
 				//////////////////////////////////////////////////////////////////////////
 				//DSKIM Test
 				//pLayerOperator->DrawRectangle(rRectNG, 5, LIGHTRED);
 				//////////////////////////////////////////////////////////////////////////
 

				rrDraw = rRectNG;
				rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
				rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

				pImgView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 5);

 				if(nChNum == CRACK_LEFT)
 				{
 					if(abs(rRectNG.left - rCrack.left) > 2)
 					{
 						//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== BeforeFind Crack2 CH : 0 Defect OK"));
 						//pLayerOperator->DrawRectangle(*iter, 1, BLUE);
						rrDraw = rRectNG;
						rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
						rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

						pImgView->GetLayer(0)->DrawShape(rrDraw, BLUE, 1);


 						strNG.Format(_T("<이물>"));
						pImgView->GetLayer(0)->DrawText(CRavidPoint<int>(rrDraw.right, rrDraw.top),strNG, BLUE,TRANSPARENCY, 20);
 						//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, BLUE,VISION_LAYER_TRANSPARENCY_COLOR, 20);
 
 						//////////////////////////////////////////////////////////////////////////
 						//CKCHOI ADDED 20191021
 						//pProj->SetCrackSubData(nChNum, &rRectNG);
 						//////////////////////////////////////////////////////////////////////////
 						continue;
 					}
 				}
 				else
 				{
 					if(abs(rRectNG.right - rCrack.right) > 2)
 					{
 						//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== BeforeFind Crack2 CH : 1 Defect OK"));
 						//pLayerOperator->DrawRectangle(*iter, 1, BLUE);

						rrDraw = rRectNG;
						rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
						rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());

						pImgView->GetLayer(0)->DrawShape(rrDraw, BLUE, 1);

 						strNG.Format(_T("<이물>"));
						pImgView->GetLayer(0)->DrawText(CRavidPoint<int>(rrDraw.right, rrDraw.top),strNG, BLUE,TRANSPARENCY, 20);
 						//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, BLUE,VISION_LAYER_TRANSPARENCY_COLOR, 20);
 
 						//////////////////////////////////////////////////////////////////////////
 						//CKCHOI ADDED 20191021
 						//pProj->SetCrackSubData(nChNum, &rRectNG);
 						//////////////////////////////////////////////////////////////////////////
 						continue;
 					}
 				}
 
 				CRect crRectSub(rRectNG);
 				if(nChNum == CRACK_LEFT)
 				{
 					crRectSub.left = (LONG)dptCenter.x - 2;
 				}
 				else
 				{
 					crRectSub.right = (LONG)dptCenter.x + 2;
 				}
 
 #ifdef T_PJT
 				crRectSub.top -= 100;//pModel.lOverlap;//pModel.lOverlap/2;
 				crRectSub.bottom += 100;//pModel.lOverlap;//pModel.lOverlap/2;
 #endif
 #ifdef G_PJT
 				crRectSub.top -=pModel.lOverlap / 2;
 				crRectSub.bottom +=pModel.lOverlap / 2;
 #endif
 				//pLayerDeveloper->DrawRectangle(crRectSub, 3, YELLOW);
 			//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
 				CAlgOevBlobSingle oevBlobDefectSub;
 
 				switch(nChNum)
 				{
 #ifdef T_PJT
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
 				if(oevBlobDefectSub.Encode(&ImgTemp, &crRectSub))
 				{
 					//CAlgCvImage cvimge;
 					//cvimge.SaveImage(&ImgTemp, _T("C:\\TempImage2.bmp"));
 					switch(nChNum)
 					{
 					case CRACK_LEFT:
 					{
 						oevBlobDefectSub.AddFilter(EFeature_EllipseWidth, 5/*pModel.lDefectSize_X1/ pCameraParam>dblRealSizePerPixel*/, ESingleThresholdMode_GreaterEqual);
 						oevBlobDefectSub.AddFilter(EFeature_EllipseHeight, 1/*pModel.lDefectSize_Y1/ pCameraParam>dblRealSizePerPixel*/, ESingleThresholdMode_GreaterEqual);
 
 					}
 					break;
 					case CRACK_RIGHT:
 					{
 						oevBlobDefectSub.AddFilter(EFeature_EllipseWidth, 5/*pModel.lDefectSize_X2/ pCameraParam>dblRealSizePerPixel*/, ESingleThresholdMode_GreaterEqual);
 						oevBlobDefectSub.AddFilter(EFeature_EllipseHeight, 1/*pModel.lDefectSize_Y2/ pCameraParam>dblRealSizePerPixel*/, ESingleThresholdMode_GreaterEqual);
 					}
 					break;
 					}
 
 					std::vector<RECT> vctDefectBlackSub;
 					vctDefectBlackSub.clear();
 					vctDefectBlackSub = oevBlobDefectSub.GetPositionRect();
 
 
 					for(auto iterSub = vctDefectBlackSub.begin(); iterSub != vctDefectBlackSub.end(); ++iterSub)
 					{
 						CRect crRectCrack;
 						crRectCrack = *iterSub;

						rrDraw = crRectCrack;
						rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
						rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());


						pImgView->GetLayer(0)->DrawShape(rrDraw, MAGENTA, 2);
 						//pLayerDeveloper->DrawRectangle(*iterSub, 2, MAGENTA);
 
 						int nObjGap1 = 0;
 						int nObjGap2 = 0;
 						double dblCrackSizeX1;
 						double dblCrackSizeY1;
 						double dblCrackSizeCareX1;
 						double dblCrackSizeCareY1;
 						if(nChNum == CRACK_LEFT)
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
 
 
 						if(/*(vctDefectBlackSub.size() <= 1) &&*/ (nObjGap1 < 3) && (nObjGap2 < 3))
 						{
 							if(pModel.lCheck_UsedCrackCare)
 							{
 								//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] =====UsedCrackCare"));
 								if((rRectNG.Width() > dblCrackSizeX1) && (rRectNG.Height() > dblCrackSizeY1))
 								{
 #ifdef T_PJT
 									int nCrackTickness = 0;
 									int nInspGV = nAvgGV - ((nChNum == CRACK_LEFT) ? pModel.lDefectGv1 :pModel.lDefectGv2);
 
 									GetDominantThicknessImproved(&ImgTemp, rRectNG, &nCrackTickness);
 									if(nCrackTickness > pModel.m_nCrackTickness)
 									{
 										//pLayerOperator->DrawRectangle(rRectNG, 1, LIGHTRED);
 

										rrDraw = rRectNG;
										rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
										rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());


										pImgView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 2);

 										CString strTemp;
 										strTemp.Format(_T("< %s , Thickness : %d px >"), nCrackTickness > pModel.m_nCrackTickness ? _T("크랙") : _T("스크래치"), nCrackTickness);


										pImgView->GetLayer(0)->DrawText(CRavidPoint<int>(rrDraw.right, rrDraw.top),strTemp, BLUE,TRANSPARENCY, 20);
 										//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strTemp, LIGHTRED, BLACK);
 
 										//pProj->SetCrackData(nChNum, &rRectNG);
 									}
 									else
 									{
 										//pLayerOperator->DrawRectangle(rRectNG, 1, LIME);
 
										rrDraw = rRectNG;
										rrDraw.top += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());
										rrDraw.bottom += (double)(nShot * theApp.GetEvtMain()->LineCam[(ELineCamSel)nChannel]->GetPage_Ln());


										pImgView->GetLayer(0)->DrawShape(rrDraw, LIME, 1);

 										CString strTemp;
 										strTemp.Format(_T("< %s , Thickness : %d px >"), nCrackTickness > pModel.m_nCrackTickness ? _T("크랙") : _T("스크래치"), nCrackTickness);

										pImgView->GetLayer(0)->DrawText(CRavidPoint<int>(rrDraw.right, rrDraw.top),strTemp, BLUE,TRANSPARENCY, 20);
 										//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strTemp, LIME, BLACK);
 
 										//pProj->SetScrechData(nChNum, &rRectNG);
 									}
 #endif
 #ifdef G_PJT
 									pProj->SetCrackData(nChNum, &rRectNG);
 
 									pLayerOperator->DrawRectangle(rRectNG/**iterSub*/, 1, LIGHTRED);
 									strNG.Format(_T("<크렉>"));
 									pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, LIGHTRED,VISION_LAYER_TRANSPARENCY_COLOR, 20);
 #endif
 								}
 								else
 								{
 									//pProj->SetCrackCareData(nChNum, &rRectNG);
 #ifdef T_PJT
 									CString strTemp;
 									strTemp.Format(_T("< 크랙 Care >"));
 									//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strTemp, YELLOW, BLACK);
 #endif
 #ifdef G_PJT
 									pLayerOperator->DrawRectangle(rRectNG/**iterSub*/, 1, ORANGE);
 									strNG.Format(_T("<크렉Care>"));
 									pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, ORANGE,VISION_LAYER_TRANSPARENCY_COLOR, 20);
 #endif
 								}
 							}
 							else
 							{
 								//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== U UsedCrackCare"));
 #ifdef T_PJT
 								int nCrackTickness = 0;
 								int nInspGV = nAvgGV - ((nChNum == CRACK_LEFT) ? pModel.lDefectGv1 :pModel.lDefectGv2);
 
 								GetDominantThicknessImproved(&ImgTemp, rRectNG, &nCrackTickness);
 								if(nCrackTickness > pModel.m_nCrackTickness)
 								{
 									//pLayerOperator->DrawRectangle(rRectNG, 1, LIGHTRED);
 
 									CString strTemp;
 									strTemp.Format(_T("< %s , Thickness : %d px >"), nCrackTickness > pModel.m_nCrackTickness ? _T("크랙") : _T("스크래치"), nCrackTickness);
 									//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strTemp, LIGHTRED, BLACK);
 
 									//pProj->SetCrackData(nChNum, &rRectNG);
 								}
 								else
 								{
 									//pLayerOperator->DrawRectangle(rRectNG, 1, LIME);
 
 									CString strTemp;
 									strTemp.Format(_T("< %s , Thickness : %d px >"), nCrackTickness > pModel.m_nCrackTickness ? _T("크랙") : _T("스크래치"), nCrackTickness);
 									//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strTemp, LIME, BLACK);
 
 									//pProj->SetScrechData(nChNum, &rRectNG);
 								}
 #endif
 #ifdef G_PJT
 								pProj->SetCrackData(nChNum, &rRectNG);
 
 								pLayerOperator->DrawRectangle(rRectNG/**iterSub*/, 1, LIGHTRED);
 								strNG.Format(_T("<크렉>"));
 								pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, LIGHTRED,VISION_LAYER_TRANSPARENCY_COLOR, 20);
 #endif
 							}
 						}
 						else
 						{
 							//pLayerOperator->DrawRectangle(*iter, 1, BLUE);
 							strNG.Format(_T("< 이물 >"));
 							//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, BLUE,VISION_LAYER_TRANSPARENCY_COLOR, 20);
 
 							//////////////////////////////////////////////////////////////////////////
 							//CKCHOI ADDED 20191021
 							//pProj->SetCrackSubData(nChNum, &rRectNG);
 							//////////////////////////////////////////////////////////////////////////
 						}
 					}
 				}
 			//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
 			}
 			vctDefectBlack.clear();
 		}
 
 		//////////////////////////////////////////////////////////////////////////
 		//////////////////////////////////////////////////////////////////////////
 		//////////////////////////////////////////////////////////////////////////
 
 		// 		CAlgOevBlobSingle oevBlobWhiteDefect;
 		// 		switch(nChNum)
 		// 		{
 		// 			//확인해볼 필요 있음.
 		// 		case 0: oevBlobWhiteDefect.SetAbsoluteThreshold(nAvgGV +pModel.lWhiteDefectGv1); break;
 		// 		case 1: oevBlobWhiteDefect.SetAbsoluteThreshold(nAvgGV +pModel.lWhiteDefectGv2); break;
 		// 		}
 		// 
 		// 		oevBlobWhiteDefect.SetMode(EGrayscaleSingleThreshold_Absolute);
 		// 		oevBlobWhiteDefect.SetColorLayer(eBlobColorLayer_White);
 		// 
 		// 		//Test
 		// 		if(oevBlobWhiteDefect.Encode(&ImgTemp/*pImgInfo*/, &rCrack))
 		// 		{
 		// 			switch(nChNum)
 		// 			{
 		// 			case 0:
 		// 				{
 		// 					oevBlobWhiteDefect.AddFilter(EFeature_FeretBoxWidth,pModel.lDefectSize_X1/ pCameraParam>dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
 		// 					oevBlobWhiteDefect.AddFilter(EFeature_FeretBoxHeight,pModel.lDefectSize_Y1/ pCameraParam>dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
 		// 
 		// 				}
 		// 				break;
 		// 			case 1:
 		// 				{
 		// 					oevBlobWhiteDefect.AddFilter(EFeature_FeretBoxWidth,pModel.lDefectSize_X2/ pCameraParam>dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
 		// 					oevBlobWhiteDefect.AddFilter(EFeature_FeretBoxHeight,pModel.lDefectSize_Y2/ pCameraParam>dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
 		// 				}
 		// 				break;
 		// 			}
 		// 
 		// 			std::vector<RECT> vctDefectBlack;
 		// 			vctDefectBlack.clear();
 		// 			vctDefectBlack = oevBlobWhiteDefect.GetPositionRect();
 		// 
 		// 			for(auto iter = vctDefectBlack.begin(); iter != vctDefectBlack.end(); ++iter)
 		// 			{
 		// 				CString strNG;
 		// 
 		// 				CRect rRectNG;
 		// 				rRectNG = *iter;
 		// 
 		// 				if(nChNum == 0)
 		// 				{
 		// 					if(abs(rRectNG.left - rCrack.left) > 2)
 		// 					{
 		// 						m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 CH : 0 DefectOK"));
 		// 						pProj->SetScrechData(nChNum, &rRectNG);
 		// 						pLayerOperator->DrawRectangle(*iter, 1, GREEN);
 		// 						strNG.Format(_T("<스크래치>"));
 		// 						pLayerOperator->DrawString(rRectNG.right,rRectNG.top,strNG,GREEN,VISION_LAYER_TRANSPARENCY_COLOR,20);
 		// 						continue;
 		// 					}
 		// 				}
 		// 				else
 		// 				{
 		// 					if(abs(rRectNG.right - rCrack.right) > 2)
 		// 					{
 		// 						m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 CH : 1 DefectOK"));
 		// 						pProj->SetScrechData(nChNum, &rRectNG);
 		// 						pLayerOperator->DrawRectangle(*iter, 1, GREEN);
 		// 						strNG.Format(_T("<스크래치>"));
 		// 						pLayerOperator->DrawString(rRectNG.right,rRectNG.top,strNG,GREEN,VISION_LAYER_TRANSPARENCY_COLOR,20);
 		// 						continue;
 		// 					}
 		// 				}
 		// 
 		// 				CRect crRectSub(rRectNG);
 		// 				if(nChNum == 0)
 		// 				{
 		// 					crRectSub.left = dptCenter.x + 6;
 		// 				}
 		// 				else
 		// 				{
 		// 					crRectSub.right = dptCenter.x - 6;
 		// 				}
 		// 
 		// 				crRectSub.top -=pModel.lOverlap/2;
 		// 				crRectSub.bottom +=pModel.lOverlap/2;
 		// 
 		// 				pLayerOperator->DrawRectangle(crRectSub, 1, DARKGREEN);
 		// 			//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
 		// 				CAlgOevBlobSingle oevBlobWhiteDefectSub;
 		// 
 		// 				switch(nChNum)
 		// 				{
 		// 					case 0: oevBlobWhiteDefect.SetAbsoluteThreshold(nAvgGV +pModel.lWhiteDefectGv1); break;
 		// 					case 1: oevBlobWhiteDefect.SetAbsoluteThreshold(nAvgGV +pModel.lWhiteDefectGv1); break;
 		// 				}
 		// 
 		// 				oevBlobWhiteDefectSub.SetMode(EGrayscaleSingleThreshold_Absolute);
 		// 				oevBlobWhiteDefectSub.SetColorLayer(eBlobColorLayer_White);
 		// 
 		// 				//Test
 		// 				if(oevBlobWhiteDefectSub.Encode(&ImgTemp, &crRectSub))
 		// 				{
 		// 					CAlgCvImage cvimge;
 		// 					//cvimge.SaveImage(&ImgTemp, _T("C:\\TempImage2.bmp"));
 		// 					switch(nChNum)
 		// 					{
 		// 					case 0:
 		// 						{
 		// 							oevBlobWhiteDefectSub.AddFilter(EFeature_EllipseWidth, 1/*pModel.lDefectSize_X1/PXL_RESOLUTION*/, ESingleThresholdMode_GreaterEqual);
 		// 							oevBlobWhiteDefectSub.AddFilter(EFeature_EllipseHeight, 1/*pModel.lDefectSize_Y1/PXL_RESOLUTION*/, ESingleThresholdMode_GreaterEqual);
 		// 
 		// 						}
 		// 						break;
 		// 					case 1:
 		// 						{
 		// 							oevBlobWhiteDefectSub.AddFilter(EFeature_EllipseWidth, 1/*pModel.lDefectSize_X2/PXL_RESOLUTION*/, ESingleThresholdMode_GreaterEqual);
 		// 							oevBlobWhiteDefectSub.AddFilter(EFeature_EllipseHeight, 1/*pModel.lDefectSize_Y2/PXL_RESOLUTION*/, ESingleThresholdMode_GreaterEqual);
 		// 						}
 		// 						break;
 		// 					}
 		// 
 		// 					std::vector<RECT> vctDefectBlackSub;
 		// 					vctDefectBlackSub.clear();
 		// 					vctDefectBlackSub = oevBlobWhiteDefectSub.GetPositionRect();
 		// 
 		// 
 		// 					for(auto iterSub = vctDefectBlackSub.begin(); iterSub != vctDefectBlackSub.end(); ++iterSub)
 		// 					{
 		// 						CRect crRectCrack;
 		// 						crRectCrack = *iterSub;
 		// 						pLayerOperator->DrawRectangle(*iterSub, 1, ORANGE);
 		// 
 		// 						int nObjGap1 = 0;
 		// 						int nObjGap2 = 0;
 		// 						double dblCrackSizeX1;
 		// 						double dblCrackSizeY1;
 		// 						double dblCrackSizeCareX1;
 		// 						double dblCrackSizeCareY1;
 		// 						if(nChNum == 0)
 		// 						{
 		// 							nObjGap1 = abs(crRectCrack.right - rRectNG.right);
 		// 							nObjGap2 = abs(crRectCrack.left - dptCenter.x);	
 		// 							dblCrackSizeX1 =pModel.lDefectSize_X1 / PXL_RESOLUTION;
 		// 							dblCrackSizeY1 =pModel.lDefectSize_Y1 / PXL_RESOLUTION;
 		// 							dblCrackSizeCareX1 =pModel.lDefectSize_Care_X1 / PXL_RESOLUTION;
 		// 							dblCrackSizeCareY1 =pModel.lDefectSize_Care_Y1 / PXL_RESOLUTION;
 		// 						}
 		// 						else
 		// 						{
 		// 							nObjGap1 = abs(crRectCrack.left - rRectNG.left);
 		// 							nObjGap2 = abs(crRectCrack.right - dptCenter.x);
 		// 							dblCrackSizeX1 =pModel.lDefectSize_X2 / PXL_RESOLUTION;
 		// 							dblCrackSizeY1 =pModel.lDefectSize_Y2 / PXL_RESOLUTION;
 		// 							dblCrackSizeCareX1 =pModel.lDefectSize_Care_X2 / PXL_RESOLUTION;
 		// 							dblCrackSizeCareY1 =pModel.lDefectSize_Care_Y2 / PXL_RESOLUTION;
 		// 						}
 		// 
 		// 
 		// 						if(/*(vctDefectBlackSub.size() <= 1) &&*/ (nObjGap1 < 3) && (nObjGap2 < 3))
 		// 						{
 		// 							if(pModel.lCheck_UsedCrackCare)
 		// 							{
 		// 								m_pVision->WriteLogUser(_T("==========Project========== UsedCrackCare"));
 		// 								if((rRectNG.Width() > dblCrackSizeX1) && (rRectNG.Height() > dblCrackSizeY1))
 		// 								{
 		// 									pProj->SetScrechData(nChNum, &rRectNG);
 		// 
 		// 									pLayerOperator->DrawRectangle(rRectNG/**iterSub*/, 1, LIGHTRED);
 		// 									strNG.Format(_T("<스크래치>"));
 		// 									pLayerOperator->DrawString(rRectNG.right,rRectNG.top,strNG,LIGHTRED,VISION_LAYER_TRANSPARENCY_COLOR,20);
 		// 								}
 		// 								else
 		// 								{
 		// 									pProj->SetScrechCareData(nChNum, &rRectNG);
 		// 
 		// 									pLayerOperator->DrawRectangle(rRectNG/**iterSub*/, 1, ORANGE);
 		// 									strNG.Format(_T("<스크래치Care>"));
 		// 									pLayerOperator->DrawString(rRectNG.right,rRectNG.top,strNG,ORANGE,VISION_LAYER_TRANSPARENCY_COLOR,20);
 		// 								}
 		// 							}
 		// 							else
 		// 							{
 		// 								m_pVision->WriteLogUser(_T("==========Project========== Un UsedCrackCare"));
 		// 								pProj->SetScrechData(nChNum, &rRectNG);
 		// 
 		// 								pLayerOperator->DrawRectangle(rRectNG/**iterSub*/, 1, LIGHTRED);
 		// 								strNG.Format(_T("<스크래치>"));
 		// 								pLayerOperator->DrawString(rRectNG.right,rRectNG.top,strNG,LIGHTRED,VISION_LAYER_TRANSPARENCY_COLOR,20);
 		// 
 		// 							}
 		// 						}
 		// 						else
 		// 						{
 		// 							pProj->SetScrechData(nChNum, &rRectNG);
 		// 							pLayerOperator->DrawRectangle(*iter, 1, GREEN);
 		// 							strNG.Format(_T("<스크래치>"));
 		// 							pLayerOperator->DrawString(rRectNG.right,rRectNG.top,strNG,GREEN,VISION_LAYER_TRANSPARENCY_COLOR,20);
 		// 						}
 		// 					}
 		// 				}
 		// 			//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
 		// 			}
 		// 			vctDefectBlack.clear();
 		// 		}
 
 	}
 	if(pCrackRect != nullptr)
 	{
 		delete pCrackRect;
 		pCrackRect = nullptr;
 	}
 
 	
 	//m_pVision->WriteLogAddedTab(_T("InspectCrack"), _T("===== Inspect [ Find_Crack ] ===== Find_Crack Shot[%d] - Time :[%.3f]ms"), nShot, m_Stopwatch.GetDurationMilliSecond());
 
 	return true;
 }

CRavidQuadrangle<double> CInspector_Crack::InflateQuadrangle(CRavidQuadrangle<double>& rqBase, double dblLeft, double dblTop, double dblRight, double dblBottom)
{
	CRavidQuadrangle<double> rqReturn(rqBase);

	CRavidPoint<double> rpUV = rqBase.rpPoints[0].GetUnitVector(rqBase.rpPoints[1]);

	rqReturn.rpPoints[0].x += rpUV.x * -dblLeft;
	rqReturn.rpPoints[0].y += rpUV.y * -dblLeft;

	rqReturn.rpPoints[1].x += rpUV.x * dblRight;
	rqReturn.rpPoints[1].y += rpUV.y * dblRight;

	rpUV = rqBase.rpPoints[1].GetUnitVector(rqBase.rpPoints[2]);

	rqReturn.rpPoints[1].x += rpUV.x * -dblTop;
	rqReturn.rpPoints[1].y += rpUV.y * -dblTop;

	rqReturn.rpPoints[2].x += rpUV.x * dblBottom;
	rqReturn.rpPoints[2].y += rpUV.y * dblBottom;

	rpUV = rqBase.rpPoints[3].GetUnitVector(rqBase.rpPoints[2]);

	rqReturn.rpPoints[3].x += rpUV.x * -dblLeft;
	rqReturn.rpPoints[3].y += rpUV.y * -dblLeft;

	rqReturn.rpPoints[2].x += rpUV.x * dblRight;
	rqReturn.rpPoints[2].y += rpUV.y * dblRight;

	rpUV = rqBase.rpPoints[0].GetUnitVector(rqBase.rpPoints[3]);

	rqReturn.rpPoints[0].x += rpUV.x * -dblTop;
	rqReturn.rpPoints[0].y += rpUV.y * -dblTop;

	rqReturn.rpPoints[3].x += rpUV.x * dblBottom;
	rqReturn.rpPoints[3].y += rpUV.y * dblBottom;

	return rqReturn;
}

std::vector<CRavidQuadrangle<double>> CInspector_Crack::MergeQuadrangleVectors(const std::vector<CRavidQuadrangle<double>>& vec1, const std::vector<CRavidQuadrangle<double>>& vec2)
{
	std::vector<CRavidQuadrangle<double>>vecResult;
	vecResult.clear();

	for(const CRavidQuadrangle<double>& rect : vec1)
	{
		vecResult.push_back(rect);
	}

	for(const CRavidQuadrangle<double>& rect : vec2)
	{
		bool found = false;
		for(const CRavidQuadrangle<double>& existingRect : vec1)
		{
			if(EqualQuadrangle(rect, existingRect))
			{
				found = true;
				break;
			}
		}
		if(!found)
		{
			vecResult.push_back(rect);
		}
	}

	return vecResult;
}

bool CInspector_Crack::EqualQuadrangle(const CRavidQuadrangle<double>& quad1, const CRavidQuadrangle<double>& quad2)
{
	return quad1.rpPoints[0].x == quad2.rpPoints[0].x &&
		quad1.rpPoints[0].y == quad2.rpPoints[0].y  &&
		quad1.rpPoints[1].x == quad2.rpPoints[1].x  &&
		quad1.rpPoints[1].y == quad2.rpPoints[1].y  &&
		quad1.rpPoints[2].x == quad2.rpPoints[2].x  &&
		quad1.rpPoints[2].y == quad2.rpPoints[2].y  &&
		quad1.rpPoints[3].x == quad2.rpPoints[3].x  &&
		quad1.rpPoints[3].y == quad2.rpPoints[3].y;

}


bool CInspector_Crack::GetDominantThicknessImproved(CImageInfo * pImgInfo, RECT rcRegion, int * pResultThickness)
{
	bool bReturn = false;

	do
	{
		CAlgOevImage oevImage;

		int nThreshold;
		int nSizeX = 0, nSizeY = 0;

		nSizeX = (int)pImgInfo->GetSizeX();
		nSizeY = (int)pImgInfo->GetSizeY();

		if(rcRegion.left < 0)
			rcRegion.left = 0;
		if(rcRegion.top < 0)
			rcRegion.top = 0;
		if(rcRegion.right > nSizeX)
			rcRegion.right = (LONG)nSizeX;
		if(rcRegion.bottom > nSizeY)
			rcRegion.bottom = (LONG)nSizeY;

		if(rcRegion.left >= rcRegion.right || rcRegion.top >= rcRegion.bottom)
			break;

		std::vector<double> vctDatas;

		for(int y = rcRegion.top; y < rcRegion.bottom; ++y)
		{
			for (int x = rcRegion.left; x < rcRegion.right; ++x)
			//for (int x = rcRegion.right; x < rcRegion.left; ++x)
			{
				vctDatas.push_back(pImgInfo->GetPixelGray(x, y));
				//pImgInfo->SetPixelGray(x, y, 100);

			}
		}

		double dblMean = 0.;

		for(auto iter = vctDatas.begin(); iter != vctDatas.end(); ++iter)
			dblMean += *iter;

		dblMean /= vctDatas.size();

		double dblStdev = 0.;

		for(auto iter = vctDatas.begin(); iter != vctDatas.end(); ++iter)
			dblStdev += (*iter - dblMean) * (*iter - dblMean);

		dblStdev = sqrt(dblStdev / (vctDatas.size() - 1));

		double dblAllowGVStdev = 20.;

		if(dblStdev < dblAllowGVStdev)
			break;

		oevImage.GetThresholdValue_MinResidue(pImgInfo, &nThreshold, &rcRegion);

		std::vector<std::vector<int> > vctResults;

		for(int x = rcRegion.left; x < rcRegion.right; ++x)
		{
			vctResults.push_back(std::vector<int>());

			auto iter = vctResults.rbegin();

			bool bFindWhite = false;

			for(int y = rcRegion.top; y < rcRegion.bottom; ++y)
			{
				int cGV = pImgInfo->GetPixelGray(x, y);

				if(bFindWhite && cGV > nThreshold || !bFindWhite && cGV <= nThreshold)
				{
					iter->push_back(y);
					bFindWhite = !bFindWhite;
				}
			}

			if(bFindWhite && !iter->empty())
				iter->push_back(rcRegion.bottom);
		}

		std::map<int, int> mapCandidate;

		for(auto iter = vctResults.begin(); iter != vctResults.end(); ++iter)
		{
			for(int i = 0; i < (int(iter->size()) - 1); i += 2)
			{
				int nResult = iter->at(i + 1) - iter->at(i);

				if(nResult <= (rcRegion.bottom - rcRegion.top))
				{
					auto iter2 = mapCandidate.find(nResult);

					if(iter2 != mapCandidate.end())
						++iter2->second;
					else
						mapCandidate.insert(std::make_pair(nResult, 1));
				}
			}
		}

		int nMaxIndex = -1;
		int nMaxCount = 0;

		int nAverage = 0;

		for(auto iter = mapCandidate.begin(); iter != mapCandidate.end(); ++iter)
			nAverage += iter->second;

		if (mapCandidate.size() == 0)
			break;

		nAverage /= (int)mapCandidate.size();

		int nFilterCount = (rcRegion.right - rcRegion.left) / 25;
		int nFilterCount2 = 5;
		int nValue = 0;

		for(auto iter = mapCandidate.rbegin(); iter != mapCandidate.rend(); ++iter)
		{
			nValue = (*iter).second;
			if ((nValue >= nAverage) && (nFilterCount < nValue) /*&& (nFilterCount2 < nValue)*/)
			{
				nMaxIndex = (*iter).first;
				nMaxCount = (*iter).second;
				break;
			}
		}

		if(nMaxIndex == -1)
			break;

		*pResultThickness = nMaxIndex;

		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CInspector_Crack::AssignRavidImageToSherpaImage(CRavidImage * pRI, CImageInfo * pSI)
{
	bool bReturn = false;

	do
	{
		if(!pRI || !pRI->GetBuffer())
			break;

		if(!pSI)
			break;

		bReturn = pSI->SetImagePtr(pRI->GetBuffer(), pRI->GetSizeX(), pRI->GetSizeY(), pRI->GetPixelSizeByte() * 8, pRI->IsColor(), false);
	}
	while(false);

	return bReturn;
}

bool CInspector_Crack::AssignSherpaImageToRavidImage(CImageInfo * pSI, CRavidImage * pRI)
{
	bool bReturn = false;

	do
	{
		if(!pSI || !pSI->GetBuffer())
			break;

		if(!pRI)
			break;

		if(pSI->IsColor())
			bReturn = !pRI->SetImagePtr(pSI->GetBuffer(), pSI->GetSizeX(), pSI->GetSizeY(), CRavidImage::EValueFormat_3C_U8);
		else
			bReturn = !pRI->SetImagePtr(pSI->GetBuffer(), pSI->GetSizeX(), pSI->GetSizeY(), CRavidImage::EValueFormat_1C_U8);
	}
	while(false);

	return bReturn;
}

void CInspector_Crack::SetInspect(CRavidImage * pImageInfo,int nChannel,int nShot)
{
	m_csCrackInfo[nChannel].Lock();
	sImageInspectInfo* psImageInfo = new sImageInspectInfo(pImageInfo, nChannel ,nShot);
	m_deqCrackInfo[nChannel].push_back(psImageInfo);
	m_csCrackInfo[nChannel].Unlock();
}

sImageInspectInfo* CInspector_Crack::GetInspect(int nChannel)
{
	
	m_csCrackInfo[nChannel].Lock();

	if(m_deqCrackInfo[nChannel].size() <= 0)
	{
		m_csCrackInfo[nChannel].Unlock();
		return nullptr;
	}
		
	

	sImageInspectInfo* GrabImageInfo;
	ZeroMemory(&GrabImageInfo, sizeof(GrabImageInfo));

	GrabImageInfo = m_deqCrackInfo[nChannel].front();
	m_deqCrackInfo[nChannel].pop_front();
	m_csCrackInfo[nChannel].Unlock();

	return GrabImageInfo;

}

bool CInspector_Crack::GetInspectSize(int nChannel)
{
	bool bResult = false;

	m_csCrackInfo[nChannel].Lock();

	if (m_deqCrackInfo[nChannel].size()>0)
		bResult = true;
	m_csCrackInfo[nChannel].Unlock();

	return bResult;
}

int CInspector_Crack::GetRectDistance(CRavidRect<int>& r1, CRavidRect<int>& r2)
{
	if((r2.top >= r1.top && r2.top <= r1.bottom) ||
		(r2.bottom >= r1.top && r2.bottom <= r1.bottom) ||
	   (r2.top <= r1.top && r2.bottom >= r1.bottom))
		return __min(abs(r2.right - r1.left), abs(r1.right - r2.left));
	else if((r2.left >= r1.left && r2.left <= r1.right) ||
		(r2.right >= r1.left && r2.right <= r1.right) ||
			(r2.left <= r1.left && r2.right >= r1.right))
		return __min(abs(r2.bottom - r1.top), abs(r1.bottom - r2.top));
	else
	{
		int d1 = __min(abs(r2.right - r1.left), abs(r1.right - r2.left));
		int d2 = __min(abs(r2.bottom - r1.top), abs(r1.bottom - r2.top));

		return (int)sqrt((double)(d1*d1) + (double)(d2*d2));
	}
}
void CInspector_Crack::SetCcutLengthX(int nCh, int nPos, double dblCcutLengthX)
{

	if (nCh == CRACK_LEFT)
		GetCrackData(nCh)->dblCcutLengthLX[nPos] = dblCcutLengthX;
	else
		GetCrackData(nCh)->dblCcutLengthRX[nPos] = dblCcutLengthX;
}

void CInspector_Crack::SetCcutLengthY(int nCh, int nPos, double dblCcutLengthY)
{
	if (nCh == CRACK_LEFT)
		GetCrackData(nCh)->dblCcutLengthLY[nPos] = dblCcutLengthY;
	else
		GetCrackData(nCh)->dblCcutLengthRY[nPos] = dblCcutLengthY;
}
