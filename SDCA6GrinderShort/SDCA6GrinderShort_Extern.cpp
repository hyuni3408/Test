#include "stdafx.h"
#include "SDCA6GrinderShort_Extern.h"

double GetCrossPointQurd(OUT LPDPOINT ptRetVal, DPOINT dptCenter, DPOINT dpt1, double dbangle1, DPOINT dpt2, double dbangle2)
{
	DPOINT dpP1, dpP2;

	dpP1.x = dpt1.x - dptCenter.x;
	dpP1.y = dptCenter.y - dpt1.y;

	dpP2.x = dpt2.x - dptCenter.x;
	dpP2.y = dptCenter.y - dpt2.y;

	double x, y;

	double a1, a2, b1, b2;


	a1 = tan(dbangle1 * (PI / 180));
	a2 = tan(dbangle2 * (PI / 180));

	b1 = dpP1.y - a1 * dpP1.x;
	b2 = dpP2.y - a2 * dpP2.x;

	if (a1 == a2)
		return false;

	x = (b2 - b1) / (a1 - a2);
	y = a1 * x + b1;


	ptRetVal->x = dptCenter.x + x;
	ptRetVal->y = dptCenter.y - y;

	return true;
}


//CString GetCrackSideName(const int& nObjID)
//{
//	CString stName = _T("");
//
//	do
//	{
//		switch ((ELineCamSel)nObjID)
//		{
//		case ELineCamSel::LEFT_VISION:
//		{
//			stName = _T("Left");
//			break;
//		}
//		case ELineCamSel::RIGHT_VISION:
//		{
//			stName = _T("Right");
//			break;
//		}
//		default:
//			break;
//		}
//	} while (false);
//
//	return stName;
//}

CString GetObjectName(int nObjID)
{
	CString stName = _T("");
	do
	{
		stName.Format(_T("[%s] "), GetCrackSideName(nObjID));
	} while (false);

	return stName;
}

CString	GetCameraName(int nID)
{
	CString	stName = _T("");

	do
	{
		switch ((ELineCamSel)nID)
		{
		case ELineCamSel::LEFT_VISION:
		{	stName = _T("좌측 크랙 Cam");		break;	}
		case ELineCamSel::RIGHT_VISION:
		{	stName = _T("우측 크랙 Cam");		break;	}
#ifndef DF_PG_SHORT
		case ELineCamSel::SIDE_VISION:
		{	stName = _T("측면 면취 Cam");		break;	}
		case ELineCamSel::LINE_LEFT:
		{	stName = _T("상부 면취 Cam");		break;	}
		case ELineCamSel::LINE_RIGHT:
		{	stName = _T("하부 면취 Cam");		break;	}
#endif
		default:
			break;
		}
	} while (false);

	return stName;
}

CString GetLightCtrlName(int nID)
{
	CString	stName = _T("");

	do
	{
#ifndef DF_PG_SHORT

		switch (nID)
		{
		case eLightUnit_Crack:
		{	stName = _T("크랙 조명");		break;	}
		case eLightUnit_Side:
		{	stName = _T("측면 조명");		break;	}
		case eLightUnit_Grinder:
		{	stName = _T("면취 조명");		break;	}
		default:
			break;
		}
#else
		stName = _T("크랙 조명");
#endif
	} while (false);
	return stName;
}

CString GetTcpIpName(int nID)
{
	CString	stName = _T("");
	do
	{
		switch (nID)
		{
		case 0:
		{	stName = _T("I/F 통신");		break;	}
		case 1:
		{	stName = _T("Result 통신");		break;	}
		case 2:
		{	stName = _T("Image 통신");		break;	}
		case 3:
		{	stName = _T("Etc 통신");		break;	}
		}
	} while (false);
	return stName;
}

