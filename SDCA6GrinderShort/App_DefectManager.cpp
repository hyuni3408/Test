#include "stdafx.h"
#include "App_DefectManager.h"

//Public Function
double Pixel2Real(double dblPixel, double dblResolution)
{
	double dblReal = 0.;

	dblReal = dblPixel * dblResolution;

	return dblReal;
}

double Real2Pixel(double dblReal, double dblResolution)
{
	double dblPixel = 0.;

	dblPixel = dblReal / dblResolution;

	return dblPixel;
}

double Micro2Mili(double dMicro)
{
	double dMili = 0.;

	dMili = dMicro / 1000.;

	return dMili;
}

double Mili2Micro(double dMili)
{
	double dMicro = 0.;

	dMicro = dMili * 1000.;

	return dMicro;
}

CString	GetDefectName(IN const EDefectType& eType)
{
	CString	stName = _T("");

	do
	{
		switch (eType)
		{
		case EDefectType_Particle:
		{
			stName = _T("이물");
			break;
		}
		case EDefectType_Screach:
		{
			stName = _T("스크래치");
			break;
		}
		case EDefectType_Crack:
		{
			stName = _T("크랙");
			break;
		}
		case EDefectType_Chipping:
		{
			stName = _T("Chipping");
			break;
		}
		case EDefectType_Ccut:
		{
			stName = _T("C-cut");
			break;
		}
		case EDefectType_G_Distance:
		{
			stName = _T("면취");
			break;
		}
		default:
			break;
		}
	} while (false);

	return stName;
}

int	GetDefectNum(IN const CString& strName)
{
	CString	stName = _T("");
	int	nNum = EDefectType_None;

	do
	{
		for (int i = 0; i < EDefectType_MAX; i++)
		{
			if (GetDefectName((EDefectType)i).Compare(strName) == 0)
			{
				nNum = i;
				break;
			}
		}
	} while (false);

	return nNum;
}

CString GetCrackSideName(const int& nObjID)
{
	CString stName = _T("");

	do
	{
		switch ((ELineCamSel)nObjID)
		{
		case ELineCamSel::LEFT_VISION:
		{
			stName = _T("Left");
			break;
		}
		case ELineCamSel::RIGHT_VISION:
		{
			stName = _T("Right");
			break;
		}
		default:
			break;
		}
	} while (false);

	return stName;
}

void Fill_DefectInfoData(OUT int& nDefectCnt, OUT CString& strDefectName, OUT sDefectInfo_s& sDefect, OUT int& nRow, VecString& vec_token)
{
	do
	{
		sDefect.clear();
		if (vec_token.size() == eDefectTitle_MAX_Count)
		{
			for (int nCol = 0; nCol < eDefectTitle_MAX_Count; nCol++)
			{
				switch (nCol)
				{
				case eDefectTitle_No:
				{
					nRow = from_str_to_long(vec_token[nCol]) - 1;
					break;
				}
				case eDefectTitle_Type:
				{
					sDefect.eType = (EDefectType)GetDefectNum(from_str_to_CString(vec_token[nCol]));
					break;
				}
				case eDefectTitle_Type_Cnt:
				{
					nDefectCnt = from_str_to_long(vec_token[nCol]);
					break;
				}
				case eDefectTitle_Grab_Cnt:
				{
					sDefect.nShotNum = from_str_to_long(vec_token[nCol]);
					break;
				}
				case eDefectTitle_Rect_L:
				{
					sDefect.rrDefectArea.left = Real2Pixel(Micro2Mili(from_str_to_double(vec_token[nCol])));
					break;
				}
				case eDefectTitle_Rect_T:
				{
					sDefect.rrDefectArea.top = Real2Pixel(Micro2Mili(from_str_to_double(vec_token[nCol])));
					break;
				}
				case eDefectTitle_Rect_R:
				{
					sDefect.rrDefectArea.right = Real2Pixel(Micro2Mili(from_str_to_double(vec_token[nCol])));
					break;
				}
				case eDefectTitle_Rect_B:
				{
					sDefect.rrDefectArea.bottom = Real2Pixel(Micro2Mili(from_str_to_double(vec_token[nCol])));
					break;
				}
				case eDefectTitle_Defect_SizeX:
				{
					sDefect.nSizeX = from_str_to_long(vec_token[nCol]);
					break;
				}
				case eDefectTitle_Defect_SizeY:
				{
					sDefect.nSizeY = from_str_to_long(vec_token[nCol]);
					break;
				}
				}
			}

		}

	} while (false);
}

