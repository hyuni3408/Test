#pragma once

using namespace std;

#define MAX_CRACK_CNT (200)

typedef std::vector<std::string> VecString;

enum EDefectType
{
	EDefectType_None = -1,
	EDefectType_Crack,
	EDefectType_Chipping,
	EDefectType_Screach,
	EDefectType_Particle,
	EDefectType_Ccut,
	EDefectType_G_Distance,

	EDefectType_MAX,
};

#pragma pack(push, 1)
enum class eChamferType
{
	TOP = 0,
	BOTTOM,
	COUNT,
};
#pragma pack(pop)

enum TopBtm
{
	eTop = 0,
	eBtm,

	eTopBtm_Count,
};


#pragma pack(push, 1)
typedef struct sAutoRunInfo
{
	TCHAR lpszFlowID[256];
	TCHAR lpszStepID[256];
	TCHAR lpszLotID[256];
	TCHAR lpszGlassID[256];
	TCHAR lpszProductkind[256];
	TCHAR lpszPPID[256];
	int nThickness;


	TCHAR lpszDate[256];
	TCHAR lpszTime[256];

	sAutoRunInfo()
	{
		Init();
	}

	void Init()
	{
		memset(this, 0, sizeof(*this));
	}

	sAutoRunInfo &operator=(const sAutoRunInfo &src)
	{
		if (this != &src)
		{

			_tcscpy_s(lpszFlowID, _countof(lpszFlowID), src.lpszFlowID);
			_tcscpy_s(lpszStepID, _countof(lpszStepID), src.lpszStepID);
			_tcscpy_s(lpszLotID, _countof(lpszLotID), src.lpszLotID);
			_tcscpy_s(lpszGlassID, _countof(lpszGlassID), src.lpszGlassID);
			_tcscpy_s(lpszProductkind, _countof(lpszProductkind), src.lpszProductkind);
			_tcscpy_s(lpszPPID, _countof(lpszPPID), src.lpszPPID);

			//_tcscpy_s(nThickness, _countof(nThickness), src.nThickness);
			nThickness = src.nThickness;
			_tcscpy_s(lpszDate, _countof(lpszDate), src.lpszDate);
			_tcscpy_s(lpszTime, _countof(lpszTime), src.lpszTime);
		}

		return *this;
	}


}SAutoRunInfo;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct SInterfacePacket
{
	char chStx = SCH;

	char chHead = EHead_Unknown;
	char chChannel = EHead_Unknown;

	char chData[(int)EInterface::EInterface_Count] = { 0, };

	int nModelNo = 0;

	SAutoRunInfo sGlassInfo;

	word	wPcState[DF_PC_STATE_COUNT];

	char chECH = ECH;


	SInterfacePacket()
	{
		Clear();

	}
	void Clear()
	{

		chStx = SCH;


		for (int i = 0; i < (int)EInterface::EInterface_Count; ++i)
		{
			chData[i] = 0;
		}



		sGlassInfo.Init();

		memset(wPcState, 0, sizeof(word) * DF_PC_STATE_COUNT);


		chECH = ECH;

	}

	SInterfacePacket &operator=(const SInterfacePacket &src)
	{

		if (this != &src)
		{

			chStx = src.chStx;
			chHead = src.chHead;
			chChannel = src.chChannel;
			nModelNo = src.nModelNo;
			chECH = src.chECH;


			for (int i = 0; i < (int)EInterface::EInterface_Count; ++i)
			{
				chData[i] = src.chData[i];
			}

			sGlassInfo = src.sGlassInfo;

			CopyMemory(wPcState, src.wPcState, DF_PC_STATE_COUNT * sizeof(word));
		}

		return *this;

	}

}SInterfacePacket, *pInterfacePacket;
#pragma pack(pop)


typedef struct sDefectInfo
{
	EDefectType	eType;
	CRavidRect<double> rrDefectArea;
	CRavidRect<double> rrCropArea;
	int			nShotNum;

	int			nSizeX;
	int			nSizeY;

	sDefectInfo()
	{
		clear();
	}

	void clear()
	{
		eType = EDefectType_None;
		rrDefectArea = CRavidRect<double>(0., 0., 0., 0.);
		rrCropArea = CRavidRect<double>(0., 0., 0., 0.);
		nShotNum = 0;

		nSizeX = 0;
		nSizeY = 0;
	}

	sDefectInfo& operator=(const sDefectInfo& src)
	{
		if (this != &src)
		{
			eType = src.eType;
			rrDefectArea = src.rrDefectArea;
			rrCropArea = src.rrCropArea;
			nShotNum = src.nShotNum;

			nSizeX = src.nSizeX;
			nSizeY = src.nSizeY;
		}

		return *this;
	}
}sDefectInfo_s;


