#pragma once

#include "Def_Color.h"
#include "Def_Error.h"
#include "Def_stringConv.h"

#define CAM_SIZE_X		(2048)	
#define INSP_SIZE_Y		(5000)
#define GRAB_COUNT		(20)
#define IMAGE_SIZE_Y	INSP_SIZE_Y * GRAB_COUNT
#define LIVE_SIZE_Y		(300)

#define SCH '#'
#define ECH '$'

#define PXL_RESOLUTION	(0.014)

#define RANGE_IN(x, x1, x2)		((((x)>=(x1)) && ((x)<=(x2))) ? (true) : (false))

#define SOCKET_INTERVAL	(100)
#define PC_STATE_INTERVAL	(5000)

#define DF_PC_STATE_COUNT	(10)

//#define GIF_PATH	_T("C:\\Mvtech\\SDCA6GrinderShort\\SDCA6GrinderShort\\res\\icon\\PROGRESS_3.gif")
#define GIF_PATH	_T("res\\icon\\PROGRESS_3.gif")
#define DF_PATH_MODEL_LOG _T("D:\\OLED_Recipe")
#define DF_ROOTPATH_ERROR_LOG	_T("D:\\OLED_A6LCH01R_CLHU_VISION1\\")
#define DF_PATH_INFO_LOG	_T("D:\\OLED_A6LCH01R_CLHU_VISION1\\Log\\")
#define DF_PATH_ERROR_LOG	_T("D:\\OLED_A6LCH01R_CLHU_VISION1\\ErrLog\\")

#define DF_PATH_REPORT_DB	_T("D:\\DB")
#define DF_PATH_REPORT_IMG	_T("D:\\IMAGE")

#define DF_PTN_GLS_SEP		_T("AL0")

#define UM_EASYTOOL_CAMERA				(WM_USER + 0x0101)
#define UM_EASYTOOL_SETTING				(WM_USER + 0x0102)

#define	SET_MASK(val, mask)		((val) |= (mask))
#define	CLR_MASK(val, mask)		((val) &= ~(mask))

#define ISMASKON(val, mask)		((((val) & (mask)) == (mask)) ? (true) : (false))

#define SET_BIT(n, pos)	((n) |= (0x01 << (pos)))
#define CLR_BIT(n, pos)	((n) &= ~(0x01 << (pos)))

#define PXL_RESOLUTION_CRACK			(0.014)

#define DF_MASK_COUNT		(10)

#define DF_CRACK_DATA_COUNT	(20)
#define DF_GRIND_DATA_COUNT	(35)
#define DF_SIDE_DATA_COUNT	(225)

#define DF_INTERVAL_1us		(1)
#define DF_INTERVAL_10us	(DF_INTERVAL_1us * (10))
#define DF_INTERVAL_100us	(DF_INTERVAL_10us * (10))
#define DF_INTERVAL_1S		(DF_INTERVAL_100us * (10))
#define DF_INTERVAL_10S		(DF_INTERVAL_1S * (10))
#define DF_INTERVAL_15S		(DF_INTERVAL_1S * (15))

#define CLIENT_TYPE

typedef enum Crack_Cam
{
	CRACK_RIGHT = 0,
	CRACK_LEFT,

	CRACK_MAX,
}Crack_Cam_e;

enum eEventHandler
{
	eEventHandler_Main=0,
	eEventHandler_Camera1,
	eEventHandler_Camera2,

	eEventHandler_Count
};

enum eDevice
{
	eDevice_LightCtrl=0,
	eDevice_TCP1,
	eDevice_TCP2,
	eDevice_TCP3,
	eDevice_TCP4,

	eDevice_Count
};

enum ESocket
{
	ESocket_Interface = 0,
	ESocket_EdgeResult,
	ESocket_SideMountResult,
	ESocket_Image,
	ESocket_Count,
};

enum eViewType
{
	eViewType_Image01,
	eViewType_Image02,
	eViewType_Main,
	eViewType_Top,
};

enum eMainLogType
{
	//eLogType_Initialize = 0,
	eLogType_Main=0,
	eLogType_Model,
	eLogType_Vision,
	eLogType_Sequence,
	eLogType_Packet,
	eLogType_Device,

	eLogType_Count
};


enum class eError
{
	Img_Object = 0,
	Img_Buffer,
	Img_Chanel,