bool DefectImageLoad(OUT CRavidImage* Img, IN const int& nCh, IN const CString& strImgPath, IN const CString& strDefectName, IN const int& nRow, IN const int& nDefectCnt)
{
	CString	strDefectImgName = _T("");
	EAlgorithmResult rst;
	CRavidImage		*rImg = nullptr;
	bool bRet = false;

	do
	{
		strDefectImgName.Format(_T("%s\\%d_%s_%s_%d.jpg"), strImgPath, nRow + 1, GetCrackSideName(nCh), strDefectName, nDefectCnt);

		rImg = new CRavidImage;
		rst = rImg->Load(strDefectImgName);
		if (rst == EAlgorithmResult_OK && rImg->IsLoaded() == true)
		{
			Img->Copy(rImg);
			bRet = true;
		}
	} while (false);

	if (rImg != nullptr)
	{
		rImg->Clear();
		delete rImg;
		rImg = nullptr;
	}

	return bRet;
}

CString MergeImgName(CString strFirstName, CString strSecondName)
{
	CString strPathName = _T("");

	strPathName = strFirstName + strSecondName;

	return strPathName;
}

bool FindLastFileName(CString& stFindPathName, const CString& stPathName)
{
	CFileFind	cfile;
	MSG		msg;
	bool bLoop = false;
	int nLoopCnt = 0;
	bool bRet = false;
	do
	{
		stFindPathName = _T("");

		//while (true)
		//{
		bLoop = cfile.FindFile(stPathName);
		while (bLoop)
		{
			while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
			{
				TranslateMessage(&msg);
				DispatchMessage(&msg);
			}

			bLoop = cfile.FindNextFile();

			if (cfile.IsDots())
				continue;

			stFindPathName = cfile.GetFilePath();

		}
		//break;
	//}

		bRet = stFindPathName.Compare(_T("")) != 0 ? true : false;
	} while (false);

	return bRet;
}


#ifdef CLIENT_TYPE
void	GetFilePath_Root(OUT CString& strPath, OUT CString& strDate, OUT CString& strTime)
{
	CUtilCommFuncFile commfile;
	CString strPath1 = _T(""), strPath2 = _T(""), strPath3 = _T(""), strPathLotID = _T("");
	CString	strGlsID = _T(""), strLotID = _T("");

	do
	{
		strPath1.Format(DF_PATH_REPORT_DB);
		if (!commfile.IsFolderExist(strPath1))
			commfile.MakeFolder(strPath1);

		strDate = theApp.GetEvtMain()->GetLogDate();
		strTime = theApp.GetEvtMain()->GetLogTime();
		strPath2 = strPath1 + "\\" + strDate;

		if (!commfile.IsFolderExist(strPath2))
			commfile.MakeDirectoryFullPath(strPath2);

		strLotID = theApp.GetEvtMain()->GetLotID();
		strPathLotID.Format(_T("%s\\%s"), strPath2, strLotID.Compare(_T("")) == 0 ? _T("NULL_LotID") : strLotID);
		if (!commfile.IsFolderExist(strPathLotID))
			commfile.MakeFolder(strPathLotID);

		strGlsID = theApp.GetEvtMain()->GetGlassID();
		strPath3.Format(_T("%s\\%s"), strPathLotID, strGlsID.Compare(_T("")) == 0 ? _T("NULL_GLASS") : strGlsID);
		if (!commfile.IsFolderExist(strPath3))
			commfile.MakeFolder(strPath3);

		if (!commfile.IsFolderExist(strPath3))
		{
			commfile.MakeDirectoryFullPath(strPath3);
		}
		strPath = strPath3;
	} while (false);

}

void GetFilePath_Data(OUT CString& stFilePath, OUT CString& strDate, OUT CString& strTime, IN const CString& stTitle)
{
	CUtilCommFuncFile commfile;
	CString strFile = _T("");
	CString strPath3, strPath4;

	do
	{
		GetFilePath_Root(strPath3, strDate, strTime);

		strPath4.Format(_T("%s\\%s"), strPath3, stTitle);
		if (!commfile.IsFolderExist(strPath4))
			commfile.MakeFolder(strPath4);

		stFilePath = strPath4;
	} while (false);

}

void GetFilePath_Image(OUT CString& strImgPath)
{
	CUtilCommFuncFile commfile;
	CString strFile, strDate;
	CString strPath1, strPath2, strPathLotID, strPath3, strPath4;
	CString	strLotID, strGlassID;

	do
	{
		strPath1.Format(DF_PATH_REPORT_IMG);
		if (!commfile.IsFolderExist(strPath1))
			commfile.MakeFolder(strPath1);

		strDate = theApp.GetEvtMain()->GetLogDate();

		strPath2 = strPath1 + "\\" + strDate;
		if (!commfile.IsFolderExist(strPath2))
			commfile.MakeDirectoryFullPath(strPath2);

		strLotID = theApp.GetEvtMain()->GetLotID();
		if (strLotID.Compare(_T("")) == 0)
			strLotID = _T("NULL_LotID");

		strPathLotID = strPath2 + "\\" + strLotID;
		if (!commfile.IsFolderExist(strPathLotID))
			commfile.MakeDirectoryFullPath(strPathLotID);


		strGlassID = theApp.GetEvtMain()->GetGlassID();
		if (strGlassID.Compare(_T("")) == 0)
			strGlassID = _T("NULL_GLASS");

		strPath3 = strPathLotID + "\\" + strGlassID;
		if (!commfile.IsFolderExist(strPath3))
			commfile.MakeDirectoryFullPath(strPath3);

		strImgPath = strPath3;
	} while (false);
}

