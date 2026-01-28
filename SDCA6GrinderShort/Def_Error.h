 #pragma once

enum EErrorPart
{
	EErrorPart_Hardware,
	EErrorPart_Inspection,
	EErrorPart_Sequence,
	EErrorPart_Common,

	EErrorPart_Count,
};

enum EErrorNo
{
	EErrorSequenceNo_00 = 0,			// Mark Align Grab Error
	EErrorSequenceNo_01,				// Sequence Time Out
	//EErrorSequenceNo_02,				// Align Interlock data reading Error	
	//EErrorSequenceNo_03,				// Edge Align Grab Error
	//EErrorSequenceNo_04,				// Edge Align Inspection Error
	//EErrorSequenceNo_05,				// Chamfer First Grab Error
	//EErrorSequenceNo_06,				// Chamfer Second Grab Error
	//EErrorSequenceNo_07,				// Chamfer Inspection Error
	//EErrorSequenceNo_08,				// Mark To Edge Grab Error
	//EErrorSequenceNo_09,				// Mark To Edge Inspection Error
	//EErrorSequenceNo_10,				// Review Inspection Error

	EErrorSequenceNo_Count,

	EErrorInspectionNo_00 = 0,			// [Common] 글라스를 찾지 못했습니다
	//EErrorInspectionNo_01,				// [Common] 글라스 이미지가 정상적이지 않습니다 (밑단이 보이지 않음)
	//EErrorInspectionNo_02,				// [Chamfer] End line find NG
	//EErrorInspectionNo_03,				// [Chamfer] Top 이미지 없음
	//EErrorInspectionNo_04,				// [Chamfer] Start line find NG
	//EErrorInspectionNo_05,				// [Chamfer] Angle Limit Interlock NG
	//EErrorInspectionNo_06,				// [Top Edge] 상부 엣지 검출 안됨
	//EErrorInspectionNo_07,				// [Top Edge] Align Angle Interlock NG
	//EErrorInspectionNo_08,				// [Side Edge] 글라스가 지정된 크기보다 크게 들어왔습니다
	//EErrorInspectionNo_09,				// [Side Edge] 상부 엣지 검출 실패
	//EErrorInspectionNo_10,				// [Side Edge] 측면 엣지 검출 실패
	//EErrorInspectionNo_11,				// [CCut] 상부 엣지 검출 실패
	//EErrorInspectionNo_12,				// [CCut] 측면 엣지 검출 실패
	//EErrorInspectionNo_13,				// [CCut] 기준치 만큼 C-Cut이 되지 않았습니다
	//EErrorInspectionNo_14,				// [CCut] Diagonal Fail
	//EErrorInspectionNo_15,				// [Align Mark] Not Find Mark
	//EErrorInspectionNo_16,				// [Align Mark] Mark Score Low
	//EErrorInspectionNo_17,				// [Align Mark] Find Line Fail
	//EErrorInspectionNo_18,				// [Align Mark] Find Center ROI Inner Fail
	//EErrorInspectionNo_19,				// [Align Mark] Align Mark NG
	//EErrorInspectionNo_20,				// [MarkToEdge] Blob Fail1
	//EErrorInspectionNo_21,				// [MarkToEdge] Top line find NG

	EErrorInspectionNo_Count,

	EErrorHardwareNo_00 = 0,			// 카메라 연결 상태 Error
	EErrorHardwareNo_01,				// 조명 컨트롤러 연결 상태 Error
	EErrorHardwareNo_02,				// I/O 연결 상태 Error
	EErrorHardwareNo_03,				// TCP 연결 상태 Error
	EErrorHardwareNo_04,				// PLC 연결 상태 Error
	EErrorHardwareNo_05,				// FTP 연결 상태 Error
	EErrorHardwareNo_06,				// FTP 연결 상태 Error
	EErrorHardwareNo_07,				// FTP 연결 상태 Error

	EErrorHardwareNo_Count,

	EErrorCommonNo_00 = 0,				// Offset dY Limit NG
	//EErrorCommonNo_01,					// Offset dX Limit NG
	//EErrorCommonNo_02,					// Offset Th Limit NG
	//EErrorCommonNo_03,					// [Write] Data Send Fail
	//EErrorCommonNo_04,					// [Read] Data Receive Fail

	EErrorCommonNo_Count,
};

