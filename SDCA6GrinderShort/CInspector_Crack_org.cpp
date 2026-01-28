#include "stdafx.h"
#include "CInspector_Crack.h"



using namespace Ravid;
using namespace Algorithms;

CInspector_Crack::CInspector_Crack()
{
	m_CrossCcutLength_LX = m_CrossCcutLength_LY = m_CrossCcutLength_RX = m_CrossCcutLength_RY = 0.;
	m_lNgCnt = 0;
	m_nData = nullptr;
	m_nID = 0;

	//for(int i = 0; i < 2; ++i)
	{
		for(auto& item : m_deqCrackInfo)
		{
			delete item;
		}
		m_deqCrackInfo.clear();
	}

	ZeroMemory(&m_dblCrackPos, sizeof(m_dblCrackPos));


	ZeroMemory(&m_lCrackCurveStep, sizeof(m_lCrackCurveStep));

}

CInspector_Crack::~CInspector_Crack()
{
	//for(int i = 0; i < 2; ++i)
	{
		for(auto& item : m_deqCrackInfo)
		{
			delete item;
		}
		m_deqCrackInfo.clear();
	}
}

bool CInspector_Crack::InspectCrack(Ravid::Algorithms::CRavidImage * pImgInfo, int nInspectionType)
{

	bool bReturn = false;

	USES_CONVERSION;

	m_nData = new SInspectData;

	CString strResult;
	strResult.Format(_T("Crack Inspect End"));
	CLogManager::Write(0, strResult);

	delete m_nData;
	m_nData = nullptr;

	return bReturn;
}

void CInspector_Crack::ResetNGCnt()
{
	m_lNgCnt = 0;
}


//Camera CallBack에서Que 채워주는데...??
bool CInspector_Crack::InspectCrack_Main(Ravid::Algorithms::CRavidImage * pImgInfo, int nInspectionType, int nShot)
{
	bool bReturn = false;
	int nID = 0;
	CImageViewCustom* pImgView = nullptr;

	do
	{
		nID = GetID();
		pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), nID));
		if(!pImgView)
			break;

		CRavidRect<double> rFindAlign;
		bool bFindAlign = false;
		int nSixe = (int)pImgInfo->GetSizeX();
		int nSixey = (int)pImgInfo->GetSizeY();

		bFindAlign = Find_Align_2(pImgInfo, pImgView, nShot, &rFindAlign);
		if(bFindAlign)
		{
			if(rFindAlign.left == 0 &&
			   rFindAlign.right == 0 &&
			   rFindAlign.top == 0 &&
			   rFindAlign.bottom == 0)
			{
				pImgView->GetLayer(0)->DrawText(CRavidPoint<double>(pImgInfo->GetSizeX() / 2, (pImgInfo->GetSizeY()*(nShot + 1)) - pImgInfo->GetSizeY() / 2), _T("NG"), LIGHTRED, TRANSPARENCY, 20);
			}
			else
			{
				//pImgView->GetLayer(0)->DrawText(CRavidPoint<double>(pImgInfo->GetSizeX() / 2, (pImgInfo->GetSizeY()*(nShot + 1)) - pImgInfo->GetSizeY() / 2), _T("OK"), LIME, TRANSPARENCY, 20);
				//pImgView->GetLayer(0)->DrawShape(rFindAlign[nChannel], LIME, 1);
			}

			Find_Crack2(pImgInfo, pImgView, nShot, &rFindAlign);
		}
		else
		{
			CRavidPoint<double>(pImgInfo->GetSizeX() / 2, pImgInfo->GetSizeY() / 2 * (nShot + 1));
			pImgView->GetLayer(0)->DrawText(CRavidPoint<double>(pImgInfo->GetSizeX() / 2, pImgInfo->GetSizeY() * nShot), _T("NG"), LIGHTRED, TRANSPARENCY, 20);
 		}
 
		pImgView->Invalidate();
		bReturn = true;
	}
	while(false);

	return bReturn;
}

bool CInspector_Crack::Find_Align_2(Ravid::Algorithms::CRavidImage * pImgInfo,Ravid::Framework::CRavidImageView * pView, int nShot, CRavidRect<double>* pRect)
{
	bool bResult = false;
	EInpLineCam eID;
	
	CRavidPoint<double>rpDraw;
	CRavidRect<double>rrDraw;
	CString strLog = _T("");
	CRavidRect<double> rRectROI;
	int nNgCnt = 0;
	bool bFindObjectTop = false;
	bool bFindObjectBtm = false;
	CLineGauge lineGaugeObj;
	CLineGauge lg;

	do
	{
		eID = (EInpLineCam)GetID();
		CImageViewCustom* pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), (int)eID));
		if(!pView)
			break;

		//open model
		m_bFindTopFirstCcut = false;
		m_bFindBtmFirstCcut = false;

		rRectROI.SetRect(0, 0, 0, 0);

		rRectROI.top = 0;
		rRectROI.bottom = 5000;
		rRectROI.left = 150.;
		rRectROI.right = (double)pImgInfo->GetSizeX() - 150.;


		rrDraw = rRectROI;
		rrDraw.top += (double)(nShot * 5000);
		rrDraw.bottom += (double)(nShot * 5000);


		lg.SetTransitionType(CLineGauge::ETransitionType_BW);
		lg.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//
		lg.SetThreshold(15);
		lg.SetMinimumAmplitude(2);
		lg.SetThickness(2);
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

		rrbottom.top += 2500;
		rrbottom.bottom;

		//rrbottom.Deflate(0,2000);

		lg.SetMeasurementRegion(&rrTop, (int)eID == 0 ? CLineGauge::EDirectionType::EDirectionType_LtoR : CLineGauge::EDirectionType::EDirectionType_RtoL);



		double dbScore = 0;

		rrDraw = rrTop;
		rrDraw.top += (double)(nShot * 5000);
		rrDraw.bottom += (double)(nShot * 5000);

		if(lg.Measure(pImgInfo, &rrTop) != EAlgorithmResult_OK)
		{
			pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);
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
		rpDraw.y += (nShot * 5000);


		pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIME, 1, true);



		lg.SetMeasurementRegion(&rrbottom, (int)eID == 0 ? CLineGauge::EDirectionType::EDirectionType_LtoR : CLineGauge::EDirectionType::EDirectionType_RtoL);


		//pView->GetLayer(0)->DrawShape(rrbottom,YELLOW,1);

		rrDraw = rrbottom;
		rrDraw.top += (double)(nShot * 5000);
		rrDraw.bottom += (double)(nShot * 5000);

		if(lg.Measure(pImgInfo, &rrbottom) != EAlgorithmResult_OK)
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
		rpDraw.y += (nShot * 5000);


		pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIGHTRED, 1, true);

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
			switch(eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				rRectTop.left = (double)pImgInfo->GetSizeX() / 1.5;
				rRectTop.top = rRectROI.top;
				rRectTop.right = (double)pImgInfo->GetSizeX() - 1.;
				rRectTop.bottom = rRectROI.bottom;
			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{
				rRectTop.left = 0;
				rRectTop.top = rRectROI.top;
				rRectTop.right = (double)pImgInfo->GetSizeX() / 3.;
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

			if(lg.Measure(pImgInfo, &rRectTop) != EAlgorithmResult_OK)
			{

				return false;
			}
			lg.GetMeasuredObject(rlMeasuredObject);

			rpDraw = rlMeasuredObject.GetCenter();
			rpDraw.y += (nShot * 5000);
			pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIGHTRED, 2, true);

			CRavidRect<double>rRectVer;
			rRectVer.left = 10;
			rRectVer.top = rlMeasuredObject.GetCenter().y;
			rRectVer.right = (double)pImgInfo->GetSizeX() - 1.;
			rRectVer.bottom = rRectROI.bottom;



			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_LtoR);

			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_RtoL);
			}
			break;

			}


			if(lg.Measure(pImgInfo, &rRectVer) != EAlgorithmResult_OK)
			{
				//Ng
				return false;
			}
			lg.GetMeasuredObject(rlMeasuredObject);
			//pView->GetLayer(0)->DrawShape(rlMeasuredObject, LIGHTRED, 10);


			rpDraw = rlMeasuredObject.GetCenter();
			rpDraw.y += (nShot * 5000);
			pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIGHTRED, 2, true);

			strLog.Format(_T("Inspect top %d"), nShot);
			CLogManager::Write(0, strLog);


			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				pRect->left = rlMeasuredObject.GetCenter().x;
				pRect->top = rlMeasuredObject.GetCenter().y;
				pRect->right = (double)pImgInfo->GetSizeX() - 1.;
				pRect->bottom = rRectROI.bottom;
			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{
				pRect->left = 0;
				pRect->top = rlMeasuredObject.GetCenter().y;
				pRect->right = rlMeasuredObject.GetCenter().x;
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
			rRectVer.right = (double)pImgInfo->GetSizeX() - 1.;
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


			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_LtoR);

			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_RtoL);
			}
			break;
			}


			if(lg.Measure(pImgInfo, &rRectVer) != EAlgorithmResult_OK)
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
			rpDraw.y += (nShot * 5000);
			pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIGHTRED, 10, true);

			strLog.Format(_T("Inspect top %d"), nShot);
			CLogManager::Write(0, strLog);



			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				pRect->left = rlMeasuredObject.GetCenter().x;
				pRect->top = rRectROI.top;
				pRect->right = (double)pImgInfo->GetSizeX() - 1.;
				pRect->bottom = rRectROI.bottom;
			}
			break;
			case EInpLineCam::RIGHT_VISION:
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
			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				rRectBtm.left = (double)pImgInfo->GetSizeX() * 2. / 3.;
				rRectBtm.top = rRectROI.top;
				rRectBtm.right = (double)pImgInfo->GetSizeX() - 1.;
				rRectBtm.bottom = rRectROI.bottom;
			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{
				rRectBtm.left = 0;
				rRectBtm.top = rRectROI.top;
				rRectBtm.right = (double)pImgInfo->GetSizeX() / 3.;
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
			if(lg.Measure(pImgInfo, &rRectBtm) != EAlgorithmResult_OK)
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
			rpDraw.y += (nShot * 5000);
			pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIGHTRED, 2, true);


// 			for(int i = 0; i < vctMeasuredValidPoints.size(); i++)
// 				pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(),LIGHTBLUE, 5,  true);


			/////////////////////////////////////////////////////////////////////////////

			//Ver
			/////////////////////////////////////////////////////////////////////////////
			CRavidRect<double> rRectVer;
			rRectVer.left = 10;
			rRectVer.top = rRectROI.top;
			rRectVer.right = (double)pImgInfo->GetSizeX() - 1.;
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

			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_LtoR);

			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_RtoL);

			}
			break;

			}


			if(lg.Measure(pImgInfo, &rRectVer) != EAlgorithmResult_OK)
			{
				//Ng
				return false;
			}
			lg.GetMeasuredObject(rlMeasuredObject);

			//pView->GetLayer(0)->DrawShape(rRectVer, LIGHTRED, 5);

			rpDraw = rlMeasuredObject.GetCenter();
			rpDraw.y += (nShot * 5000);
			pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIGHTRED, 2, true);

			strLog.Format(_T("Inspect top %d"), nShot);
			CLogManager::Write(0, strLog);



			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				pRect->left = rlMeasuredObject.GetCenter().x;
				pRect->top = rRectROI.top;
				pRect->right = (double)pImgInfo->GetSizeX() - 1.;
				pRect->bottom = rlMeasuredObject.GetCenter().y;
			}
			break;
			case EInpLineCam::RIGHT_VISION:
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
	}
	while(false);

	return bResult;
}