bool GrabDrawShape(CRavidImageView* pView, int nLayer, int nGrabShot, int nSizeY, const RECT* rgDraw, COLORREF clr, int nShapeSize)
{
	bool bRet = false;
	CRavidRect<double>	rrDraw;

	do
	{
		if (pView == nullptr)
			break;

		rrDraw = *rgDraw;
		rrDraw.top += (double)(nGrabShot * nSizeY);
		rrDraw.bottom += (double)(nGrabShot * nSizeY);
		pView->GetLayer(nLayer)->DrawShape(rrDraw, clr, nShapeSize);
		bRet = true;
	} while (false);

	return bRet;
}

bool GrabDrawShapePt(CRavidImageView* pView, int nLayer, int nGrabShot, int nSizeY, const DPOINT* rgPt, COLORREF clr, int nShapeSize)
{
	bool bRet = false;
	CRavidPoint<double>	rrDraw;

	do
	{
		if (pView == nullptr)
			break;
		rrDraw = (DPOINT)*rgPt;
		rrDraw.y += (double)(nGrabShot * nSizeY);
		pView->GetLayer(nLayer)->DrawShape(rrDraw, clr, nShapeSize);
		bRet = true;
	} while (false);

	return bRet;
}

bool SaveInspectImage(int nID, CString& strImgPath, CString&  strTime)
{
	CImageViewCustom* pImgView = nullptr;
	CRavidImage* Img = nullptr;
	bool			bSave = false;
	CString			strImgFileName = _T("");

	do
	{
		pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), (long)nID));

		if (pImgView == nullptr)
			break;

		Img = pImgView->GetImageInfo();

		if (Img == nullptr)
			break;

		switch ((ELineCamSel)nID)
		{
		case ELineCamSel::LEFT_VISION:
		{
			strImgFileName.Format(_T("%s\\%s_%s.bmp"), strImgPath, strTime, GetCrackSideName(nID));
			bSave = true;
			break;
		}
		case ELineCamSel::RIGHT_VISION:
		{
			strImgFileName.Format(_T("%s\\%s_%s.bmp"), strImgPath, strTime, GetCrackSideName(nID));
			bSave = true;
			break;
		}
#ifndef DF_PG_SHORT
		case ELineCamSel::SIDE_VISION:
		{
			strImgFileName.Format(_T("%s\\Side.bmp"), strImgPath);
			bSave = true;
			break;
		}
		case ELineCamSel::LINE_LEFT:
		{
			strImgFileName.Format(_T("%s\\Top.bmp"), strImgPath);
			bSave = true;
			break;
		}
		case ELineCamSel::LINE_RIGHT:
		{
			strImgFileName.Format(_T("%s\\Btm.bmp"), strImgPath);
			bSave = true;
			break;
		}
#endif // 

		default:
			break;
		}

		if (bSave)
		{
			EAlgorithmResult rt;
			rt = Img->Save(strImgFileName);
			CLogManager::Write(0, _T("Img Save : %s (%s)"), strImgFileName, rt == EAlgorithmResult_OK ? _T("Success") : _T("Fail"));
		}

	} while (false);

	return bSave;
}

bool GetInspectImageName(OUT CString& strImgFileName, int nID, const CString& strImgPath)
{
	//CString			strImgFileName = _T("");
	bool bSave = false;

	do
	{
		switch ((ELineCamSel)nID)
		{
		case ELineCamSel::LEFT_VISION:
		{
			strImgFileName.Format(_T("%s\\Left"), strImgPath);
			bSave = true;
			break;
		}
		case ELineCamSel::RIGHT_VISION:
		{
			strImgFileName.Format(_T("%s\\Right"), strImgPath);
			bSave = true;
			break;
		}
		/*case ELineCamSel::SIDE_VISION:
		{
			strImgFileName.Format(_T("%s\\Side"), strImgPath);
			bSave = true;
			break;
		}
		case ELineCamSel::LINE_LEFT:
		{
			strImgFileName.Format(_T("%s\\Top"), strImgPath);
			bSave = true;
			break;
		}
		case ELineCamSel::LINE_RIGHT:
		{
			strImgFileName.Format(_T("%s\\Btm"), strImgPath);
			bSave = true;
			break;
		}
		default:
			break;*/
		}
	} while (false);

	return bSave;
}

