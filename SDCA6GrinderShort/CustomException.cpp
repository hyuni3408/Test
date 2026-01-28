#include "stdafx.h"
#include "CustomException.h"


int CCustomException::ReportError(eError e)
{


	CString strError;
	switch (e)
	{
	case eError::Img_Object:
		strError.Format(_T("[Error] Img_Object"));  break;
	case eError::Img_Buffer:
		strError.Format(_T("[Error] Img_Buffer"));  break;
	case eError::Img_Chanel:
		strError.Format(_T("[Error] Img_Chanel"));  break;
	case eError::ImgView_Main:
		strError.Format(_T("[Error] ImgView_Main")); break;

	case eError::ForView_Main:
		strError.Format(_T("[Error] ForView_Main")); break;
	case eError::FormView_Top:
		strError.Format(_T("[Error] FormView_Top")); break;

	case eError::Device_Camera:
		strError.Format(_T("[Error] Device_Camera"));break;
	case eError::Device_Camera_IsInitialized:
		strError.Format(_T("[Error] Device_Camera_IsInitialized")); break;
	case eError::Device_Camera_IsGrabAvailable:
		strError.Format(_T("[Error] Device_Camera_IsGrabAvailable")); break;
	case eError::Device_Camera_EDeviceGrabResult_OK:
		strError.Format(_T("[Error] Device_Camera_EDeviceGrabResult_OK")); break;
	case eError::Device_Camera_EDeviceLiveResult_OK:
		strError.Format(_T("[Error] Device_Camera_EDeviceGrabResult_OK")); break;
	case eError::Device_Camera_EDeviceStopResult_OK:
		strError.Format(_T("[Error] Device_Camera_EDeviceStopResult_OK")); break;

	case eError::Device_TcpClient:
		strError.Format(_T("[Error] Device_TcpClient")); break;
	case eError::TCP_Not_Connected:
		strError.Format(_T("[Error] TCP_Not_Connected")); break;
	case eError::TCP_Send_Fail:
		strError.Format(_T("[Error] TCP_Send_Fail")); break;

	case eError::EventHandle_Main:
		strError.Format(_T("[Error] Handle_Main")); break;
	case eError::EventHandle_Cam1:
		strError.Format(_T("[Error] Handle_Cam1")); break;
	case eError::EventHandle_Cam2:
		strError.Format(_T("[Error] Handle_Cam2")); break;


	case eError::Model_Info:
		strError.Format(_T("[Error] ModelInfo")); break;
		

	case eError::OpenFail:
		strError.Format(_T("[Error] OpenFail")); break;
	}

	CLogManager::Write(0, _T("%s"), strError);

	return 0;
}