struct sErrorMsg
{
//	EErrorNo	eErrorNumber;
	//CString		strErrMsg;
	//CString		strSolveMsg;
	LPCTSTR		strErrMsg;
	LPCTSTR		strSolveMsg;

	sErrorMsg()
	{
		clear();
	}
	sErrorMsg(const sErrorMsg& src)
	{
		//eErrorNumber = src.eErrorNumber;
		//strErrMsg = src.strErrMsg;
		//strSolveMsg = src.strSolveMsg;
	}

	void clear()
	{
		//eErrorNumber = EErrorHardwareNo_00;
		//strErrMsg = _T("");
		//strSolveMsg = _T("");
		//memset(strErrMsg, 0, sizeof(wchar_t) * 256);// = _T("");
		//memset(strSolveMsg, 0, sizeof(wchar_t) * 256);// = _T("");
	}
};

struct SErrorInfo
{
	EErrorPart eErrorPart;
	EErrorNo eErrorNumber;
	int nErrorCamera;

	SErrorInfo()
	{
		clear();
	}

	void clear()
	{
		eErrorPart = EErrorPart_Hardware;
		eErrorNumber = EErrorHardwareNo_00;
		nErrorCamera = 0;
	}
};

static LPCTSTR GetErrorPart(EErrorPart eErrorPart)
{
	static LPCTSTR lpszErrorPart[EErrorPart_Count] =
	{
		_T("Hardware"),
		_T("Inspection"),
		_T("Sequence"),
		_T("Common"),
	};
	return lpszErrorPart[eErrorPart];
};

static LPCTSTR GetStringErrorHardware(EErrorNo eErrorNo) // 00 Hardware
{
	static LPCTSTR lpszError[EErrorHardwareNo_Count] =
	{
		_T("Camera Disconnect Error 발생"),						// 00
		_T("Camera Disconnect Error 해결"),							// 01
		_T("Light Controler Disconnect Error 발생"),				// 02
		_T("Light Controler Disconnect Error 해결"),				// 03
		_T("I/O Disconnect Error 발생"),							// 04
		_T("I/O Disconnect Error 해결"),							// 05
		_T("TCP Disconnect Error 발생"),							// 06
		_T("TCP Disconnect Error 해결"),							// 07
		//_T("PLC Initialize Error"),							// 04
		//_T("FTP Connect Fail"),								// 05
	};

	return lpszError[eErrorNo];
};

static LPCTSTR GetStringSolveHardware(EErrorNo eErrorNo) // 00 Hardware
{
	static LPCTSTR lpszSolve[EErrorHardwareNo_Count] =
	{
		_T("카메라 케이블 / 전원 / 초기화 상태 등을 확인해 주세요."),							 // 00
		_T("조명 RS232케이블 / 전원 / 초기화 상태 등을 확인해 주세요."),						 // 01
		//_T("I/O케이블 / I/O보드 / 초기화 상태 등을 확인해 주세요."),							 // 02
		_T("IP / 렌케이블 / 초기화 상태 등을 확인해 주세요."),									 // 03
		//_T("IP / 렌케이블 / 초기화 상태 등을 확인해 주세요."),									 // 04
		//_T("IP / 렌케이블 등을 확인해 주세요."),												 // 05
	};

	return lpszSolve[eErrorNo];
};