void GetFilePath_DefectImage(OUT CString& strImgPath, IN const int& nCh)
{
	CString strPath = _T("");
	CString strPath4 = _T("");
	CUtilCommFuncFile commfile;

	do
	{
		GetFilePath_Image(strPath);
		strPath4.Format(_T("%s\\CrackCurve_%s"), strPath, GetCrackSideName(nCh));

		if (!commfile.IsFolderExist(strPath4))
			commfile.MakeFolder(strPath4);

		strImgPath = strPath4;
	} while (false);

}


//Defect Save Function
void Write_DefectInfoTitle(IN CMVCsvWrite& csvWrite)
{
	CString	strLine = _T("");

	do
	{
		for (int i = 0; i < eDefectTitle_MAX_Count; i++)
		{
			strLine.Append(strDefectTitle[i]);
			if (i != (eDefectTitle_MAX_Count - 1))
				strLine.Append(_T(", "));
		}
		csvWrite.SetLine(strLine);
	} while (false);
}

void Write_DefectInfoData(OUT int&	nDefectCnt, OUT CString& strDefectName, IN sDefectInfo_s& sDefect, IN int& nRow, IN CMVCsvWrite& csvWrite)
{
	CString	strLine = _T("");
	CString stTmp = _T("");

	do
	{
		strLine = _T("");
		nDefectCnt++;
		strDefectName.Format(_T("%s"), GetDefectName(sDefect.eType));

		for (int nCol = 0; nCol < eDefectTitle_MAX_Count; nCol++)
		{
			switch (nCol)
			{
			case eDefectTitle_No:
			{
				stTmp.Format(_T("%d,"), nRow + 1);
				break;
			}
			case eDefectTitle_Type:
			{
				stTmp.Format(_T("%s,"), strDefectName);
				break;
			}
			case eDefectTitle_Type_Cnt:
			{
				stTmp.Format(_T("%d,"), nDefectCnt);
				break;
			}
			case eDefectTitle_Grab_Cnt:
			{
				stTmp.Format(_T("%d,"), sDefect.nShotNum);
				break;
			}
			case eDefectTitle_Center_X:
			{
				stTmp.Format(_T("%.03f,"), Mili2Micro(Pixel2Real(sDefect.rrDefectArea.GetCenter().x)));
				break;
			}
			case eDefectTitle_Center_Y:
			{
				stTmp.Format(_T("%.03f,"), Mili2Micro(Pixel2Real(sDefect.rrDefectArea.GetCenter().y)));
				break;
			}
			case eDefectTitle_Rect_L:
			{
				stTmp.Format(_T("%.03f,"), Mili2Micro(Pixel2Real(sDefect.rrDefectArea.left)));
				break;
			}
			case eDefectTitle_Rect_T:
			{
				stTmp.Format(_T("%.03f,"), Mili2Micro(Pixel2Real(sDefect.rrDefectArea.top)));
				break;
			}
			case eDefectTitle_Rect_R:
			{
				stTmp.Format(_T("%.03f,"), Mili2Micro(Pixel2Real(sDefect.rrDefectArea.right)));
				break;
			}
			case eDefectTitle_Rect_B:
			{
				stTmp.Format(_T("%.03f,"), Mili2Micro(Pixel2Real(sDefect.rrDefectArea.bottom)));
				break;
			}
			case eDefectTitle_Rect_W:
			{
				stTmp.Format(_T("%.03f,"), Mili2Micro(Pixel2Real(sDefect.rrDefectArea.GetWidth())));
				break;
			}
			case eDefectTitle_Rect_H:
			{
				stTmp.Format(_T("%.03f,"), Mili2Micro(Pixel2Real(sDefect.rrDefectArea.GetHeight())));
				break;
			}
			case eDefectTitle_Defect_SizeX:
			{
				stTmp.Format(_T("%d,"), sDefect.nSizeX);
				break;
			}
			case eDefectTitle_Defect_SizeY:
			{
				stTmp.Format(_T("%d,"), sDefect.nSizeY);
				break;
			}
			}

			strLine.Append(stTmp);
			if (nCol != (eDefectTitle_MAX_Count - 1))
				strLine.Append(_T(" "));
		}
		csvWrite.SetLine(strLine);
	} while (false);
}

void CropImageSave(const CString& strPathName, CRavidRect<double> rrPast, CRavidImage* pImg)
{
	CRavidImage*	pCropImg;

	do
	{
		pCropImg = new CRavidImage;
		pImg->Paste(pCropImg, &rrPast);
		pCropImg->Save(strPathName);

		delete pCropImg;
		pCropImg = nullptr;
	} while (false);
}

