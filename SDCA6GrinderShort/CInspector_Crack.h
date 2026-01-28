#pragma once

#define T_PJT
//#define G_PJT
#define  T_PJG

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


	void ResetNGCnt();

	bool m_bFindFirst = false;
	bool m_bObjectFind = false;

	
	bool Find_Align(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRavidQuadrangle<double>* pRect);


	bool Find_Curved(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRavidQuadrangle<double>* pRect);


	bool Find_Align_2(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRavidRect<double>* pRect);


	bool Find_CcutTop(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRavidRect<double>* pRect);
	bool Find_CcutBtm(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, CRavidRect<double>* pRect);

	CRavidPoint<double> m_dptCcut[2];

	bool Find_Crack2(Ravid::Algorithms::CRavidImage * pImgInfoData, int nChannel, int nShot, CRavidRect<double>* pRect);
	bool Find_Crack(Ravid::Algorithms::CRavidImage * pImgInfoData, int nChannel, int nShot, CRavidQuadrangle<double>* pRect);
	bool Find_Crack3(Ravid::Algorithms::CRavidImage * pImgInfoData, int nChannel, int nShot, CRavidQuadrangle<double>* pRect);
	bool Find_Crack3_new(Ravid::Algorithms::CRavidImage * pImgInfoData, int nChNum, int nShot, CRavidQuadrangle<double>* pRect);
	void FillInspectCrackRect(OUT RECT** pCrackRect, OUT int& nDevision_Y, IN const int& nShot, IN const int nChNum, IN const SParameterModelParam& pModel, IN CRavidQuadrangle<double>* pRect);
	bool DetectInspCrackVerticalEdge(OUT DPOINT& dptCenter, IN const int& nChNum, IN CImageInfo& ImgTemp, IN const RECT& pCrackRect, IN const SParameterModelParam& pModel);
	bool GetCrackRect(
		OUT RECT& rCrack, IN  const int& nShot, IN const int& nChNum,
		IN const int& Dev_y, IN const int& nDevision_Y, IN RECT* pCrackRect,
		IN DPOINT& dptCenter, IN SParameterModelParam& pModel);

	bool RunDetectCrackDefect(OUT std::vector<RECT>& vctDefectBlack,
		IN CImageInfo& ImgTemp, IN SParameterModelParam& pModel, IN const int& nChNum,
		IN const int& nAvgGV, IN RECT& rCrack);

	bool  RunDetectCrackSubDefect(OUT std::vector<RECT>& vctDefectBlackSub,
		IN CImageInfo& ImgTemp, IN SParameterModelParam& pModel, IN const int& nChNum,
		IN const int& nAvgGV, IN const CRect& crRectSub);

	void DefectCrackJudge(OUT vector<sDefectInfo_s>& m_vecDefext, IN const int& nChNum, IN const int& nShot, IN const CRect& crRectCrack, IN const CRect& rRectNG,
		IN const DPOINT& dptCenter, IN SParameterModelParam& pModel, IN CImageInfo& ImgTemp, IN const int& nAvgGV, IN CRavidImageView* pView);


	void FillDetectCrackSubDefect(
		OUT int& nObjGap1, OUT int& nObjGap2,
		OUT double& dblCrackSizeX1, OUT double& dblCrackSizeY1,
		OUT double& dblCrackSizeCareX1, OUT double& dblCrackSizeCareY1,
		IN const int& nChNum, IN const CRect& crRectCrack, IN const CRect& rRectNG,
		IN const DPOINT& dptCenter, IN SParameterModelParam& pModel);

	bool CheckCrackSubAreaRect(OUT CRect& crRectSub, IN const int& nChNum, IN const int& nShot, IN const DPOINT& dptCenter, IN CRavidImage& rlmgTemp);

	bool CheckMeanGv(OUT int& nAvgGV, IN CRavidImage& rlmgTemp, IN RECT& rCrack);


	
	bool Find_Crack4(Ravid::Algorithms::CRavidImage * pImgInfoData, int nChannel,int nShot, CRavidQuadrangle<double>* pRect);






	eCCutDirection Jubge_CCut_Direction(Ravid::Algorithms::CRavidImage* pImgInfoData, int nChannel, int nShot, CRavidQuadrangle<double>* pRect);

	bool Find_CCut_Dev(Ravid::Algorithms::CRavidImage* pImgInfoData, int nChannel, int nShot,eCCutDirection eType, CRavidQuadrangle<double>* pRect);

	bool Find_Chipping_Dev(Ravid::Algorithms::CRavidImage* pImgInfoData, int nChannel, int nShot, CRavidQuadrangle<double>* pRect);



	//기존 코드....
	bool InspectCrack_Main_Ori(Ravid::Algorithms::CRavidImage* pImgInfo, int nChannel, int nShot, CRACK_DATA* pData);

	bool Find_Align_Ori(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, const LPRECT pRect);
	bool Find_CcutTop_Ori(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, const LPRECT pRect);
	bool Find_CcutBtm_Ori(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, const LPRECT pRect);
	bool Find_Chipping_Ori(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, const LPRECT pRect);
	bool Find_Chipping_New(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot, const LPRECT pRect);
	
	void FillInspectChippingRect(OUT RECT** pChippingRect, OUT int& nDevision_Y, OUT double& dblChippingSizeX, OUT double& dblChippingSizeY, IN const int& nShot, IN const int nChNum, IN const SParameterModelParam& pModel, IN LPRECT pRect);
	bool DetectInspChippingVerticalEdge(
		OUT DPOINT& dptCenter, OUT std::vector<DPOINT>& vctPointChipping, 
		OUT double& fMeasureAngle, IN const int& nChNum, IN const int& nSampling,
		IN const long& lEdgeGV, IN CImageInfo& ImgTemp, IN const RECT& pCrackRect, IN const SParameterModelParam& pModel);

	bool DefectChippingJudge(IN CRavidImageView* pView,
		IN const int& nChNum, IN const int& nShot, IN const int& nSizeY, IN const int& nSampling, IN const double& dblAngle, IN const double& dblChippingSizeX, IN const double& dblChippingSizeY,
		IN const DPOINT& dptCenter, IN const std::vector<DPOINT>& vctPointChipping, IN const RECT& pChippingRect);
	
	void DrawChippingRect(IN CRavidImageView* pView,
		IN const CRect& rChipping, IN const int& nShot, IN const int& nSizeY, IN const float& fWidth, IN const float& fHeight);
	bool Find_Crack_Ori(Ravid::Algorithms::CRavidImage * pImgInfo, int nChannel, int nShot,LPRECT pRect);


	CRavidQuadrangle<double> InflateQuadrangle(CRavidQuadrangle<double>& rqBase, double dblLeft, double dblTop, double dblRight, double dblBottom);

	std::vector<CRavidQuadrangle<double>> MergeQuadrangleVectors(const std::vector<CRavidQuadrangle<double>>& vec1, const std::vector<CRavidQuadrangle<double>>& vec2);
	bool EqualQuadrangle(const CRavidQuadrangle<double>& rect1, const CRavidQuadrangle<double>& rect2);


	enum class BlobJudge
	{
		CRACK,
		SCRATCH,
		MATTER,
		KNOWN,

	};



	bool GetDominantThicknessImproved(CImageInfo* pImgInfo, RECT rcRegion, int* pResultThickness);
	bool GetRavidDominantThicknessImproved(CRavidImage* pImgInfo, RECT rcRegion, int* pResultThickness, const bool& bReverse);


	bool AssignRavidImageToSherpaImage(CRavidImage * pRI, CImageInfo * pSI);
	bool AssignSherpaImageToRavidImage(CImageInfo * pSI, CRavidImage * pRI);
