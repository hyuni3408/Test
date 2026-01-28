#pragma once
class CLightCustom : public Ravid::Framework::CEventHandlerBase
{
public:


	CLightCustom();
	virtual ~CLightCustom();

	enum eStrobe
	{
		eStrobe_default = 1234,	// °³º°
		eStrobe_signal13 = 1133,	// [1 => 1,2], [3 => 3,4]
		eStrobe_signal134 = 1134,	// [1 => 1,2], [3 => 3], [4 => 4]
		eStrobe_signal4 = 1114,	// [1 => 1.2.3], [4 => 4]
		eStrobe_signal1 = 1111,	// [1 => 1,2,3,4]
	};

	virtual void OnReceivingPacket(_In_ Ravid::Framework::CPacket* pPacket, _In_ Ravid::Device::CDeviceBase* pDevice);


	CDeviceRS232C* m_pRS232C;
	void init();


	bool		SetLightSB(int nCh, int nValue);
	bool		SetLightSO(int nCh, int nValue);
	bool		SetLightPage(int nPageNumber);

	bool		SetLightAllON(bool bResult);
	bool		SetStrobe(eStrobe eSignal);

protected:


private:


};

