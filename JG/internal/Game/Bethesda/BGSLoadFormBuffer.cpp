#include "BGSLoadFormBuffer.hpp"

// GAME - 0x8648E0
bool BGSLoadFormBuffer::LoadFormID(FormID& arFormID) {
    return ThisCall<bool>(0x8648E0, this, &arFormID);
}
