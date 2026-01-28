#include "stdafx.h"
#include "ModelCtrl.h"



CModelCtrl::CModelCtrl()
{
}

CModelCtrl::~CModelCtrl()
{
}



CModelInfo * CModelCtrl::GetOpenedModelInfo()
{
	CModelInfo* pReturn = nullptr;

	for (int i = 0; i < (int)CModelManager::GetModelInfoCount(); ++i)
	{
		CModelInfo* pModelInfo = CModelManager::GetModelInfo(i);
		if (pModelInfo)
		{
			if (pModelInfo->IsOpen())
			{
				pReturn = pModelInfo;
				break;;
			}
		}
	}

	return pReturn;
}

bool CModelCtrl::SaveLastModel()
{
	bool bReturn = false;
	do
	{
		int nModelNo = 0;
		CString strModelName;
		CModelInfo* pModelInfo = GetOpenedModelInfo();
		if (!pModelInfo)
		{
			nModelNo = 1;
			strModelName.Format(_T("Default Model"));
		}
		else
		{
			nModelNo = pModelInfo->GetModelNumber();
			strModelName = pModelInfo->GetModelName();
		}

		CFileUtility fu;

		CString strFilePath = CModelManager::GetModelRootPath();
		strFilePath.Format(_T("%s\\LastModel.ini"), strFilePath);

		CUtilCommFuncFile cff;
		if (cff.IsFileExist((LPCTSTR)strFilePath))
			cff.FileDelete((LPCTSTR)strFilePath);

		CString strApp;
		CString strKey;
		CString strIni;

		strApp = _T("LAST MODEL");
		strKey = _T("Model Number");

		strIni.Format(_T("%d"), nModelNo);

		if (!cff.WriteInIString(strApp, strKey, strIni, strFilePath))
			break;

		strKey = _T("Model Name");
		strIni.Format(_T("%s"), strModelName);
		if (!cff.WriteInIString(strApp, strKey, strIni, strFilePath))
			break;

		bReturn = true;
	} while (false);

	return bReturn;
}

bool CModelCtrl::OpenLastModel()
{
	bool bReturn = false;
	do
	{
		CUtilCommFuncFile cff;

		CString strFilePath = CModelManager::GetModelRootPath();
		strFilePath.Format(_T("%s\\LastModel.ini"), strFilePath);

		int nModelNumber = 0;

		if (!cff.IsFileExist((LPCTSTR)strFilePath))
		{
			CLogManager::Write(0, _T("[Error] Failed to find Last Model File"));
			SaveLastModel();
			nModelNumber = 1;
		}

		CString strApp;
		CString strKey;

		TCHAR	lpszBuf[256];

		strApp = _T("LAST MODEL");
		strKey = _T("Model Number");

		ZeroMemory(lpszBuf, sizeof(lpszBuf));
		if (!cff.ReadInIString(strApp, strKey, strFilePath, lpszBuf, sizeof(lpszBuf)))
			break;

		cff.INI_GetInfoOfString(lpszBuf, &nModelNumber);

		strKey = _T("Model Name");

		ZeroMemory(lpszBuf, sizeof(lpszBuf));
		if (!cff.ReadInIString(strApp, strKey, strFilePath, lpszBuf, sizeof(lpszBuf)))
			break;

		CString strMsg;
		strMsg.Format(_T("[Last Model] %d - %s"), nModelNumber, lpszBuf);
		CLogManager::Write(0, strMsg);

		CModelManager::OpenModelInfo(nModelNumber);

		bReturn = true;
	} while (false);

	return bReturn;
}

bool CModelCtrl::SaveModelParam(SParameterModelParam sParam)
{
	bool bReturn = false;
	do 
	{
		CModelInfo* pModelInfo = GetOpenedModelInfo();
		if (!pModelInfo)
			break;

 		if (!pModelInfo->SaveData(&sParam, sizeof(sParam)))
 			break;

		bReturn = true;
	} while (false);
	return bReturn;
}

bool CModelCtrl::GetModelParam(SParameterModelParam& sParam)
{
	bool bReturn = false;
	do 
	{
		CModelInfo* pModelInfo = GetOpenedModelInfo();
		if(!pModelInfo)
			break;
		if(!pModelInfo->GetData(&sParam, sizeof(sParam)))
			break;

			bReturn = true;
	} while (false);

	return bReturn;
}