bool CInspector_Crack::Find_CcutTop(Ravid::Algorithms::CRavidImage * pImgInfo, Ravid::Framework::CRavidImageView * pView, int nShot, CRavidRect<double>* pRect)
{
	EInpLineCam eID = (EInpLineCam)GetID();

	//model open
	int nStartGap;
	int nThickness;

	if (eID == EInpLineCam::LEFT_VISION)
	{
		nStartGap = 150; // pParam->lInspectPosition;;
		nThickness = 200; // pParam->lInspectArea;
	}
	else if (eID == EInpLineCam::RIGHT_VISION)
	{
		nStartGap = 200;
		nThickness = 200;
	}
	else
		return false;


	CLineGauge lineGauge;

	CRavidLine<double> lineGaugeHor;
	CRavidLine<double> lineGaugeVer;

	std::vector<CRavidPoint<double> > vctMeasuredValidPoints;
	std::vector<CRavidPoint<double> > vctMeasuredInvalidPoints;

	CRavidRect<double> rTopCcutHor;

	switch(eID)
	{
	case EInpLineCam::LEFT_VISION:
	{
		rTopCcutHor.left = pRect->left + nStartGap;
		rTopCcutHor.top = pRect->top;
		rTopCcutHor.right = rTopCcutHor.left + nThickness;
		rTopCcutHor.bottom = rTopCcutHor.top + nThickness;



	}
	break;
	case EInpLineCam::RIGHT_VISION:
	{
		rTopCcutHor.right = pRect->right - nStartGap;
		rTopCcutHor.left = rTopCcutHor.right - nThickness;
		rTopCcutHor.top = pRect->top;
		rTopCcutHor.bottom = rTopCcutHor.top + nThickness;

	}
	break;
	}

	pView->GetLayer(0)->DrawShape(rTopCcutHor, YELLOW, 2);

	if(rTopCcutHor.left < 0) rTopCcutHor.left = 0;
	if(rTopCcutHor.right < 0) rTopCcutHor.right = 0;
	if(nShot == 0)
	{
		if(rTopCcutHor.top < nShot * GetPageLength()) rTopCcutHor.top = nShot * GetPageLength();
		if(rTopCcutHor.bottom > (nShot + 1) * GetPageLength()) rTopCcutHor.bottom = (nShot + 1) * GetPageLength();
	}
	else
	{
		if(rTopCcutHor.top < nShot * GetPageLength() - 15/*pParam->lOverlap*/) rTopCcutHor.top = nShot * GetPageLength() - 15/*pParam->lOverlap*/;
		if(rTopCcutHor.bottom > (nShot + 1) * GetPageLength()) rTopCcutHor.bottom = (nShot + 1) * GetPageLength();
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
	if(lineGauge.Measure(pImgInfo) != EAlgorithmResult_OK)
	{
		return false;
	}
	lineGauge.GetMeasuredObject(lineGaugeHor);
	lineGauge.GetMeasuredValidPoints(vctMeasuredValidPoints);
	lineGauge.GetMeasuredInvalidPoints(vctMeasuredInvalidPoints);


	pView->GetLayer(0)->DrawShape(lineGaugeHor.GetCenter().MakeCrossHair(), LIGHTRED, 5, true);




	for(size_t i = 0; i < vctMeasuredValidPoints.size(); i++)
	{
		pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(), LIGHTBLUE, 2, true);
	}
	/////////////////////////////////////////////////////////////////////////////


	//Ver
	/////////////////////////////////////////////////////////////////////////////

	CRavidRect<double> rTopCcutVer;

	switch (eID)
	{
	case EInpLineCam::LEFT_VISION:
	{
		rTopCcutVer.left = pRect->left;
		rTopCcutVer.top = pRect->top + nStartGap;
		rTopCcutVer.right = rTopCcutVer.left + nThickness;
		rTopCcutVer.bottom = rTopCcutVer.top + nThickness;

	}
	break;
	case EInpLineCam::RIGHT_VISION:
	{
		rTopCcutVer.right = pRect->right;
		rTopCcutVer.left = rTopCcutVer.right - nThickness;
		rTopCcutVer.top = pRect->top + nStartGap;
		rTopCcutVer.bottom = rTopCcutVer.top + nThickness;

	}
	break;
	}


	pView->GetLayer(0)->DrawShape(rTopCcutVer, YELLOW, 2);

	if(rTopCcutVer.left < 0) rTopCcutVer.left = 0;
	if(rTopCcutVer.right < 0) rTopCcutVer.right = 0;
	if(nShot == 0)
	{
		if(rTopCcutVer.top < nShot * GetPageLength())  rTopCcutVer.top = nShot * GetPageLength();
		if(rTopCcutVer.bottom > (nShot + 1) * GetPageLength()) rTopCcutVer.bottom = (nShot + 1) * GetPageLength();
	}
	else
	{
		if(rTopCcutVer.top < nShot * GetPageLength() - 15/**/) rTopCcutVer.top = nShot * GetPageLength() - 15;
		if(rTopCcutVer.bottom > (nShot + 1) * GetPageLength()) rTopCcutVer.bottom = (nShot + 1) *GetPageLength();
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


	switch (eID)
	{
	case EInpLineCam::LEFT_VISION:
	{
		lineGauge.SetMeasurementRegion(rTopCcutHor, CLineGauge::EDirectionType::EDirectionType_LtoR);

	}
	break;
	case EInpLineCam::RIGHT_VISION:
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

	pView->GetLayer(0)->DrawShape(lineGaugeVer.GetCenter().MakeCrossHair(), LIGHTRED, 5, true);

	for(size_t i = 0; i < vctMeasuredValidPoints.size(); i++)
	{
		pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(), LIGHTBLUE, 2, true);
	}
	///////////////////////////////////////////////////////////////////////////////


	CRavidPoint<double>	dptCnt;
	dptCnt.x = pImgInfo->GetSizeX() / 2.0;// ->GetSizeX()/2;
	dptCnt.y = pImgInfo->GetSizeY() / 2.0;//pImgInfo->GetSizeY()/2;
	//	dptCnt.y = nShot*pCamera->GetCameraParamStruct()->nGrabBufferSizeY;


	CRavidPoint<double> dptCross;
	dptCross = lineGaugeVer.GetInfiniteLine().GetIntersection(lineGaugeHor.GetInfiniteLine());

	pView->GetLayer(0)->DrawShape(dptCross.MakeCrossHair(), RED, 20, true);

	m_dptCcut = dptCross;


	//SubHor
	/////////////////////////////////////////////////////////////////////////////
	CRavidPoint<double> dptCenterSubVer;
	CRavidLine<double>lineGaugeSubVer;

	CRavidRect<double> rTopCcutSubVer;

	switch (eID)
	{
	case EInpLineCam::LEFT_VISION:
	{
		rTopCcutSubVer.left = dptCross.x;
		rTopCcutSubVer.top = dptCross.y;
		rTopCcutSubVer.right = dptCross.x + 500;
		rTopCcutSubVer.bottom = dptCross.y + 30;
	}
	break;
	case EInpLineCam::RIGHT_VISION:
	{
		rTopCcutSubVer.left = dptCross.x - 500;
		rTopCcutSubVer.top = dptCross.y;
		rTopCcutSubVer.right = dptCross.x;
		rTopCcutSubVer.bottom = dptCross.y + 30;
	}
	break;
	}

	if(rTopCcutSubVer.left < 0) rTopCcutSubVer.left = 0;
	if(rTopCcutSubVer.right < 0) rTopCcutSubVer.right = 0;
	if(nShot == 0)
	{
		if(rTopCcutSubVer.top < nShot * GetPageLength()) rTopCcutSubVer.top = nShot * GetPageLength();
		if(rTopCcutSubVer.bottom > (nShot + 1) * GetPageLength()) rTopCcutSubVer.bottom = (nShot + 1) *GetPageLength();
	}
	else
	{
		if(rTopCcutSubVer.top < nShot * GetPageLength() - 15) rTopCcutSubVer.top = nShot * GetPageLength() - 15;
		if(rTopCcutSubVer.bottom > (nShot + 1) * GetPageLength()) rTopCcutSubVer.bottom = (nShot + 1) *GetPageLength();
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

	pView->GetLayer(0)->DrawShape(rTopCcutSubVer, VIOLET, 2);

	switch (eID)
	{
	case EInpLineCam::LEFT_VISION:
	{
		//lineGaugeSubVer.SetAngle(-90.0f/*-45.0f*//*lineGaugeHor.GetMeasuredAngle()-90.0f*/);
		//lineGaugeSubVer.SetTransitionType(ETransitionType_Wb);
		//lineGaugeSubVer.SetCenterXY(rTopCcutSubVer.left, rTopCcutSubVer.top + rTopCcutSubVer.Height()/2);

	}
	break;
	case EInpLineCam::RIGHT_VISION:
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

	pView->GetLayer(0)->DrawShape(lineGaugeSubVer.GetCenter().MakeCrossHair(), ORANGE, 5, true);




	for(size_t i = 0; i < vctMeasuredValidPoints.size(); i++)
	{
		pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(), ORANGE, 2, true);
	}
	/////////////////////////////////////////////////////////////////////////////

	//SubHor
	/////////////////////////////////////////////////////////////////////////////
	CRavidPoint<double> dptCenterSubHor;
	CRavidLine<double> lineGaugeSubHor;

	CRavidRect<double> rTopCcutSubtHor;
	switch (eID)
	{
	case EInpLineCam::LEFT_VISION:
	{
		rTopCcutSubtHor.left = dptCross.x;
		rTopCcutSubtHor.top = dptCross.y;
		rTopCcutSubtHor.right = dptCross.x + 30;
		rTopCcutSubtHor.bottom = dptCross.y + 500;
	}
	break;
	case EInpLineCam::RIGHT_VISION:
	{
		rTopCcutSubtHor.right = dptCross.x;
		rTopCcutSubtHor.left = dptCross.x - 30;
		rTopCcutSubtHor.top = dptCross.y;
		rTopCcutSubtHor.bottom = dptCross.y + 500;
	}
	break;
	}

	if(rTopCcutSubtHor.left < 0) rTopCcutSubtHor.left = 0;
	if(rTopCcutSubtHor.right < 0) rTopCcutSubtHor.right = 0;
	if(nShot == 0)
	{
		if(rTopCcutSubtHor.top < nShot * GetPageLength()) rTopCcutSubtHor.top = nShot * GetPageLength();
		if(rTopCcutSubtHor.bottom > (nShot + 1) * GetPageLength()) rTopCcutSubtHor.bottom = (nShot + 1) * GetPageLength();
	}
	else
	{
		if(rTopCcutSubtHor.top < nShot * GetPageLength() - 15) rTopCcutSubtHor.top = nShot * GetPageLength() - 15;
		if(rTopCcutSubtHor.bottom > (nShot + 1) * GetPageLength()) rTopCcutSubtHor.bottom = (nShot + 1) * GetPageLength();
	}
	pView->GetLayer(0)->DrawShape(rTopCcutSubtHor, VIOLET, 2);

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

	if(eID == EInpLineCam::LEFT_VISION)
	{
		//lineGaugeSubHor.SetCenterXY(rTopCcutSubtHor.left + rTopCcutSubtHor.Width()/2, rTopCcutSubtHor.top);
		//lineGaugeSubHor.SetAngle(0/*-45.0f*//*lineGaugeHor.GetMeasuredAngle()/ *0.0f* /*/);
	}
	else if(eID == EInpLineCam::RIGHT_VISION)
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
	pView->GetLayer(0)->DrawShape(dptCenterSubHor.MakeCrossHair(), LIME, 5, true);


	for(size_t i = 0; i < vctMeasuredValidPoints.size(); i++)
	{
		pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(), LIME, 2, true);
	}
	/////////////////////////////////////////////////////////////////////////////

	CRavidPoint<double> dptCrossSubHor;

	dptCrossSubHor = lineGaugeHor.GetInfiniteLine().GetIntersection(lineGaugeSubVer.GetInfiniteLine());

	pView->GetLayer(0)->DrawShape(dptCrossSubHor.MakeCrossHair(), ORANGE, 5, true);

	CRavidPoint<double> dptCrossSubVer;
	dptCrossSubVer = lineGaugeVer.GetInfiniteLine().GetIntersection(lineGaugeSubHor.GetInfiniteLine());

	pView->GetLayer(0)->DrawShape(dptCrossSubVer.MakeCrossHair(), LIME, 5, true);


	//////////////////////////////////////////////////////////////////////////
	if (eID == EInpLineCam::RIGHT_VISION)
	{
		//////////////////////////////////////////////////////////////////////////
		m_CrossCcutLength_RX = 0;
		m_CrossCcutLength_RY = 0;
		CString strCcutRX, strCcutRY;

		m_CrossCcutLength_RX = (sqrt(pow((dptCross.x - dptCrossSubHor.x), 2) + pow((dptCross.y - dptCrossSubHor.y), 2)))*PXL_RESOLUTION;
		m_CrossCcutLength_RY = (sqrt(pow((dptCross.x - dptCrossSubVer.x), 2) + pow((dptCross.y - dptCrossSubVer.y), 2)))*PXL_RESOLUTION;
		strCcutRX.Format(_T("Length : %.3f"), m_CrossCcutLength_RX);
		strCcutRY.Format(_T("Length : %.3f"), m_CrossCcutLength_RY);

		//Data Set
		//sClientData.m_dblCcutLengthRX = m_CrossCcutLength_RX;
		//sClientData.m_dblCcutLengthRY = m_CrossCcutLength_RY;


		//CCut Alram Skip
 // 		if(0/*Check Box*/)
 // 		{
 // 			if(pParam->bUsedCcutLengthAlram_ConditionOR)
 // 			{
 // 				if((m_CrossCcutLength_RX > (pParam->dblCcutLengthBase + pParam->dblCcutLengthOffSetP)) || (m_CrossCcutLength_RX < (pParam->dblCcutLengthBase - pParam->dblCcutLengthOffSetM)) && (m_CrossCcutLength_RY > (pParam->dblCcutLengthBase + pParam->dblCcutLengthOffSetP)) || (m_CrossCcutLength_RY < (pParam->dblCcutLengthBase - pParam->dblCcutLengthOffSetM)))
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
 // 				if((m_CrossCcutLength_RX > (pParam->dblCcutLengthBase + pParam->dblCcutLengthOffSetP)) || (m_CrossCcutLength_RX < (pParam->dblCcutLengthBase - pParam->dblCcutLengthOffSetM)) || (m_CrossCcutLength_RY > (pParam->dblCcutLengthBase + pParam->dblCcutLengthOffSetP)) || (m_CrossCcutLength_RY < (pParam->dblCcutLengthBase - pParam->dblCcutLengthOffSetM)))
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
	crCcut.left = __min(dptCrossSubVer.x, dptCrossSubHor.x) - 10;
	crCcut.top = __min(dptCrossSubVer.y, dptCrossSubHor.y);
	crCcut.right = __max(dptCrossSubVer.x, dptCrossSubHor.x) + 10;
	crCcut.bottom = __max(dptCrossSubVer.y, dptCrossSubHor.y);

	pView->GetLayer(0)->DrawShape(crCcut, YELLOW, 2);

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

	if (eID == EInpLineCam::LEFT_VISION)
	{
		//	lineChipping.SetAngle(45.0f);
		lineGauge.SetTransitionType(CLineGauge::ETransitionType_BW);
		lineGauge.SetTransitionChoice(CLineGauge::ETransitionChoice_End);//
		lineGauge.SetMeasurementRegion(crCcut, CLineGauge::EDirectionType::EDirectionType_RtoL);

	}
	else if (eID == EInpLineCam::RIGHT_VISION)
	{
		lineGauge.SetTransitionType(CLineGauge::ETransitionType_WB);
		lineGauge.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//
		lineGauge.SetMeasurementRegion(crCcut, CLineGauge::EDirectionType::EDirectionType_RtoL);


	}



	if(lineGauge.Measure(pImgInfo) != EAlgorithmResult_OK)
	{
		pView->GetLayer(0)->DrawShape(crCcut, LIGHTRED, 1);
		return false;
	}

	vctMeasuredValidPoints.clear();
	vctMeasuredInvalidPoints.clear();
	lineGauge.GetMeasuredObject(lineChipping);
	lineGauge.GetMeasuredValidPoints(vctMeasuredValidPoints);
	lineGauge.GetMeasuredInvalidPoints(vctMeasuredInvalidPoints);


	dptCenter = lineChipping.GetCenter();
	// 		pLayerOperator->DrawString( dptCenter.x, dptCenter.y, strtemp, LIME, VISION_LAYER_TRANSPARENCY_COLOR, 300, true);

	for(size_t i = 0; i < vctMeasuredValidPoints.size(); i++)
		pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(), LIME, 2, true);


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

	for(int i = 0; i < (int)crCcut.GetHeight(); i++)
	{
		if((size_t)i >= vctMeasuredValidPoints.size())
			continue;

		CRavidRect<double> rScanRect(crCcut);

		//pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i))
		//pLayerAdministrator->DrawCrossLine(vctPointChipping.at(i), 2, 3, true, LIME);
		if(eID == EInpLineCam::LEFT_VISION)
		{
			dRotPt.x = dptLineChipping.x - ((int)crCcut.GetHeight() / 2 - i) / tan((dblAngle)*(PI / 180));
			dRotPt.y = crCcut.top + i;
		}
		else
		{
			dRotPt.x = dptLineChipping.x - ((int)crCcut.GetHeight() / 2 - i) / tan((dblAngle)*(PI / 180));
			dRotPt.y = crCcut.top + i;
		}

		pView->GetLayer(0)->DrawShape(dRotPt.MakeCrossHair(), LIGHTRED, 2, true);
		//pLayerAdministrator->DrawCrossLine(dRotPt.x,dRotPt.y, 2, 2, true, LIGHTRED);


		//	float n_Lenght_X = fabs(dRotPt.x - vctPointChipping.at(i).x);
		double n_Limit_x = ((((int)eID == 0) ? 0.55 : 0.55) / PXL_RESOLUTION);

		for(size_t k = 0; k < vctMeasuredValidPoints.size(); k++)
		{
			if(fabs(dRotPt.y - vctMeasuredValidPoints.at(k).y) < 1)
			{
				double n_Lenght_X = fabs(dRotPt.x - vctMeasuredValidPoints.at(k).x);
				pView->GetLayer(0)->DrawShape(CRavidLine<double>(dRotPt, vctMeasuredValidPoints.at(i)), LIGHTRED, 1);
				//pLayerAdministrator->DrawLine(dRotPt.x,dRotPt.y,vctPointChipping.at(k).x,vctPointChipping.at(k).y, 1,LIGHTRED);

				if(n_Lenght_X > /*3*/n_Limit_x)
				{
					bCrack = true;
					nCntCrkHeight++;

					if(eID == EInpLineCam::LEFT_VISION)
					{
						rChippingCcut.right = __max(vctMeasuredValidPoints.at(k).x, rChippingCcut.right);
						rChippingCcut.right = __max(dRotPt.x, rChippingCcut.right);

						rChippingCcut.left = __min(vctMeasuredValidPoints.at(k).x, rChippingCcut.left);
						rChippingCcut.left = __min(dRotPt.x, rChippingCcut.left);
					}
					else  if(eID == EInpLineCam::RIGHT_VISION)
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

						if (eID == EInpLineCam::LEFT_VISION)
							rChippingCcut.right = dRotPt.x;

						else if (eID == EInpLineCam::RIGHT_VISION)
							rChippingCcut.right = dRotPt.x;


						rChippingCcut.bottom = vctMeasuredValidPoints.at(k).y;
					}

					if(rChippingCcut.bottom <= vctMeasuredValidPoints.at(k).y + 0.5)
					{
						double nY = (((int)eID == 0) ? 0.55 : 0.552) / PXL_RESOLUTION;
						if(nCntCrkHeight > nY)
						{
							bRtnNG = true;
							IsCrack = false;

						}
					}


				}
				else
				{
					if(nCntCrkHeight > (((int)eID == 0) ? 0.55 : 0.55 / PXL_RESOLUTION))
					{
						if(IsCrackStart)
						{
							bRtnNG = true;
							IsCrack = false;
							IsCrackStart = false;

							double fWidth = (((int)eID == 0) ? 0.55 : 0.55)  / PXL_RESOLUTION;
							double fHeight = (((int)eID == 0) ? 0.55 : 0.55) / PXL_RESOLUTION;


							if((abs(rChippingCcut.right - rChippingCcut.left) > fWidth) && (abs(rChippingCcut.bottom - rChippingCcut.top) > fHeight))
							{

								rChippingCcut.top = rChippingCcut.top - 2;
								rChippingCcut.bottom = rChippingCcut.bottom + 2;
								m_vctDefectChipping.push_back(rChippingCcut);
								//m_pVision->WriteLogUser(_T("==========Project========== Top - m_vctDefectChipping[0] Cnt : [%d]"), m_vctDefectChipping[0].size());
								//m_pVision->WriteLogUser(_T("==========Project========== Top - m_vctDefectChipping[1] Cnt : [%d]"), m_vctDefectChipping[1].size());

								//m_pVision->WriteLogUser(_T("==========Project========== Ccut Top Chipping - Area Left : %d"), rChippingCcut.left);
								//m_pVision->WriteLogUser(_T("==========Project========== Ccut Top Chipping - Area Right : %d"), rChippingCcut.right);
								//m_pVision->WriteLogUser(_T("==========Project========== Ccut Top Chipping - Area Top : %d"), rChippingCcut.top);
								//m_pVision->WriteLogUser(_T("==========Project========== Ccut Top Chipping - Area Bottom : %d"), rChippingCcut.bottom);

								pView->GetLayer(0)->DrawShape(rChippingCcut, LIGHTRED, 1);
								CString strDaga;
								strDaga.Format(_T(""));
								CRavidPoint<double>rpDrawPoint(rChippingCcut.left, rChippingCcut.top);
								rpDrawPoint.x += 200;
								pView->GetLayer(0)->DrawText(rpDrawPoint, _T("<--Chipping"), LIGHTRED, TRANSPARENCY, 20);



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
	if (eID == EInpLineCam::LEFT_VISION)
	{

		crCrack.left = __min(dptCrossSubVer.x, dptCrossSubHor.x);
		crCrack.top = __min(dptCrossSubVer.y, dptCrossSubHor.y);
		crCrack.right = __max(dptCrossSubVer.x, dptCrossSubHor.x);
		crCrack.bottom = __max(dptCrossSubVer.y, dptCrossSubHor.y);
	}
	else if (eID == EInpLineCam::RIGHT_VISION)
	{

		crCrack.left = __min(dptCrossSubVer.x, dptCrossSubHor.x);
		crCrack.top = __min(dptCrossSubVer.y, dptCrossSubHor.y);
		crCrack.right = __max(dptCrossSubVer.x, dptCrossSubHor.x);
		crCrack.bottom = __max(dptCrossSubVer.y, dptCrossSubHor.y);
	}

	if(crCrack.left < 0) crCrack.left = 0;
	if(crCrack.top < 0) crCrack.top = 0;
	if(crCrack.right > pImgInfo->GetSizeX() - 1) crCrack.right = pImgInfo->GetSizeX() - 1.0;
	if(crCrack.bottom > pImgInfo->GetSizeY() - 1) crCrack.bottom = pImgInfo->GetSizeY() - 1.0;

	pView->GetLayer(0)->DrawShape(crCrack, LIME, 1);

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

	if (eID == EInpLineCam::LEFT_VISION)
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



		//lineCrack.SetAngle(-90.0f);
		lineCrack_Gauge.SetMeasurementRegion(crCcut, CLineGauge::EDirectionType::EDirectionType_LtoR);

		//lineCrack.SetTransitionType(ETransitionType_Wb/*ETransitionType_Bw*/);
		lineCrack_Gauge.SetTransitionType(CLineGauge::ETransitionType_WB);





		if(lineCrack_Gauge.Measure(pImgInfo) != EAlgorithmResult_OK)
		{

			//pLayerOperator->DrawRectangle(crCrack, 1, LIGHTRED);
			pView->GetLayer(0)->DrawShape(crCrack, LIGHTRED, 1);

			return false;
		}

		vctMeasuredValidPoints.clear();
		vctMeasuredInvalidPoints.clear();
		lineCrack_Gauge.GetMeasuredObject(lineCrack);
		lineCrack_Gauge.GetMeasuredValidPoints(vctMeasuredValidPoints);


		dptCenterCrack = lineCrack.GetCenter();



		for(size_t i = 0; i < vctMeasuredValidPoints.size(); i++)
			pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(), LIGHTBLUE, 3, true);

		pView->GetLayer(0)->DrawShape(lineCrack.GetCenter(), LIGHTRED, 5, true);
		//pView->GetLayer(0)->DrawShape(crCrack.left + crCrack.Width()/2,crCrack.top + crCrack.Height()/2, 5, 5, true, LIME);


		///////////////////////////////////////////////////////////////////////////////
		double dblCcutDistance1, dblCcutDistance2;
		dblCcutDistance1 = abs(0.6 / sin((lineCrack.GetAngle())*(PI / 180)));
		dblCcutDistance2 = abs(0.6 / sin((lineCrack.GetAngle())*(PI / 180)));

		double dblMinPointY = 0;

		for(auto iter = vctMeasuredValidPoints.begin(); iter != vctMeasuredValidPoints.end(); ++iter)
			dblMinPointY = __max(dblMinPointY, iter->y);

		if(crCrack.bottom >= dblMinPointY)
			crCrack.bottom = dblMinPointY + (0.55 / PXL_RESOLUTION);
		else if(crCrack.bottom <= dblMinPointY)
			crCrack.bottom = crCrack.bottom + (0.55 / PXL_RESOLUTION);

		///////////////////////////////////////////////////////////////////////////////
		double dblMinPointX = 0;
		//double dblMaxPointX = 0;

		for(auto iter = vctMeasuredValidPoints.begin(); iter != vctMeasuredValidPoints.end(); ++iter)
			dblMinPointX = __max(dblMinPointX, iter->x);


		if(crCrack.right >= dblMinPointX)
			crCrack.right = dblMinPointX + (0.55 / PXL_RESOLUTION);
		else if(crCrack.right < dblMinPointX)
			crCrack.right = crCrack.right + (0.55 / PXL_RESOLUTION);
		////////////////////////////////////////////////////////////////////////////////

		pView->GetLayer(0)->DrawShape(crCrack, SKYBLUE, 2);

		std::vector<CRavidPoint<double>> vctPointMask;
		vctPointMask.clear();

		////////////////////////////////////////////////////////////////////////////////////
		dblAngle = lineCrack.GetAngle();
		CRavidPoint<double> dptLineCrack = lineCrack.GetCenter();

		for(int i = 0; i < crCrack.GetHeight(); i++)
		{
			int nGap_x = (int)(crCrack.GetWidth() / 2 - dptLineCrack.x);
			int nGap_y = (int)(crCrack.GetHeight() / 2 - dptLineCrack.y);

			dRotPt.x = dptLineCrack.x - (dptLineCrack.y - crCrack.top - i) / tan((dblAngle)*(PI / 180));
			dRotPt.y = crCrack.top + i;

			pView->GetLayer(0)->DrawShape(dRotPt.MakeCrossHair(), LIGHTRED, 2, true);
			//pLayerAdministrator->DrawCrossLine(dRotPt.x,dRotPt.y, 2, 2, true, LIGHTRED);

			if(crCrack.left <= dRotPt.x + (dblCcutDistance1 / PXL_RESOLUTION))
			{
				for(int x = (int)crCrack.left; x < (int)(dRotPt.x + (dblCcutDistance1 / PXL_RESOLUTION)); x++)
				{
					pView->GetLayer(0)->DrawShape(CRavidPoint<double>(x, dRotPt.y), LIME, 2, true);
					//pLayerAdministrator->DrawCrossLine((double)x,dRotPt.y, 2, 2, true, LIME);
					pImgData[(int)(nWidth * dRotPt.y + x)] = 255;
				}
			}
			///////////////////////////////////////////////////////////////////////////////
			for(int subX = (int)crCrack.left; subX < crCrack.left + (0.55 / PXL_RESOLUTION); ++subX)
			{
				pView->GetLayer(0)->DrawShape(CRavidPoint<double>(subX, dRotPt.y), LIME, 2, true);
				//pLayerAdministrator->DrawCrossLine((double)subX,dRotPt.y, 2, 2, true, LIME);
				pImgData[(int)(nWidth * dRotPt.y + subX)] = 255;
			}
			///////////////////////////////////////////////////////////////////////////////

			///////////////////////////////////////////////////////////////////////////////
			if(i <= (0.55 / PXL_RESOLUTION))
			{
				for(int subY = (int)(crCrack.left + (0.55 / PXL_RESOLUTION)); subY <= (int)crCrack.right; ++subY)
				{
					pView->GetLayer(0)->DrawShape(CRavidPoint<double>(subY, dRotPt.y), LIME, 2, true);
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
		ptTemp.y = crCrack.top + (0.55 / PXL_RESOLUTION);
		vctPointMask.push_back(ptTemp);
		//////////////////////////////////////////////////////////////////////////

		///////////////////////////////////////////////////////////////////////////////
		dRotPt.x = dptLineCrack.x - (dptLineCrack.y - crCrack.top - ((0.55 / PXL_RESOLUTION))) / tan((dblAngle)*(PI / 180));
		ptTemp.x = (dRotPt.x + (dblCcutDistance1 / PXL_RESOLUTION));
		ptTemp.y = crCrack.top + (0.55 / PXL_RESOLUTION);
		vctPointMask.push_back(ptTemp);
		///////////////////////////////////////////////////////////////////////////////

		///////////////////////////////////////////////////////////////////////////////
		ptTemp.x = crCrack.left + (0.55 / PXL_RESOLUTION);
		//ptTemp.y = crCrack.top + (pParam->dblCcut_LeftBtm_Left / pCameraParam->dblRealSizePerPixel);
		for(int i = 0; i < crCrack.GetHeight(); ++i)
		{
			dRotPt.x = dptLineCrack.x - (dptLineCrack.y - crCrack.top - i) / tan((dblAngle)*(PI / 180));
			if(dRotPt.x + (dblCcutDistance1 / PXL_RESOLUTION) <= crCrack.left + (0.55 / PXL_RESOLUTION))
			{
				ptTemp.y = crCrack.top + i;
				break;
			}
		}
		vctPointMask.push_back(ptTemp);
		///////////////////////////////////////////////////////////////////////////////

		///////////////////////////////////////////////////////////////////////////////
		ptTemp.x = crCrack.left + (0.55 / PXL_RESOLUTION);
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
			delete[] pPt;
			pPt = nullptr;
			m_csCcut.Unlock();
		}
		///////////////////////////////////////////////////////////////////////////////
	}
	else if (eID == EInpLineCam::RIGHT_VISION)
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

		lineCrack_Gauge.SetTransitionType(CLineGauge::ETransitionType_WB);
		lineCrack_Gauge.SetMeasurementRegion(crCcut, CLineGauge::EDirectionType::EDirectionType_RtoL);
		//lineCrack.SetAngle(90.0f);
	//	lineCrack.SetTransitionType(ETransitionType_Wb);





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


		for(size_t i = 0; i < vctMeasuredValidPoints.size(); i++)
			pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(), LIME, 3, true);
		//	pLayerAdministrator->DrawCrossLine(vctPointCrack.at(i), 2, 3, true, LIME);

 // 		pLayerOperator->DrawCrossLine(lineCrack.GetMeasuredCenter(), 5, 5, true, LIGHTRED);
 // 		pLayerOperator->DrawCrossLine(crCrack.left + crCrack.Width()/2,crCrack.top + crCrack.Height()/2, 5, 5, true, LIME);


		///////////////////////////////////////////////////////////////////////////////
		double dblCcutDistance1, dblCcutDistance2;
		dblCcutDistance1 = abs(0.6 / sin((lineCrack.GetAngle())*(PI / 180)));
		dblCcutDistance2 = abs(0.6 / sin((lineCrack.GetAngle())*(PI / 180)));

		if(vctMeasuredValidPoints.size())
		{
			double dblMinPointY = 0;

			for(auto iter = vctMeasuredValidPoints.begin(); iter != vctMeasuredValidPoints.end(); ++iter)
				dblMinPointY = __max(dblMinPointY, iter->y);

			if(crCrack.bottom >= dblMinPointY)
				crCrack.bottom = dblMinPointY + (0.55 / PXL_RESOLUTION);
			else if(crCrack.bottom < dblMinPointY)
				crCrack.bottom = crCrack.bottom - (0.55 / PXL_RESOLUTION);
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
				crCrack.left = dblMinPointX - (0.55 / PXL_RESOLUTION);
			else if(crCrack.left > dblMinPointX)
				crCrack.left = crCrack.left - (0.55 / PXL_RESOLUTION);
		}
		pView->GetLayer(0)->DrawShape(crCrack, BLUE, 1);

		std::vector<CRavidPoint<double>> vctPointMask;
		vctPointMask.clear();

		dblAngle = lineCrack.GetAngle();
		CRavidPoint<double> dptLineCrack = lineCrack.GetCenter();
		///////////////////////////////////////////////////////////////////////////////
		for(int i = 0; i < crCrack.GetHeight() + 1; i++)
		{
			int nGap_x = (int)((crCrack.GetWidth() / 2.) - dptLineCrack.x);
			int nGap_y = (int)((crCrack.GetHeight() / 2.) - dptLineCrack.y);

			if(bCutGrind)
			{
				dRotPt.x = dptLineCrack.x - (dptLineCrack.y - crCrack.top - i) / tan(45 * (PI / 180));
			}
			else
			{
				dRotPt.x = dptLineCrack.x - (dptLineCrack.y - crCrack.top - i) / tan((dblAngle)*(PI / 180));
			}

			dRotPt.y = crCrack.top + i;


			for(int x = (int)crCrack.right; x > (int)(dRotPt.x - (dblCcutDistance2 / PXL_RESOLUTION)); x--)
			{
				if(x >= (int)crCrack.left)
				{
					pView->GetLayer(0)->DrawShape(CRavidPoint<double>(x, dRotPt.y), LIME, 2, true);
					//pLayerAdministrator->DrawCrossLine((double)x,dRotPt.y, 2, 2, true, LIME);
					pImgData[(int)(nWidth * dRotPt.y + x)] = 255;
				}
			}

			for(int subX = (int)crCrack.right; subX > (int)(crCrack.right - (0.55 / PXL_RESOLUTION)); --subX)
			{
				pView->GetLayer(0)->DrawShape(CRavidPoint<double>(subX, dRotPt.y), LIME, 2, true);
				//pLayerAdministrator->DrawCrossLine((double)subX,dRotPt.y, 2, 2, true, LIME);
				pImgData[(int)(nWidth * dRotPt.y + subX)] = 255;
			}

			if(i <= ((0.55 / PXL_RESOLUTION)))
			{
				for(int subY = (int)(crCrack.right - (0.55 / PXL_RESOLUTION)); subY >= (int)crCrack.left; --subY)
				{
					pView->GetLayer(0)->DrawShape(CRavidPoint<double>(subY, dRotPt.y), LIME, 2, true);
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
		ptTemp.x = crCrack.right - (0.55 / PXL_RESOLUTION) + 1;
		ptTemp.y = crCrack.bottom;

		vctPointMask.push_back(ptTemp);
		///////////////////////////////////////////////////////////////////////////////

		///////////////////////////////////////////////////////////////////////////////
		ptTemp.x = crCrack.right - (0.55 / PXL_RESOLUTION) + 1;
		//ptTemp.y = crCrack.top + (pParam->dblCcut_LeftBtm_Left / pCameraParam->dblRealSizePerPixel);
		for(int i = 0; i < crCrack.GetHeight(); ++i)
		{
			dRotPt.x = dptLineCrack.x - (dptLineCrack.y - crCrack.top - i) / tan((dblAngle)*(PI / 180));
			if(dRotPt.x - (dblCcutDistance2 / PXL_RESOLUTION) >= crCrack.right - (0.55 / PXL_RESOLUTION))
			{
				ptTemp.y = crCrack.top + i - 2;
				break;
			}
		}
		vctPointMask.push_back(ptTemp);
		///////////////////////////////////////////////////////////////////////////////

		///////////////////////////////////////////////////////////////////////////////
		dRotPt.x = dptLineCrack.x - (dptLineCrack.y - crCrack.top - ((0.55 / PXL_RESOLUTION))) / tan((dblAngle)*(PI / 180));
		ptTemp.x = (dRotPt.x - (dblCcutDistance2 / PXL_RESOLUTION));
		ptTemp.y = crCrack.top + (0.55 / PXL_RESOLUTION);
		vctPointMask.push_back(ptTemp);
		///////////////////////////////////////////////////////////////////////////////

		///////////////////////////////////////////////////////////////////////////////
		ptTemp.x = crCrack.left;
		ptTemp.y = crCrack.top + (0.55 / PXL_RESOLUTION);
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
			delete[] pPt;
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
 // 	case 0: oevBlobDefect.SetAbsoluteThreshold(pGV - pParam->lDefectGv1); break;
 // 	case 1: oevBlobDefect.SetAbsoluteThreshold(pGV - pParam->lDefectGv2); break;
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
 // 				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth/*EFeature_EllipseWidth*/, pParam->lDefectSizeCcut_X1/ pCameraParam->dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
 // 				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight/*EFeature_EllipseHeight*/, pParam->lDefectSizeCcut_Y1/ pCameraParam->dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
 // 			}
 // 			break;
 // 		case 1:
 // 			{
 // 				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth/*EFeature_EllipseWidth*/, pParam->lDefectSizeCcut_X2/ pCameraParam->dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
 // 				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight/*EFeature_EllipseHeight*/, pParam->lDefectSizeCcut_Y2/ pCameraParam->dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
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

bool CInspector_Crack::Find_CcutBtm(Ravid::Algorithms::CRavidImage * pImgInfo, Ravid::Framework::CRavidImageView * pView, int nShot, CRavidRect<double>* pRect)
{

	return false;
}

bool CInspector_Crack::InspectCrack_Test(CRavidImage * pImgInfo, int nShot, CRavidRect<double>* pRect)
{

	bool bResult = false;
	EInpLineCam	eID;

	do
	{
		eID = (EInpLineCam)GetID();
		CImageViewCustom* pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), (int)eID));
		if (!pView)
			break;

		CRavidPoint<double>rpDraw;
		CRavidRect<double>rrDraw;

		CRavidRect<double> rRectROI;

		int nNgCnt = 0;

		CString strLog;

		int nLineLength = 5000;

		bool bFindObjectTop = false;
		bool bFindObjectBtm = false;


		m_bFindTopFirstCcut = false;
		m_bFindBtmFirstCcut = false;


		rrDraw = rRectROI;
		rrDraw.top += (double)(nShot * nLineLength);
		rrDraw.bottom += (double)(nShot * nLineLength);

		//pView->GetLayer(0)->DrawShape(rrDraw,BLUE,1);


		CLineGauge lineGaugeObj;

		CRavidLine<double> rlMeasuredObject;
		std::vector<CRavidPoint<double> > vctMeasuredValidPoints;
		std::vector<CRavidPoint<double> > vctMeasuredInvalidPoints;


		CLineGauge lg;
		lg.SetTransitionType(CLineGauge::ETransitionType_BW);
		lg.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//
		lg.SetThreshold(15);
		lg.SetMinimumAmplitude(2);
		lg.SetThickness(2);
		lg.SetSamplingStep(1.000);
		lg.SetOutLiersThreshold(1.000);
		lg.SetNumOfPass(2);

		rRectROI.SetRect(0, 0, 0, 0);
		rRectROI.top = 0.;
		rRectROI.bottom = (double)nLineLength;
		rRectROI.left = 150.;
		rRectROI.right = (double)pImgInfo->GetSizeX() - 150.;


		CRavidRect<double>rrTop(rRectROI);
		CRavidRect<double>rrbottom(rRectROI);


		rrTop.top;
		rrTop.bottom -= nLineLength / 2;

		rrbottom.top += nLineLength / 2;
		rrbottom.bottom;

		//rrbottom.Deflate(0,2000);

		// Top Out Line 
		lg.SetMeasurementRegion(&rrTop, (int)eID == 0 ? CLineGauge::EDirectionType::EDirectionType_LtoR : CLineGauge::EDirectionType::EDirectionType_RtoL);



		double dbScore = 0;

		rrDraw = rrTop;
		rrDraw.top += (double)(nShot * nLineLength);
		rrDraw.bottom += (double)(nShot * nLineLength);

		if (lg.Measure(pImgInfo, &rrTop) != EAlgorithmResult_OK)
		{
			pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);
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
			if (dbScore > 30)
			{
				bFindObjectTop = true;
			}

		}


		rpDraw = rlMeasuredObject.GetCenter();
		rpDraw.y += (nShot * nLineLength);


		pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIME, 1, true);



		lg.SetMeasurementRegion(&rrbottom, (int)eID == 0 ? CLineGauge::EDirectionType::EDirectionType_LtoR : CLineGauge::EDirectionType::EDirectionType_RtoL);


		//pView->GetLayer(0)->DrawShape(rrbottom,YELLOW,1);

		rrDraw = rrbottom;
		rrDraw.top += (double)(nShot * nLineLength);
		rrDraw.bottom += (double)(nShot * nLineLength);

		if (lg.Measure(pImgInfo, &rrbottom) != EAlgorithmResult_OK)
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
			if (dbScore > 15)
			{
				bFindObjectBtm = true;
			}
		}

		rpDraw = rlMeasuredObject.GetCenter();
		rpDraw.y += (nShot * nLineLength);


		pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIGHTRED, 1, true);


		//////////////////////////////////////////////////////////////////////////
		//////////////////////////////////////////////////////////////////////////
		//////////////////////////////////////////////////////////////////////////

		if (!bFindObjectTop && bFindObjectBtm)
		{
			m_bFindTopFirstCcut = true;
			m_bFindBtmFirstCcut = false;

		}
		else if (bFindObjectTop && bFindObjectBtm)
		{
			m_bFindTopFirstCcut = false;
			m_bFindBtmFirstCcut = false;

		}
		else if (bFindObjectTop && !bFindObjectBtm)
		{
			m_bFindTopFirstCcut = false;
			m_bFindBtmFirstCcut = true;

		}


		if (!bFindObjectTop && bFindObjectBtm)
		{
			//top

			CRavidRect<double> rRectTop;
			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				rRectTop.left = (double)pImgInfo->GetSizeX() / 1.5;
				rRectTop.top = rRectROI.top;
				rRectTop.right = (double)pImgInfo->GetSizeX() - 1.;
				rRectTop.bottom = rRectROI.bottom;
			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{
				rRectTop.left = 0.;
				rRectTop.top = rRectROI.top;
				rRectTop.right = (double)pImgInfo->GetSizeX() / 3.;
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

			if (lg.Measure(pImgInfo, &rRectTop) != EAlgorithmResult_OK)
			{

				return false;
			}
			lg.GetMeasuredObject(rlMeasuredObject);

			rpDraw = rlMeasuredObject.GetCenter();
			rpDraw.y += (nShot * 5000);
			pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIGHTRED, 2, true);

			CRavidRect<double>rRectVer;
			rRectVer.left = 10.;
			rRectVer.top = rlMeasuredObject.GetCenter().y;
			rRectVer.right = (double)pImgInfo->GetSizeX() - 1.;
			rRectVer.bottom = rRectROI.bottom;



			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_LtoR);

			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_RtoL);
			}
			break;

			}


			if (lg.Measure(pImgInfo, &rRectVer) != EAlgorithmResult_OK)
			{
				//Ng
				return false;
			}
			lg.GetMeasuredObject(rlMeasuredObject);
			//pView->GetLayer(0)->DrawShape(rlMeasuredObject, LIGHTRED, 10);


			rpDraw = rlMeasuredObject.GetCenter();
			rpDraw.y += (nShot * 5000);
			pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIGHTRED, 2, true);

			strLog.Format(_T("Inspect top %d"), nShot);
			CLogManager::Write(0, strLog);


			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				pRect->left = rlMeasuredObject.GetCenter().x;
				pRect->top = rlMeasuredObject.GetCenter().y;
				pRect->right = (double)pImgInfo->GetSizeX() - 1.;
				pRect->bottom = rRectROI.bottom;
			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{
				pRect->left = 0;
				pRect->top = rlMeasuredObject.GetCenter().y;
				pRect->right = rlMeasuredObject.GetCenter().x;
				pRect->bottom = rRectROI.bottom;
			}
			break;
			}


		}
		else if (bFindObjectTop && bFindObjectBtm)
		{
			//middle
			CRavidRect<double> rRectVer;
			rRectVer.left = 10.;
			rRectVer.top = rRectROI.top;
			rRectVer.right = (double)pImgInfo->GetSizeX() - 1.;
			rRectVer.bottom = rRectROI.bottom;

			CLineGauge lg;




			lg.SetTransitionType(CLineGauge::ETransitionType_BW);
			lg.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);
			lg.SetThreshold(10);
			lg.SetMinimumAmplitude(10);
			lg.SetThickness(4);
			lg.SetSamplingStep(1.000);
			lg.SetOutLiersThreshold(1.000);
			lg.SetNumOfPass(2);


			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_LtoR);

			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_RtoL);
			}
			break;
			}


			if (lg.Measure(pImgInfo, &rRectVer) != EAlgorithmResult_OK)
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
			rpDraw.y += (nShot * 5000);
			pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIGHTRED, 10, true);

			strLog.Format(_T("Inspect top %d"), nShot);
			CLogManager::Write(0, strLog);



			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				pRect->left = rlMeasuredObject.GetCenter().x;
				pRect->top = rRectROI.top;
				pRect->right = (double)pImgInfo->GetSizeX() - 1.;
				pRect->bottom = rRectROI.bottom;
			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{
				pRect->left = 0;
				pRect->top = rRectROI.top;
				pRect->right = rlMeasuredObject.GetCenter().x;
				pRect->bottom = rRectROI.bottom;
			}
			break;
			}

		}
		else if (bFindObjectTop && !bFindObjectBtm)
		{

			//bottom
			CRavidRect<double> rRectBtm;
			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				rRectBtm.left = ((double)pImgInfo->GetSizeX() * 2.) / 3.;
				rRectBtm.top = rRectROI.top;
				rRectBtm.right = (double)pImgInfo->GetSizeX() - 1.;
				rRectBtm.bottom = rRectROI.bottom;
			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{
				rRectBtm.left = 0.;
				rRectBtm.top = rRectROI.top;
				rRectBtm.right = (double)pImgInfo->GetSizeX() / 3.;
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
			if (lg.Measure(pImgInfo, &rRectBtm) != EAlgorithmResult_OK)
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
			rpDraw.y += (nShot * 5000);
			pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIGHTRED, 2, true);


			// 			for(int i = 0; i < vctMeasuredValidPoints.size(); i++)
			// 				pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(),LIGHTBLUE, 5,  true);


						/////////////////////////////////////////////////////////////////////////////

						//Ver
						/////////////////////////////////////////////////////////////////////////////
			CRavidRect<double> rRectVer;
			rRectVer.left = 10.;
			rRectVer.top = rRectROI.top;
			rRectVer.right = (double)pImgInfo->GetSizeX() - 1.;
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

			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_LtoR);

			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{
				lg.SetMeasurementRegion(&rRectVer, CLineGauge::EDirectionType::EDirectionType_RtoL);

			}
			break;

			}


			if (lg.Measure(pImgInfo, &rRectVer) != EAlgorithmResult_OK)
			{
				//Ng
				return false;
			}
			lg.GetMeasuredObject(rlMeasuredObject);

			//pView->GetLayer(0)->DrawShape(rRectVer, LIGHTRED, 5);

			rpDraw = rlMeasuredObject.GetCenter();
			rpDraw.y += (nShot * 5000);
			pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIGHTRED, 2, true);

			strLog.Format(_T("Inspect top %d"), nShot);
			CLogManager::Write(0, strLog);



			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				pRect->left = rlMeasuredObject.GetCenter().x;
				pRect->top = rRectROI.top;
				pRect->right = (double)pImgInfo->GetSizeX() - 1.;
				pRect->bottom = rlMeasuredObject.GetCenter().y;
			}
			break;
			case EInpLineCam::RIGHT_VISION:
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

