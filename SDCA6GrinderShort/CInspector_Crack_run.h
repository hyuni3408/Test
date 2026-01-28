#pragma once


class CInspector_Crack
{
public:
	CInspector_Crack();
	virtual ~CInspector_Crack();

	enum class eCCutDirection
	{
		eLT_DIR = 0,	//LeftTop
		eLB_DIR,		//LeftBtm 
		eRT_DIR,		//RightTop
		eRB_DIR,		//RightBtm
		
		eNONE_CCUT,
	};

	typedef struct _sInspectDataInfo
	{
		int nIndex = 0;

		double nCurvedData = 0.f;

		int nForeignCount = 0; 
		int nScratchCount = 0;
		int nCrackCount = 0;

		std::vector<double>vecCrackSize; 

		CRavidQuadrangle<double> rqROI; //->나중에 보낼 때 DPOINT 로 보내야 한다....

	}SInspectDataInfo, * LPSInspectDataInfo;



	SInspectDataInfo *m_InspectData;


	bool InspectCrack(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRACK_DATA* pData);


	void ResetNGCnt();

	bool m_bFindFirst = false;
	bool m_bObjectFind = false;


	bool InspectCrack_Main(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRACK_DATA * pData);
	
	bool Find_Align(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRavidQuadrangle<double>* pRect);


	bool Find_Curved(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRavidQuadrangle<double>* pRect);


	bool Find_Align_2(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRavidRect<double>* pRect);


	bool Find_CcutTop(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRavidRect<double>* pRect);
	bool Find_CcutBtm(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRavidRect<double>* pRect);

	CRavidPoint<double> m_dptCcut[2];

	bool Find_Crack2(Ravid::Algorithms::CRavidImage * pImgInfoData, int nChannel, int nShot, CRavidRect<double>* pRect);
	bool Find_Crack(Ravid::Algorithms::CRavidImage * pImgInfoData, int nChannel, int nShot, CRavidQuadrangle<double>* pRect);
	bool Find_Crack3(Ravid::Algorithms::CRavidImage * pImgInfoData, int nChannel, int nShot, CRavidQuadrangle<double>* pRect);
	bool Find_Crack4(Ravid::Algorithms::CRavidImage * pImgInfoData, int nChannel,int nShot, CRavidQuadrangle<double>* pRect);






	eCCutDirection Jubge_CCut_Direction(Ravid::Algorithms::CRavidImage* pImgInfoData, int nChannel, int nShot, CRavidQuadrangle<double>* pRect);

	bool Find_CCut_Dev(Ravid::Algorithms::CRavidImage* pImgInfoData, int nChannel, int nShot,eCCutDirection eType, CRavidQuadrangle<double>* pRect);

	bool Find_Chipping_Dev(Ravid::Algorithms::CRavidImage* pImgInfoData, int nChannel, int nShot, CRavidQuadrangle<double>* pRect);



	//기존 코드....
	bool InspectCrack_Main_Ori(Ravid::Algorithms::CRavidImage* pImgInfo, int nChannel, int nShot, CRACK_DATA* pData);

	bool Find_Align_Ori(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, LPRECT pRect);
	bool Find_CcutTop_Ori(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, LPRECT pRect);
	bool Find_CcutBtm_Ori(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, LPRECT pRect);
 	bool Find_Chipping_Ori(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, LPRECT pRect);
 	bool Find_Crack_Ori(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot,LPRECT pRect);

	double GetCrossPointQurd(DPOINT dptCenter, DPOINT dpt1,double dbangle1, DPOINT dpt2,double dbangle2, LPDPOINT ptRetVal);
	typedef struct _sDefectInfo
	{
		int nIndex = 0;

		double dblAvg_Dev = 0.;
		double dbldeviation_Dev = 0.;


		double dblWidth = 0.;
		double dblHeight = 0.;
		double dblArea = 0.;
		double dblGV = 0.;


		CRavidRect<int> rrBoundary;
		CRavidLine<double> rlFeret;
		CRavidQuadrangle<double> rqMECR;
		CRavidPolygon rpgConvexHull;
		CRavidPolygon rpgContour;
	}SDefectInfo,*LPSDefectInfo;

	bool Find_Crack_Dev(Ravid::Algorithms::CRavidImage * pImgInfoData, int nChannel, int nShot, CRavidQuadrangle<double>* pRect);