static LPCTSTR GetStringErrorInspection(EErrorNo eErrorNo) // 01 Inspection
{
	static LPCTSTR lpszError[] =
	{
		_T("[Common] 글라스를 찾지 못했습니다"),										// 00
		_T("[Common] 글라스 이미지가 정상적이지 않습니다.(밑단이 보이지 않음)"),			// 01
		_T("[Chamfer] 글라스 Top End line을 찾지 못했습니다."),							// 02
		_T("[Chamfer] Grab Top 이미지가 존재 하지 않습니다."),							// 03
		_T("[Chamfer] 글라스 Top Start line을 찾지 못했습니다."),						// 04
		_T("[Chamfer] 글라스 Angle이 Spec을 벗어났습니다."),							// 05
		_T("[Top Edge] 상부 엣지 검출 안되었습니다."),									// 06
		_T("[Top Edge] 글라스 Align Angle이 Spec을 벗어났습니다."),						// 07
		_T("[Side Edge] 글라스가 지정된 크기보다 크게 들어왔습니다."),						// 08
		_T("[Side Edge] 상부 엣지 검출 안되었습니다."),									// 09
		_T("[Side Edge] 측면 엣지 검출 안되었습니다."),									// 10
		_T("[CCut] 상부 엣지 검출 안되었습니다."),										// 11
		_T("[CCut] 측면 엣지 검출 안되었습니다."),										// 12
		_T("[CCut] 기준치 만큼 C-Cut이 되지 않았습니다."),								// 13
		_T("[CCut] 대각선 검출 안되었습니다."),											// 14
		_T("[Align Mark] 마크를 찾지 못했습니다."),										// 15
		_T("[Align Mark] Mark Score가 Spec보다 낮습니다."),							// 16
		_T("[Align Mark] Mark Line을 찾지 못했습니다."),								// 17
		_T("[Align Mark] Mark 중심이 알맞지 않습니다."),								// 18
		_T("[Align Mark] Align Mark 최종 NG 입니다."),								// 19
		_T("[MarkToEdge] 글라스를 찾지 못했습니다."),									// 20
		_T("[MarkToEdge] 상부 엣지 검출 안되었습니다."),								// 21
	};

	return lpszError[eErrorNo];
};

static LPCTSTR GetStringSolveInspection(EErrorNo eErrorNo) // 01 Inspection
{
	static LPCTSTR lpszSolve[] =
	{
		_T("제품이 정상적으로 들어왔는지 확인 해주세요."),															// 00
		_T("제품이 정상적으로 들어왔는지 확인 해주세요."),															// 01
		_T("검사 이미지 Top End Line이 정상인지 확인 해주세요."),													// 02
		_T("조명 값이 정상인지 확인 해주세요."),																	// 03
		_T("검사 이미지 Top Start Line이 정상인지 확인 해주세요."),												// 04
		_T("제품이 정상적으로 들어왔는지 확인 해주시고 Spec이 얼마나 벗어났는지 확인 해주세요."),						// 05
		_T("Top Edge 파라미터 값들이 정상적인지 확인 해주세요."),													// 06
		_T("제품이 정상적으로 들어왔는지 확인 해주시고 Spec이 얼마나 벗어났는지 확인 해주세요."),						// 07
		_T("제품이 정상적으로 들어왔는지 확인 해주시고 Spec이 얼마나 벗어났는지 확인 해주세요."),						// 08
		_T("Side Edge 상부 파라미터 값들이 정상적인지 확인 해주세요."),											// 09
		_T("Side Edge 측면 파라미터 값들이 정상적인지 확인 해주세요."),											// 10
		_T("CCut 파라미터 값들이 정상적인지 확인 해주세요."),														// 11
		_T("CCut 파라미터 값들이 정상적인지 확인 해주세요."),														// 12
		_T("이미지로 CCut이 기준치 만큼 되었는지 확인 해주시고 CCut 파라미터 값들이 정상적인지 확인 해주세요."),			// 13
		_T("CCut 파라미터 값들이 정상적인지 확인 해주세요."),														// 14
		_T("Mark Teaching을 다시 시도 후 Mark를 찾아주세요."),													// 15
		_T("Mark Score 확인 후 Align Mark 파라미터 값들이 정상인지 확인해주세요."),								// 16
		_T("Mark 이미지 확인 후 Align Mark 파라미터 값들이 정상인지 확인해주세요."),								// 17
		_T("Mark 이미지 확인 후 Align Mark 파라미터 값들이 정상인지 확인해주세요."),								// 18
		_T("Mark 이미지 확인 후 Align Mark 파라미터 값들이 정상인지 확인해주세요."),								// 19
		_T("제품이 정상적으로 들어왔는지 확인 해주세요."),															// 20
		_T("Top Edge 파라미터 값들이 정상적인지 확인 해주세요."),													// 21
	};

	return lpszSolve[eErrorNo];
};

static LPCTSTR GetStringErrorSequence(EErrorNo eErrorNo) // 02 Sequence
{
	static LPCTSTR lpszError[] =
	{
		_T("Sequence Time Out(10 Sec Over) !!!"),	// 00
		_T("Mark Align Inspection End !!!"),		// 01
		_T("Align Interlock data reading Error"),	// 02
		_T("Edge Align Grab End !!!"),				// 03
		_T("Edge Align Inspection End !!!"),		// 04
		_T("Chamfer First Grab End !!!"),			// 05
		_T("Chamfer Second Grab End !!!"),			// 06
		_T("Chamfer Inspection End !!!"),			// 07
		_T("Mark To Edge Grab End !!!"),			// 08
		_T("Mark To Edge Inspection End !!!"),		// 09
		_T("Review Inspection End !!!"),			// 10
	};

	return lpszError[eErrorNo];
};

