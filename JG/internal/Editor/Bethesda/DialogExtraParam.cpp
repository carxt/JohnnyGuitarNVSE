#include "DialogExtraParam.hpp"
#include "Bethesda/BSMemObject.hpp"

// GECK - 0x477930
DialogExtraParam* DialogExtraParam::Create() {
    return BSMemory::create<DialogExtraParam, 0x477930>();
}