#pragma pack(push, 1)
typedef struct IMG_DATA
{
	long	nSizeX;
	long	nSizeY;

	BYTE* pBuffer;

	IMG_DATA() { Clear(); }

	void Clear()
	{
		nSizeX = 0;
		nSizeY = 0;

		pBuffer = nullptr;
	}

	IMG_DATA& operator=(const IMG_DATA& src)
	{
		nSizeX = src.nSizeX;
		nSizeY = src.nSizeY;
		pBuffer = src.pBuffer;

		return *this;
	}

}IMG_DATA, *LPIMG_DATA;

#pragma pack(pop)

#pragma pack(push, 1)
typedef struct CRACK_DATA
{
	//Chipping
	long		lChippingCnt;//
	DEVPOINT	dbtChippingSize[MAX_CRACK_CNT];
	DEVPOINT	dptChippingPos[MAX_CRACK_CNT];

	//Crack
	long		lCrackCnt;//
	long		lCrackCareCnt;//
	DEVPOINT	dbtCrackSize[MAX_CRACK_CNT];//
	DEVPOINT	dbtCrackCareSize[MAX_CRACK_CNT];//
	DEVPOINT	dptCrackPos[MAX_CRACK_CNT];//
	DEVPOINT	dptCrackCarePos[MAX_CRACK_CNT];//

	bool		bUsedCrackCare;

	//이물
	long		lParticleCnt;
	DEVPOINT	dbtParticleSize[MAX_CRACK_CNT];
	DEVPOINT	dptParticlePos[MAX_CRACK_CNT];

	//이물
	long		lScreachCnt;
	DEVPOINT	dbtScreachSize[MAX_CRACK_CNT];
	DEVPOINT	dptScreachPos[MAX_CRACK_CNT];

	double dblStartPos;			//글라스 시작 위치 리얼 좌표
	double dblEndtPos;			//글라스 종료 위치 리얼 좌표

	double  dblCcutLengthLX[(int)ECrackCamPos::ECrackCamPos_MAX];
	double  dblCcutLengthLY[(int)ECrackCamPos::ECrackCamPos_MAX];
	double  dblCcutLengthRX[(int)ECrackCamPos::ECrackCamPos_MAX];
	double  dblCcutLengthRY[(int)ECrackCamPos::ECrackCamPos_MAX];

	long	lCrackCurveStep;
	double  dblCrackPos[MAX_CRACK_CNT];//

	double dblCurveValue;

	IMG_DATA	ImgInfo;

	CRACK_DATA() { Clear(); }

	void Clear()
	{
		ZeroMemory(this, sizeof(*this));


		for (int nCnt = 0; nCnt < MAX_CRACK_CNT; ++nCnt)
		{
			dbtChippingSize[nCnt].Clear();
			dptChippingPos[nCnt].Clear();

			dbtCrackSize[nCnt].Clear();
			dbtCrackCareSize[nCnt].Clear();
			dptCrackPos[nCnt].Clear();
			dptCrackCarePos[nCnt].Clear();

			dbtParticleSize[nCnt].Clear();
			dptParticlePos[nCnt].Clear();

			dbtScreachSize[nCnt].Clear();
			dptScreachPos[nCnt].Clear();

			dblCrackPos[nCnt] = 0;
		}

		bUsedCrackCare = false;

		dblStartPos = 0.;
		dblEndtPos = 0.;

		for (size_t i = 0; i < (int)ECrackCamPos::ECrackCamPos_MAX; i++)
		{
			dblCcutLengthLX[i] = 0.0;
			dblCcutLengthLY[i] = 0.0;
			dblCcutLengthRX[i] = 0.0;
			dblCcutLengthRY[i] = 0.0;

		}

		lCrackCurveStep = 0;

		dblCurveValue = 0.;

		ImgInfo.Clear();

	}

	CRACK_DATA &operator=(const CRACK_DATA &src)
	{

		// 배열 및 구조체 멤버에 대한 복사

		memcpy(&lChippingCnt, &src.lChippingCnt, sizeof(lChippingCnt));
		memcpy(&lCrackCnt, &src.lCrackCnt, sizeof(lCrackCnt));
		memcpy(&lCrackCareCnt, &src.lCrackCareCnt, sizeof(lCrackCareCnt));
		memcpy(&lParticleCnt, &src.lParticleCnt, sizeof(lParticleCnt));
		memcpy(&lScreachCnt, &src.lScreachCnt, sizeof(lScreachCnt));

		memcpy(dbtChippingSize, src.dbtChippingSize, sizeof(dbtChippingSize));
		memcpy(dptChippingPos, src.dptChippingPos, sizeof(dptChippingPos));

		memcpy(dbtCrackSize, src.dbtCrackSize, sizeof(dbtCrackSize));
		memcpy(dbtCrackCareSize, src.dbtCrackCareSize, sizeof(dbtCrackCareSize));
		memcpy(dptCrackPos, src.dptCrackPos, sizeof(dptCrackPos));
		memcpy(dptCrackCarePos, src.dptCrackCarePos, sizeof(dptCrackCarePos));

		memcpy(dbtParticleSize, src.dbtParticleSize, sizeof(dbtParticleSize));
		memcpy(dptParticlePos,  src.dptParticlePos,  sizeof(dptParticlePos));

		memcpy(dbtScreachSize, src.dbtScreachSize, sizeof(dbtScreachSize));
		memcpy(dptScreachPos, src.dptScreachPos, sizeof(dptScreachPos));

		memcpy(dblCrackPos, src.dblCrackPos, sizeof(dblCrackPos));

		// 논리형 멤버에 대한 복사
		bUsedCrackCare = src.bUsedCrackCare;

		dblStartPos = src.dblStartPos;
		dblEndtPos = src.dblEndtPos;

		for (size_t i = 0; i < (int)ECrackCamPos::ECrackCamPos_MAX; i++)
		{
			dblCcutLengthLX[i] = src.dblCcutLengthLX[i];
			dblCcutLengthLY[i] = src.dblCcutLengthLY[i];
			dblCcutLengthRX[i] = src.dblCcutLengthRX[i];
			dblCcutLengthRY[i] = src.dblCcutLengthRY[i];
		}
		lCrackCurveStep = src.lCrackCurveStep;

		dblCurveValue = src.dblCurveValue;

		ImgInfo = src.ImgInfo;


		return *this;
	}

}CRACK_DATA, *LPCRACK_DATA;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct SIDE_DATA
{
	long		lSideNgCnt;
	bool		bSideNG[DF_SIDE_DATA_COUNT];
	double		dblSideTopData[DF_SIDE_DATA_COUNT];
	double		dblSideGapData[DF_SIDE_DATA_COUNT];
	double		dblSideBtmData[DF_SIDE_DATA_COUNT];
	double		dblSideTopPos[DF_SIDE_DATA_COUNT];

	DEVPOINT	dptSidePos[DF_SIDE_DATA_COUNT];

	long		lSideChippingCnt;
	long		lSideChippingCareCnt;
	DEVPOINT	dbtSideChippingSize[MAX_CRACK_CNT];
	DEVPOINT	dbtSideChippingPos[MAX_CRACK_CNT];

	bool		bSideChippingNg;
	bool		bSideChippingCareNg;


	bool		bCurved_LorR_Crack[2];
	bool		bCurved_Side;
	double		dCurved_LorR_Crack[2];
	double		dCurved_Side;
	double		SideCurve;


	IMG_DATA	ImgInfo;


	SIDE_DATA() { Clear(); }

	void Clear()
	{
		ZeroMemory(this, sizeof(*this));

		for (int i = 0; i < DF_SIDE_DATA_COUNT; ++i)
		{
			dptSidePos[i].Clear();
		}

		for (int i = 0; i < MAX_CRACK_CNT; ++i)
		{
			dbtSideChippingSize[i].Clear();
			dbtSideChippingPos[i].Clear();
		}

		ImgInfo.Clear();

	}

	SIDE_DATA &operator=(const SIDE_DATA &src)
	{

		// 배열 및 구조체 멤버에 대한 복사
		memcpy(&lSideNgCnt, &src.lSideNgCnt, sizeof(lSideNgCnt));
		memcpy(bSideNG, src.bSideNG, sizeof(bSideNG));
		memcpy(dblSideTopData, src.dblSideTopData, sizeof(dblSideTopData));
		memcpy(dblSideGapData, src.dblSideGapData, sizeof(dblSideGapData));
		memcpy(dblSideBtmData, src.dblSideBtmData, sizeof(dblSideBtmData));
		memcpy(dptSidePos, src.dptSidePos, sizeof(dptSidePos));
		memcpy(dblSideTopPos, src.dblSideTopPos, sizeof(dblSideTopPos));

		memcpy(bCurved_LorR_Crack, src.bCurved_LorR_Crack, sizeof(bCurved_LorR_Crack));
		memcpy(dCurved_LorR_Crack, src.dCurved_LorR_Crack, sizeof(dCurved_LorR_Crack));

		memcpy(&bCurved_Side, &src.bCurved_Side, sizeof(bCurved_Side));
		memcpy(&dCurved_Side, &src.dCurved_Side, sizeof(dCurved_Side));


		memcpy(&lSideChippingCnt, &src.lSideChippingCnt, sizeof(lSideChippingCnt));
		memcpy(&lSideChippingCareCnt, &src.lSideChippingCareCnt, sizeof(lSideChippingCareCnt));
		memcpy(dbtSideChippingSize, src.dbtSideChippingSize, sizeof(dbtSideChippingSize));
		memcpy(dbtSideChippingPos, src.dbtSideChippingPos, sizeof(dbtSideChippingPos));

		// 논리형 멤버에 대한 복사
		bSideChippingNg = src.bSideChippingNg;
		bSideChippingCareNg = src.bSideChippingCareNg;
		SideCurve = src.SideCurve;

		ImgInfo = src.ImgInfo;


		return *this;
	}

}SIDE_DATA, *LPSIDE_DATA;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct CHAMFER_DATA
{

	long		lGrindNgCnt;
	bool		bGringNG[100];
	double		dblGrindData[100];
	DEVPOINT	dptGrindNgPos[100];
	long		lCcutTopNgCnt;
	long		lCcutBtmNgCnt;

	double dblStartPos;			//글라스 시작 위치 리얼 좌표
	double dblEndtPos;			//글라스 종료 위치 리얼 좌표

	IMG_DATA	ImgInfo;


	CHAMFER_DATA()
	{
		Clear();
	}

	void Clear()
	{
		// 배열 및 구조체 멤버 초기화
		ZeroMemory(this, sizeof(*this));

		// Initialize structure array
		for (int nCnt = 0; nCnt < 100; ++nCnt)
			dptGrindNgPos[nCnt].Clear();

		lCcutTopNgCnt = 0;
		lCcutBtmNgCnt = 0;

		dblStartPos = 0. ;
		dblEndtPos = 0. ;

		// Clear the vector

		ImgInfo.Clear();
	}

	CHAMFER_DATA& operator=(const CHAMFER_DATA& src)
	{
		// Assign scalar members
		lGrindNgCnt = src.lGrindNgCnt;

		// Assign boolean array
		std::copy(std::begin(src.bGringNG), std::end(src.bGringNG), std::begin(bGringNG));

		// Assign double array
		std::copy(std::begin(src.dblGrindData), std::end(src.dblGrindData), std::begin(dblGrindData));

		// Assign structure array
		std::copy(std::begin(src.dptGrindNgPos), std::end(src.dptGrindNgPos), std::begin(dptGrindNgPos));

		lCcutTopNgCnt = src.lCcutTopNgCnt;
		lCcutBtmNgCnt = src.lCcutBtmNgCnt;

		dblStartPos = src.dblStartPos;
		dblEndtPos= src.dblEndtPos;

		// Assign the vector
		//m_vctDefectGrindNG = src.m_vctDefectGrindNG;
		ImgInfo = src.ImgInfo;

		return *this;
	}


}CHAMFER_DATA, *LPCHAMFER_DATA;
#pragma pack(pop)