void DefectImageSave(const int& nCh, CRavidRect<double> rrPast, CRavidImage* pImg, const CString& strImgPath, const CString& strDefectName, const int& nRow, const int& nDefectCnt)
{
	CString	strDefectImgName = _T("");

	do
	{
		strDefectImgName.Format(_T("%s\\%d_%s_%s_%d.jpg"), strImgPath, nRow + 1, GetCrackSideName(nCh), strDefectName, nDefectCnt);
		CropImageSave(strDefectImgName, rrPast, pImg);
	} while (false);

}

void SaveData_DefectInfo(IN const int& nCh, IN vector<sDefectInfo_s>& vecDefect, IN CRavidImage* pImg)
{
	std::string filename;
	CString	strLine = _T("");

	CString	strPath4 = _T(""), strImgPath = _T(""), strDate = _T(""), strTime = _T("");
	CString strFileName = _T("");
	CString	strDefectImgName = _T("");
	CString	strDefectName = _T("");
	CString stTmp = _T("");
	int nSize = 0;

	vector<int>	vecDefectCnt;
	vecDefectCnt.assign(EDefectType_MAX, 0);

	do
	{
		GetFilePath_Data(strPath4, strDate, strTime, _T("CurvedData"));
		GetFilePath_DefectImage(strImgPath, nCh);
		strFileName.Format(_T("%s\\CrackDefect_%s_%s.csv"), strPath4, GetCrackSideName(nCh), strTime);

		filename = CT2A(strFileName);
		CMVCsvWrite csvWrite(filename);

		nSize = (int)vecDefect.size();

		if (nSize > 0)
		{
			//Defect Title 출력
			Write_DefectInfoTitle(csvWrite);

			for (int i = 0; i < nSize; i++)
			{
				//Data 출력
				Write_DefectInfoData(vecDefectCnt[vecDefect[i].eType], strDefectName, vecDefect[i], i, csvWrite);

				//Image 저장
				DefectImageSave(nCh, vecDefect[i].rrCropArea, pImg, strImgPath, strDefectName, i, vecDefectCnt[vecDefect[i].eType]);
			}
		}
	} while (false);
}

void LoadData_DefectInfo(OUT vector<sDefectInfo_s>& vecDefect, OUT vector<CRavidImage*>& vecImg, IN const int& nCh)
{
	std::string filename;
	CString	strLine = _T("");

	CString	strPath4 = _T(""), strImgPath = _T(""), strDate = _T(""), strTime = _T("");
	CString strFileName = _T("");
	CString	strDefectImgName = _T("");
	CString	strDefectName = _T("");
	CString stTmp = _T("");
	VecString vec_token;
	sDefectInfo	sDefect;

	int	nDefectCnt = 0;
	int nSize = 0;
	int nRow = 0;
	int nCount = 0;

	do
	{
		GetFilePath_Data(strPath4, strDate, strTime, _T("CurvedData"));
		GetFilePath_DefectImage(strImgPath, nCh);
		strFileName.Format(_T("%s\\CrackDefect_%s.csv"), strPath4, GetCrackSideName(nCh));

		vecDefect.clear();
		nCount = (int)vecImg.size();
		for (int i = 0; i < nCount; i++)
		{
			if (vecImg[i] != nullptr)
			{
				vecImg[i]->Clear();
				delete vecImg[i];
				vecImg[i] = nullptr;
			}
		}

		filename = CT2A(strFileName);
		vec_token.clear();
		CMVCsvRead csvRead(filename);

		//file Read
		csvRead.GetLine(vec_token);			//Title
		//Data
		while (csvRead.GetLine(vec_token))
		{
			CRavidImage*	ri;
			nDefectCnt = 0;
			sDefect.clear();
			ri = new CRavidImage;

			//Data Fill
			Fill_DefectInfoData(nDefectCnt, strDefectName, sDefect, nRow, vec_token);

			//Image Load
			if (DefectImageLoad(ri, nCh, strImgPath, strDefectName, nRow, nDefectCnt) == true)
			{
				vecDefect.push_back(sDefect);
				vecImg.push_back(ri);
			}
			else
			{
				CLogManager::Write(0, _T("Image Load Fail : Ch(%d), ImgPath(%s), DefectName(%s), Row(%d), DefectCnt(%d)"), nCh, strImgPath, strDefectName, nRow, nDefectCnt);
			}
		}
	} while (false);
}



#else

