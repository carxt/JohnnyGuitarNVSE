#pragma once

#include <nvse/FormExtraData.hpp>

class JGExtraMapMarkerIcon final : public NVSE::FormExtraData {
public:
	NVSE_FED_DEFAULTS(JGExtraMapMarkerIcon);

	NiFixedString strPath;

	virtual const char* __fastcall GetIconPath() const;
	virtual void __fastcall SetIconPath(const char* apPath);
};