bool CInspector_Crack::CrackAlign_Test(CRavidImage * pImgInfo, int nShot, CRavidRect<double>* pRect)
{
	EInpLineCam	eID;

	do
	{
		eID = (EInpLineCam)GetID();
		CImageViewCustom* pView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), (int)eID));
		if (!pView)
			break;

		CRavidPoint<double>rpDraw;
		CRavidRect<double>rrDraw;

		CRavidRect<double> rRectROI;

		int nNgCnt = 0;

		CString strLog;

		int nLineLength = 5000;

		bool bFindObjectTop = false;
		bool bFindObjectBtm = false;


		m_bFindTopFirstCcut = false;
		m_bFindBtmFirstCcut = false;


		rrDraw = rRectROI;
		rrDraw.top += (double)(nShot * nLineLength);
		rrDraw.bottom += (double)(nShot * nLineLength);

		//pView->GetLayer(0)->DrawShape(rrDraw,BLUE,1);


		CLineGauge lineGaugeObj;

		CRavidLine<double> rlMeasuredObject;
		std::vector<CRavidPoint<double> > vctMeasuredValidPoints;
		std::vector<CRavidPoint<double> > vctMeasuredInvalidPoints;



		CLineGauge lg;
		lg.SetTransitionType(CLineGauge::ETransitionType_BW);
		lg.SetTransitionChoice(CLineGauge::ETransitionChoice_Begin);//
		lg.SetThreshold(15);
		lg.SetMinimumAmplitude(2);
		lg.SetThickness(2);
		lg.SetSamplingStep(1.000);
		lg.SetOutLiersThreshold(1.000);
		lg.SetNumOfPass(2);

		rRectROI.SetRect(0, 0, 0, 0);
		rRectROI.top = 0.;
		rRectROI.bottom = (double)nLineLength;
		rRectROI.left = 150.;
		rRectROI.right = (double)pImgInfo->GetSizeX() - 150.;


		CRavidRect<double>rrTop(rRectROI);
		CRavidRect<double>rrbottom(rRectROI);


		rrTop.top;
		rrTop.bottom -= 2500.;

		rrbottom.top += 2500.;
		rrbottom.bottom;

		//rrbottom.Deflate(0,2000);


		// Top Out Line 
		lg.SetMeasurementRegion(&rrTop, (int)eID == 0 ? CLineGauge::EDirectionType::EDirectionType_LtoR : CLineGauge::EDirectionType::EDirectionType_RtoL);



		double dbScore = 0;

		rrDraw = rrTop;
		rrDraw.top += (double)(nShot * nLineLength);
		rrDraw.bottom += (double)(nShot * nLineLength);

		if (lg.Measure(pImgInfo, &rrTop) != EAlgorithmResult_OK)
		{
			pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);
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
			if (dbScore > 30)
			{
				bFindObjectTop = true;
			}

		}


		rpDraw = rlMeasuredObject.GetCenter();
		rpDraw.y += (nShot * 5000);


		pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIME, 1, true);



		lg.SetMeasurementRegion(&rrbottom, (int)eID == 0 ? CLineGauge::EDirectionType::EDirectionType_LtoR : CLineGauge::EDirectionType::EDirectionType_RtoL);


		//pView->GetLayer(0)->DrawShape(rrbottom,YELLOW,1);

		rrDraw = rrbottom;
		rrDraw.top += (double)(nShot * 5000);
		rrDraw.bottom += (double)(nShot * 5000);

		if (lg.Measure(pImgInfo, &rrbottom) != EAlgorithmResult_OK)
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
			if (dbScore > 15)
			{
				bFindObjectBtm = true;
			}
		}

		rpDraw = rlMeasuredObject.GetCenter();
		rpDraw.y += (nShot * 5000);


		pView->GetLayer(0)->DrawShape(rpDraw.GetCenter().MakeCrossHair(), LIGHTRED, 1, true);

	} while (false);

	return false;
}