	ImgView_Main,

	ForView_Main,
	FormView_Top,

	Handelr_Main,

	Device_Camera,
	Device_Camera_IsInitialized,
	Device_Camera_IsGrabAvailable,
	Device_Camera_EDeviceGrabResult_OK,
	Device_Camera_EDeviceLiveResult_OK,
	Device_Camera_EDeviceStopResult_OK,

	Device_TcpClient,
	TCP_Not_Connected,
	TCP_Send_Fail,

	Device_RS232C_Unconnected,
	Device_RS232C_IsInitialized,


	EventHandle_Main,
	EventHandle_Cam1,
	EventHandle_Cam2,

	Model_Info,


	OpenFail,
};

enum eLogPath
{
	eLogPath_CreackImage =0,
	eLogPath_CreackCsv,

	eLogPath_Count
};

enum eViewIndex
{
	eView_RightImage = 0,
	eView_LeftImage,
	eView_Main,
	eView_Top,
	eView_LeftBar,
	eView_RightBar,

	eView_Count,
};

enum class ELineCamSel
{
	RIGHT_VISION = 0,
	LEFT_VISION,

#ifndef DF_PG_SHORT
#
	SIDE_VISION,
	LINE_LEFT,
	LINE_RIGHT,

#endif

	LINE_VISONCOUNT,

	NONE = -1,
};

enum class EInpLineCam
{
	RIGHT_VISION = 0,
	LEFT_VISION,

	COUNT,
};

enum EImgPacketIndex
{
	EImgHeader = 0,
	EImgData,

	EImgPacket_Count,
};

enum EDefectAreaInterval
{
	EDefectInterval_Imul_X = 150,
	EDefectInterval_Imul_Y = 150,

	EDefectInterval_Screach_X = 250,
	EDefectInterval_Screach_Y = 250,

	EDefectInterval_Crack_X = 350,
	EDefectInterval_Crack_Y = 350,

	EDefectInterval_Chipping_X = 350,
	EDefectInterval_Chipping_Y = 350,
};

enum class ECrackCamPos
{
	ECrackCamPos_Top = 0,
	ECrackCamPos_Btm,

	ECrackCamPos_MAX,
};

typedef struct sImageInspectInfo
{
	sImageInspectInfo(CRavidImage* pRI)
	{
		if(pRI)
		{
			pImage = new CRavidImage(pRI);
		}
	}

	sImageInspectInfo(CRavidImage* pRI, int nIndex, int nShotCount)
	{
		if(pRI)
		{
			pImage = new CRavidImage(pRI);
			nChannel = nIndex;
			nShot = nShotCount;
		}
	}

	sImageInspectInfo(sImageInspectInfo* pImageInfo)
	{
		if(pImageInfo)
		{
			if(pImageInfo->pImage)
				pImage = new CRavidImage(pImageInfo->pImage);

			nChannel = pImageInfo->nChannel;
			nShot = pImageInfo->nShot;
		}
	}

	~sImageInspectInfo()
	{
		if(pImage)
		{
			delete pImage;
			pImage = nullptr;
		}
	}

	int nChannel = 0;
	int nShot = 0;

	CRavidImage* pImage = nullptr;

}
SImageInspectInfo, *pImageInspectInfo;


typedef struct SDPOINT
{
	double	x = 0.;
	double	y = 0.;


	SDPOINT()
	{
		Clear();
	}
	void Clear()
	{
		x = 0;
		y = 0;
	}

	operator POINT()
	{
		POINT pt;

		pt.x = (long)x;
		pt.y = (long)y;

		return pt;
	}

	SDPOINT& operator =(POINT& pt)
	{
		x = pt.x;
		y = pt.y;

		return *this;
	}
}
SDPOINT, *LPSDPOINT;


enum EChannel_SOCKET
{
	E_Unknown = -1,
	EChannel_Short = 0,
	EChannel_Long,

};

enum class ESocketHead
{
	EHead_Unknown = -1,
	eInterface = 0,
	eResult,
	eImage,
	eSub,
	eSocketCount,
};

enum EHead
{
	EHead_Unknown = -1,
	EHead_Seq = 0,
	EHead_Image,
	EHead_Result,
};


//#pragma pack(push, 1)
//enum class eCrackType
//{
//	LEFT = 0,
//	RIGHT,
//
//	COUNT,
//};
//#pragma pack(pop)