//이걸 모두 가지고 있는 구조체
//Galss는 A,B 종류가 있다  ->> 원장 HalfCut
#pragma pack(push, 1)
typedef struct GLASS_DATA
{
	enum class eInspectType
	{
		eUnkown = -1,

		INSPECT_CRACK = 0,
		INSPECT_SIDE,
		INSPECT_GRIND,
		INSPECT_ALL_RESULT,

	};


	enum class ePacketClinetType
	{
		eUnkown = -1,

		eClient_Short = 0,

		eClient_Long,


	};



	eInspectType		nGlassInspectInfo = eInspectType::eUnkown;

	ePacketClinetType	eChannel = ePacketClinetType::eUnkown;;


	TCHAR	lpszFlowID[256];
	TCHAR	lpszStepID[256];
	TCHAR	lpszLotID[256];
	TCHAR	lpszGlassID[256];

	TCHAR	lpszDate[256];
	TCHAR	lpszTime[256];


	CRACK_DATA sCrack_Data[2];

	SIDE_DATA sSide_Data;

	CHAMFER_DATA sChamfer_Data[2];


	GLASS_DATA()
	{
		Clear();
	}

	void Clear()
	{
		nGlassInspectInfo = eInspectType::eUnkown;
		eChannel = ePacketClinetType::eUnkown;

		_tcscpy_s(lpszFlowID, _T(""));
		_tcscpy_s(lpszStepID, _T(""));
		_tcscpy_s(lpszLotID, _T(""));
		_tcscpy_s(lpszGlassID, _T(""));
		_tcscpy_s(lpszDate, _T(""));
		_tcscpy_s(lpszTime, _T(""));

		sCrack_Data[0].Clear();
		sCrack_Data[1].Clear();

		sSide_Data.Clear();

		sChamfer_Data[0].Clear();
		sChamfer_Data[1].Clear();

	}


	GLASS_DATA &operator=(const GLASS_DATA &src)
	{
		// 문자열 복사
		_tcscpy_s(this->lpszFlowID, src.lpszFlowID);
		_tcscpy_s(this->lpszStepID, src.lpszStepID);
		_tcscpy_s(this->lpszLotID, src.lpszLotID);
		_tcscpy_s(this->lpszGlassID, src.lpszGlassID);
		_tcscpy_s(this->lpszDate, src.lpszDate);
		_tcscpy_s(this->lpszTime, src.lpszTime);

		// 다른 구조체 멤버에 대한 복사
		this->sCrack_Data[0] = src.sCrack_Data[0];
		this->sCrack_Data[1] = src.sCrack_Data[1];

		this->sSide_Data = src.sSide_Data;

		this->sChamfer_Data[0] = src.sChamfer_Data[0];
		this->sChamfer_Data[1] = src.sChamfer_Data[1];

		this->nGlassInspectInfo = src.nGlassInspectInfo;
		this->eChannel = src.eChannel;

		return *this;
	}

}GLASS_DATA, *LPGLASS_DATA;
#pragma pack(pop)

