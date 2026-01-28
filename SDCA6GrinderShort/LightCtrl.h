#pragma once
class CLightCtrl
{

public:
	CLightCtrl();
	CLightCtrl(const CLightCtrl&) {};
	virtual ~CLightCtrl();

	enum eRS232Error
	{
		eRS232Error_Unconnected,
		eRS232CError_IsInitialized,
	};

	enum eStrobe
	{
		eStrobe_default =	1234,	// 개별
		eStrobe_signal13 =	1133,	// [1 => 1,2], [3 => 3,4]
		eStrobe_signal134 = 1134,	// [1 => 1,2], [3 => 3], [4 => 4]
		eStrobe_signal4 =	1114,	// [1 => 1.2.3], [4 => 4]
		eStrobe_signal1	=	1111,	// [1 => 1,2,3,4]
	};

	typedef struct sPageData
	{
		int nLightValue[4] = { 0, };
		int nOntime[4] = { 0, };
	}PageData, *pPageData;


private:
	CCriticalSection m_csSendpacket;
	bool SendData(CPacket &packet, int nDev = 0);

	PageData sData = { 0, };
	int			m_nDev;

public:
	bool InitDeviceLight(int nDev = 0);
	bool TerminateDviceLight(int nDev = 0);

	// 조명 제어
	bool SetLightOn(int nCh = 0);
	bool SetLightOff(int nCh = 0);
	bool SetLightAllON(bool bOn);



	// 조명 설정
	bool SetLightBright(int nCh, int nVal);
	bool SetLightLimit(int nLimit, int nCh = 0 );
	bool SetLightPage(int nPage, PageData pageData = { 0, });
	bool SetStrobe(eStrobe eSignal);

	bool GetLightPage(int nPage);


	// 오류 처리
	void ErrorProcess(eRS232Error error);
};