//   	bool AssignRavidImageToOpenCVImage(CRavidImage *riSrc, cv::Mat *pDst);										
//   	bool AssignOpenCVImageToRavidImage(cv::Mat &matSrc, CRavidImage *pDst);	

protected:

	CCriticalSection m_csCcut;


private:

	CRACK_DATA * m_ResultData[(int)EInpLineCam::COUNT];

	volatile long	m_lNgCnt;
	
	
	std::vector<CRavidRect<double>> m_vctDefectCrack[(int)EInpLineCam::COUNT];
	std::vector<CRavidRect<double>> m_vctDefectCrackCare[(int)EInpLineCam::COUNT];
	std::vector<CRavidRect<double>> m_vctDefectChipping[(int)EInpLineCam::COUNT];
	std::vector<CRavidRect<double>> m_vctDefectCcutLength[(int)EInpLineCam::COUNT];
	std::vector<long> m_vctDefectCrackCnt[(int)EInpLineCam::COUNT];
	std::vector<long> m_vctDefectCrackCareCnt[(int)EInpLineCam::COUNT];
	std::vector<CRavidRect<double>> m_vctSideChipping;
	std::vector<CRavidRect<double>> m_vctSideChipping_Care;


	bool m_bFindTopFirstCcut = false;
	bool m_bFindBtmFirstCcut = false;

	double m_CrossCcutLength_LX;
	double m_CrossCcutLength_LY;
	double m_CrossCcutLength_RX;
	double m_CrossCcutLength_RY;

	


	std::deque<sImageInspectInfo*> m_deqCrackInfo[(int)EInpLineCam::COUNT];
	CCriticalSection m_csCrackInfo[(int)EInpLineCam::COUNT];