int GetPartitialImageCnt(int nID)
{
	int nPartitialCount = 4;

	switch ((ELineCamSel)nID)
	{
	case ELineCamSel::LEFT_VISION:
	case ELineCamSel::RIGHT_VISION:
	{
		nPartitialCount = 4;
		break;
	}
	//case ELineCamSel::LINE_LEFT:
	//case ELineCamSel::LINE_RIGHT:
	//{
	//	nPartitialCount = 1;
	//	break;
	//}
	//case ELineCamSel::SIDE_VISION:
	//{
	//	nPartitialCount = 5;
	//	break;
	//}
	default:
		nPartitialCount = 4;
		break;
	}

	return nPartitialCount;
}

bool SavePartitialInspectImage(int nID, CString& strImgPath)
{
	CImageViewCustom* pImgView = nullptr;
	CRavidImage*	Img = nullptr;
	CRavidImage*	pCropImg = nullptr;
	bool			bSave = false;
	CString			strImgFileName = _T("");
	CString			strSaveFileName = _T("");
	CString			strType = _T("");
	CString			strPartitial = _T("");
	int				nPartitialCount;
	int				nSizeX = 0, nSizeY = 0;
	int				nPartitialY = 0;
	CRavidRect<int>	rr;
	CRavidRect<int>	rrPast;
	EAlgorithmResult rt;

	do
	{
		strType = _T(".jpg");
		bSave = GetInspectImageName(strImgFileName, nID, strImgPath);

		pCropImg = new CRavidImage;
		if (bSave == true)
		{
			pImgView = dynamic_cast<CImageViewCustom*>(CUIManager::FindView(typeid(CImageViewCustom), (long)nID));
			if (pImgView == nullptr)
				break;

			Img = pImgView->GetImageInfo();
			nSizeX = (int)Img->GetSizeX();
			nSizeY = (int)Img->GetSizeY();
			nPartitialCount = GetPartitialImageCnt(nID);
			nPartitialY = nSizeY / nPartitialCount;

			rr.left = 0;
			rr.top = 0;
			rr.right = nSizeX - 1;
			rr.bottom = nPartitialY - 1;

			if (nPartitialCount > 1)
			{
				rrPast = rr;
				for (int i = 0; i < nPartitialCount; i++)
				{
					Img->Paste(pCropImg, &rrPast);
					strPartitial.Format(_T("_%d%s"), i + 1, strType);

					strSaveFileName = MergeImgName(strImgFileName, strPartitial);
					rt = pCropImg->Save(strSaveFileName);
					CLogManager::Write(0, _T("Img Save : %s (%s)"), strSaveFileName, rt == EAlgorithmResult_OK ? _T("Success") : _T("Fail"));
					rrPast.Offset(0, nPartitialY);
				}


			}
			else
			{
				strSaveFileName = MergeImgName(strImgFileName, strType);
				rt = Img->Save(strSaveFileName);
				CLogManager::Write(0, _T("Img Save : %s (%s)"), strSaveFileName, rt == EAlgorithmResult_OK ? _T("Success") : _T("Fail"));
			}
		}
	} while (false);

	if (pCropImg != nullptr)
	{
		delete pCropImg;
		pCropImg = nullptr;
	}

	return bSave;
}


void GenPasteRect(OUT CRavidRect<int>& rrPast, IN const int& nWidth, IN const int& nGrabSize, IN const int& nShot)
{
	rrPast.left = 0;
	rrPast.top = nGrabSize * nShot;
	rrPast.right = (int)nWidth;
	rrPast.bottom = rrPast.top + nGrabSize;
	rrPast.angle = 0;
}