#pragma pack(push, 1)
struct FindPairPoint
{
	CRavidPoint<double> rpInner;
	CRavidPoint<double> rpOuter;
	CRavidLine<double> rlInner;
	CRavidLine<double> rlOuter;
	double				dDistance;
	bool				bGrindNG;

	FindPairPoint()
	{
		clear();
	}

	void clear()
	{
		rpInner = CRavidPoint<double>(0., 0.);
		rpOuter = CRavidPoint<double>(0., 0.);
		rlInner = CRavidLine<double>(CRavidPoint<double>(0., 0.), CRavidPoint<double>(0., 0.));
		rlOuter = CRavidLine<double>(CRavidPoint<double>(0., 0.), CRavidPoint<double>(0., 0.));
		dDistance = 0.;
		bGrindNG = false;
	}

	FindPairPoint& operator=(const FindPairPoint& src)
	{
		if (this != &src)
		{
			rpInner = src.rpInner;
			rpOuter = src.rpOuter;
			rlInner = src.rlInner;
			rlOuter = src.rlOuter;

			dDistance = src.dDistance;
			bGrindNG = src.bGrindNG;
		}

		return *this;
	}

};
#pragma pack(pop)

#pragma pack(push, 1)
struct CcutPairPtInfo
{
	CRavidPoint<double> rrHorizontalPt;
	CRavidPoint<double> rrVerticalPt;
	CRavidPoint<double> rrCornerPt;
	CRavidPoint<double> rrCrossPt;

