#pragma once

struct NVSEInterface;

namespace JohnnyLoaders {

#ifdef GAME
	void OnNVSEPreload();
#endif

	void OnAllocatorInit();

	void OnNVSEQuery(const NVSEInterface* apNVSE);

	void OnPostQueryPlugins();

	void OnNVSELoad(const NVSEInterface* apNVSE);
	
	void OnPostLoad();
	
	void OnPostPostLoad();

	void OnWinMain();

#ifdef GAME
	void OnDeferredInit();
#endif

}