#pragma once

#include "Bethesda/BSExtraData.hpp"

class TESForm;

class DialogExtraParam : public BSExtraData {
public:
	union Data {
		bool		b;
		int8_t		c;
		int16_t		s;
		int32_t		i;
		uint8_t		uc;
		uint16_t	us;
		uint32_t	ui;
		void*		p;
	};

	Data	uData[3];

	BSEXTRA_TYPE(DialogExtraParam);

	static DialogExtraParam* Create();
};

ASSERT_SIZE(DialogExtraParam, 0x18);