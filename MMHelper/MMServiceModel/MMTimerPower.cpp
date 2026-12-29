#include "stdafx.h"
#include "MMTimerPower.h"

//////////////////////////////////////////////////////////////////////////
struct tagTimerNode
{
	void *								pOwner = nullptr;
	uint32_t							uTimerID = 0;
	uint32_t							uTimerTarget = 0;
	uint32_t							uElapse = 0;
	FuncTimer							pCallBack = NULL;
	bool								bRepeat = false;
	bool								bKilled = false;

	tagTimerNode()
	{

	}
	tagTimerNode(void *pOwner, uint32_t uTimerID, uint32_t uTimerTarget, uint32_t uElapse, FuncTimer pCallBack, bool bRepeat)
		: pOwner(pOwner)
		, uTimerID(uTimerID)
		, uTimerTarget(uTimerTarget)
		, uElapse(uElapse)
		, pCallBack(pCallBack)
		, bRepeat(bRepeat)
	{

	}
	bool operator < (const tagTimerNode &NodeComp) const
	{
		return uTimerTarget < NodeComp.uTimerTarget;
	}
	bool operator == (const tagTimerNode &NodeComp)
	{
		return (uTimerID == NodeComp.uTimerID && pOwner == NodeComp.pOwner);
	}
};

struct CMMTimerPower::tagData
{
	std::recursive_mutex				DataLock;
	bool								bInited = false;
	uint32_t							uTimeCur = 0;
	std::deque<tagTimerNode>			queTimerTask;
	std::thread							ThreadPower;
	bool								bStop = false;

	void Init()
	{
		{
			std::lock_guard<std::recursive_mutex> Lock(DataLock);

			if (bInited) return;

			bInited = true;
			bStop = false;
		}

		ThreadPower = std::thread([&]()
		{
#ifdef DuiPlatform_SDL
			uTimeCur = static_cast<uint32_t>(SDL_GetTicks());

			while (false == bStop)
			{
				PowerTime();

				SDL_Delay(1);
			}
#else
			// Init Com
			::CoInitialize(nullptr);
			::OleInitialize(nullptr);

			uTimeCur = GetTickCount();

			while (false == bStop)
			{
				PowerTime();

				Sleep(1);
			}

			::CoUninitialize();
			::OleUninitialize();
#endif
		});

		return;
	}

	void UnInit()
	{
		bStop = true;
		if (ThreadPower.joinable())
		{
			ThreadPower.join();
		}

		//info
		{
			std::lock_guard<std::recursive_mutex> Lock(DataLock);

			bInited = false;
		}

		return;
	}

	void SetTimer(uint32_t uTimerID, uint32_t uElapse, bool bRepeat, FuncTimer pCallBack, void *pOwner)
	{
		if (bStop || NULL == pCallBack) return;

		KillTimer(uTimerID, pOwner);

		{
			std::lock_guard<std::recursive_mutex> Lock(DataLock);

			uint32_t uTimerTarget = uTimeCur + uElapse;
			tagTimerNode TimerNode;
			TimerNode.pOwner = pOwner;
			TimerNode.uTimerID = uTimerID;
			TimerNode.uTimerTarget = uTimerTarget;
			TimerNode.uElapse = uElapse;
			TimerNode.bRepeat = bRepeat;
			TimerNode.pCallBack = pCallBack;
			queTimerTask.push_back(TimerNode);
		}

		return;
	}

	void KillTimer(uint32_t uTimerID, void *pOwner)
	{
		std::lock_guard<std::recursive_mutex> Lock(DataLock);

		auto pFind = find_if(queTimerTask.begin(), queTimerTask.end(), [=](const tagTimerNode &NodeComp)
		{
			return (NodeComp.pOwner == pOwner 
				&& NodeComp.uTimerID == uTimerID
				&& false == NodeComp.bKilled);
		});
		if (pFind != queTimerTask.end())
		{
			pFind->bKilled = true;
		}

		return;
	}

	void KillTimerAll(void *pOwner)
	{
		std::lock_guard<std::recursive_mutex> Lock(DataLock);

		for (auto &TimerNode : queTimerTask)
		{
			if (TimerNode.pOwner == pOwner
				&& false == TimerNode.bKilled)
			{
				TimerNode.bKilled = true;
			}
		}

		return;
	}

	void PowerTime()
	{
		std::lock_guard<std::recursive_mutex> Lock(DataLock);

#ifdef DuiPlatform_SDL
		uTimeCur = static_cast<uint32_t>(SDL_GetTicks());
#else
		uTimeCur = GetTickCount();
#endif

		bool bNeedClear = false;
		for (int n = 0; n < queTimerTask.size(); n++)
		{
			auto &TimerNode = queTimerTask[n];
			if (TimerNode.uTimerTarget <= uTimeCur
				&& false == TimerNode.bKilled)
			{
				TimerNode.pCallBack();

				if (TimerNode.bRepeat)
				{
					TimerNode.uTimerTarget = uTimeCur + TimerNode.uElapse;
				}
				else
				{
					TimerNode.bKilled = true;
					bNeedClear = true;
				}

				continue;
			}
			if (TimerNode.bKilled)
			{
				bNeedClear = true;
			}
		}
		if (bNeedClear)
		{
			queTimerTask.erase(std::remove_if(queTimerTask.begin(), queTimerTask.end(), [](const tagTimerNode &TimerNode)
			{
				return TimerNode.bKilled;
			}), queTimerTask.end());
		}

		return;
	}
};

//////////////////////////////////////////////////////////////////////////
CMMTimerPower::CMMTimerPower()
{
	return;
}

CMMTimerPower::~CMMTimerPower()
{
	UnInit();

	return;
}

void CMMTimerPower::Init()
{
	if (m_pData) return;

	m_pData = new tagData();
	m_pData->Init();

	return;
}

void CMMTimerPower::UnInit()
{
	if (NULL == m_pData) return;

	m_pData->UnInit();

	MMSafeDelete(m_pData);

	return;
}

void CMMTimerPower::SetTimer(uint32_t uTimerID, uint32_t uElapse, bool bRepeat, FuncTimer pCallBack, void *pOwner)
{
	if (NULL == m_pData) return;

	return m_pData->SetTimer(uTimerID, uElapse, bRepeat, pCallBack, pOwner);
}

void CMMTimerPower::KillTimer(uint32_t uTimerID, void *pOwner)
{
	if (NULL == m_pData) return;

	return m_pData->KillTimer(uTimerID, pOwner);
}

void CMMTimerPower::KillTimerAll(void *pOwner)
{
	if (NULL == m_pData) return;

	return m_pData->KillTimerAll(pOwner);
}

//////////////////////////////////////////////////////////////////////////
CMMTimerPowerSingle::CMMTimerPowerSingle()
{
	return;
}

CMMTimerPowerSingle::~CMMTimerPowerSingle()
{
	return;
}

CMMTimerPowerSingle * CMMTimerPowerSingle::GetInstance()
{
	static CMMTimerPowerSingle Obj;
	return &Obj;
}