// bool CInspector_Crack::Find_CcutTop_New(CRavidImage* pInspectionInfo, int nChanel, int nShot,CRavidRect<double>* pRect)
// 
// {
// 	
// 
// 	
// 	//m_pVision->WriteLogUser(_T("====Find Ccut Top==== Ccut Find Start Ch : &d, Shot : %d"), pInspectionInfo->GetChannelNo(), nShot);
// 	CRavidImage* pImgInfo = pInspectionInfo;
// 
// 	CImageInfo* pImgInfo = pInspectionInfo->GetImageInfo();
// 
// 	CDeviceModuleCamera* pCamera = m_pVision->GetDeviceManager()->GetCameraModule(pInspectionInfo->GetChannelNo());
// 	CDeviceModuleCamera::SCameraParamStruct* pCameraParam = pCamera->GetCameraParamStruct();
// 
// 	CModelBase* pModel = m_pVision->GetModelManager()->GetOpenedModel();
// 
// 	if(!pModel) return false;
// 
// 	CModelSDCA3GrindShort::SModelSDCA3GrindShort_Param* pParam = (CModelSDCA3GrindShort::SModelSDCA3GrindShort_Param*)pModel->GetModelParameters();
// 	if( !pParam ) return false;
// 
// 	CLayer* pLayerOperator = pInspectionInfo->GetOperatorLayer();
// 	CLayer* pLayerAdministrator = pInspectionInfo->GetAdministratorLayer();
// 	CLayer* pLayerDeveloper = pInspectionInfo->GetDeveloperLayer();
// 
// 	
// 
// 
// 	int nStartGap = 350;
// 	int nThickness = 200;
// 
// 	POINT dptCenterHor;
// 	CAlgOevLineGauge lineGaugeHor;
// 
// 	CRect rTopCcutHor;
// 	switch(pInspectionInfo->GetChannelNo())
// 	{
// 	case 0:
// 		{
// 			rTopCcutHor.left	 = pRect->left + nStartGap;
// 			rTopCcutHor.top	 = pRect->top;
// 			rTopCcutHor.right  = rTopCcutHor.left + nThickness;
// 			rTopCcutHor.bottom = rTopCcutHor.top + nThickness;
// 			pLayerAdministrator->DrawRectangle(rTopCcutHor, 2, YELLOW);
// 		}
// 		break;
// 	case 1:
// 		{
// 			rTopCcutHor.right  = pRect->right - nStartGap;
// 			rTopCcutHor.left	 = rTopCcutHor.right - nThickness;
// 			rTopCcutHor.top	 = pRect->top;
// 			rTopCcutHor.bottom = rTopCcutHor.top + nThickness;
// 			pLayerAdministrator->DrawRectangle(rTopCcutHor, 2, YELLOW);
// 		}
// 		break;
// 	}
// 
// 	if(rTopCcutHor.left < 0) rTopCcutHor.left = 0;
// 	if(rTopCcutHor.right < 0) rTopCcutHor.right = 0;
// 	if(nShot == 0)	
// 	{
// 		if(rTopCcutHor.top < nShot * pCameraParam->nGrabBufferSizeY ) rTopCcutHor.top = nShot * pCameraParam->nGrabBufferSizeY;
// 		if(rTopCcutHor.bottom > (nShot+1) * pCameraParam->nGrabBufferSizeY) rTopCcutHor.bottom = (nShot+1) * pCameraParam->nGrabBufferSizeY;
// 	}
// 	else
// 	{
// 		if(rTopCcutHor.top < nShot * pCameraParam->nGrabBufferSizeY-pParam->lOverlap ) rTopCcutHor.top = nShot * pCameraParam->nGrabBufferSizeY-pParam->lOverlap;
// 		if(rTopCcutHor.bottom > (nShot+1) * pCameraParam->nGrabBufferSizeY) rTopCcutHor.bottom = (nShot+1) * pCameraParam->nGrabBufferSizeY;
// 	}
// 
// 	// CK. Find OutLine
// 
// 	lineGaugeHor.SetFilteringThreshold(2.f);
// 	lineGaugeHor.SetKnownAngle(false);
// 	lineGaugeHor.SetNumFilteringPasses(2);
// 	lineGaugeHor.SetSamplingStep(1);
// 	lineGaugeHor.SetSmoothing(3);
// 	lineGaugeHor.SetThickness(5);
// 	lineGaugeHor.SetThreshold((pInspectionInfo->GetChannelNo()==0)?pParam->lEdgeGv1:pParam->lEdgeGv2);
// 	lineGaugeHor.SetTransitionChoice(ETransitionChoice_NthFromBegin);
// 	lineGaugeHor.SetTolerance(200);
// 	lineGaugeHor.SetLength(rTopCcutHor.Width());
// 
// 	// left top
// 	lineGaugeHor.SetTransitionType(ETransitionType_Wb);
// 	lineGaugeHor.SetAngle(0.0f);
// 	lineGaugeHor.SetCenterXY(rTopCcutHor.left + rTopCcutHor.Width()/2, rTopCcutHor.top);
// 	lineGaugeHor.Measure(pImgInfo);
// 	if(lineGaugeHor.GetScore() < 10)
// 	{
// 		m_pVision->WriteLogUser(_T("Not Find Top Edge %d"), nShot);
// 		return false;
// 	}
// 
// 	dptCenterHor = lineGaugeHor.GetMeasuredCenter();
// 	pLayerAdministrator->DrawCrossLine(dptCenterHor, 50, 3, true, LIGHTRED);
// 
// 	std::vector<DPOINT> vctPointHor;
// 	vctPointHor.clear();
// 	lineGaugeHor.GetMeasuredValidPoints(&vctPointHor);
// 
// 	for(size_t i=0; i<vctPointHor.size(); i++)
// 	{
// 		pLayerOperator->DrawCrossLine(vctPointHor.at(i),2, 2, true, LIGHTBLUE);
// 	}
// 	/////////////////////////////////////////////////////////////////////////////
// 
// 	
// 	//Ver
// 	/////////////////////////////////////////////////////////////////////////////
// 	DPOINT dptCenterVer;
// 	CAlgOevLineGauge lineGaugeVer;
// 
// 	CRect rTopCcutVer;
// 
// 	switch(pInspectionInfo->GetChannelNo())
// 	{
// 	case 0:
// 		{
// 			rTopCcutVer.left = pRect->left;
// 			rTopCcutVer.top	= pRect->top + nStartGap;
// 			rTopCcutVer.right  = rTopCcutVer.left + nThickness;
// 			rTopCcutVer.bottom = rTopCcutVer.top + nThickness;
// 			pLayerAdministrator->DrawRectangle(rTopCcutVer, 2, YELLOW);
// 		}
// 		break;
// 	case 1:
// 		{
// 			rTopCcutVer.right  = pRect->right;
// 			rTopCcutVer.left	 = rTopCcutVer.right - nThickness;
// 			rTopCcutVer.top	 = pRect->top + nStartGap;
// 			rTopCcutVer.bottom = rTopCcutVer.top + nThickness;
// 			pLayerAdministrator->DrawRectangle(rTopCcutVer, 2, YELLOW);
// 		}
// 		break;
// 	}
// 
// 	if(rTopCcutVer.left < 0) rTopCcutVer.left = 0;
// 	if(rTopCcutVer.right < 0) rTopCcutVer.right = 0;
// 	if(nShot == 0)	
// 	{
// 		if(rTopCcutVer.top < nShot * pCameraParam->nGrabBufferSizeY ) rTopCcutVer.top = nShot * pCameraParam->nGrabBufferSizeY;
// 		if(rTopCcutVer.bottom > (nShot+1) * pCameraParam->nGrabBufferSizeY) rTopCcutVer.bottom = (nShot+1) * pCameraParam->nGrabBufferSizeY;
// 	}
// 	else
// 	{
// 		if(rTopCcutVer.top < nShot * pCameraParam->nGrabBufferSizeY-pParam->lOverlap ) rTopCcutVer.top = nShot * pCameraParam->nGrabBufferSizeY-pParam->lOverlap;
// 		if(rTopCcutVer.bottom > (nShot+1) * pCameraParam->nGrabBufferSizeY) rTopCcutVer.bottom = (nShot+1) * pCameraParam->nGrabBufferSizeY;
// 	}
// 
// 	lineGaugeVer.SetFilteringThreshold(2.f);
// 	lineGaugeVer.SetKnownAngle(false);
// 	lineGaugeVer.SetNumFilteringPasses(2);
// 	lineGaugeVer.SetSamplingStep(1);
// 	lineGaugeVer.SetSmoothing(3);
// 	lineGaugeVer.SetThickness(5);
// 	lineGaugeVer.SetThreshold((pInspectionInfo->GetChannelNo()==0)?pParam->lEdgeGv1:pParam->lEdgeGv2);
// 	lineGaugeVer.SetTransitionChoice(ETransitionChoice_NthFromBegin);
// 	lineGaugeVer.SetTolerance(150);
// 	lineGaugeVer.SetLength(rTopCcutVer.Height());
// 
// 	
// 	// CK. 검사 방향
// 	switch(pInspectionInfo->GetChannelNo())
// 	{
// 	case 0:
// 		{
// 			lineGaugeVer.SetAngle(-90.0f);
// 			lineGaugeVer.SetTransitionType(ETransitionType_Wb);
// 			lineGaugeVer.SetCenterXY(rTopCcutVer.left, rTopCcutVer.top + rTopCcutVer.Height()/2);
// 
// 		}
// 		break;
// 	case 1:
// 		{
// 			lineGaugeVer.SetAngle(90.0f);
// 			lineGaugeVer.SetTransitionType(ETransitionType_Wb);
// 			lineGaugeVer.SetCenterXY(rTopCcutVer.right, rTopCcutVer.top + rTopCcutVer.Height()/2);
// 		}
// 		break;
// 
// 	}
// 
// 	lineGaugeVer.Measure(pImgInfo);
// 	if(lineGaugeVer.GetScore() < 10)
// 	{
// 		m_pVision->WriteLogUser(_T("Not Find Ver Edge %d"), nShot);
// 		return false;
// 	}
// 
// 	dptCenterVer = lineGaugeVer.GetMeasuredCenter();
// 	pLayerAdministrator->DrawCrossLine(dptCenterVer, 50, 3, true, LIGHTRED);
// 
// 	std::vector<DPOINT> vctPointVer;
// 	vctPointVer.clear();
// 	lineGaugeVer.GetMeasuredValidPoints(&vctPointVer);
// 
// 	for(size_t i=0; i<vctPointVer.size(); i++)
// 	{
// 		pLayerOperator->DrawCrossLine(vctPointVer.at(i),2, 2, true, LIGHTBLUE);
// 	}
// 	///////////////////////////////////////////////////////////////////////////////
// 
// 	CCommFuncMath cfm;
// 
// 	DPOINT	dptCnt;
// 	dptCnt.x = pInspectionInfo->GetImageInfo()->GetSizeX()/2;// ->GetSizeX()/2;
// 	dptCnt.y = pInspectionInfo->GetImageInfo()->GetSizeY()/2;//pImgInfo->GetSizeY()/2;
// //	dptCnt.y = nShot*pCamera->GetCameraParamStruct()->nGrabBufferSizeY;
// 
// 	
// 	DPOINT dptCross;
// 	cfm.GetCrossPointQurd(dptCnt, lineGaugeHor.GetMeasuredCenter(), (-1)*lineGaugeHor.GetMeasuredAngle(), lineGaugeVer.GetMeasuredCenter(), (-1)*lineGaugeVer.GetMeasuredAngle(), &dptCross);
// 
// 	pLayerOperator->DrawCrossLine(dptCross,20, 3, true, RED);
// 
// 	m_dptCcut[pInspectionInfo->GetChannelNo()] = dptCross;
// 	
// 
// 	//SubHor
// 	/////////////////////////////////////////////////////////////////////////////
// 	DPOINT dptCenterSubVer;
// 	CAlgOevLineGauge lineGaugeSubVer;
// 
// 	CRect rTopCcutSubVer;
// 
// 	switch(pInspectionInfo->GetChannelNo())
// 	{
// 	case 0:
// 		{
// 			rTopCcutSubVer.left = dptCross.x;
// 			rTopCcutSubVer.top	= dptCross.y;
// 			rTopCcutSubVer.right  = dptCross.x + 500;
// 			rTopCcutSubVer.bottom = dptCross.y + 30;
// 		}
// 		break;
// 	case 1:
// 		{
// 			rTopCcutSubVer.left   = dptCross.x - 500;
// 			rTopCcutSubVer.top	 = dptCross.y;
// 			rTopCcutSubVer.right  = dptCross.x;			
// 			rTopCcutSubVer.bottom = dptCross.y + 30;
// 		}
// 		break;
// 	}
// 
// 	if(rTopCcutSubVer.left < 0) rTopCcutSubVer.left = 0;
// 	if(rTopCcutSubVer.right < 0) rTopCcutSubVer.right = 0;
// 	if(nShot == 0)	
// 	{
// 		if(rTopCcutSubVer.top < nShot * pCameraParam->nGrabBufferSizeY ) rTopCcutSubVer.top = nShot * pCameraParam->nGrabBufferSizeY;
// 		if(rTopCcutSubVer.bottom > (nShot+1) * pCameraParam->nGrabBufferSizeY) rTopCcutSubVer.bottom = (nShot+1) * pCameraParam->nGrabBufferSizeY;
// 	}
// 	else
// 	{
// 		if(rTopCcutSubVer.top < nShot * pCameraParam->nGrabBufferSizeY-pParam->lOverlap ) rTopCcutSubVer.top = nShot * pCameraParam->nGrabBufferSizeY-pParam->lOverlap;
// 		if(rTopCcutSubVer.bottom > (nShot+1) * pCameraParam->nGrabBufferSizeY) rTopCcutSubVer.bottom = (nShot+1) * pCameraParam->nGrabBufferSizeY;
// 	}
// 
// 	lineGaugeSubVer.SetFilteringThreshold(2.f);
// 	lineGaugeSubVer.SetKnownAngle(false);
// 	lineGaugeSubVer.SetNumFilteringPasses(2);
// 	lineGaugeSubVer.SetSamplingStep(1);
// 	lineGaugeSubVer.SetSmoothing(3);
// 	lineGaugeSubVer.SetThickness(5);
// 	lineGaugeSubVer.SetThreshold((pInspectionInfo->GetChannelNo()==0)?pParam->lEdgeGv1:pParam->lEdgeGv2);
// 	lineGaugeSubVer.SetTransitionChoice(ETransitionChoice_NthFromBegin);
// 	lineGaugeSubVer.SetTolerance(500/*150*/);
// 	lineGaugeSubVer.SetLength(rTopCcutSubVer.Height());
// 
// 
// 	switch(pInspectionInfo->GetChannelNo())
// 	{
// 	case 0:
// 		{
// 			lineGaugeSubVer.SetAngle(-90.0f/*-45.0f*//*lineGaugeHor.GetMeasuredAngle()-90.0f*/);
// 			lineGaugeSubVer.SetTransitionType(ETransitionType_Wb);
// 			lineGaugeSubVer.SetCenterXY(rTopCcutSubVer.left, rTopCcutSubVer.top + rTopCcutSubVer.Height()/2);
// 
// 		}
// 		break;
// 	case 1:
// 		{
// 			lineGaugeSubVer.SetAngle(90.0f/*45.0f*//*lineGaugeHor.GetMeasuredAngle()+90.0f*/);
// 			lineGaugeSubVer.SetTransitionType(ETransitionType_Wb);
// 			lineGaugeSubVer.SetCenterXY(rTopCcutSubVer.right, rTopCcutSubVer.top + rTopCcutSubVer.Height()/2);
// 		}
// 		break;
// 
// 	}
// 
// 	lineGaugeSubVer.Measure(pImgInfo);
// 	if(lineGaugeSubVer.GetScore() < 10)
// 	{
// 		m_pVision->WriteLogUser(_T("Not Find SubtVer Edge %d"), nShot);
// 		return false;
// 	}
// 
// 	dptCenterSubVer = lineGaugeSubVer.GetMeasuredCenter();
// 	pLayerAdministrator->DrawCrossLine(dptCenterSubVer, 50, 3, true, ORANGE);
// 
// 	std::vector<DPOINT> vctPointSubVer;
// 	vctPointSubVer.clear();
// 	lineGaugeSubVer.GetMeasuredValidPoints(&vctPointSubVer);
// 
// 	for(size_t i=0; i<vctPointSubVer.size(); i++)
// 	{
// 		pLayerOperator->DrawCrossLine(vctPointSubVer.at(i),2, 2, true, ORANGE);
// 	}
// 	/////////////////////////////////////////////////////////////////////////////
// 
// 	//SubHor
// 	/////////////////////////////////////////////////////////////////////////////
// 	POINT dptCenterSubHor;
// 	CAlgOevLineGauge lineGaugeSubHor;
// 
// 	CRect rTopCcutSubtHor;
// 	switch(pInspectionInfo->GetChannelNo())
// 	{
// 	case 0:
// 		{
// 			rTopCcutSubtHor.left = dptCross.x;
// 			rTopCcutSubtHor.top	 = dptCross.y;
// 			rTopCcutSubtHor.right  = dptCross.x + 30;
// 			rTopCcutSubtHor.bottom = dptCross.y + 500;
// 		}
// 		break;
// 	case 1:
// 		{
// 			rTopCcutSubtHor.right  = dptCross.x;
// 			rTopCcutSubtHor.left = dptCross.x - 30;
// 			rTopCcutSubtHor.top	 = dptCross.y;
// 			rTopCcutSubtHor.bottom = dptCross.y + 500;
// 		}
// 		break;
// 	}
// 
// 	if(rTopCcutSubtHor.left < 0) rTopCcutSubtHor.left = 0;
// 	if(rTopCcutSubtHor.right < 0) rTopCcutSubtHor.right = 0;
// 	if(nShot == 0)	
// 	{
// 		if(rTopCcutSubtHor.top < nShot * pCameraParam->nGrabBufferSizeY ) rTopCcutSubtHor.top = nShot * pCameraParam->nGrabBufferSizeY;
// 		if(rTopCcutSubtHor.bottom > (nShot+1) * pCameraParam->nGrabBufferSizeY) rTopCcutSubtHor.bottom = (nShot+1) * pCameraParam->nGrabBufferSizeY;
// 	}
// 	else
// 	{
// 		if(rTopCcutSubtHor.top < nShot * pCameraParam->nGrabBufferSizeY-pParam->lOverlap ) rTopCcutSubtHor.top = nShot * pCameraParam->nGrabBufferSizeY-pParam->lOverlap;
// 		if(rTopCcutSubtHor.bottom > (nShot+1) * pCameraParam->nGrabBufferSizeY) rTopCcutSubtHor.bottom = (nShot+1) * pCameraParam->nGrabBufferSizeY;
// 	}
// 
// 	lineGaugeSubHor.SetFilteringThreshold(2.f);
// 	lineGaugeSubHor.SetKnownAngle(false);
// 	lineGaugeSubHor.SetNumFilteringPasses(2);
// 	lineGaugeSubHor.SetSamplingStep(1);
// 	lineGaugeSubHor.SetSmoothing(3);
// 	lineGaugeSubHor.SetThickness(3);
// 	lineGaugeSubHor.SetThreshold((pInspectionInfo->GetChannelNo()==0)?pParam->lEdgeGv1:pParam->lEdgeGv2);
// 	lineGaugeSubHor.SetTransitionChoice(ETransitionChoice_NthFromBegin);
// 	lineGaugeSubHor.SetTolerance(500/*200*/);
// 	lineGaugeSubHor.SetLength(rTopCcutSubtHor.Width());
// 
// 	// left top
// 	lineGaugeSubHor.SetTransitionType(ETransitionType_Wb);
// 	
// 	/*lineGaugeSubHor.SetCenterXY(rTopCcutSubtHor.left + rTopCcutSubtHor.Width()/2, rTopCcutSubtHor.top);*/
// 
// 	if(pInspectionInfo->GetChannelNo() == 0)
// 	{
// 		lineGaugeSubHor.SetCenterXY(rTopCcutSubtHor.left + rTopCcutSubtHor.Width()/2, rTopCcutSubtHor.top);
// 		lineGaugeSubHor.SetAngle(0/*-45.0f*//*lineGaugeHor.GetMeasuredAngle()/ *0.0f* /*/);
// 	}
// 	else
// 	{
// 		lineGaugeSubHor.SetCenterXY(rTopCcutSubtHor.right - rTopCcutSubtHor.Width()/2, rTopCcutSubtHor.top);
// 		lineGaugeSubHor.SetAngle(0/*45.0f*//*lineGaugeHor.GetMeasuredAngle()/ *0.0f* /*/);
// 	}
// 	lineGaugeSubHor.Measure(pImgInfo);
// 	if(lineGaugeSubHor.GetScore() < 10)
// 	{
// 		m_pVision->WriteLogUser(_T("Not Find Top Edge %d"), nShot);
// 		return false;
// 	}
// 
// 	dptCenterSubHor = lineGaugeSubHor.GetMeasuredCenter();
// 	pLayerAdministrator->DrawCrossLine(dptCenterSubHor, 50, 3, true, LIME);
// 
// 	std::vector<DPOINT> vctPointSubtHor;
// 	vctPointSubtHor.clear();
// 	lineGaugeSubHor.GetMeasuredValidPoints(&vctPointSubtHor);
// 
// 	for(size_t i=0; i<vctPointSubtHor.size(); i++)
// 	{
// 		pLayerOperator->DrawCrossLine(vctPointSubtHor.at(i),2, 2, true, LIME);
// 	}
// 	/////////////////////////////////////////////////////////////////////////////
// 
// 	DPOINT dptCrossSubHor;
// 	cfm.GetCrossPointQurd(dptCnt, lineGaugeHor.GetMeasuredCenter(), lineGaugeHor.GetMeasuredAngle()*-1, lineGaugeSubVer.GetMeasuredCenter(), lineGaugeSubVer.GetMeasuredAngle()*-1, &dptCrossSubHor);
// 	pLayerOperator->DrawCrossLine(dptCrossSubHor,20, 3, true, ORANGE);
// 
// 	DPOINT dptCrossSubVer;
// 	cfm.GetCrossPointQurd(dptCnt, lineGaugeVer.GetMeasuredCenter(), lineGaugeVer.GetMeasuredAngle(), lineGaugeSubHor.GetMeasuredCenter(), lineGaugeSubHor.GetMeasuredAngle()*-1, &dptCrossSubVer);
// 	pLayerOperator->DrawCrossLine(dptCrossSubVer,20, 3, true, LIME);
// 
// 
// 	RECT rChipping;
// 	rChipping.left = pRect->left;
// 	rChipping.top = __max(dptCrossSubHor.y, dptCrossSubVer.y);
// 	rChipping.right = pRect->right;
// 	rChipping.bottom = pRect->bottom;
// 
// 	memcpy(pRect, &rChipping, sizeof(RECT));
// 
// 	///////////////////////////////////////////////////////////////////////////////////////////
// 	//Ccut_Chipping Inspect Add
// 	CRect crCcut;
// 	crCcut.left = __min(dptCrossSubVer.x,dptCrossSubHor.x)-10;
// 	crCcut.top = __min(dptCrossSubVer.y,dptCrossSubHor.y);
// 	crCcut.right = __max(dptCrossSubVer.x,dptCrossSubHor.x)+10;
// 	crCcut.bottom = __max(dptCrossSubVer.y,dptCrossSubHor.y);
// 
// 	pLayerAdministrator->DrawRectangle(crCcut, 2, YELLOW);
// 
// 	//////////////////////////////////////////////////////////////////////////////////////
// 	//Chipping
// 	DPOINT dptCenter;
// 	CAlgOevLineGauge lineChipping;
// 	lineChipping.SetFilteringThreshold(3.f);
// 	lineChipping.SetKnownAngle(false);
// 	lineChipping.SetNumFilteringPasses(0);
// 	lineChipping.SetSamplingStep(1);
// 	lineChipping.SetSmoothing(1);
// 	lineChipping.SetThickness(1);
// 	lineChipping.SetThreshold((pInspectionInfo->GetChannelNo()==0)?pParam->lEdgeGv1:pParam->lEdgeGv2);
// 	lineChipping.SetTolerance(crCcut.Width()/2);
// 	lineChipping.SetLength(crCcut.Height());
// 	lineChipping.SetMinAmplitude(2);
// 
// 	//	lineChipping.SetTransitionType(ETransitionType_Wb);
// 	//	lineChipping.SetTransitionChoice(ETransitionChoice_NthFromEnd/*ETransitionChoice_LargestAmplitude*/);
// 
// 	if(pInspectionInfo->GetChannelNo() == 0)
// 	{
// 		//	lineChipping.SetAngle(45.0f);
// 		lineChipping.SetAngle(90.0f);
// 		lineChipping.SetTransitionType(ETransitionType_Bw);
// 		lineChipping.SetTransitionChoice(ETransitionChoice_NthFromEnd/*ETransitionChoice_LargestAmplitude*/);
// 	}
// 	else
// 	{
// 		lineChipping.SetAngle(90.0f);
// 		lineChipping.SetTransitionType(ETransitionType_Wb);
// 		lineChipping.SetTransitionChoice(ETransitionChoice_NthFromBegin/*ETransitionChoice_LargestAmplitude*/);
// 	}
// 
// 
// 	lineChipping.SetCenterXY(crCcut.left + crCcut.Width()/2,crCcut.top + crCcut.Height()/2);
// 
// 	lineChipping.Measure(pImgInfo);
// 	if(lineChipping.GetScore() < 70)
// 	{
// 		m_pVision->WriteLogUser(_T("Not Find Btm Ccut"));
// 		pLayerOperator->DrawRectangle(crCcut, 1, LIGHTRED);
// 		return false;
// 	}
// 
// 	dptCenter = lineChipping.GetMeasuredCenter();
// 	// 		pLayerOperator->DrawString( dptCenter.x, dptCenter.y, strtemp, LIME, VISION_LAYER_TRANSPARENCY_COLOR, 300, true);
// 
// 	std::vector<DPOINT> vctPointChipping;
// 	vctPointChipping.clear();
// 	lineChipping.GetMeasuredValidPoints(&vctPointChipping);
// 
// 	for(size_t i=0; i<vctPointChipping.size(); i++)
// 		pLayerAdministrator->DrawCrossLine(vctPointChipping.at(i), 2, 3, true, LIME);
// 
// 
// 	CRect rChippingCcut;
// 	bool IsCrackStart = false;
// 
// 	rChippingCcut.left = 10000;
// 	rChippingCcut.right = 0;
// 	DPOINT	dRotPt;
// 	BOOL	bCrack;
// 	long nCntCrkHeight = 0;
// 	bool bRtnNG = false;
// 	bool IsCrack = false;
// 
// 
// 	for(int i=0; i<crCcut.Height(); i++)
// 	{
// 		if((size_t)i >= vctPointChipping.size())
// 			continue;
// 
// 		CRect rScanRect(crCcut);
// 
// 		pLayerAdministrator->DrawCrossLine(vctPointChipping.at(i), 2, 3, true, LIME);
// 		if(pInspectionInfo->GetChannelNo() == 0)
// 		{
// 			dRotPt.x = lineChipping.GetMeasuredCenter().x - (crCcut.Height()/2- i)/tan((lineChipping.GetMeasuredAngle())*(PI/180));
// 			dRotPt.y = crCcut.top + i;
// 		}
// 		else
// 		{
// 			dRotPt.x = lineChipping.GetMeasuredCenter().x - (crCcut.Height()/2- i)/tan((lineChipping.GetMeasuredAngle())*(PI/180));
// 			dRotPt.y = crCcut.top + i;
// 		}
// 
// 
// 		pLayerAdministrator->DrawCrossLine(dRotPt.x,dRotPt.y, 2, 2, true, LIGHTRED);
// 
// 
// 		//	float n_Lenght_X = fabs(dRotPt.x - vctPointChipping.at(i).x);
// 		float n_Limit_x = (((pInspectionInfo->GetChannelNo() == 0) ? pParam->lChippingSizeCcut_X1 : pParam->lChippingSizeCcut_X2) / pCameraParam->dblRealSizePerPixel) ;
// 
// 		for(size_t k=0; k<vctPointChipping.size();k++)
// 		{
// 			if(fabs(dRotPt.y - vctPointChipping.at(k).y) < 1)
// 			{
// 				float n_Lenght_X = fabs(dRotPt.x - vctPointChipping.at(k).x);
// 				pLayerAdministrator->DrawLine(dRotPt.x,dRotPt.y,vctPointChipping.at(k).x,vctPointChipping.at(k).y, 1,LIGHTRED);
// 
// 				if(n_Lenght_X >  /*3*/n_Limit_x)
// 				{
// 					bCrack = true;
// 					nCntCrkHeight ++;
// 
// 					if(pInspectionInfo->GetChannelNo() == 0)
// 					{
// 						rChippingCcut.right = __max(vctPointChipping.at(k).x, rChippingCcut.right);
// 						rChippingCcut.right = __max(dRotPt.x, rChippingCcut.right);
// 
// 						rChippingCcut.left = __min(vctPointChipping.at(k).x, rChippingCcut.left);
// 						rChippingCcut.left = __min(dRotPt.x, rChippingCcut.left);
// 					}
// 
// 					if(pInspectionInfo->GetChannelNo() == 1)
// 					{
// 						rChippingCcut.right = __max(vctPointChipping.at(k).x, rChippingCcut.right);
// 						rChippingCcut.right = __max(dRotPt.x, rChippingCcut.right);
// 
// 						rChippingCcut.left = __min(vctPointChipping.at(k).x, rChippingCcut.left);
// 						rChippingCcut.left = __min(dRotPt.x, rChippingCcut.left);
// 					}
// 
// 					rChippingCcut.bottom = vctPointChipping.at(k).y;
// 
// 
// 					if(!IsCrackStart)
// 					{
// 						IsCrackStart = true;
// 						rChippingCcut.left = dRotPt.x;
// 						rChippingCcut.top = vctPointChipping.at(k).y;
// 
// 						if(pInspectionInfo->GetChannelNo() == 0)
// 							rChippingCcut.right = dRotPt.x;
// 
// 						if(pInspectionInfo->GetChannelNo() == 1)
// 							rChippingCcut.right = dRotPt.x;
// 
// 
// 						rChippingCcut.bottom = vctPointChipping.at(k).y;
// 					}
// 
// 					if( rChippingCcut.bottom <= vctPointChipping.at(k).y + 0.5 )
// 					{
// 						float nY = ((pInspectionInfo->GetChannelNo() == 0)?pParam->lChippingSizeCcut_Y1:pParam->lChippingSizeCcut_Y2) / pCameraParam->dblRealSizePerPixel;
// 						if(nCntCrkHeight > nY)//((pInspectionInfo->GetChannelNo() == 0)?pParam->lChippingSize_Y1:pParam->lChippingSize_Y2 / pCameraParam->dblRealSizePerPixel))
// 						{
// 							bRtnNG = true;
// 							IsCrack = false;
// 
// 						}
// 					}
// 
// 
// 				}
// 				else 
// 				{					
// 					if( nCntCrkHeight > ((pInspectionInfo->GetChannelNo() == 0)?pParam->lChippingSizeCcut_Y1:pParam->lChippingSizeCcut_Y2 / pCameraParam->dblRealSizePerPixel) )//(((pStructInspect->nCh == 0) ? pParam->dblVerChippingCcut_y_1 : pParam->dblVerChippingCcut_y_2)/m_pVision->GetDeviceManager()->GetCameraModuleOfChannel(0)->GetCameraParamStruct()->dblRealSizePerPixel/((pStructInspect->nCh == 0) ? pParam->lOuterSampling_1 : pParam->lOuterSampling_2)))
// 					{
// 						if(IsCrackStart)
// 						{
// 							bRtnNG = true;
// 							IsCrack = false;
// 							IsCrackStart = false;
// 
// 							float fWidth = ((pInspectionInfo->GetChannelNo() == 0)?pParam->lChippingSizeCcut_X1:pParam->lChippingSizeCcut_X2) / pCameraParam->dblRealSizePerPixel;
// 							float fHeight =((pInspectionInfo->GetChannelNo() == 0)?pParam->lChippingSizeCcut_Y1:pParam->lChippingSizeCcut_Y2) / pCameraParam->dblRealSizePerPixel;
// 
// 
// 							if( (abs(rChippingCcut.right - rChippingCcut.left) > fWidth) &&  (abs(rChippingCcut.bottom - rChippingCcut.top) > fHeight) )
// 							{
// 
// 								rChippingCcut.top = rChippingCcut.top-2;
// 								rChippingCcut.bottom = rChippingCcut.bottom + 2;
// 								m_vctDefectChipping[pInspectionInfo->GetChannelNo()].push_back(rChippingCcut);
// 								m_pVision->WriteLogUser(_T("==========Project========== Ccut Top Chipping - m_vctDefectChipping[0]  :  [%d]"), (size_t)m_vctDefectChipping[0].size());
// 								m_pVision->WriteLogUser(_T("==========Project========== Ccut Top Chipping - m_vctDefectChipping[1]  :  [%d]"), (size_t)m_vctDefectChipping[1].size());
// 								pLayerOperator->DrawRectangle(rChippingCcut, 1, LIGHTRED);
// 								pLayerOperator->DrawString( rChippingCcut.left + 200, rChippingCcut.top, _T("<--Chipping"), LIGHTRED, VISION_LAYER_TRANSPARENCY_COLOR, 20);
// 
// 							}
// 
// 						}
// 					}
// 					else 
// 					{	
// 						nCntCrkHeight = 0;
// 						IsCrack = false;
// 						IsCrackStart = false;
// 					}
// 
// 				}
// 			}
// 		}
// 	}
// 
// 	CRect crCrack;
// 	if(pInspectionInfo->GetChannelNo() == 0)
// 	{
// // 		crCrack.left = __min(dptCrossSubVer.x,dptCrossSubHor.x) + (pParam->dblCcut_LeftTop_Left/ pCameraParam->dblRealSizePerPixel);
// // 		crCrack.top = __min(dptCrossSubVer.y,dptCrossSubHor.y) + (pParam->dblCcut_LeftTop_Top / pCameraParam->dblRealSizePerPixel);
// // 		crCrack.right = __max(dptCrossSubVer.x,dptCrossSubHor.x) + (pParam->dblCcut_LeftTop_Width / pCameraParam->dblRealSizePerPixel);
// // 		crCrack.bottom = __max(dptCrossSubVer.y,dptCrossSubHor.y) + (pParam->dblCcut_LeftTop_Height / pCameraParam->dblRealSizePerPixel);
// 		crCrack.left = __min(dptCrossSubVer.x,dptCrossSubHor.x);
// 		crCrack.top = __min(dptCrossSubVer.y,dptCrossSubHor.y);
// 		crCrack.right = __max(dptCrossSubVer.x,dptCrossSubHor.x);
// 		crCrack.bottom = __max(dptCrossSubVer.y,dptCrossSubHor.y);
// 	}
// 	else
// 	{
// // 		crCrack.left = __min(dptCrossSubVer.x,dptCrossSubHor.x) - (pParam->dblCcut_RightTop_Width / pCameraParam->dblRealSizePerPixel);
// // 		crCrack.top = __min(dptCrossSubVer.y,dptCrossSubHor.y) + (pParam->dblCcut_RightTop_Top / pCameraParam->dblRealSizePerPixel);
// // 		crCrack.right = __max(dptCrossSubVer.x,dptCrossSubHor.x) - (pParam->dblCcut_RightTop_Right / pCameraParam->dblRealSizePerPixel);
// // 		crCrack.bottom = __max(dptCrossSubVer.y,dptCrossSubHor.y) + (pParam->dblCcut_RightTop_Height / pCameraParam->dblRealSizePerPixel);
// 		crCrack.left = __min(dptCrossSubVer.x,dptCrossSubHor.x);
// 		crCrack.top = __min(dptCrossSubVer.y,dptCrossSubHor.y);
// 		crCrack.right = __max(dptCrossSubVer.x,dptCrossSubHor.x);
// 		crCrack.bottom = __max(dptCrossSubVer.y,dptCrossSubHor.y);
// 	}
// 	
// 
// 	if(crCrack.left < 0) crCrack.left = 0;
// 	if(crCrack.top < 0) crCrack.top = 0;
// 	if(crCrack.right > pImgInfo->GetSizeX()-1) crCrack.right = pImgInfo->GetSizeX()-1;
// 	if(crCrack.bottom > pImgInfo->GetSizeY()-1) crCrack.bottom = pImgInfo->GetSizeY()-1;
// 
// 	pLayerOperator->DrawRectangle(crCrack, 1, LIME);
// 
// 	CImageInfo ImgTemp(pInspectionInfo->GetImageInfo());
// 	BYTE* pImgData = ImgTemp.GetBuffer();
// 	int nWidth = ImgTemp.GetSizeX();
// 
// 	CRgn sRgn;
// 	std::vector<DPOINT> vctPolygon;
// 	//	DPOINT dptPolygunTemp;
// 
// 	CRect crRegionPolygon;
// 	ZeroMemory(&crRegionPolygon,sizeof(crRegionPolygon));
// 
// 	crRegionPolygon.left = 10000;
// 	crRegionPolygon.top = 10000;
// 	crRegionPolygon.right = -10000;
// 	crRegionPolygon.bottom = -10000;
// 
// 	if(pInspectionInfo->GetChannelNo() == 0)
// 	{
// 		DPOINT dptCenterCrack;
// 		CAlgOevLineGauge lineCrack;
// 		lineCrack.SetFilteringThreshold(3.f);
// 		lineCrack.SetKnownAngle(false);
// 		lineCrack.SetNumFilteringPasses(0);
// 		lineCrack.SetSamplingStep(1);
// 		lineCrack.SetSmoothing(0);
// 		lineCrack.SetThickness(3);
// 		lineCrack.SetThreshold((pInspectionInfo->GetChannelNo()==0)?pParam->lEdgeGv1:pParam->lEdgeGv2);
// 		lineCrack.SetTolerance(crCcut.Width()/2);
// 		lineCrack.SetLength(crCcut.Height());
// 		lineCrack.SetMinAmplitude(2);
// 
// 		//	lineChipping.SetTransitionType(ETransitionType_Wb);
// 		lineCrack.SetTransitionChoice(ETransitionChoice_NthFromBegin);
// 
// 		if(pInspectionInfo->GetChannelNo() == 0)
// 		{
// 			lineCrack.SetAngle(-90.0f);
// 			lineCrack.SetTransitionType(ETransitionType_Wb/*ETransitionType_Bw*/);
// 		}
// 		else
// 		{
// 			lineCrack.SetAngle(90.0f);
// 			lineCrack.SetTransitionType(ETransitionType_Wb);
// 		}
// 
// 
// 		lineCrack.SetCenterXY(crCcut.left + crCcut.Width()/2,crCcut.top + crCcut.Height()/2);
// 
// 		lineCrack.Measure(pImgInfo);
// 		if(lineCrack.GetScore() < 10)
// 		{
// 			m_pVision->WriteLogUser(_T("Not Find Btm Ccut"));
// 			pLayerOperator->DrawRectangle(crCrack, 1, LIGHTRED);
// 			return false;
// 		}
// 
// 		dptCenterCrack = lineCrack.GetMeasuredCenter();
// 
// 		std::vector<DPOINT> vctPointCrack;
// 		vctPointCrack.clear();
// 		lineCrack.GetMeasuredValidPoints(&vctPointCrack);
// 
// 		for(size_t i=0; i<vctPointCrack.size(); i++)
// 			pLayerAdministrator->DrawCrossLine(vctPointCrack.at(i), 2, 3, true, LIGHTBLUE);
// 
// 		pLayerOperator->DrawCrossLine(lineCrack.GetMeasuredCenter(), 5, 5, true, LIGHTRED);
// 		pLayerOperator->DrawCrossLine(crCrack.left + crCrack.Width()/2,crCrack.top + crCrack.Height()/2, 5, 5, true, LIME);
// 
// 
// 		///////////////////////////////////////////////////////////////////////////////
// 		double dblCcutDistance1, dblCcutDistance2;
// 		dblCcutDistance1 = abs(pParam->dblCcut_DefectArea_Offset1 / sin((lineCrack.GetMeasuredAngle())*(PI/180)));
// 		dblCcutDistance2 = abs(pParam->dblCcut_DefectArea_Offset2 / sin((lineCrack.GetMeasuredAngle())*(PI/180)));
// 
// 		double dblMinPointY = 0;
// 
// 		for(auto iter = vctPointCrack.begin(); iter != vctPointCrack.end(); ++iter)
// 			dblMinPointY = __max(dblMinPointY, iter->y);
// 
// 		if(crCrack.bottom >= dblMinPointY)
// 			crCrack.bottom = dblMinPointY + (pParam->dblCcut_LeftTop_Height / pCameraParam->dblRealSizePerPixel);
// 		else if(crCrack.bottom <= dblMinPointY)
// 			crCrack.bottom = crCrack.bottom + (pParam->dblCcut_LeftTop_Height / pCameraParam->dblRealSizePerPixel);
// 
// 		///////////////////////////////////////////////////////////////////////////////
// 		double dblMinPointX = 0;
// 		//double dblMaxPointX = 0;
// 
// 		for(auto iter = vctPointCrack.begin(); iter != vctPointCrack.end(); ++iter)
// 			dblMinPointX = __max(dblMinPointX, iter->x);
// 
// 
// 		if(crCrack.right >= dblMinPointX)
// 			crCrack.right = dblMinPointX + (pParam->dblCcut_LeftTop_Width / pCameraParam->dblRealSizePerPixel);
// 		else if(crCrack.right < dblMinPointX)
// 			crCrack.right = crCrack.right + (pParam->dblCcut_LeftTop_Width / pCameraParam->dblRealSizePerPixel);
// 		////////////////////////////////////////////////////////////////////////////////
// 
// 		pLayerOperator->DrawRectangle(crCrack, 2, SKYBLUE);
// 
// 		std::vector<POINT> vctPointMask;
// 		vctPointMask.clear();
// 
// 		////////////////////////////////////////////////////////////////////////////////////
// 		for(int i=0; i<crCrack.Height(); i++)
// 		{
// 			int nGap_x = crCrack.Width()/2 - lineCrack.GetMeasuredCenter().x;
// 			int nGap_y = crCrack.Height()/2 - lineCrack.GetMeasuredCenter().y;
// 
// 			dRotPt.x = lineCrack.GetMeasuredCenter().x - (lineCrack.GetMeasuredCenter().y - crCrack.top - i)/tan((lineCrack.GetMeasuredAngle())*(PI/180));
// 			dRotPt.y = crCrack.top + i;
// 
// 			pLayerAdministrator->DrawCrossLine(dRotPt.x,dRotPt.y, 2, 2, true, LIGHTRED);
// 
// 			if(crCrack.left <= dRotPt.x+(dblCcutDistance1 / pCameraParam->dblRealSizePerPixel))
// 			{
// 				for(int x=crCrack.left; x<dRotPt.x+(dblCcutDistance1 / pCameraParam->dblRealSizePerPixel); x++)
// 				{
// 					pLayerAdministrator->DrawCrossLine((double)x,dRotPt.y, 2, 2, true, LIME);
// 					pImgData[(int)(nWidth * dRotPt.y + x)] = 255;
// 				}
// 			}
// 			///////////////////////////////////////////////////////////////////////////////
// 			for(int subX=crCrack.left; subX<crCrack.left + (pParam->dblCcut_LeftTop_Left / pCameraParam->dblRealSizePerPixel); ++subX)
// 			{
// 				pLayerAdministrator->DrawCrossLine((double)subX,dRotPt.y, 2, 2, true, LIME);
// 				pImgData[(int)(nWidth * dRotPt.y + subX)] = 255;
// 			}
// 			///////////////////////////////////////////////////////////////////////////////
// 
// 			///////////////////////////////////////////////////////////////////////////////
// 			if(i <= (pParam->dblCcut_LeftTop_Top / pCameraParam->dblRealSizePerPixel))
// 			{
// 				for(int subY = crCrack.left + (pParam->dblCcut_LeftTop_Left / pCameraParam->dblRealSizePerPixel); subY <= crCrack.right; ++subY)
// 				{
// 					pLayerAdministrator->DrawCrossLine((double)subY,dRotPt.y, 2, 2, true, LIME);
// 					pImgData[(int)(nWidth * dRotPt.y + subY)] = 255;
// 				}
// 			}
// 			///////////////////////////////////////////////////////////////////////////////
// 		}
// 		///////////////////////////////////////////////////////////////////////////////
// 		DPOINT ptTemp;
// 
// 		//		dRotPt.x = lineCrack.GetMeasuredCenter().x - (lineCrack.GetMeasuredCenter().y - crCrack.top - i)/tan((lineCrack.GetMeasuredAngle())*(PI/180));
// 
// 		ptTemp = crCrack.TopLeft();
// 		vctPointMask.push_back(ptTemp);
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		ptTemp.x = crCrack.right;
// 		ptTemp.y = crCrack.top;
// 		vctPointMask.push_back(ptTemp);
// 		//////////////////////////////////////////////////////////////////////////
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		ptTemp.x = crCrack.right;
// 		ptTemp.y = crCrack.top + (pParam->dblCcut_LeftTop_Top / pCameraParam->dblRealSizePerPixel);
// 		vctPointMask.push_back(ptTemp);
// 		//////////////////////////////////////////////////////////////////////////
// 
// 		///////////////////////////////////////////////////////////////////////////////
// 		dRotPt.x = lineCrack.GetMeasuredCenter().x - (lineCrack.GetMeasuredCenter().y - crCrack.top - ((pParam->dblCcut_LeftTop_Top / pCameraParam->dblRealSizePerPixel)))/tan((lineCrack.GetMeasuredAngle())*(PI/180));
// 		ptTemp.x = (dRotPt.x + (dblCcutDistance1 / pCameraParam->dblRealSizePerPixel));
// 		ptTemp.y = crCrack.top + (pParam->dblCcut_LeftTop_Top / pCameraParam->dblRealSizePerPixel);
// 		vctPointMask.push_back(ptTemp);
// 		///////////////////////////////////////////////////////////////////////////////
// 
// 		///////////////////////////////////////////////////////////////////////////////
// 		ptTemp.x = crCrack.left + (pParam->dblCcut_LeftTop_Left / pCameraParam->dblRealSizePerPixel);
// 		//ptTemp.y = crCrack.top + (pParam->dblCcut_LeftBtm_Left / pCameraParam->dblRealSizePerPixel);
// 		for(int i=0; i<crCrack.Height(); ++i)
// 		{
// 			dRotPt.x = lineCrack.GetMeasuredCenter().x - (lineCrack.GetMeasuredCenter().y - crCrack.top - i)/tan((lineCrack.GetMeasuredAngle())*(PI/180));
// 			if(dRotPt.x + (dblCcutDistance1 / pCameraParam->dblRealSizePerPixel) <= crCrack.left + (pParam->dblCcut_LeftTop_Left / pCameraParam->dblRealSizePerPixel))
// 			{
// 				ptTemp.y = crCrack.top + i;
// 				break;
// 			}
// 		}
// 		vctPointMask.push_back(ptTemp);
// 		///////////////////////////////////////////////////////////////////////////////
// 
// 		///////////////////////////////////////////////////////////////////////////////
// 		ptTemp.x = crCrack.left + (pParam->dblCcut_LeftTop_Left / pCameraParam->dblRealSizePerPixel);
// 		ptTemp.y = crCrack.bottom;
// 		vctPointMask.push_back(ptTemp);
// 		///////////////////////////////////////////////////////////////////////////////
// 
// 		///////////////////////////////////////////////////////////////////////////////
// 		ptTemp.x = crCrack.left;
// 		ptTemp.y = crCrack.bottom;
// 		vctPointMask.push_back(ptTemp);
// 		///////////////////////////////////////////////////////////////////////////////
// 
// 
// 		pLayerOperator->DrawPolyline(&vctPointMask, 3, BLUE, true);
// 
// 		POINT* pPt = new POINT[vctPointMask.size()];
// 		if(pPt)
// 		{
// 			for(size_t i = 0; i < vctPointMask.size(); ++i)
// 				pPt[i] = vctPointMask.at(i);
// 
// 			sRgn.CreatePolygonRgn(pPt, vctPointMask.size(), ALTERNATE);
// 
// 			delete [] pPt;
// 			pPt = nullptr;
// 		}
// 		///////////////////////////////////////////////////////////////////////////////
// 	}
// 	else
// 	{
// 		bool bCutGrind = false;
// 		DPOINT dptCenterCrack;
// 		CAlgOevLineGauge lineCrack;
// 		lineCrack.SetFilteringThreshold(3.f);
// 		lineCrack.SetKnownAngle(false);
// 		lineCrack.SetNumFilteringPasses(0);
// 		lineCrack.SetSamplingStep(1);
// 		lineCrack.SetSmoothing(2);
// 		lineCrack.SetThickness(3);
// 		lineCrack.SetThreshold((pInspectionInfo->GetChannelNo()==0)?pParam->lEdgeGv1:pParam->lEdgeGv2);
// 		lineCrack.SetTolerance(crCcut.Width()/2);
// 		lineCrack.SetLength(crCcut.Height());
// 		lineCrack.SetMinAmplitude(2);
// 
// 		//	lineChipping.SetTransitionType(ETransitionType_Wb);
// 		lineCrack.SetTransitionChoice(ETransitionChoice_NthFromBegin);
// 
// 		if(pInspectionInfo->GetChannelNo() == 0)
// 		{
// 			lineCrack.SetAngle(-90.0f);
// 			lineCrack.SetTransitionType(ETransitionType_Wb/*ETransitionType_Bw*/);
// 		}
// 		else
// 		{
// 			lineCrack.SetAngle(90.0f);
// 			lineCrack.SetTransitionType(ETransitionType_Wb);
// 		}
// 
// 
// 		lineCrack.SetCenterXY(crCcut.left + crCcut.Width()/2,crCcut.top + crCcut.Height()/2);
// 
// 		lineCrack.Measure(pImgInfo);
// 		if(lineCrack.GetScore() < 10)
// 		{
// 			m_pVision->WriteLogUser(_T("Not Find Top Ccut"));
// 			pLayerOperator->DrawRectangle(crCrack, 1, LIGHTRED);
// 			return false;
// 		}
// // 		if(lineCrack.GetScore() < 70)
// // 		{
// // 			// 			m_pVision->WriteLogUser(_T("Not Find Btm Ccut"));
// // 			// 			pLayerOperator->DrawRectangle(crCrack, 1, LIGHTRED);
// // 			//return false;
// // 			if(pInspectionInfo->GetChannelNo() == 0)
// // 			{
// // 				lineCrack.SetAngle(-90.0f);
// // 				lineCrack.SetTransitionType(ETransitionType_Wb/*ETransitionType_Bw*/);
// // 			}
// // 			else
// // 			{
// // 				lineCrack.SetAngle(90.0f);
// // 				lineCrack.SetTransitionType(ETransitionType_Wb);
// // 			}
// // 			bCutGrind = true;
// // 			lineCrack.SetCenterXY(crCcut.left + crCcut.Width()/2,crCcut.top + crCcut.Height()/2);
// // 		}
// 
// 		dptCenterCrack = lineCrack.GetMeasuredCenter();
// 
// 		std::vector<DPOINT> vctPointCrack;
// 		vctPointCrack.clear();
// 		lineCrack.GetMeasuredValidPoints(&vctPointCrack);
// 
// 		for(size_t i=0; i<vctPointCrack.size(); i++)
// 			pLayerAdministrator->DrawCrossLine(vctPointCrack.at(i), 2, 3, true, LIME);
// 
// 		pLayerOperator->DrawCrossLine(lineCrack.GetMeasuredCenter(), 5, 5, true, LIGHTRED);
// 		pLayerOperator->DrawCrossLine(crCrack.left + crCrack.Width()/2,crCrack.top + crCrack.Height()/2, 5, 5, true, LIME);
// 
// 
// 		///////////////////////////////////////////////////////////////////////////////
// 		double dblCcutDistance1, dblCcutDistance2;
// 		dblCcutDistance1 = abs(pParam->dblCcut_DefectArea_Offset1 / sin((lineCrack.GetMeasuredAngle())*(PI/180)));
// 		dblCcutDistance2 = abs(pParam->dblCcut_DefectArea_Offset2 / sin((lineCrack.GetMeasuredAngle())*(PI/180)));
// 
// 		if(vctPointCrack.size())
// 		{
// 			double dblMinPointY = 0;
// 
// 			for(auto iter = vctPointCrack.begin(); iter != vctPointCrack.end(); ++iter)
// 				dblMinPointY = __max(dblMinPointY, iter->y);
// 
// 			if(crCrack.bottom >= dblMinPointY)
// 				crCrack.bottom = dblMinPointY + (pParam->dblCcut_RightTop_Height / pCameraParam->dblRealSizePerPixel);
// 			else if(crCrack.bottom < dblMinPointY)
// 				crCrack.bottom = crCrack.bottom - (pParam->dblCcut_RightTop_Height / pCameraParam->dblRealSizePerPixel);
// 		}
// 		///////////////////////////////////////////////////////////////////////////////
// 		if(vctPointCrack.size())
// 		{
// 			double dblMinPointX = INT_MAX;
// 			double dblMaxPointX = 0;
// 
// 			for(auto iter = vctPointCrack.begin(); iter != vctPointCrack.end(); ++iter)
// 			{
// 				dblMinPointX = __min(dblMinPointX, iter->x);
// 				dblMaxPointX = __max(dblMaxPointX, iter->x);
// 			}
// 
// 			if(crCrack.right <= dblMaxPointX)
// 				crCrack.right = dblMaxPointX;
// 			else if(crCrack.right > dblMaxPointX)
// 				crCrack.right = crCrack.right;
// 
// 
// 			if(crCrack.left <= dblMinPointX)
// 				crCrack.left = dblMinPointX - (pParam->dblCcut_RightBtm_Width / pCameraParam->dblRealSizePerPixel);
// 			else if(crCrack.left > dblMinPointX)
// 				crCrack.left = crCrack.left - (pParam->dblCcut_RightBtm_Width / pCameraParam->dblRealSizePerPixel);
// 		}
// 
// 		pLayerOperator->DrawRectangle(crCrack, 1, BLUE);
// 
// 		std::vector<POINT> vctPointMask;
// 		vctPointMask.clear();
// 
// 
// 		///////////////////////////////////////////////////////////////////////////////
// 		for(int i=0; i<crCrack.Height()+1; i++)
// 		{
// 			int nGap_x = crCrack.Width()/2 - lineCrack.GetMeasuredCenter().x;
// 			int nGap_y = crCrack.Height()/2 - lineCrack.GetMeasuredCenter().y;
// 
// 			if(bCutGrind)
// 			{
// 				dRotPt.x = lineCrack.GetMeasuredCenter().x - (lineCrack.GetMeasuredCenter().y - crCrack.top - i)/tan(45*(PI/180));
// 			}
// 			else
// 			{
// 				dRotPt.x = lineCrack.GetMeasuredCenter().x - (lineCrack.GetMeasuredCenter().y - crCrack.top - i)/tan((lineCrack.GetMeasuredAngle())*(PI/180));
// 			}
// 
// 			dRotPt.y = crCrack.top + i;
// 
// 			//			pLayerAdministrator->DrawCrossLine(dRotPt.x,dRotPt.y, 2, 2, true, LIGHTRED);
// 
// 			// 			if(crCrack.right >= dRotPt.x-(pParam->dblCcut_DefectArea_Offset1 / pCameraParam->dblRealSizePerPixel))
// 			// 			{
// 			for(int x=crCrack.right; x>dRotPt.x-(dblCcutDistance1 / pCameraParam->dblRealSizePerPixel); x--)
// 			{
// 				if(x >= crCrack.left)
// 				{
// 					pLayerAdministrator->DrawCrossLine((double)x,dRotPt.y, 2, 2, true, LIME);
// 					pImgData[(int)(nWidth * dRotPt.y + x)] = 255;
// 				}
// 			}
// 			//			}
// 			///////////////////////////////////////////////////////////////////////////////
// 			for(int subX=crCrack.right; subX>crCrack.right - (pParam->dblCcut_RightTop_Right / pCameraParam->dblRealSizePerPixel); --subX)
// 			{
// 				pLayerAdministrator->DrawCrossLine((double)subX,dRotPt.y, 2, 2, true, LIME);
// 				pImgData[(int)(nWidth * dRotPt.y + subX)] = 255;
// 			}
// 			///////////////////////////////////////////////////////////////////////////////
// 			///////////////////////////////////////////////////////////////////////////////
// 			if(i <= ((pParam->dblCcut_RightTop_Top / pCameraParam->dblRealSizePerPixel)))
// 			{
// 				for(int subY = crCrack.right - (pParam->dblCcut_RightTop_Right / pCameraParam->dblRealSizePerPixel); subY >= crCrack.left; --subY)
// 				{
// 					pLayerAdministrator->DrawCrossLine((double)subY,dRotPt.y, 2, 2, true, LIME);
// 					pImgData[(int)(nWidth * dRotPt.y + subY)] = 255;
// 				}
// 			}
// 			///////////////////////////////////////////////////////////////////////////////
// 		}
// 		///////////////////////////////////////////////////////////////////////////////
// 		DPOINT ptTemp;
// 
// 		//		dRotPt.x = lineCrack.GetMeasuredCenter().x - (lineCrack.GetMeasuredCenter().y - crCrack.top - i)/tan((lineCrack.GetMeasuredAngle())*(PI/180));
// 
// 		ptTemp = crCrack.TopLeft();
// 		vctPointMask.push_back(ptTemp);
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		ptTemp.x = crCrack.right;
// 		ptTemp.y = crCrack.top;
// 		vctPointMask.push_back(ptTemp);
// 		//////////////////////////////////////////////////////////////////////////
// 
// 		//////////////////////////////////////////////////////////////////////////
// 		ptTemp.x = crCrack.right;
// 		ptTemp.y = crCrack.bottom;
// 		/*ptTemp.y = crCrack.top + (pParam->dblCcut_LeftTop_Top / pCameraParam->dblRealSizePerPixel);*/
// 		vctPointMask.push_back(ptTemp);
// 		//////////////////////////////////////////////////////////////////////////
// 
// 		///////////////////////////////////////////////////////////////////////////////
// 		ptTemp.x = crCrack.right - (pParam->dblCcut_RightTop_Right / pCameraParam->dblRealSizePerPixel)+1;
// 		ptTemp.y = crCrack.bottom;
// 		// 		dRotPt.x = lineCrack.GetMeasuredCenter().x - (lineCrack.GetMeasuredCenter().y - crCrack.top - ((pParam->dblCcut_LeftTop_Top / pCameraParam->dblRealSizePerPixel)))/tan((lineCrack.GetMeasuredAngle())*(PI/180));
// 		// 		ptTemp.x = (dRotPt.x + (pParam->dblCcut_DefectArea_Offset1 / pCameraParam->dblRealSizePerPixel));
// 		// 		ptTemp.y = crCrack.top + (pParam->dblCcut_LeftTop_Top / pCameraParam->dblRealSizePerPixel);
// 		vctPointMask.push_back(ptTemp);
// 		///////////////////////////////////////////////////////////////////////////////
// 
// 		///////////////////////////////////////////////////////////////////////////////
// 		ptTemp.x = crCrack.right - (pParam->dblCcut_RightTop_Right / pCameraParam->dblRealSizePerPixel)+1;
// 		//ptTemp.y = crCrack.top + (pParam->dblCcut_LeftBtm_Left / pCameraParam->dblRealSizePerPixel);
// 		for(int i=0; i<crCrack.Height(); ++i)
// 		{
// 			dRotPt.x = lineCrack.GetMeasuredCenter().x - (lineCrack.GetMeasuredCenter().y - crCrack.top - i)/tan((lineCrack.GetMeasuredAngle())*(PI/180));
// 			if(dRotPt.x - (dblCcutDistance1 / pCameraParam->dblRealSizePerPixel) >= crCrack.right - (pParam->dblCcut_RightTop_Right / pCameraParam->dblRealSizePerPixel))
// 			{
// 				ptTemp.y = crCrack.top + i -2;
// 				break;
// 			}
// 		}
// 		vctPointMask.push_back(ptTemp);
// 		///////////////////////////////////////////////////////////////////////////////
// 
// 		///////////////////////////////////////////////////////////////////////////////
// 		dRotPt.x = lineCrack.GetMeasuredCenter().x - (lineCrack.GetMeasuredCenter().y - crCrack.top - ((pParam->dblCcut_RightTop_Top / pCameraParam->dblRealSizePerPixel)))/tan((lineCrack.GetMeasuredAngle())*(PI/180));
// 		ptTemp.x = (dRotPt.x - (dblCcutDistance1 / pCameraParam->dblRealSizePerPixel));
// 		ptTemp.y = crCrack.top + (pParam->dblCcut_RightTop_Top / pCameraParam->dblRealSizePerPixel);
// 		vctPointMask.push_back(ptTemp);
// 		///////////////////////////////////////////////////////////////////////////////
// 
// 		///////////////////////////////////////////////////////////////////////////////
// 		ptTemp.x = crCrack.left;
// 		ptTemp.y = crCrack.top + (pParam->dblCcut_RightTop_Top / pCameraParam->dblRealSizePerPixel);
// 		vctPointMask.push_back(ptTemp);
// 		///////////////////////////////////////////////////////////////////////////////
// 
// 
// 		pLayerOperator->DrawPolyline(&vctPointMask, 3, BLUE, true);
// 
// 		POINT* pPt = new POINT[vctPointMask.size()];
// 		if(pPt)
// 		{
// 			for(size_t i = 0; i < vctPointMask.size(); ++i)
// 				pPt[i] = vctPointMask.at(i);
// 
// 			sRgn.CreatePolygonRgn(pPt, vctPointMask.size(), ALTERNATE);
// 
// 			delete [] pPt;
// 			pPt = nullptr;
// 		}
// 		///////////////////////////////////////////////////////////////////////////////
// 	}
// 
// 	CAlgMvtImage aMvt;
// 	CAlgOevImage oev;
// 
// 	int pGV = 0;
// 	aMvt.GetAverageGV(&ImgTemp, crCrack, &pGV);
// 
// 	CAlgOevBlobSingle oevBlobDefect;
// 	switch(pInspectionInfo->GetChannelNo())
// 	{
// 	case 0: oevBlobDefect.SetAbsoluteThreshold(pGV - pParam->lDefectGv1); break;
// 	case 1: oevBlobDefect.SetAbsoluteThreshold(pGV - pParam->lDefectGv2); break;
// 	}
// 
// 	oevBlobDefect.SetMode(EGrayscaleSingleThreshold_Absolute);
// 	oevBlobDefect.SetColorLayer(eBlobColorLayer_Black);
// 
// 	if(oevBlobDefect.Encode(&ImgTemp/*pImgInfo*/, &crCrack))
// 	{
// 		switch(pInspectionInfo->GetChannelNo())
// 		{
// 		case 0:
// 			{
// 				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth/*EFeature_EllipseWidth*/, pParam->lDefectSizeCcut_X1/ pCameraParam->dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
// 				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight/*EFeature_EllipseHeight*/, pParam->lDefectSizeCcut_Y1/ pCameraParam->dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
// 
// 			}
// 			break;
// 		case 1:
// 			{
// 				oevBlobDefect.AddFilter(EFeature_FeretBoxWidth/*EFeature_EllipseWidth*/, pParam->lDefectSizeCcut_X2/ pCameraParam->dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
// 				oevBlobDefect.AddFilter(EFeature_FeretBoxHeight/*EFeature_EllipseHeight*/, pParam->lDefectSizeCcut_Y2/ pCameraParam->dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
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
// 			// 			pLayerOperator->DrawRectangle(crDefect, 1, LIGHTRED);
// 			// 			strNG.Format(_T("<크렉>"));
// 			// 			pLayerOperator->DrawString(crDefect.right, crDefect.top,strNG,LIGHTRED,VISION_LAYER_TRANSPARENCY_COLOR,20);
// 			// 
// 			// 			m_vctDefectCrack[pInspectionInfo->GetChannelNo()].push_back(crDefect/*crRectCrack*/);
// 			if(sRgn.PtInRegion(crDefect.left, crDefect.top) || sRgn.PtInRegion(crDefect.right, crDefect.top) || sRgn.PtInRegion(crDefect.left, crDefect.bottom) || sRgn.PtInRegion(crDefect.right, crDefect.bottom))
// 			{
// 				pLayerOperator->DrawRectangle(crDefect, 1, LIGHTRED);
// // 				CAlgOevImage oevImage;
// // 
// // 				int nBetween = 0, nbelow = 0, nbeove = 0;
// // 
// // 				oevImage.ImagePixelCount(pImgInfo, crDefect, pParam->nMinGV, pParam->nMaxGV, nbelow, nBetween, nbeove);
// 
// // 				if(((double)nBetween / (crDefect.Height() * crDefect.Width())) * 100.0 < pParam->dblGvPercentage)
// // 				{
// 					strNG.Format(_T("<크렉>"));
// 					pLayerOperator->DrawString(crDefect.right, crDefect.top,strNG,LIGHTRED,VISION_LAYER_TRANSPARENCY_COLOR,20);
// 
// 					m_vctDefectCrack[pInspectionInfo->GetChannelNo()].push_back(crDefect/*crRectCrack*/);
// // 				}
// // 				else
// // 				{
// // 					pLayerOperator->DrawRectangle(crDefect, 1, CYAN);
// // 					strNG.Format(_T("<물방울>"));
// // 					pLayerOperator->DrawString(crDefect.right, crDefect.top,strNG,BLUE,VISION_LAYER_TRANSPARENCY_COLOR,20);
// // 				}
// 			}
// 			else if(!sRgn.PtInRegion(crDefect.left, crDefect.top) && !sRgn.PtInRegion(crDefect.right, crDefect.top) && !sRgn.PtInRegion(crDefect.left, crDefect.bottom) && !sRgn.PtInRegion(crDefect.right, crDefect.bottom))
// 			{
// 				pLayerOperator->DrawRectangle(crDefect, 1, BLUE);
// 				strNG.Format(_T("<이물>"));
// 				pLayerOperator->DrawString(crDefect.right, crDefect.top,strNG,BLUE,VISION_LAYER_TRANSPARENCY_COLOR,20);
// 			}
// 		}
// 	}
// 
// //	oev.SaveImage(&ImgTemp, _T("C:\\teast.bmp"));
// 	if(m_pVision->IsAutoMode())
// 	{
// 		if(nShot != 0)
// 		{
// 			m_bGrabForceStop[pInspectionInfo->GetChannelNo()] = true;
// 			m_pVision->WriteLogUser(_T("=======Inspection Error====== GrabEnd is too fast Started Ch : %d"), pInspectionInfo->GetChannelNo());
// 		}
// 	}
// 
// 	m_pVision->WriteLogUser(_T("====Find Ccut Top==== Ccut Find End Ch : &d, Shot : %d"), pInspectionInfo->GetChannelNo(), nShot);
// 	return true;
// }