#define CHAR_LEN	(256)





enum class EInterface
{
	EInterface_Start = 0,

	EInterface_GrabStart,
	EInterface_GrabEnd,

	EInterface_InspectStart,
	EInterface_InspectEnd,

	EInterface_MsgDataRefresh,
	EInterface_CurvedStart,

	EInterface_CurPcState,

	EInterface_REQ_Start,
	EInterface_REQ_Stop,

	EInterface_Count,
};

#pragma pack(push, 1)
struct SParameterModelParam
{
	// 1.1. Camera
	//    1.1.1. Defult
	ModelParam(long, lBlockSize);
	ModelParam(long, lOverlap);
	//    Cam 1 Param
	ModelParam(double, lDefectSize_X1);
	ModelParam(double, lDefectSize_Y1);
	ModelParam(double, lDefectSize_Care_X1);
	ModelParam(double, lDefectSize_Care_Y1);
	ModelParam(long, lDefectGv1);
	ModelParam(long, lWhiteDefectGv1);
	ModelParam(double, lChippingSize_X1);
	ModelParam(double, lChippingSize_Y1);
	ModelParam(long, lEdgeGv1);
	ModelParam(double, lInspect_Offset_X1);
	ModelParam(double, lInspect_Width_X1);
	ModelParam(double, lInspect_Offset_TopY1);
	ModelParam(double, lInspect_Offset_BtmY1);
	//    Cam 2 Param
	ModelParam(double, lDefectSize_X2);
	ModelParam(double, lDefectSize_Y2);
	ModelParam(double, lDefectSize_Care_X2);
	ModelParam(double, lDefectSize_Care_Y2);
	ModelParam(long, lDefectGv2);
	ModelParam(long, lWhiteDefectGv2);
	ModelParam(double, lChippingSize_X2);
	ModelParam(double, lChippingSize_Y2);
	ModelParam(long, lEdgeGv2);
	ModelParam(double, lInspect_Offset_X2);
	ModelParam(double, lInspect_Width_X2);
	ModelParam(double, lInspect_Offset_TopY2);
	ModelParam(double, lInspect_Offset_BtmY2);
	//    마스크 사용 여부
	//       Cam1
	ModelParamArray(long, lMaskUsed_Left, 10);			//Not Use
	ModelParamArray(CString, lpszRegionMask_Left, 10);	//Not Use
	//       Cam2
	ModelParamArray(long, lMaskUsed_Right, 10);			//Not Use
	ModelParamArray(CString, lpszRegionMask_Right, 10);	//Not Use
	//    Curved Limit
	ModelParam(double, dblCurved_LroR_Limit);			//Not Use
	ModelParam(double, dblCurved_TroB_Limit);			//Not Use
	//    Ccut Parameter
	//    Ccut Left Top
	ModelParam(double, dblCcut_LeftTop_LeftGrind);
	ModelParam(double, dblCcut_LeftTop_TopGrind);
	ModelParam(double, dblCcut_LeftTop_GrindOffset);
	//    Ccut LeftBtm
	ModelParam(double, dblCcut_LeftBtm_LeftGrind);
	ModelParam(double, dblCcut_LeftBtm_BtmGrind);
	ModelParam(double, dblCcut_LeftBtm_GrindOffset);
	//    Ccut Right Top
	ModelParam(double, dblCcut_RightTop_RightGrind);
	ModelParam(double, dblCcut_RightTop_TopGrind);
	ModelParam(double, dblCcut_RightTop_GrindOffset);
	//    Ccut Right Btm
	ModelParam(double, dblCcut_RightBtm_RightGrind);
	ModelParam(double, dblCcut_RightBtm_BtmGrind);
	ModelParam(double, dblCcut_RightBtm_GrindOffset);
	//    Ccut DefectOffset
	ModelParam(double, dblCcut_DefectArea_Offset1);
	ModelParam(double, dblCcut_DefectArea_Offset2);
	//    Ccut Defect Size Cam1
	ModelParam(double, lDefectSizeCcut_X1);
	ModelParam(double, lDefectSizeCcut_Y1);
	ModelParam(double, lChippingSizeCcut_X1);
	ModelParam(double, lChippingSizeCcut_Y1);
	//    Ccut Defect Size Cam2
	ModelParam(double, lDefectSizeCcut_X2);
	ModelParam(double, lDefectSizeCcut_Y2);
	ModelParam(double, lChippingSizeCcut_X2);
	ModelParam(double, lChippingSizeCcut_Y2);
	//    Camera Alram On/Off
	ModelParam(long, lCheck_Side_Alram);		//Not Use
	ModelParam(long, lCheck_Crack_Alram_L);		//Not Use
	ModelParam(long, lCheck_Crack_Alram_R);		//Not Use
	ModelParam(long, lCheck_Grind_Alram);		//Not Use
	ModelParam(long, lCheck_Screch_Alram);		//Not Use
	ModelParam(long, lCheck_UsedCrackCare);
	//    HDD Cleaner Check Param
	ModelParam(double, dblHdd_Disk_Percent);	
	ModelParam(long, dblHdd_Disk_Day);
	//    Administrator
	ModelParam(long, nCheckSendDataMonitoring);	//Not Use
	//    글라스 전체 사이즈
	ModelParam(double, dblGlassSize_X);			//Not Use
	ModelParam(double, dblGlassSize_Y);			//Not Use
	//    크렉 최소 두께
	ModelParam(long, m_nCrackTickness);
	// Light
	ModelParamArray(long, nLightValue, 4);
	ModelParamArray(long, nLightOntime, 4);
};
#pragma pack(pop)


