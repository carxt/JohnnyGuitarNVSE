#pragma once

class TESForm;

class FormComponentCollection {
public:
	TESForm* pForms[38];
};

ASSERT_SIZE(FormComponentCollection, 0x98);