	double				dHorizontalDist;
	double				dVerticalDist;
	double				dCornerDist;

	bool				bGrindNG;

	CcutPairPtInfo()
	{
		clear();
	}

	void clear()
	{
		rrHorizontalPt = CRavidPoint<double>(0., 0.);
		rrVerticalPt = CRavidPoint<double>(0., 0.);
		rrCornerPt = CRavidPoint<double>(0., 0.);
		rrCrossPt = CRavidPoint<double>(0., 0.);
		dHorizontalDist = 0.;
		dVerticalDist = 0.;
		dCornerDist = 0.;
		bGrindNG = false;
	}

	CcutPairPtInfo& operator=(const CcutPairPtInfo& src)
	{
		if (this != &src)
		{
			rrHorizontalPt = src.rrHorizontalPt;
			rrVerticalPt = src.rrVerticalPt;
			rrCornerPt = src.rrCornerPt;
			rrCrossPt = src.rrCrossPt;
			dHorizontalDist = src.dHorizontalDist;
			dVerticalDist = src.dVerticalDist;
			dCornerDist = src.dCornerDist;
			bGrindNG = src.bGrindNG;
		}

		return *this;
	}


};

#pragma pack(pop)

#pragma pack(push, 1)
typedef struct stCrackReport
{
	double		dblStartPos;
	double		dblEndPos;

	long		lCrackCnt;
	long		lChippingCnt;
	long		lScreachCnt;
	long		lParticleCnt;

	stCrackReport()
	{
		clear();
	}

	void clear()
	{
		dblStartPos = 0.;
		dblEndPos = 0.;

		lCrackCnt = 0;
		lChippingCnt = 0;
		lScreachCnt = 0;
		lParticleCnt = 0;
	}

	stCrackReport& operator=(const stCrackReport& src)
	{
		dblStartPos = src.dblStartPos;
		dblEndPos = src.dblEndPos;

		lCrackCnt = src.lCrackCnt;
		lChippingCnt = src.lChippingCnt;
		lScreachCnt = src.lScreachCnt;
		lParticleCnt = src.lParticleCnt;

		return *this;
	}

}*lpstCrackReport;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct stGrindReport
{
	double		dblStartPos;
	double		dblEndPos;

	long		lCcutTopNgCnt;
	long		lCcutBtmNgCnt;
	long		lGrindNgCnt;

	stGrindReport()
	{
		clear();
	}

	void clear()
	{
		dblStartPos = 0.;
		dblEndPos = 0.;

		lCcutTopNgCnt = 0;
		lCcutBtmNgCnt = 0;
		lGrindNgCnt = 0;
	}

	stGrindReport& operator=(const stGrindReport& src)
	{
		dblStartPos = src.dblStartPos;
		dblEndPos = src.dblEndPos;

		lCcutTopNgCnt = src.lCcutTopNgCnt;
		lCcutBtmNgCnt = src.lCcutBtmNgCnt;
		lGrindNgCnt = src.lGrindNgCnt;

		return *this;
	}

}*lpstGrindReport;
#pragma pack(pop)