#pragma pack(push, 1)
typedef struct DEVPOINT
{
	double	x;
	double	y;


	DEVPOINT() : x(0.0), y(0.0) {}

	void Clear()
	{
		x = 0.0;
		y = 0.0;
	}
	void SetPoint(int nDx, int nDy)
	{
		x = (double)nDx;
		y = (double)nDy;
	}
	void SetPoint(double dbDx, double dbDy)
	{
		x = dbDx;
		y = dbDy;
	}



	DEVPOINT &operator=(const DEVPOINT &src)
	{
		this->x = src.x;
		this->y = src.y;

		return *this;
	}
	DEVPOINT &operator=(const CRavidPoint<double> &src)
	{
		this->x = src.x;
		this->y = src.y;

		return *this;
	}
	DEVPOINT &operator=(const CRavidPoint<int> &src)
	{
		this->x = (int)src.x;
		this->y = (int)src.y;

		return *this;
	}

}
DEVPOINT, *LPDEVPOINT;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct InpectImageHeader
{
	DWORD	dwDevID;
	DWORD	dwIndex;
	DWORD	dwWidth;
	DWORD	dwHeight;
	size_t	dwImageSize;

	InpectImageHeader()
	{
		clear();
	}

	void clear()
	{
		dwDevID = 0;
		dwIndex = 0;
		dwWidth = 0;
		dwHeight = 0;
		dwImageSize = 0;
	}

	void FillInpectImageHeader(DWORD val0, DWORD val1, DWORD val2, DWORD val3)
	{
		dwDevID = val0;
		if (val1 == (DWORD)ELineCamSel::LEFT_VISION)
			dwIndex = 0;
		else
			dwIndex = 1;
		dwWidth = val2;
		dwHeight = val3;
		dwImageSize = dwWidth * dwHeight;
	}
}InpectImageHeader, * LPInpectImageHeader;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct InpectImageData
{
	InpectImageHeader sHeader;
	BYTE* bImgBuffer;

	InpectImageData()
	{
		clear();
	}

	void clear()
	{
		//chStx = '#';
		sHeader.clear();
		bImgBuffer = nullptr;
		//chEnd = '&';
	}

	void FillInpectImageData(EChannel_SOCKET eDev, DWORD dwIdx, CRavidImage& prvImg)
	{
		//chStx = '#';
		sHeader.FillInpectImageHeader((DWORD)eDev, dwIdx, (DWORD)prvImg.GetSizeX(), (DWORD)prvImg.GetSizeY());

		bImgBuffer = new BYTE[sHeader.dwImageSize];
		memcpy_s(bImgBuffer, sHeader.dwImageSize, prvImg.GetBuffer(), sHeader.dwImageSize);
		//chEnd = '&';
	}

	void ClearBuffer()
	{
		if (bImgBuffer != nullptr)
		{
			delete bImgBuffer;
			bImgBuffer = nullptr;
		}
		clear();
	}
}InpectImageData, * LPInpectImageData;
#pragma pack(pop)