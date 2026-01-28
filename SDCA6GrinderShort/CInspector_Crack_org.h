#pragma once

#define PI 3.14

class CInspector_Crack
{
public:
	CInspector_Crack();
	virtual ~CInspector_Crack();



	bool InspectCrack(Ravid::Algorithms::CRavidImage * pImgInfo, int nInspectionType);

	SInspectData* m_nData ;//

	void ResetNGCnt();

	bool m_bFindFirst = false;
	bool m_bObjectFind = false;


	bool InspectCrack_Main(Ravid::Algorithms::CRavidImage * pImgInfo, int nInspectionType, int nShot);


	bool Find_Align_2(Ravid::Algorithms::CRavidImage * pImgInfo,Ravid::Framework::CRavidImageView * pView, int nShot, CRavidRect<double>* pRect);


	bool Find_CcutTop(Ravid::Algorithms::CRavidImage * pImgInfo,Ravid::Framework::CRavidImageView * pView, int nShot, CRavidRect<double>* pRect);
	bool Find_CcutBtm(Ravid::Algorithms::CRavidImage * pImgInfo,Ravid::Framework::CRavidImageView * pView, int nShot, CRavidRect<double>* pRect);


	//////////////////////////////////////////////////////////////////////////

	bool InspectCrack_Test(CRavidImage *pImgInfo, int nShot, CRavidRect<double>* pRect);

	bool CrackAlign_Test(CRavidImage *pImgInfo, int nShot, CRavidRect<double>* pRect);

// 	bool Find_CcutTop_New(CRavidImage* pInspectionInfo, int nChanel, int nShot,CRavidRect<double>* pRect);
// 	bool Find_CcutBtm_New(CRavidImage * pImgInfo, CRavidImageView * pView, int nChannel, int nShot, CRavidRect<double>* pRect);
	//////////////////////////////////////////////////////////////////////////

	CRavidPoint<double> m_dptCcut;

	bool Find_Crack2(Ravid::Algorithms::CRavidImage * pImgInfoData,Ravid::Framework::CRavidImageView * pView, int nShot, CRavidRect<double>* pRect);

	long GetPageLength(){return 10000;}
protected:
	CCriticalSection m_csCcut;
	int				m_nID;

public:
	void SetID(int nID) { m_nID = nID; };
	int GetID() { return m_nID; };

private:
	volatile long	m_lNgCnt;
	long	m_lCrackCurveStep;
	std::vector<CRavidRect<double>> m_vctDefectCrack;
	std::vector<CRavidRect<double>> m_vctDefectCrackCare;
	std::vector<CRavidRect<double>> m_vctDefectChipping;
	std::vector<CRavidRect<double>> m_vctDefectCcutLength;
	std::vector<long> m_vctDefectCrackCnt;
	std::vector<long> m_vctDefectCrackCareCnt;
	std::vector<CRavidRect<double>> m_vctSideChipping;
	std::vector<CRavidRect<double>> m_vctSideChipping_Care;

	bool m_bFindTopFirstCcut = false;
	bool m_bFindBtmFirstCcut = false;

	double m_CrossCcutLength_LX;
	double m_CrossCcutLength_LY;
	double m_CrossCcutLength_RX;
	double m_CrossCcutLength_RY;

	double m_dblCrackPos[1000];


	std::deque<sImageInspectInfo*> m_deqCrackInfo;
	CCriticalSection m_csCrackInfo;


	//volatile bool m_bCrackThread = false;
	//ThreadContext* m_pCrackThread;

public:

	void SetInspect(CRavidImage* m_deqCrackInfo, int nShot);
	sImageInspectInfo* GetInspect();
	bool GetInspectSize();

	void ClearData();

	void SaveData_Crack_Curve();

	//////////////////////////////////////////////////////////////////////////	
	double GetCrackPos(int Pos)const {	return m_dblCrackPos[Pos];}
	long GetCreackCurvStep()const { return m_lCrackCurveStep; }

	//////////////////////////////////////////////////////////////////////////

private:
	double m_dblMinData = 0;
	double m_dblMaxData = 0;
	double m_dblDiffData = 0;

public:
	void SetMinData(double dblMin) { m_dblMinData = dblMin; }
	void SetMaxData(double dblMax) { m_dblMaxData = dblMax; }
	void SetDiffData(double dblDiff) { m_dblDiffData = dblDiff; }

	double GetMinData()const { return m_dblMinData; }
	double GetMaxData()const { return m_dblMinData; }
	double GetDiffData()const { return m_dblDiffData; }
};				