#pragma pack(push, 1)
typedef struct stUnitReport
{
	std::string	strDate;
	std::string	strTime;
	std::string	strGlsID;
	std::string	strLotID;
	std::string	strClientType;

	stCrackReport	stCrack[Crack_Cam::CRACK_MAX];
	stGrindReport	stGrind[TopBtm::eTopBtm_Count];

	stUnitReport()
	{
		clear();
	}

	void clear()
	{
		strDate.clear();
		strTime.clear();
		strGlsID.clear();
		strLotID.clear();
		strClientType.clear();

		stCrack[Crack_Cam::CRACK_LEFT].clear();
		stCrack[Crack_Cam::CRACK_RIGHT].clear();

		stGrind[TopBtm::eTop].clear();
		stGrind[TopBtm::eBtm].clear();
	}

	stUnitReport& operator=(const stUnitReport& src)
	{
		strDate = src.strDate;
		strTime = src.strTime;
		strGlsID = src.strGlsID;
		strLotID = src.strLotID;
		strClientType = src.strClientType;

		stCrack[Crack_Cam::CRACK_LEFT] = src.stCrack[Crack_Cam::CRACK_LEFT];
		stCrack[Crack_Cam::CRACK_RIGHT] = src.stCrack[Crack_Cam::CRACK_RIGHT];

		stGrind[TopBtm::eTop] = src.stGrind[TopBtm::eTop];
		stGrind[TopBtm::eBtm] = src.stGrind[TopBtm::eBtm];

		return *this;
	}

}*lpstUnitReport;
#pragma pack(pop)

