#pragma once

class BSTexturePalette {
public:
	static void Lock();
	
	static bool TryLock();

	static void Unlock();

};