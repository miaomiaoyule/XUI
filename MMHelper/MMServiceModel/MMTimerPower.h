#ifndef __MM_TIMERPOWER_H__
#define __MM_TIMERPOWER_H__

#pragma once

//////////////////////////////////////////////////////////////////////////
typedef std::function<void()> FuncTimer;

//////////////////////////////////////////////////////////////////////////
class MMHELPER_API CMMTimerPower
{
	struct tagData;

public:
	CMMTimerPower();
	~CMMTimerPower();

private:
	tagData *							m_pData = NULL;

public:
	void Init();
	void UnInit();

	void SetTimer(uint32_t uTimerID, uint32_t uElapse, bool bRepeat, FuncTimer pCallBack, void *pOwner);
	void KillTimer(uint32_t uTimerID, void *pOwner);
	void KillTimerAll(void *pOwner);
};

//////////////////////////////////////////////////////////////////////////
class MMHELPER_API CMMTimerPowerSingle : public CMMTimerPower
{
protected:
	CMMTimerPowerSingle();
	~CMMTimerPowerSingle();

public:
	static CMMTimerPowerSingle * GetInstance();
};


#endif