	bool GetReferenceROI(Ravid::Algorithms::CRavidImage * pImgInfoData, CRavidQuadrangle<double>&rpBase , std::vector<SDefectInfo*>& vctResult/*나중에 모델 추가*/);

	CRavidQuadrangle<double> InflateQuadrangle(CRavidQuadrangle<double>& rqBase, double dblLeft, double dblTop, double dblRight, double dblBottom);

	std::vector<CRavidQuadrangle<double>> MergeQuadrangleVectors(const std::vector<CRavidQuadrangle<double>>& vec1, const std::vector<CRavidQuadrangle<double>>& vec2);
	bool EqualQuadrangle(const CRavidQuadrangle<double>& rect1, const CRavidQuadrangle<double>& rect2);


	std::vector<CInspector_Crack::SDefectInfo*> MergeResultVectors(const std::vector<CInspector_Crack::SDefectInfo*>& vec1, const std::vector<CInspector_Crack::SDefectInfo*>& vec2);
	

	enum class BlobJudge
	{
		CRACK,
		SCRATCH,
		MATTER,
		KNOWN,

	};


	BlobJudge GetJudgeResult(Ravid::Algorithms::CRavidImage * pImgInfoData,int nChannel,CRavidQuadrangle<double>&rpBase,SDefectInfo*pData,int nShot/*나중에 모델 추가*/);

	BlobJudge GetJudgeCrack(Ravid::Algorithms::CRavidImage * pImgInfoData,int nChannel,CRavidQuadrangle<double>&rpBase,SDefectInfo*pData,int nShot/*나중에 모델 추가*/);



	bool GetDominantThicknessImproved(CImageInfo* pImgInfo, RECT rcRegion, int* pResultThickness);


	bool AssignRavidImageToSherpaImage(CRavidImage * pRI, CImageInfo * pSI);
	bool AssignSherpaImageToRavidImage(CImageInfo * pSI, CRavidImage * pRI);
//   	bool AssignRavidImageToOpenCVImage(CRavidImage *riSrc, cv::Mat *pDst);										
//   	bool AssignOpenCVImageToRavidImage(cv::Mat &matSrc, CRavidImage *pDst);	

protected:

	CCriticalSection m_csCcut;


private:

	CRACK_DATA * m_ResultData[(int)eCrackType::COUNT];

	volatile long	m_lNgCnt;
	
	
	std::vector<CRavidRect<double>> m_vctDefectCrack[2];
	std::vector<CRavidRect<double>> m_vctDefectCrackCare[2];
	std::vector<CRavidRect<double>> m_vctDefectChipping[2];
	std::vector<CRavidRect<double>> m_vctDefectCcutLength[2];
	std::vector<long> m_vctDefectCrackCnt[2];
	std::vector<long> m_vctDefectCrackCareCnt[2];
	std::vector<CRavidRect<double>> m_vctSideChipping;
	std::vector<CRavidRect<double>> m_vctSideChipping_Care;


	bool m_bFindTopFirstCcut = false;
	bool m_bFindBtmFirstCcut = false;

	double m_CrossCcutLength_LX;
	double m_CrossCcutLength_LY;
	double m_CrossCcutLength_RX;
	double m_CrossCcutLength_RY;

	


	std::deque<sImageInspectInfo*> m_deqCrackInfo[2];
	CCriticalSection m_csCrackInfo[2];


public:
	//Data
	CRACK_DATA * GetCrackData(int nChannel)
	{
		return m_ResultData[nChannel];
	}
	void ClearCrackData()
	{
		for(int nData = 0; nData < (int)eCrackType::COUNT; ++nData)
			m_ResultData[nData]->Clear();

	}

	void SaveData_Crack_Curve(int nCh, const bool& bAuto);


	void SetInspect(CRavidImage* m_deqCrackInfo, int nChannel, int nShot);
	sImageInspectInfo* GetInspect(int nChannel);
	bool GetInspectSize(int nChannel);


	int GetRectDistance(CRavidRect<int>&r1,CRavidRect<int>&r2);

	void SetCcutLengthX(int nCh, double dblCcutLengthX);
	void SetCcutLengthY(int nCh, double dblCcutLengthX);

protected:
	double m_dblCrackPos[1000];
	long	m_lCrackCurveStep;

public:
	//////////////////////////////////////////////////////////////////////////	
	double GetCrackPos(int Pos)const { return m_dblCrackPos[Pos]; }
	long GetCreackCurvStep()const { return m_lCrackCurveStep; }
	
};
