#pragma once

#include "gdiplus.h"
#pragma comment(lib, "gdiplus")
using namespace Gdiplus;

typedef struct sSaveImage
{
	CRavidImage* pImgInfo = nullptr;
	CString strPath;
	void Clear()
	{
		CRavidImage* pImgInfo = nullptr;
		CString strPath = _T("");
	};
}SSaveImage;

typedef struct sSaveLog
{
	CString strItem;
	CString strLog;
	CString strPath;

}SSaveLog;

//////////////////////////////////////////////////////////////////////////
// UtilLog 사용시 GetInstance 함수로 CUtilog 생성자를 생성해 주어야 Thred가 생성 됩니다.
// 프로그램 종료시 DestroyInstance 함수로 CUtilLog 생성자를 소멸 시켜 주어야 합니다.


class CUtilLog
{
//////////////////////////////////////////////////////////////////////////
private:
	// 복사 생성자 삭제
	CUtilLog(CUtilLog const&) = delete;
	// 이동 생성자 삭제
	CUtilLog(CUtilLog&&) = delete;
	// 복사 연산자 삭제
	CUtilLog& operator=(CUtilLog const&) = delete;
	// 이동 생성자 삭제
	CUtilLog& operator=(CUtilLog&&) = delete;
//////////////////////////////////////////////////////////////////////////
private:
// 기본 생성자
	CUtilLog(void);
	// 생성자 변수
	static CUtilLog *instance;

protected:
	virtual ~CUtilLog(void);

public:
	// 생성자 함수
	static CUtilLog* GetInstance();
	// 생성자 소멸 함수
	static void DestroyInstance();

	// 쓰레드 생성
	static bool Initialize();
	// 쓰레드 소멸
	static bool Terminate();

///////////////////////////////////////////////////////////////////////////
// Delete File
private:
	static ThreadContext* m_pThreadDeleteFile			;
	static volatile bool m_bIsThreadDeleteFile			;
	static volatile ULONG m_ulExpirationDate			;
	static volatile bool m_bRecursive					;
	static volatile bool m_bRemoveFileAttribute			;
	static volatile bool m_bLimitDriveVolume			;
	static volatile float m_fDriveVolumeLimitPercentage ;
	static std::vector<CString> m_vctPathList;
	static CCriticalSection m_csDeleteLock;

protected:
	static bool StartDeleteThread();
	static bool StopDeleteThread();

public:
	// 폴더 삭제 여부
	static void SetRecursive(bool bRecursive) { m_bRecursive = bRecursive; }
	// 폴더 속성 변경 여부
	static void SetRemoveFileAttribute(bool bRemoveFileAttribute) { m_bRemoveFileAttribute = bRemoveFileAttribute; }
	// 저장 공간 리미트 사용 여부
	static void SetLimitDriveVolume(bool bSet) { m_bLimitDriveVolume = bSet; }
	// 데이터 저장 기간
	static void SetExpirationDate(ULONG ulDate) { m_ulExpirationDate = ulDate; }
	// 저장 공간 리미트 값 설정
	static void SetDriveVolumeLimitPercentage(float fPercentage) { m_fDriveVolumeLimitPercentage = fPercentage; }
	// 삭제 할 폴더 경로 등록
	static bool AddDeletingFolder(LPCTSTR lpszPath);		

	static bool	IsRecursive() { return m_bRecursive; }
	static bool IsLimitDriveVolume() { return m_bLimitDriveVolume; }
	static bool	IsRemoveFileAttribute() { return m_bRemoveFileAttribute; }
	static ULONG GetExpirationDate() { return m_ulExpirationDate; }
	static double GetUsedDriverPercentage(LPCTSTR lpszDriver);
	static CString GetDriverName(LPCTSTR lpszFile);
	static float GetDriveVolumeLimitPercentage() { return m_fDriveVolumeLimitPercentage; }
	static std::vector<CString>* GetPathList() { return &m_vctPathList; }

//////////////////////////////////////////////////////////////////////////
// Image Thread
private:
	static std::queue<sSaveImage> m_queImageData;
	static CCriticalSection m_csImageLock;

protected:
	static ThreadContext* m_pThreadSaveImage;
	static volatile bool m_bThreadSaveImage;

	static bool StartSaveImageThread();
	static bool StopSaveImageThread();

public:
	// 이미지 저장
	static bool SaveImage(CRavidImage* pImgInfo, CString strPath);		

//////////////////////////////////////////////////////////////////////////
// CSV Thread
private:
	static std::queue<sSaveLog> m_queCsvData;
	static CCriticalSection m_csDataSaveLock;

protected:
	static ThreadContext* m_pThreadSaveLog;
	static volatile bool m_bThreadSaveLog;

	static bool StartSaveLogThread();
	static bool StopSaveLogThread();

	static bool WriteCsvFile(const sSaveLog& sData);

public:
	// CSV 저장
	static bool SaveCsvData(const CString& strItem, const CString& strData, const CString& strPath);		

//////////////////////////////////////////////////////////////////////////
// 모델 Log
public:
	// 파라미터 오픈 시 값 저장.
	static bool SaveOriginalParamData(CModelInfo* pModel);
	// 파라미터 변경 시 값 저장.
	static bool SaveChangeParamData(CModelInfo* pModel);
	// 현재 Open 된 모델.
	//static CModelInfo* GetOpenedModelInfo();

};
