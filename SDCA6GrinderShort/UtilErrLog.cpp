#include "stdafx.h"
#include "UtilErrLog.h"

void SetAlarm(const EErrorPart& ePart, const EErrorNo& eNum)
{
	SErrorInfo sErrorInfo;

	CEventHandlerMain* pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	if (!pHandlerMain)
		return;

	sErrorInfo.eErrorPart = ePart;
	sErrorInfo.eErrorNumber = eNum;
	pHandlerMain->SetDeviceNumFlag(true);
	InsertAlarm(sErrorInfo);
}

void InsertAlarm(SErrorInfo sAlram)
{
	CEventHandlerMain* pHandlerMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
	if (!pHandlerMain)
		return;


	// 일시
	SYSTEMTIME stTime;
	GetLocalTime(&stTime);
	CString strDateTime;
	strDateTime.Format(_T("[%04d-%02d-%02d %02d:%02d:%02d]"), stTime.wYear, stTime.wMonth, stTime.wDay,
		stTime.wHour, stTime.wMinute, stTime.wSecond);


	EErrorPart eErrorPart = sAlram.eErrorPart;
	EErrorNo eErrorNo = sAlram.eErrorNumber;


	CString strPart;
	strPart = GetErrorPart(eErrorPart);

	// 오류명, 조치방법
	CString strError;
	CString strSolve;
	CString strNum;



	switch (eErrorPart)
	{
	case EErrorPart_Hardware:
	{
		if (pHandlerMain->GetDeviceNumFlag())
		{
			int nErrorDeviceNum = sAlram.nErrorCamera;
			strNum.Format(_T("Num [%d] "), nErrorDeviceNum + 1);

			strError.Append(strNum);

			pHandlerMain->SetDeviceNumFlag(false);
		}

		strError.Append(GetStringErrorHardware(eErrorNo));
		strSolve = GetStringSolveHardware(eErrorNo);
	}
	break;

	case EErrorPart_Inspection:
	{
		int nErrorCamera = sAlram.nErrorCamera;
		strNum.Format(_T("Cam [%d] "), nErrorCamera + 1);

		strError.Append(strNum);
		strError.Append(GetStringErrorInspection(eErrorNo));
		strSolve = GetStringSolveInspection(eErrorNo);
	}
	break;

	case EErrorPart_Sequence:
	{
		strError.Append(GetStringErrorSequence(eErrorNo));
		strSolve = GetStringSolveSequence(eErrorNo);
	}
	break;

	case EErrorPart_Common:
	{
		strError.Append(GetStringErrorCommon(eErrorNo));
		strSolve = GetStringSolveCommon(eErrorNo);
	}
	break;

	default:
		break;
	}
	SaveAlarmData(strDateTime, strPart, strError, strSolve);
}

void SaveAlarmData(CString& pDateTime, CString& pPart, CString& pError, CString& pSolve)
{
	do
	{
		CEventHandlerMain* pEventMain = dynamic_cast<CEventHandlerMain*>(CEventHandlerManager::GetEventHandler(eEventHandler_Main));
		if (!pEventMain)
			break;

		//CEventHandlerInspection* pEventInspection = dynamic_cast<CEventHandlerInspection*>(CEventHandlerManager::GetEventHandler(CDefinition::EEventHandler_Inspection));
		//if (!pEventInspection)
		//	break;

		CModelInfo* pModelInfo = pEventMain->GetModelCtrl().GetOpenedModelInfo();
		if (!pModelInfo)
			break;

		if (!pModelInfo->IsOpen())
			break;

		SParameterModelParam sParam;
		if (!pModelInfo->GetData(&sParam, sizeof(sParam)))
			break;


		CTime time;
		time = CTime::GetCurrentTime();

		CString strTime;
		CString strGlassID;
		SAutoRunInfo sAutoGls;
		sAutoGls = pEventMain->GetGlassInfo();

		strGlassID.Format(_T("%s"), sAutoGls.lpszGlassID);

		if (strGlassID.Compare(_T("")) == 0)
		{
			strGlassID = _T("NULL_GLASS");
		}

		CString strFilePath = DF_PATH_ERROR_LOG;// _T("D:\\LOG");
		CUtilCommFuncFile cff;
		if (!cff.IsFolderExist(strFilePath))
			cff.MakeFolder(strFilePath);

		strFilePath.Format(_T("%s01.InspectData"), DF_PATH_ERROR_LOG);
		if (!cff.IsFolderExist(strFilePath))
			cff.MakeFolder(strFilePath);

		//strFilePath.Format(_T("%s\\%s"), strFilePath, strGlassID);
		//if (!cff.IsFolderExist(strFilePath))
		//	cff.MakeFolder(strFilePath);

		strFilePath.AppendFormat(_T("\\%02d_%02d_%02d_%s_AlarmList.csv"), time.GetYear(), time.GetMonth(), time.GetDay(), pModelInfo->GetModelName());

		if (!cff.IsFileExist(strFilePath))
		{
			CString strTitleData;
			strTitleData.Format(_T("Time, Part, Error, GlassID,"));

			strTitleData.AppendFormat(_T("\n"));

			FILE* pFileTitle = nullptr;
			errno_t errCodeTitle = _tfopen_s(&pFileTitle, strFilePath, _T("wt"));
			if (!errCodeTitle)
			{
				if (&pFileTitle)
				{
					_fputts(strTitleData, pFileTitle);
					fclose(pFileTitle);
				}
			}
		}

		CString strWriteData;
		strTime.Format(_T("%02d:%02d:%02d"), time.GetHour(), time.GetMinute(), time.GetSecond());

		strWriteData.Format(_T("%s, "), pDateTime);

		strWriteData.AppendFormat(_T("%s, "), pPart);

		strWriteData.AppendFormat(_T("%s, "), pError);

		strWriteData.AppendFormat(_T("%s, "), strGlassID);

		strWriteData.AppendFormat(_T("\n"));

		FILE* pFileData = nullptr;
		errno_t errCodeData = _tfopen_s(&pFileData, strFilePath, _T("at"));
		if (!errCodeData)
		{
			if (&pFileData)
			{
				_fputts(strWriteData, pFileData);
				fclose(pFileData);
			}
		}
	} while (false);
}