void GetFilePath_ClientRoot(OUT CString& strPath, IN const int& nClientID, IN const stUnitReport& stReport)
{
	CUtilCommFuncFile commfile;
	CString strPath1 = _T(""), strPath2 = _T(""), strPath3 = _T(""), strPathLotID = _T("");
	CString	strDate = _T(""), strTime = _T("");
	CString	strGlsID = _T(""), strLotID = _T("");

	do
	{
		if (nClientID == EChannel_SOCKET::EChannel_Short)
			strPath1.Format(DF_PATH_REPORT_SHORT_DB);
		else if (nClientID == EChannel_SOCKET::EChannel_Long)
			strPath1.Format(DF_PATH_REPORT_LONG_DB);
		else
			break;

		if (!commfile.IsFolderExist(strPath1))
			break;

		strDate = from_str_to_CString(stReport.strDate);
		strTime = from_str_to_CString(stReport.strTime);
		strPath2 = strPath1 + "\\" + strDate;

		if (!commfile.IsFolderExist(strPath2))
			break;

		strLotID = from_str_to_CString(stReport.strLotID);
		strPathLotID.Format(_T("%s\\%s"), strPath2, strLotID.Compare(_T("")) == 0 ? _T("NULL_LotID") : strLotID);
		if (!commfile.IsFolderExist(strPathLotID))
			break;

		strGlsID = from_str_to_CString(stReport.strGlsID);
		strPath3.Format(_T("%s\\%s"), strPathLotID, strGlsID.Compare(_T("")) == 0 ? _T("NULL_GLASS") : strGlsID);
		if (!commfile.IsFolderExist(strPath3))
			break;

		if (!commfile.IsFolderExist(strPath3))
			break;

		strPath = strPath3;
	} while (false);

}

void GetFilePath_ClientData(OUT CString& stFilePath, IN const int& nClientID, IN const stUnitReport& stReport, IN const CString& stTitle)
{
	CUtilCommFuncFile commfile;
	CString strFile = _T("");
	CString strPath3, strPath4;

	do
	{
		stFilePath = _T("");
		GetFilePath_ClientRoot(strPath3, nClientID, stReport);

		strPath4.Format(_T("%s\\%s"), strPath3, stTitle);
		if (!commfile.IsFolderExist(strPath4))
			break;

		stFilePath = strPath4;
	} while (false);

}

void GetFilePath_ClientImage(OUT CString& strImgPath, IN const int& nClientID, IN const stUnitReport& stReport)
{
	CUtilCommFuncFile commfile;
	CString strFile, strDate;
	CString strPath1, strPath2, strPathLotID, strPath3, strPath4;
	CString	strLotID, strGlassID;

	do
	{
		if (nClientID == EChannel_SOCKET::EChannel_Short)
			strPath1.Format(DF_PATH_REPORT_SHORT_IMG);
		else if (nClientID == EChannel_SOCKET::EChannel_Long)
			strPath1.Format(DF_PATH_REPORT_LONG_IMG);
		else
			break;

		if (!commfile.IsFolderExist(strPath1))
			commfile.MakeFolder(strPath1);

		strDate = from_str_to_CString(stReport.strDate);

		strPath2 = strPath1 + "\\" + strDate;
		if (!commfile.IsFolderExist(strPath2))
			commfile.MakeDirectoryFullPath(strPath2);

		strLotID = from_str_to_CString(stReport.strLotID);
		if (strLotID.Compare(_T("")) == 0)
			strLotID = _T("NULL_LotID");

		strPathLotID = strPath2 + "\\" + strLotID;
		if (!commfile.IsFolderExist(strPathLotID))
			commfile.MakeDirectoryFullPath(strPathLotID);


		strGlassID = from_str_to_CString(stReport.strGlsID);
		if (strGlassID.Compare(_T("")) == 0)
			strGlassID = _T("NULL_GLASS");

		strPath3 = strPathLotID + "\\" + strGlassID;
		if (!commfile.IsFolderExist(strPath3))
			commfile.MakeDirectoryFullPath(strPath3);

		strImgPath = strPath3;
	} while (false);
}

void GetFilePath_ClientDefectImage(OUT CString& strImgPath, IN const int& nClientID, IN const int& nCh, IN const stUnitReport& stReport)
{
	CString strPath = _T("");
	CString strPath4 = _T("");
	CUtilCommFuncFile commfile;

	do
	{
		GetFilePath_ClientImage(strPath, nClientID, stReport);

		strPath4.Format(_T("%s\\CrackCurve_%s"), strPath, GetCrackSideName(nCh));

		if (!commfile.IsFolderExist(strPath4))
			commfile.MakeFolder(strPath4);

		strImgPath = strPath4;
	} while (false);

}



#endif

#ifdef USE_LONG
void GetFilePath_GrindNgImage(OUT CString& strImgPath, IN const CString& strRootPath, IN const int& nCh)
{
	CString strPath = _T("");
	CUtilCommFuncFile commfile;

	do
	{
#ifdef CLIENT_TYPE
		if (strRootPath == _T(""))
			GetFilePath_Image(strPath);
		else
			strPath = strRootPath;
#else
		strPath = strRootPath;
#endif
		switch (nCh)
		{
		case eTop_Distance_NG:
		{
			strImgPath.Format(_T("%s\\Grind_Top"), strPath);
			break;
		}
		case eBtm_Distance_NG:
		{
			strImgPath.Format(_T("%s\\Grind_Btm"), strPath);
			break;
		}
		case eTop_Ccut_NG:
		{
			strImgPath.Format(_T("%s\\Ccut_Top"), strPath);
			break;
		}
		case eBtm_Ccut_NG:
		{
			strImgPath.Format(_T("%s\\Ccut_Btm"), strPath);
			break;
		}
		default:
		{
			strImgPath = strPath;
			break;
		}
		}

		if (!commfile.IsFolderExist(strImgPath))
			commfile.MakeFolder(strImgPath);

	} while (false);
}

