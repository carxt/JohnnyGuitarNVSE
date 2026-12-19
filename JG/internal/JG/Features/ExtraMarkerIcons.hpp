#pragma once

class TESObjectREFR;

namespace ExtraMarkerIcons {

	void Install();

	void __fastcall SetMapMarkerIcon(TESObjectREFR* apRef, const char* apIconPath);
	const char* __fastcall GetMapMarkerIcon(const TESObjectREFR* apRef, uint16_t ausMarkerType);

};