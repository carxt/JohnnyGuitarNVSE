#include "JGExtraMapMarkerIcon.hpp"

const char* __fastcall JGExtraMapMarkerIcon::GetIconPath() const { 
	return strPath; 
}

void __fastcall JGExtraMapMarkerIcon::SetIconPath(const char* apPath) { 
	strPath = apPath; 
};