public:
	//Data
	CRACK_DATA * GetCrackData(int nChannel)
	{
		if (!RANGE_IN(nChannel, 0, (int)EInpLineCam::COUNT))
			return nullptr;

		return m_ResultData[nChannel];
	}
	void ClearCrackData()
	{
		for(int nData = 0; nData < (int)EInpLineCam::COUNT; ++nData)
			m_ResultData[nData]->Clear();
	}

	void Report_Crack_Curve(int nCh, const bool& bAuto);
	void ComputerMinMaxCurve(OUT double& dbl_Min, OUT double& dbl_Max, OUT double& dbl_Curve, IN const int& nCh);
	void Update_CurveInfo(IN const int& nCh, IN const double& dbl_Curve);
	void SaveReport(IN const int& nCh, IN CRACK_DATA* pData, IN const double& dbl_Min, IN const double& dbl_Max, IN const double& dbl_Curve);

	void SetInspect(CRavidImage* m_deqCrackInfo, int nChannel, int nShot);
	sImageInspectInfo* GetInspect(int nChannel);
	bool GetInspectSize(int nChannel);


	int GetRectDistance(CRavidRect<int>&r1,CRavidRect<int>&r2);

	void SetCcutLengthX(int nCh, int nPos, double dblCcutLengthX);
	void SetCcutLengthY(int nCh, int nPos, double dblCcutLengthX);



	public:
		vector<sDefectInfo_s> m_vecDefext[(int)EInpLineCam::COUNT];
	
};

extern bool CheckRegion(OUT CRavidRect<double>& rcRegion, IN const int& nSizeX, IN const int& nSizeY);
extern bool FillGrayValue(OUT std::vector<double>& vctDatas, IN CRavidImage* pImg, IN const CRavidRect<double>& rcRegion);
extern bool ComputeGrayMean(OUT double& dblMean, IN const std::vector<double>& vctDatas);
extern bool ComputeGrayStdev(OUT double& dblStdev, IN const std::vector<double>& vctDatas, IN const double& dblMean);
extern bool GetOtsuThreshold(OUT int& nThreshold, IN CRavidImage* pImg, IN const CRavidRect<double>& rcRegion);
extern bool FindWhiteGray(OUT std::vector<std::vector<int> >& vctResults, IN CRavidImage* pImg, IN const CRavidRect<double>& rcRegion, IN int& nThreshold, IN const bool& bReverse);
extern bool FillCandidata(OUT std::map<int, int>& mapCandidate, IN const std::vector<std::vector<int> >& vctResults, IN const CRavidRect<double>& rcRegion);
extern bool ChcekThickness(OUT int& nMaxIndex, IN std::map<int, int>& mapCandidate, IN const CRavidRect<double>& rcRegion);
extern void DrawInspectChippingRect(CRavidImageView* pView, RECT* rect, const int& nDivision_Y, const int& nSizeY, const int& nShot, const COLORREF& clr, const int& nLnWidth);

extern bool CheckDefectMaskArea(IN const int& nChNum, IN const int& nShot, IN const int& nSizeY, IN CRavidRect<double> rectArea);