void FillDefectInfo(OUT vector<sDefectInfo_s>& vecDefect, IN const  int& nCh, IN const EDefectType& eType, IN const int& nShot, int nSizeX, int nSizeY, CRavidRect<double> rrArea)
{
	sDefectInfo_s sInfo;
	CRACK_DATA*	pData;
	int	nIntervalX = 0;
	int	nIntervalY = 0;
	double	dblWidth = 0., dblHeight = 0.;

	sInfo.eType = eType;
	sInfo.rrDefectArea = rrArea;
	sInfo.nShotNum = nShot;
	sInfo.nSizeX = nSizeX;
	sInfo.nSizeY = nSizeY;

	dblWidth = rrArea.GetWidth();
	dblHeight = rrArea.GetHeight();

	do
	{
		pData = theApp.GetEvtMain()->GetCrackInspector()->GetCrackData(nCh);

		if (pData == nullptr)
			break;

		switch (eType)
		{
		case EDefectType_Particle:
		{
			nIntervalX = EDefectInterval_Imul_X;
			nIntervalY = EDefectInterval_Imul_Y;
			break;
		}
		case EDefectType_Screach:
		{
			nIntervalX = EDefectInterval_Screach_X;
			nIntervalY = EDefectInterval_Screach_Y;
			break;
		}
		case EDefectType_Crack:
		{
			nIntervalX = EDefectInterval_Crack_X;
			nIntervalY = EDefectInterval_Crack_Y;
			//pData->m_lCrackCnt++;
			break;
		}
		case EDefectType_Chipping:
		{
			nIntervalX = EDefectInterval_Chipping_X;
			nIntervalY = EDefectInterval_Chipping_Y;
			//pData->m_lChippingCnt++;
			break;
		}
		default:
			break;
		}

		sInfo.rrDefectArea.top += (double)(nShot * nSizeY);
		sInfo.rrDefectArea.bottom += (double)(nShot * nSizeY);

		sInfo.rrCropArea = sInfo.rrDefectArea;
		sInfo.rrCropArea.left -= (double)nIntervalX;
		sInfo.rrCropArea.right += (double)nIntervalX;
		sInfo.rrCropArea.top -= (double)nIntervalY;
		sInfo.rrCropArea.bottom += (double)nIntervalY;

		if (sInfo.rrCropArea.left < 0.)
			sInfo.rrCropArea.left = 0.;

		if (sInfo.rrCropArea.right >= (double)nSizeX)
			sInfo.rrCropArea.right = (double)(nSizeX - 1);

		if (sInfo.rrCropArea.top < 0.)
			sInfo.rrCropArea.top = 0.;

		if (sInfo.rrCropArea.bottom >= (double)((DF_CRACK_DATA_COUNT - 1) * (nSizeY - 1)))
			sInfo.rrCropArea.bottom = (double)((DF_CRACK_DATA_COUNT - 1) * (nSizeY - 1));

		vecDefect.push_back(sInfo);

		switch (eType)
		{
		case EDefectType_Crack:
		{
			if ((pData->lCrackCnt + 1) < MAX_CRACK_CNT)
			{
				pData->dbtCrackSize[pData->lCrackCnt].x = dblWidth;
				pData->dbtCrackSize[pData->lCrackCnt].y = dblHeight;
				pData->dptCrackPos[pData->lCrackCnt].x = sInfo.rrDefectArea.GetCenter().x;
				pData->dptCrackPos[pData->lCrackCnt].y = sInfo.rrDefectArea.GetCenter().y;

				pData->lCrackCnt++;
			}
			break;
		}
		case EDefectType_Chipping:
		{
			if ((pData->lChippingCnt + 1) < MAX_CRACK_CNT)
			{
				pData->dbtChippingSize[pData->lChippingCnt].x = dblWidth;
				pData->dbtChippingSize[pData->lChippingCnt].y = dblHeight;
				pData->dptChippingPos[pData->lChippingCnt].x = sInfo.rrDefectArea.GetCenter().x;
				pData->dptChippingPos[pData->lChippingCnt].y = sInfo.rrDefectArea.GetCenter().y;

				pData->lChippingCnt++;
			}
			break;
		}
		case EDefectType_Particle:
		{
			if ((pData->lParticleCnt + 1) < MAX_CRACK_CNT)
			{
				pData->dbtParticleSize[pData->lParticleCnt].x = dblWidth;
				pData->dbtParticleSize[pData->lParticleCnt].y = dblHeight;
				pData->dptParticlePos[pData->lParticleCnt].x = sInfo.rrDefectArea.GetCenter().x;
				pData->dptParticlePos[pData->lParticleCnt].y = sInfo.rrDefectArea.GetCenter().y;

				pData->lParticleCnt++;
			}
			break;
		}
		case EDefectType_Screach:
		{
			if ((pData->lScreachCnt + 1) < MAX_CRACK_CNT)
			{
				pData->dbtScreachSize[pData->lScreachCnt].x = dblWidth;
				pData->dbtScreachSize[pData->lScreachCnt].y = dblHeight;
				pData->dptScreachPos[pData->lScreachCnt].x = sInfo.rrDefectArea.GetCenter().x;
				pData->dptScreachPos[pData->lScreachCnt].y = sInfo.rrDefectArea.GetCenter().y;

				pData->lScreachCnt++;
			}
			break;
		}
		}


	} while (false);
}