void WriteCcutData(IN const CcutPairPtInfo* CcutInfo, IN const CString& strFileName)
{
	std::string filename;
	CString	strLine = _T("");
	CString stTmp = _T("");

	do
	{
		filename = CT2A(strFileName);
		CMVCsvWrite csvWrite(filename);

		for (int i = 0; i < ePosition_MAX; i++)
		{
			strLine = _T("");
			for (int nCol = 0; nCol < GrindCcutCsvCol_MAX2; nCol++)
			{
				switch (nCol)
				{
				case GrindCcutCsvCol_HorPt_X:
				{
					stTmp.Format(_T("%.6f"), CcutInfo[i].rrHorizontalPt.x);
					break;
				}
				case GrindCcutCsvCol_HorPt_Y:
				{
					stTmp.Format(_T("%.6f"), CcutInfo[i].rrHorizontalPt.y);
					break;
				}
				case GrindCcutCsvCol_VerPt_X:
				{
					stTmp.Format(_T("%.6f"), CcutInfo[i].rrVerticalPt.x);
					break;
				}
				case GrindCcutCsvCol_VerPt_Y:
				{
					stTmp.Format(_T("%.6f"), CcutInfo[i].rrVerticalPt.y);
					break;
				}
				case GrindCcutCsvCol_CornerPt_X:
				{
					stTmp.Format(_T("%.6f"), CcutInfo[i].rrCornerPt.x);
					break;
				}
				case GrindCcutCsvCol_CornerPt_Y:
				{
					stTmp.Format(_T("%.6f"), CcutInfo[i].rrCornerPt.y);
					break;
				}
				case GrindCcutCsvCol_CrossPt_X:
				{
					stTmp.Format(_T("%.6f"), CcutInfo[i].rrCrossPt.x);
					break;
				}
				case GrindCcutCsvCol_CrossPt_Y:
				{
					stTmp.Format(_T("%.6f"), CcutInfo[i].rrCrossPt.x);
					break;
				}
				case GrindCcutCsvCol_HorDist:
				{
					stTmp.Format(_T("%.6f"), CcutInfo[i].dHorizontalDist);
					break;
				}
				case GrindCcutCsvCol_VerDist:
				{
					stTmp.Format(_T("%.6f"), CcutInfo[i].dVerticalDist);
					break;
				}
				case GrindCcutCsvCol_CornerDist:
				{
					stTmp.Format(_T("%.6f"), CcutInfo[i].dCornerDist);
					break;
				}
				case GrindCcutCsvCol_Judge:
				{
					stTmp.Format(_T("%s"), ((CcutInfo[i].bGrindNG == true) ? _T("NG") : _T("OK")));
					break;
				}
				}

				strLine.Append(stTmp);
				if (nCol != (GrindCcutCsvCol_MAX2 - 1))
					strLine.Append(_T(" "));
			}
			csvWrite.SetLine(strLine);
		}

	} while (false);
}

