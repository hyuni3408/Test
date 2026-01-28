#pragma once

#ifndef __AFXWIN_H__
	#error "PCH에 대해 이 파일을 포함하기 전에 'stdafx.h'를 포함합니다."
#endif

#include "resource.h"
#include "SDCA6GrinderShort_Extern.h"

class CSDCA6GrinderShort : public CWinAppEx
{
public:
	CSDCA6GrinderShort();

public:
	virtual BOOL InitInstance();
	virtual int ExitInstance();

	CEventHandlerMain* GetEvtMain();


private:
	CString m_strVer = _T(__DATE__);

public:
	CString GetVerStr()const { return m_strVer; }

	word GetPcTemp();
	bool m_bTest = false;

	DECLARE_MESSAGE_MAP()
	virtual BOOL PreTranslateMessage(MSG* pMsg);


private:
	ULONG_PTR m_gdiplusToken;
};

extern CSDCA6GrinderShort theApp;



// - 화면 구성 - 
// 뷰 : Crak, Chipping
// 폼 : 이미지 영역의 검사 파라미터 값, 사행(평해 틀어짐) 정도를 수치 표시


// - 시퀀스 실행 - 
//Start => Server PC 시작 버튼시 네트워크로 신호 받아 시작.


// - 검사 - 
	// 이물과 크랙 구분
	// CCut에 대한 크랙 검출을 위해 CCut 검사


// Align
// Chipping

// - 검사 데이터 -

	// 수동 검사 시 Client 정지버튼 => 이미지 불러오기후 검사
	// 검사 영역 선택 
	// 검사 이미지 D에 저장

	// CrackData : 개수와 해당 위치좌표, 크기 포함
	// ChippingData : Chipping 갯수, 크기, 좌표 값 저장



	//////////////////////////////////////////////////////////////////////////
	// Crack Curve
	//Crack 검사 좌,우 나눠 저장 좌우 사행에 대한 포지션 위치 편차로 표기

	//Curve Data  검사한 이미지, 검출 데이터 저장.
	// Crack 및 Chipping의 개수와 해당 위치 좌표, 크기 포함

	//////////////////////////////////////////////////////////////////////////
	//Data




	// Crack , Chipping


	// 파라미터, 평행 틀어짐