static LPCTSTR GetStringSolveSequence(EErrorNo eErrorNo) // 02 Sequence
{
	static LPCTSTR lpszSolve[] =
	{
		_T("카메라 케이블 / 전원 / 초기화 상태, 트리거 카운트 등을 확인해 주세요."),   // 00
		_T("Mark Align 검사 Error Log를 확인해 주세요."),						  // 01
		_T("PLC 연결 상태를 확인해 주세요."),									  // 02
		_T("카메라 케이블 / 전원 / 초기화 상태, 트리거 카운트 등을 확인해 주세요."),   // 03
		_T("Edge Align 검사 Error Log를 확인해 주세요."),						  // 04
		_T("카메라 케이블 / 전원 / 초기화 상태, 트리거 카운트 등을 확인해 주세요."),   // 05
		_T("카메라 케이블 / 전원 / 초기화 상태, 트리거 카운트 등을 확인해 주세요."),   // 06
		_T("Chamfer 검사 Error Log를 확인해 주세요."),							  // 07
		_T("카메라 케이블 / 전원 / 초기화 상태, 트리거 카운트 등을 확인해 주세요."),   // 08
		_T("Mark To Edge 검사 Error Log를 확인해 주세요."),					  // 09
		_T("Review 검사 Error Log를 확인해 주세요."),							  // 10
	};

	return lpszSolve[eErrorNo];
};

static LPCTSTR GetStringErrorCommon(EErrorNo eErrorNo) // 03 Common
{
	static LPCTSTR lpszError[] =
	{
		_T("Align 보정 Data Offset dY Limit NG"),				// 00
		_T("Align 보정 Data Offset dX Limit NG"),				// 01
		_T("Align 보정 Data Offset Th Limit NG"),				// 02
		_T("[Vision to PLC] Data Send Fail"),					// 03
		_T("[PLC to Vision] Data Receive Fail"),				// 04
	};

	return lpszError[eErrorNo];
};

static LPCTSTR GetStringSolveCommon(EErrorNo eErrorNo) // 03 Common
{
	static LPCTSTR lpszSolve[] =
	{
		_T("제품이 정상적으로 들어왔는지 확인 해주시고, Align 보정 Data dY Limit 값을 확인해 주세요."),				// 00
		_T("제품이 정상적으로 들어왔는지 확인 해주시고, Align 보정 Data dX Limit 값을 확인해 주세요."),				// 01
		_T("제품이 정상적으로 들어왔는지 확인 해주시고, Align 보정 Data Th Limit 값을 확인해 주세요."),				// 02
		_T("PLC 연결 상태를 확인해 주세요."),																	// 03
		_T("PLC 연결 상태를 확인해 주세요."),																	// 04
	};

	return lpszSolve[eErrorNo];
};

static LPCTSTR GetError(EErrorNo eErrorNo) // Sequence
{
	static LPCTSTR lpszTopError[] =
	{
		_T("TimeOut - Mark Align Grab"),
		_T("TimeOut - Mark Align Inspection"),
		_T("PLCRead - Align Interlock data reading"),
		_T("TimeOut - Edge Align Grab"),
		_T("TimeOut - Edge Align Inspection"),
		_T("TimeOut - Chamfer First Grab"),
		_T("TimeOut - Chamfer Second Grab"),
		_T("TImeOut - Chamfer Inspection"),
		_T("TimeOut - Mark To Edge Grab"),
		_T("TimeOut - Mark To Edge Inspection"),
		_T("TimeOut - Review Inspection"),
	};
	return lpszTopError[eErrorNo];
};

//static sErrorMsg	sHwErrMsgArray[2] = {
//	{/*EErrorHardwareNo_00 ,*/ _T("Camera Initialize Error"), _T("카메라 케이블 / 전원 / 초기화 상태 등을 확인해 주세요."), },
//	{/*EErrorHardwareNo_01 ,*/ _T("Light Controler Initialize Error"), _T("조명 RS232케이블 / 전원 / 초기화 상태 등을 확인해 주세요."), },
//
//};