bool ReadCcutData(OUT CcutPairPtInfo* CcutInfo, IN const CString& strFileName)
{
	bool bRet = false;
	std::string filename;
	VecString vec_token;
	CString	strLine = _T("");
	int		nIndex = 0;

	do
	{
		filename = CT2A(strFileName);
		vec_token.clear();
		CMVCsvRead csvRead(filename);

		while (csvRead.GetLine(vec_token))
		{
			if (vec_token.size() == GrindCcutCsvCol_MAX)
			{
				CcutInfo[nIndex].rrHorizontalPt.x = from_str_to_double(vec_token[GrindCcutCsvCol_HorPt_X]);
				CcutInfo[nIndex].rrHorizontalPt.y = from_str_to_double(vec_token[GrindCcutCsvCol_HorPt_Y]);
				CcutInfo[nIndex].rrVerticalPt.x = from_str_to_double(vec_token[GrindCcutCsvCol_VerPt_X]);
				CcutInfo[nIndex].rrVerticalPt.y = from_str_to_double(vec_token[GrindCcutCsvCol_VerPt_Y]);
				CcutInfo[nIndex].rrCornerPt.x = from_str_to_double(vec_token[GrindCcutCsvCol_CornerPt_X]);
				CcutInfo[nIndex].rrCornerPt.y = from_str_to_double(vec_token[GrindCcutCsvCol_CornerPt_Y]);
				CcutInfo[nIndex].rrCrossPt.x = from_str_to_double(vec_token[GrindCcutCsvCol_CrossPt_X]);
				CcutInfo[nIndex].rrCrossPt.y = from_str_to_double(vec_token[GrindCcutCsvCol_CrossPt_Y]);

				CcutInfo[nIndex].dHorizontalDist = from_str_to_double(vec_token[GrindCcutCsvCol_HorDist]);
				CcutInfo[nIndex].dVerticalDist = from_str_to_double(vec_token[GrindCcutCsvCol_VerDist]);
				CcutInfo[nIndex].dCornerDist = from_str_to_double(vec_token[GrindCcutCsvCol_CornerDist]);

				CcutInfo[nIndex].bGrindNG = false;
				++nIndex;
			}
			else if (vec_token.size() == GrindCcutCsvCol_MAX2)
			{
				CcutInfo[nIndex].rrHorizontalPt.x = from_str_to_double(vec_token[GrindCcutCsvCol_HorPt_X]);
				CcutInfo[nIndex].rrHorizontalPt.y = from_str_to_double(vec_token[GrindCcutCsvCol_HorPt_Y]);
				CcutInfo[nIndex].rrVerticalPt.x = from_str_to_double(vec_token[GrindCcutCsvCol_VerPt_X]);
				CcutInfo[nIndex].rrVerticalPt.y = from_str_to_double(vec_token[GrindCcutCsvCol_VerPt_Y]);
				CcutInfo[nIndex].rrCornerPt.x = from_str_to_double(vec_token[GrindCcutCsvCol_CornerPt_X]);
				CcutInfo[nIndex].rrCornerPt.y = from_str_to_double(vec_token[GrindCcutCsvCol_CornerPt_Y]);
				CcutInfo[nIndex].rrCrossPt.x = from_str_to_double(vec_token[GrindCcutCsvCol_CrossPt_X]);
				CcutInfo[nIndex].rrCrossPt.y = from_str_to_double(vec_token[GrindCcutCsvCol_CrossPt_Y]);

				CcutInfo[nIndex].dHorizontalDist = from_str_to_double(vec_token[GrindCcutCsvCol_HorDist]);
				CcutInfo[nIndex].dVerticalDist = from_str_to_double(vec_token[GrindCcutCsvCol_VerDist]);
				CcutInfo[nIndex].dCornerDist = from_str_to_double(vec_token[GrindCcutCsvCol_CornerDist]);

				CcutInfo[nIndex].bGrindNG = (vec_token[GrindCcutCsvCol_Judge].compare(CT2A(_T("NG"))) == 0) ? true : false;

				++nIndex;

			}
			vec_token.clear();
		}
		if (nIndex == 0)
			break;
		bRet = true;
	} while (false);

	return bRet;
}

bool CcutImageLoad(OUT CRavidImage* Img, IN const int& nPos, IN const CString& strLoadImgPath)
{
	bool bRet = false;
	CString strPartitial = _T("");
	CString strImgFileName = _T("");
	CString strLoadFileName = _T("");
	CString strType = _T("");
	EAlgorithmResult rt;
	CRavidImage		*rImg = nullptr;

	do
	{
		strType = _T(".jpg");

		if(nPos == ePosition_Top)
			strPartitial.Format(_T("_%d%s"), 0 + 1, strType);
		else
			strPartitial.Format(_T("_%d%s"), DF_GRIND_DATA_COUNT, strType);

		strImgFileName = strLoadImgPath + _T("\\") + _T("Shot");
		strLoadFileName = MergeImgName(strImgFileName, strPartitial);

		rImg = new CRavidImage;
		rt = rImg->Load(strLoadFileName);
		if (rt == EAlgorithmResult_OK && rImg->IsLoaded() == true)
		{
			Img->Copy(rImg);
			bRet = true;
		}
	} while (false);

	return bRet;
}

bool GrindDistImageLoad(OUT CRavidImage* Img, IN const double& dblIdx, IN const CString& strLoadImgPath)
{
	bool bRet = false;
	CString strPartitial = _T("");
	CString strImgFileName = _T("");
	CString strLoadFileName = _T("");
	CString strType = _T("");
	EAlgorithmResult rt;
	CRavidImage		*rImg = nullptr;

	do
	{
		strType = _T(".jpg");

		strPartitial.Format(_T("_%d%s"), (int)dblIdx, strType);

		strImgFileName = strLoadImgPath + _T("\\") + _T("Shot");
		strLoadFileName = MergeImgName(strImgFileName, strPartitial);

		rImg = new CRavidImage;
		rt = rImg->Load(strLoadFileName);
		if (rt == EAlgorithmResult_OK && rImg->IsLoaded() == true)
		{
			Img->Copy(rImg);
			bRet = true;
		}
	} while (false);

	return bRet;
}