bool CInspector_Crack::Find_Crack2(Ravid::Algorithms::CRavidImage * pImgInfoData,Ravid::Framework::CRavidImageView * pView, int nShot, CRavidRect<double>* pRect)
{
	EInpLineCam	eID;
	bool bResult = false;

	do
	{
		eID = (EInpLineCam)GetID();
		CRavidPoint<double>rpDraw;
		CRavidRect<double>rrDraw;

		CRavidImage pImgInfo(pImgInfoData);

		//model open

		CRavidImage ImgTemp(pImgInfoData);
		CRavidImage ImgTemp2(pImgInfoData);




		//CAlgMvtMask algMask;
		//int nChNum = nChannel;
		int nBlock = 2500;//2000;
		CRavidRect<double> crInspect(pRect);
		if(nShot == 0)
		{
			if(eID == EInpLineCam::LEFT_VISION)
			{
				crInspect.top = pRect->top + 0.5 / PXL_RESOLUTION;
			}
			else if (eID == EInpLineCam::RIGHT_VISION)
			{
				crInspect.top = pRect->top + 0.5 / PXL_RESOLUTION;
			}
		}

		if(nShot == 20 - 1)
		{
			if (eID == EInpLineCam::LEFT_VISION)
			{
				crInspect.bottom = pRect->bottom - 0.5 / PXL_RESOLUTION;
			}
			else if (eID == EInpLineCam::RIGHT_VISION)
			{
				crInspect.bottom = pRect->bottom - 0.5 / PXL_RESOLUTION;
			}
		}

		int lWidth  = (int)crInspect.GetWidth();
		int lHeight = (int)crInspect.GetHeight();

		int nDevision_X = lWidth / (nBlock - 15) + 1;
		int nDevision_Y = lHeight / (nBlock - 15) + 1;

		LPRECT pCrackRect = new RECT[nDevision_Y];
		memset(pCrackRect, 0x00, sizeof(LPRECT)*nDevision_Y);

		CRavidRect<int>rr;
		CRavidRect<double>rrTemp;

		for(int Dev_y = 0; Dev_y < nDevision_Y; Dev_y++)
		{


			switch(eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				pCrackRect[Dev_y].left  = (LONG)crInspect.left;// + pParam->lInspect_Offset_X;
				pCrackRect[Dev_y].right = (LONG)crInspect.left + 20;
			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{
				pCrackRect[Dev_y].left  = (LONG)crInspect.right - 20;
				pCrackRect[Dev_y].right = (LONG)crInspect.right;
			}
			break;
			}

			if(nShot == 39 && Dev_y == nDevision_Y - 1)
			{
				int z = 0;
			}

			if(Dev_y == nDevision_Y - 1)
			{
				pCrackRect[Dev_y].bottom = (LONG)crInspect.bottom;// - pParam->lInspect_Offset_BtmY;;
				pCrackRect[Dev_y].top	 = (LONG)crInspect.bottom - (LONG)nBlock;
			}
			else
			{
				if(Dev_y == 0)
				{
					pCrackRect[Dev_y].top	 = (LONG)crInspect.top + (LONG)(nBlock*Dev_y) - (LONG)(15 * Dev_y);// + pParam->lInspect_Offset_TopY;										
					pCrackRect[Dev_y].bottom = pCrackRect[Dev_y].top + (LONG)nBlock;
				}
				else
				{
					pCrackRect[Dev_y].top	 = (LONG)crInspect.top + (LONG)(nBlock*Dev_y) - (LONG)(15 * Dev_y);
					pCrackRect[Dev_y].bottom = pCrackRect[Dev_y].top + (LONG)nBlock;
				}

			}

			if(pCrackRect[Dev_y].top < (LONG)crInspect.top)
			{
				pCrackRect[Dev_y].top = (LONG)crInspect.top;
			}

			if(pCrackRect[Dev_y].bottom > (LONG)crInspect.bottom)
			{
				pCrackRect[Dev_y].bottom = (LONG)crInspect.bottom;
			}
			//확인

			rr.left = pCrackRect[Dev_y].left;
			rr.top = pCrackRect[Dev_y].top;
			rr.right = pCrackRect[Dev_y].right;
			rr.bottom = pCrackRect[Dev_y].bottom;

			rrDraw = rr;
			rrDraw.top += (nShot * 5000);
			rrDraw.bottom += (nShot * 5000);

			pView->GetLayer(0)->DrawShape(rrDraw, SKYBLUE, 4);
			//pLayerAdministrator->DrawRectangle(pCrackRect[Dev_y], 4, YELLOW);

			if(Dev_y == nDevision_Y - 1)
			{
				//확인
				//pLayerOperator->DrawRectangle(pCrackRect[Dev_y], 1, YELLOW);
				pView->GetLayer(0)->DrawShape(rrDraw, YELLOW, 1);
			}
		}


		CRavidRect<double> rAlign;
		rAlign.left = 0;
		rAlign.top = /*nShot * */(double)pImgInfo.GetSizeY();
		rAlign.right = (double)pImgInfo.GetSizeX();
		rAlign.bottom = /*(nShot + 1)**/(double)pImgInfo.GetSizeY();

// 		for(int nMask = 0; nMask < 10; nMask++)
// 		{
// 			RECT rRect;
// 
// 			rRect = pModel->ConvertRectStringToRectStructure(pParam->lpszRegionMask[nChNum][nMask]);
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
// 				if(pParam->lMaskUsed[nChNum][nMask] == 1)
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
			lineCrack_Gauge.SetTransitionChoice(CLineGauge::ETransitionChoice_LargestAmplitude);
			lineCrack_Gauge.SetThreshold(15);
			lineCrack_Gauge.SetMinimumAmplitude(2);
			lineCrack_Gauge.SetThickness(3);
			lineCrack_Gauge.SetSamplingStep(1);
			lineCrack_Gauge.SetOutLiersThreshold(1.000);
			lineCrack_Gauge.SetNumOfPass(2);



			rrTemp.left = (double)pCrackRect[Dev_y].left;
			rrTemp.top = (double)pCrackRect[Dev_y].top;
			rrTemp.right = (double)pCrackRect[Dev_y].right;
			rrTemp.bottom = (double)pCrackRect[Dev_y].bottom;

			switch (eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				lineCrack_Gauge.SetMeasurementRegion(&rrTemp, CLineGauge::EDirectionType::EDirectionType_LtoR);

				//lineCrack.SetAngle(-90.0f);
				//lineCrack.SetCenterXY(pCrackRect[Dev_y].left, pCrackRect[Dev_y].top + (pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top) / 2);
			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{
				lineCrack_Gauge.SetMeasurementRegion(&rrTemp, CLineGauge::EDirectionType::EDirectionType_RtoL);

				//lineCrack.SetAngle(90.0f);
				//lineCrack.SetCenterXY(pCrackRect[Dev_y].right, pCrackRect[Dev_y].top + (pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top) / 2);
			}
			break;
			}


			rrDraw = rrTemp;
			rrDraw.top += (nShot * 5000);
			rrDraw.bottom += (nShot * 5000);


			if(lineCrack_Gauge.Measure(pImgInfo, &rrTemp) != EAlgorithmResult_OK)
			{
				//m_pVision->WriteLogUser(_T("Not Find Top Edge %d_%d"), nShot, Dev_y);
				pView->GetLayer(0)->DrawShape(&rrDraw, LIGHTRED, 1);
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
			rpDraw.y += (nShot * 5000);

			pView->GetLayer(0)->DrawShape(rpDraw.MakeCrossHair(), BLACK, 5, true);
			//pLayerOperator->DrawCrossLine(dptCenter, 50, 3, true, LIME);


			if (eID == EInpLineCam::LEFT_VISION)
				m_dblCrackPos[m_lCrackCurveStep] = rpDraw.x;
			if (eID == EInpLineCam::RIGHT_VISION)
				m_dblCrackPos[m_lCrackCurveStep] = rpDraw.x;

			m_lCrackCurveStep++;

			CString strPos;
			strPos.Format(_T("%d"), m_lCrackCurveStep);
			//pView->GetLayer(0)->DrawText(rpDraw,strPos,BLUE,TRANSPARENCY,20);
			//pLayerAdministrator->DrawString(dptCenter.x, dptCenter.y, strPos, BLUE, VISION_LAYER_TRANSPARENCY_COLOR, 20);



			CRavidRect<double> rCrack;
			bool IsCrackStart = false;

			long nCntCrkHeight = 0;
			bool bRtnNG = false;
			bool IsCrack = false;

			for(size_t i = 0; i < vctMeasuredValidPoints.size(); i++)
			{
				//pView->GetLayer(0)->DrawShape(vctMeasuredValidPoints.at(i).MakeCrossHair(),YELLOW,2,true);
				//pLayerAdministrator->DrawCrossLine(vctPointCrack.at(i), 2, 2, true, YELLOW);
			}

			if(nShot == 0)
			{
				if (eID == EInpLineCam::LEFT_VISION)
				{
					if(Dev_y == 0)
					{
						rCrack.top = pCrackRect[Dev_y].top;// + pParam->lInspect_Offset_TopY1/pCameraParam->dblRealSizePerPixel;
						rCrack.bottom = pCrackRect[Dev_y].bottom;
					}
					else
					{
						rCrack.top = pCrackRect[Dev_y].top;
						rCrack.bottom = pCrackRect[Dev_y].bottom;
					}
				}
				else if (eID == EInpLineCam::RIGHT_VISION)
				{
					if(Dev_y == 0)
					{
						rCrack.top = pCrackRect[Dev_y].top;// + pParam->lInspect_Offset_TopY2/pCameraParam->dblRealSizePerPixel;
						rCrack.bottom = pCrackRect[Dev_y].bottom;
					}
					else
					{
						rCrack.top = pCrackRect[Dev_y].top;
						rCrack.bottom = pCrackRect[Dev_y].bottom;
					}
				}

			}
			if(nShot == 20 - 1)
			{
				if(Dev_y == nDevision_Y - 1)
				{
					if (eID == EInpLineCam::LEFT_VISION)
					{
						rCrack.top = pCrackRect[Dev_y].top;
						rCrack.bottom = pCrackRect[Dev_y].bottom;// - pParam->lInspect_Offset_BtmY1/pCameraParam->dblRealSizePerPixel;
					}
					else if (eID == EInpLineCam::RIGHT_VISION)
					{
						rCrack.top = pCrackRect[Dev_y].top;
						rCrack.bottom = pCrackRect[Dev_y].bottom;// - pParam->lInspect_Offset_BtmY2/pCameraParam->dblRealSizePerPixel;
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


			switch(eID)
			{
			case EInpLineCam::LEFT_VISION:
			{
				rCrack.left = dptCenter.x + (0.6 / PXL_RESOLUTION);
				rCrack.right = rCrack.left + (2 / PXL_RESOLUTION);
			}
			break;
			case EInpLineCam::RIGHT_VISION:
			{

				rCrack.right = dptCenter.x - (0.6 / PXL_RESOLUTION);
				rCrack.left = rCrack.right - (2 / PXL_RESOLUTION);;
			}
			break;
			}

			//pView->GetLayer(0)->DrawShape(rCrack,LIME,3);
			//pLayerOperator->DrawRectangle(rCrack, 3, LIME);

			if(nShot == 20 - 1)
			{
				if(Dev_y == nDevision_Y - 1)
				{
					if (eID == EInpLineCam::LEFT_VISION)
					{
						rrDraw = rCrack;
						rrDraw.top += (nShot * 5000);
						rrDraw.bottom += (nShot * 5000);

						pView->GetLayer(0)->DrawShape(rrDraw, DARKGREEN, 3);

						//pLayerOperator->DrawRectangle(rCrack, 2, DARKGREEN);
						//m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - rCrack Area Left : %d"), rCrack.left);
						//m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - rCrack Area Top : %d"), rCrack.top);
						//m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - rCrack Area Right	: %d"), rCrack.right);
						//m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - rCrack Area Bottom : %d"), rCrack.bottom);
					}
				}
			}
			rrDraw = rCrack;
			rrDraw.top += (nShot * 5000);
			rrDraw.bottom += (nShot * 5000);

			pView->GetLayer(0)->DrawShape(rrDraw, LIME, 1);
			//	continue;
			//CAlgMvtImage aMvt;
			//CAlgOevImage oev;
//
			CMultipleVariable mvResult;
			pImgInfo.GetMean(mvResult, &rCrack);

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
			if (eID == EInpLineCam::RIGHT_VISION)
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
				oevLineGrindErrorIn.SetMeasurementRegion(&rCrack, CLineGauge::EDirectionType::EDirectionType_RtoL);
// 				oevLineGrindErrorIn.SetAngle(-90.0f);
// 				oevLineGrindErrorIn.SetCenterXY(pCrackRect[Dev_y].left, pCrackRect[Dev_y].top + (pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top) / 2);

				oevLineGrindErrorIn.Measure(pImgInfo, &rCrack);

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
				oevLineGrindErrorOut.SetMeasurementRegion(&rCrack, CLineGauge::EDirectionType::EDirectionType_LtoR);
				//oevLineGrindErrorOut.SetCenterXY(pCrackRect[Dev_y].left, pCrackRect[Dev_y].top + (pCrackRect[Dev_y].bottom - pCrackRect[Dev_y].top) / 2);

				oevLineGrindErrorOut.Measure(pImgInfo, &rCrack);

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
				rrDraw.top += (nShot * 5000);
				rrDraw.bottom += (nShot * 5000);
				pView->GetLayer(0)->DrawShape(rrDraw, BLUE, 4);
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
// 						oevBlobDefectGrindError.AddFilter(EFeature_FeretBoxWidth, /*pParam->lDefectSize_X1*/0.02 / pCameraParam->dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
// 						oevBlobDefectGrindError.AddFilter(EFeature_FeretBoxHeight, /*pParam->lDefectSize_Y1*/0.07 / pCameraParam->dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
// 					}
// 					break;
// 					case 1:
// 					{
// 						oevBlobDefectGrindError.AddFilter(EFeature_FeretBoxWidth, /*pParam->lDefectSize_X1*/0.02 / pCameraParam->dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
// 						oevBlobDefectGrindError.AddFilter(EFeature_FeretBoxHeight, /*pParam->lDefectSize_Y1*/0.07 / pCameraParam->dblRealSizePerPixel, ESingleThresholdMode_GreaterEqual);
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
			switch(eID)
			{
				//확인해볼 필요 있음.
			case EInpLineCam::LEFT_VISION: oevBlobDefect.SetSingleThreshold(nAvgGV - 35); break;
			case EInpLineCam::RIGHT_VISION: oevBlobDefect.SetSingleThreshold(nAvgGV - 35); break;
			}

			oevBlobDefect.SetLogicalCondition(ELogicalCondition_Less);
			oevBlobDefect.SetMultipleChannelCondition(CConnectedComponent::EMultipleChannelCondition_1);
			if(oevBlobDefect.Encode(&ImgTemp/*pImgInfo*/, &rCrack) == EAlgorithmResult_OK)
			{
				switch(eID)
				{
				case EInpLineCam::LEFT_VISION:
				{

					oevBlobDefect.Filter(CConnectedComponent::EFilterItem_BoundingBoxWidth, 0.3 / PXL_RESOLUTION, ELogicalCondition_LessEqual);
					oevBlobDefect.Filter(CConnectedComponent::EFilterItem_BoundingBoxWidth, 0.035 / PXL_RESOLUTION, ELogicalCondition_LessEqual);

				}
				break;
				case EInpLineCam::RIGHT_VISION:
				{

					oevBlobDefect.Filter(CConnectedComponent::EFilterItem_BoundingBoxWidth, 0.3 / PXL_RESOLUTION, ELogicalCondition_LessEqual);
					oevBlobDefect.Filter(CConnectedComponent::EFilterItem_BoundingBoxWidth, 0.035 / PXL_RESOLUTION, ELogicalCondition_LessEqual);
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

					if(eID == EInpLineCam::LEFT_VISION)
					{
						if(abs(rRectNG.left - rCrack.left) > 2)
						{
							rrDraw = rRectNG;
							rrDraw.top += (nShot * 5000);
							rrDraw.bottom += (nShot * 5000);

// 							m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 CH : 0 Defect OK"));
// 							pLayerOperator->DrawRectangle(*iter, 1, BLUE);
							pView->GetLayer(0)->DrawShape(rrDraw, BLUE, 1);
							strNG.Format(_T("<이물>"));
							pView->GetLayer(0)->DrawText(rrDraw.GetCenter(), strNG, BLUE, TRANSPARENCY, 20/*, false, 0, 0, &asd, 2, 1*/);
							//pLayerOperator->DrawString(rRectNG.right, rRectNG.top, strNG, BLUE, VISION_LAYER_TRANSPARENCY_COLOR, 20);
							continue;
						}
					}
					else if(eID == EInpLineCam::RIGHT_VISION)
					{
						if(abs(rRectNG.right - rCrack.right) > 2)
						{
							rrDraw = rRectNG;
							rrDraw.top += (nShot * 5000);
							rrDraw.bottom += (nShot * 5000);
							pView->GetLayer(0)->DrawShape(rrDraw, BLUE, 1);
// 							m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 CH : 1 Defect OK"));
// 							pLayerOperator->DrawRectangle(*iter, 1, BLUE);
							strNG.Format(_T("<이물>"));
							pView->GetLayer(0)->DrawText(rrDraw.GetCenter(), strNG, BLUE, TRANSPARENCY/*, 20, false, 0, 0, &asd, 2, 1*/);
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
					if (eID == EInpLineCam::LEFT_VISION)
					{
						crRectSub.left = (int)dptCenter.x - 2;
// 						m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - CH : 0 lineCrack GetMeasuredCenter x : %.3f"), dptCenter.x);
// 						m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - CH : 0 crRectSub left : %d"), crRectSub.left);
					}
					else if (eID == EInpLineCam::RIGHT_VISION)
					{
						crRectSub.right = (int)dptCenter.x + 2;
// 						m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - CH : 1 lineCrack GetMeasuredCenter x : %.3f"), dptCenter.x);
// 						m_pVision->WriteLogUser(_T("==========Project========== Before Find Crack2 - CH : 1 crRectSub right : %d"), crRectSub.right);
					}

					crRectSub.top -= 15 / 2;
					crRectSub.bottom += 15 / 2;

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
					switch(eID)
					{
					case EInpLineCam::LEFT_VISION: oevBlobDefectSub.SetSingleThreshold(nAvgGV - 35); break;
					case EInpLineCam::RIGHT_VISION: oevBlobDefectSub.SetSingleThreshold(nAvgGV - 35); break;
					}

					oevBlobDefectSub.SetLogicalCondition(ELogicalCondition_Less);
					oevBlobDefectSub.SetMultipleChannelCondition(CConnectedComponent::EMultipleChannelCondition_1);

					if(oevBlobDefectSub.Encode(&ImgTemp, &crRectSub) == EAlgorithmResult_OK)
					{
						switch(eID)
						{
						case EInpLineCam::LEFT_VISION:
						{
							oevBlobDefectSub.Filter(CConnectedComponent::EFilterItem_BoundingBoxWidth, 1, ELogicalCondition_LessEqual);
							oevBlobDefectSub.Filter(CConnectedComponent::EFilterItem_BoundingBoxWidth, 1, ELogicalCondition_LessEqual);

						}
						break;
						case EInpLineCam::RIGHT_VISION:
						{
							oevBlobDefectSub.Filter(CConnectedComponent::EFilterItem_BoundingBoxWidth, 1, ELogicalCondition_LessEqual);
							oevBlobDefectSub.Filter(CConnectedComponent::EFilterItem_BoundingBoxWidth, 1, ELogicalCondition_LessEqual);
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
							rrDraw.top += (nShot * 5000);
							rrDraw.bottom += (nShot * 5000);

							pView->GetLayer(0)->DrawShape(rrDraw, ORANGE, 1);


							int nObjGap1 = 0;
							int nObjGap2 = 0;
							double dblCrackSizeX1;
							double dblCrackSizeY1;
							double dblCrackSizeCareX1;
							double dblCrackSizeCareY1;
							if(eID == EInpLineCam::LEFT_VISION)
							{
								nObjGap1 = (int)abs(crRectCrack.right - rRectNG.right);
								nObjGap2 = (int)abs(crRectCrack.left - dptCenter.x);
								dblCrackSizeX1 = 0.3   / PXL_RESOLUTION;
								dblCrackSizeY1 = 0.035 / PXL_RESOLUTION;
								dblCrackSizeCareX1 = 1 / PXL_RESOLUTION;
								dblCrackSizeCareY1 = 0.035 / PXL_RESOLUTION;
							}
							else if (eID == EInpLineCam::RIGHT_VISION)
							{
								nObjGap1 = (int)abs(crRectCrack.left - rRectNG.left);
								nObjGap2 = (int)abs(crRectCrack.right - dptCenter.x);
								dblCrackSizeX1 = 0.3	/ PXL_RESOLUTION;
								dblCrackSizeY1 = 0.035	/ PXL_RESOLUTION;
								dblCrackSizeCareX1 = 1	/ PXL_RESOLUTION;
								dblCrackSizeCareY1 = 0.035 / PXL_RESOLUTION;
							}


							if(/*(vctDefectBlackSub.size() <= 1) &&*/ (nObjGap1 < 3) && (nObjGap2 < 3))
							{
								// 							if(((double)nBetween / (rRectNG.Height() * rRectNG.Width())) * 100.0 < pParam->dblGvPercentage)
								// 							{
								m_lNgCnt++;

								if(1)
								{
									//sClientData.m_bUsedCrackCare = true;
									//m_bUsedCrackCare = true;
									if((rRectNG.GetWidth() > dblCrackSizeCareX1) && (rRectNG.GetHeight() > dblCrackSizeCareY1))
									{
										//m_vctDefectCrackCare[nChNum].push_back(rRectNG/*crRectCrack*/);
										rrDraw = rRectNG;
										rrDraw.top += (nShot * 5000);
										rrDraw.bottom += (nShot * 5000);
										pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);

										strNG.Format(_T("<크렉>"));
										pView->GetLayer(0)->DrawText(CRavidPoint<double>(rrDraw.right, rrDraw.top), strNG, LIGHTRED, TRANSPARENCY/*, 20, false, 0, 0, &asd, 2, 1*/);

									}
									else
									{
										//m_vctDefectCrack[nChNum].push_back(rRectNG);
										rrDraw = rRectNG;
										rrDraw.top += (nShot * 5000);
										rrDraw.bottom += (nShot * 5000);
										pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);

										strNG.Format(_T("<크렉Care>"));
										pView->GetLayer(0)->DrawText(rrDraw.GetCenter(), strNG, LIGHTRED, TRANSPARENCY/*, 20, false, 0, 0, &asd, 2, 1*/);

									}
								}
								else
								{
									//m_pVision->WriteLogUser(_T("==========Project========== Un UsedCrackCare"));
									//sClientData.m_bUsedCrackCare = false;
									//m_bUsedCrackCare = false;

									m_vctDefectCrack.push_back(rRectNG/*crRectCrack*/);

									rrDraw = rRectNG;
									rrDraw.top += (nShot * 5000);
									rrDraw.bottom += (nShot * 5000);

									pView->GetLayer(0)->DrawShape(rrDraw, LIGHTRED, 1);

									strNG.Format(_T("<크렉>"));
									pView->GetLayer(0)->DrawText(rrDraw.GetCenter(), strNG, LIGHTRED, TRANSPARENCY/*, 20, false, 0, 0, &asd, 2, 1*/);


								}

							}
							else
							{

								pView->GetLayer(0)->DrawShape(rrDraw, BLUE, 1);
								rrDraw = rRectNG;
								rrDraw.top += (nShot * 5000);
								rrDraw.bottom += (nShot * 5000);

								strNG.Format(_T("<이물>"));

								pView->GetLayer(0)->DrawText(rrDraw.GetCenter(), strNG, BLUE, TRANSPARENCY/*, 20, false, 0, 0, &asd, 2, 1*/);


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


		pView->Invalidate();
	}
	while(false);
	return bResult;
}


void CInspector_Crack::SetInspect(CRavidImage * pImageInfo, int nShot)
{
	EInpLineCam	eID;
	eID = (EInpLineCam)GetID();

	m_csCrackInfo.Lock();
	sImageInspectInfo* psImageInfo = new sImageInspectInfo(pImageInfo, (int)eID, nShot);
	m_deqCrackInfo.push_back(psImageInfo);
	m_csCrackInfo.Unlock();
}

sImageInspectInfo* CInspector_Crack::GetInspect()
{

	sImageInspectInfo* GrabImageInfo = nullptr;

	m_csCrackInfo.Lock();
	do
	{
		if (m_deqCrackInfo.size() <= 0)
			break;

		ZeroMemory(&GrabImageInfo, sizeof(sImageInspectInfo));

		GrabImageInfo = m_deqCrackInfo.front();
		m_deqCrackInfo.pop_front();

	} while (false);
	m_csCrackInfo.Unlock();

	return GrabImageInfo;
}

bool CInspector_Crack::GetInspectSize()
{
	bool bResult = false;

	m_csCrackInfo.Lock();

	if(m_deqCrackInfo.size() > 0)
		bResult = true;
	m_csCrackInfo.Unlock();

	return bResult;
}

void CInspector_Crack::ClearData()
{
	ZeroMemory(&m_dblCrackPos, sizeof(m_dblCrackPos));


	ZeroMemory(&m_lCrackCurveStep, sizeof(m_lCrackCurveStep));
}

void CInspector_Crack::SaveData_Crack_Curve()
{
	CString strApp;
	CString strKey;
	CString strIni;

	EInpLineCam	eID;
	CUtilCommFuncFile commfile;
	CString strFile, strTime;
	CString strPath1, strPath2, strPath3;
	CTime tm = CTime::GetCurrentTime();

	do
	{
		eID = (EInpLineCam)GetID();

		strPath1.Format(_T("D:\\DB"));
		if (!commfile.IsFolderExist(strPath1))
			commfile.MakeFolder(strPath1);


		strTime.Format(_T("\\%04d%02d%02d"), tm.GetYear(), tm.GetMonth(), tm.GetDay());
		strPath2 = strPath1 + strTime;

		if (!commfile.IsFolderExist(strPath2))
		{
			commfile.MakeDirectoryFullPath(strPath2);
		}

		if (eID == EInpLineCam::LEFT_VISION)
			strPath3.Format(_T("%s\\Crack_Curve1"), strPath2);
		else if (eID == EInpLineCam::RIGHT_VISION)
			strPath3.Format(_T("%s\\Crack_Curve2"), strPath2);

		if (!commfile.IsFolderExist(strPath3))
			commfile.MakeFolder(strPath3);


		CString strFileName, strLotName;
		CString strAdd;

		CTime time;
		time = CTime::GetCurrentTime();
		CString strDate, strModel;
		strDate.Format(_T("%s"), time.Format(_T("%y%m%d")));
		strTime.Format(_T("%s"), time.Format(_T("%H%M%S")));

		strPath3.AppendFormat(_T("\\%s"), strDate);
		if (!commfile.IsFolderExist(strPath3))
			commfile.MakeFolder(strPath3);

		strFileName.Format(_T("%s\\%s_CrackCurve_%d.csv"), strPath3, _T("NullGlass"), (int)eID);
		CString strMeasur = _T("");
		CString strCurved = _T("");
		CString strFirst = _T(""), strData = _T("");

		double dbl_Max = -1;
		double dbl_Min = 100000;
		FILE* fp = nullptr;

		for (int i = 0; i < m_lCrackCurveStep; i++)
		{
			strFirst.Format(_T("%.3f\n"), m_dblCrackPos[i] * PXL_RESOLUTION);

			if (m_dblCrackPos[i] * PXL_RESOLUTION > 0)
			{
				dbl_Max = __max(dbl_Max, m_dblCrackPos[i] * PXL_RESOLUTION);
				dbl_Min = __min(dbl_Min, m_dblCrackPos[i] * PXL_RESOLUTION);
			}

			_tfopen_s(&fp, strFileName, _T("at"));
			if (fp)
			{
				fputws(strFirst, fp);
				fclose(fp);
			}
		}

		m_dblMinData = dbl_Min;
		m_dblMaxData = dbl_Max;
		m_dblDiffData = dbl_Max - dbl_Min;

		strMeasur.Format(_T("min:%.3f\tmax:%.3f\tdiff:%.3f\n"), dbl_Min, dbl_Max, dbl_Max - dbl_Min);
		_tfopen_s(&fp, strFileName, _T("at"));
		if (fp)
		{
			fputws(strMeasur, fp);
			fclose(fp);
		}

		strCurved.Format(_T("Curved : %.3f"), dbl_Max - dbl_Min);

	} while (false);

}