void TotalSaveCurveData(IN const int& nCh, IN const double& dblMin, IN const double& dblMax, IN const double& dblCurve)
{
	CUtilCommFuncFile commfile;
	CString strPath1 = _T(""), strPath2 = _T(""), strFile = _T("");
	CString	strGlassID = _T("");
	CString	strDate = _T(""), strTime = _T(""), strFilePath = _T("");
	bool bNoneFile = false;
	std::string filename;
	CString	strLine = _T("");

	do
	{
		strPath1.Format(DF_PATH_REPORT_DB);
		if (!commfile.IsFolderExist(strPath1))
			commfile.MakeFolder(strPath1);

		strDate = theApp.GetEvtMain()->GetLogDate();
		strTime = theApp.GetEvtMain()->GetLogTime2();

		strPath2 = strPath1 + "\\" + strDate;

		if (!commfile.IsFolderExist(strPath2))
		{
			commfile.MakeDirectoryFullPath(strPath2);
		}
		strFile.Format(_T("TotalCurveData_%s.csv"), strDate);
		strFilePath = strPath2 + _T("\\") + strFile;

		if (!commfile.IsFileExist(strFilePath))
		{
			bNoneFile = true;
		}

		strGlassID = theApp.GetEvtMain()->GetGlassID();

		if (strGlassID.Compare(_T("")) == 0)
		{
			strGlassID = _T("NULL_GLASS");
		}

		filename = CT2A(strFilePath);
		CMVCsvWrite csvWrite(filename);

		if (bNoneFile == true)
		{
			strLine = _T("시간, GlassID, 방향, Min, Max, Curve");
			csvWrite.SetLine(strLine);
		}

		strLine.Format(_T("%s, %s, %s, %.03f, %.03f, %.03f"), strTime, strGlassID, GetCrackSideName(nCh), dblMin, dblMax, dblCurve);
		csvWrite.SetLine(strLine);

	} while (false);
}




void FillDefectString(CString& strLine,  IN CRavidRect<double>& rr, IN int& nDftTypeCnt, IN int& nShot, IN CString& strDefectName)
{
	CRavidPoint<double> pt;

	do
	{
		pt = rr.GetCenter();
		strLine.Format(_T("%s, %d, %.03f, %.03f, %.03f, %.03f, %.03f, %.03f, %.03f, %.03f,"),
			strDefectName, nShot,
			Mili2Micro(Pixel2Real(pt.x)), Mili2Micro(Pixel2Real(pt.y)),
			Mili2Micro(Pixel2Real(rr.left)), Mili2Micro(Pixel2Real(rr.top)),
			Mili2Micro(Pixel2Real(rr.right)), Mili2Micro(Pixel2Real(rr.bottom)),
			Mili2Micro(Pixel2Real(rr.GetWidth())),
			Mili2Micro(Pixel2Real(rr.GetHeight())));

	} while (false);
}