bool ReadGrindPairPointData(map<double, FindPairPoint>& mapElement, const CString& stPathName)
{
	bool bRet = false;
	std::string filename;
	VecString vec_token;
	double		dIndex = 0.;
	double		dValue = 0.;
	FindPairPoint fpp;
	CRavidPoint<double>	rp[2];
	CRavidLine<double> rl;

	do
	{
		filename = CT2A(stPathName);
		vec_token.clear();
		CMVCsvRead csvRead(filename);

		while (csvRead.GetLine(vec_token))
		{
			if ((int)vec_token.size() == GrindCsvCol_MAX)
			{
				++dIndex;
				fpp.dDistance = from_str_to_double(vec_token[GrindCsvCol_Calue]);
				fpp.rpInner.x = from_str_to_double(vec_token[GrindCsvCol_InnerX]);
				fpp.rpInner.y = from_str_to_double(vec_token[GrindCsvCol_InnerY]);
				fpp.rpOuter.x = from_str_to_double(vec_token[GrindCsvCol_OuterX]);
				fpp.rpOuter.y = from_str_to_double(vec_token[GrindCsvCol_OuterY]);
				rl = CRavidLine<double>(CRavidPoint<double>(0., 0.), CRavidPoint<double>(0., 0.));
				fpp.rlInner = rl;
				fpp.rlOuter = rl;

				mapElement.insert(std::make_pair(dIndex, fpp));
			}
			else if ((int)vec_token.size() == GrindCsvCol_MAX2)
			{
				++dIndex;
				fpp.dDistance = from_str_to_double(vec_token[GrindCsvCol_Calue]);
				fpp.rpInner.x = from_str_to_double(vec_token[GrindCsvCol_InnerX]);
				fpp.rpInner.y = from_str_to_double(vec_token[GrindCsvCol_InnerY]);
				fpp.rpOuter.x = from_str_to_double(vec_token[GrindCsvCol_OuterX]);
				fpp.rpOuter.y = from_str_to_double(vec_token[GrindCsvCol_OuterY]);
				rp[0].x = from_str_to_double(vec_token[GrindCsvCol_LineInnerX1]);
				rp[0].y = from_str_to_double(vec_token[GrindCsvCol_LineInnerY1]);
				rp[1].x = from_str_to_double(vec_token[GrindCsvCol_LineInnerX2]);
				rp[1].y = from_str_to_double(vec_token[GrindCsvCol_LineInnerY2]);
				rl = CRavidLine<double>(rp[0], rp[1]);;
				fpp.rlInner = rl;
				rp[0].x = from_str_to_double(vec_token[GrindCsvCol_LineOuterX1]);
				rp[0].y = from_str_to_double(vec_token[GrindCsvCol_LineOuterY1]);
				rp[1].x = from_str_to_double(vec_token[GrindCsvCol_LineOuterX2]);
				rp[1].y = from_str_to_double(vec_token[GrindCsvCol_LineOuterY2]);
				rl = CRavidLine<double>(rp[0], rp[1]);;
				fpp.rlOuter = rl;
				fpp.bGrindNG = false;

				mapElement.insert(std::make_pair(dIndex, fpp));
			}
			else if ((int)vec_token.size() == GrindCsvCol_MAX3)
			{
				++dIndex;
				fpp.dDistance = from_str_to_double(vec_token[GrindCsvCol_Calue]);
				fpp.rpInner.x = from_str_to_double(vec_token[GrindCsvCol_InnerX]);
				fpp.rpInner.y = from_str_to_double(vec_token[GrindCsvCol_InnerY]);
				fpp.rpOuter.x = from_str_to_double(vec_token[GrindCsvCol_OuterX]);
				fpp.rpOuter.y = from_str_to_double(vec_token[GrindCsvCol_OuterY]);
				rp[0].x = from_str_to_double(vec_token[GrindCsvCol_LineInnerX1]);
				rp[0].y = from_str_to_double(vec_token[GrindCsvCol_LineInnerY1]);
				rp[1].x = from_str_to_double(vec_token[GrindCsvCol_LineInnerX2]);
				rp[1].y = from_str_to_double(vec_token[GrindCsvCol_LineInnerY2]);
				rl = CRavidLine<double>(rp[0], rp[1]);;
				fpp.rlInner = rl;
				rp[0].x = from_str_to_double(vec_token[GrindCsvCol_LineOuterX1]);
				rp[0].y = from_str_to_double(vec_token[GrindCsvCol_LineOuterY1]);
				rp[1].x = from_str_to_double(vec_token[GrindCsvCol_LineOuterX2]);
				rp[1].y = from_str_to_double(vec_token[GrindCsvCol_LineOuterY2]);
				rl = CRavidLine<double>(rp[0], rp[1]);;
				fpp.rlOuter = rl;
				fpp.bGrindNG = (vec_token[GrindCsvCol_Judge].compare(CT2A(_T("NG"))) == 0) ? true : false;

				mapElement.insert(std::make_pair(dIndex, fpp));
			}

			vec_token.clear();
		}
		if (dIndex == 0)
			break;

		bRet = true;
	} while (false);

	return bRet;
}

#endif



