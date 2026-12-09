#include "fn_region.h"
#include "Bethesda/TESRegionDataManager.hpp"
#include "Bethesda/TESDataHandler.hpp"
#include "Bethesda/Interface.hpp"

TESRegionDataWeather* __fastcall GetWeatherData(const TESRegion* apRegion) {
	TESRegionData* pData = apRegion->GetRegionDataList()->Find(REGION_DATA_ID::WEATHER);
	if (pData)
		return static_cast<TESRegionDataWeather*>(pData);
	return nullptr;
}

TESRegionDataMap* __fastcall GetMapData(const TESRegion* apRegion) {
	TESRegionData* pData = apRegion->GetRegionDataList()->Find(REGION_DATA_ID::MAP);
	if (pData)
		return static_cast<TESRegionDataMap*>(pData);
	return nullptr;
}

SCRIPT_FN_EXECUTE(GetNthRegionWeatherGlobal) {
	TESRegion* pRegion = nullptr;
	int iIndex = -1;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRegion, &iIndex) && iIndex > 0 && pRegion && IS_FORM_TYPE(pRegion, TESRegion)) {
		TESRegionDataWeather* pWeatherData = GetWeatherData(pRegion);
		if (pWeatherData && !pWeatherData->kWeatherList.IsEmpty()) {
			auto pItem = pWeatherData->kWeatherList.GetAt(iIndex);
			if (pItem && pItem->GetItem() && pItem->GetItem()->uiChance)
				arResult.SetForm(pItem->GetItem()->pChanceVar);
		}
	}
	return true;
}

SCRIPT_FN_EXECUTE(GetNthRegionWeatherChance) {
	arResult.Reset();
	TESRegion* pRegion = nullptr;
	int32_t iIndex = -1;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRegion, &iIndex) && iIndex > 0 && pRegion && IS_FORM_TYPE(pRegion, TESRegion)) {
		TESRegionDataWeather* pWeatherData = GetWeatherData(pRegion);
		if (pWeatherData && !pWeatherData->kWeatherList.IsEmpty()) {
			auto pItem = pWeatherData->kWeatherList.GetAt(iIndex);
			if (pItem && pItem->GetItem())
				arResult.dVal = pItem->GetItem()->uiChance;
		}
	}
	return true;
}

SCRIPT_FN_EXECUTE(GetNthRegionWeatherType) {
	arResult.Reset();
	TESRegion* pRegion = nullptr;
	int32_t iIndex = -1;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRegion, &iIndex) && iIndex > 0 && pRegion && IS_FORM_TYPE(pRegion, TESRegion)) {
		TESRegionDataWeather* pWeatherData = GetWeatherData(pRegion);
		if (pWeatherData && !pWeatherData->kWeatherList.IsEmpty()) {
			auto pItem = pWeatherData->kWeatherList.GetAt(iIndex);
			if (pItem && pItem->GetItem() && pItem->GetItem()->pWeather)
				arResult.SetForm(pItem->GetItem()->pWeather);
		}
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetRegionMapName) {
	arResult.Reset();
	TESRegion* pRegion = nullptr;
	char cName[MAX_PATH];
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRegion, &cName) && pRegion && IS_FORM_TYPE(pRegion, TESRegion)) {
		TESRegionDataMap* pMapData = GetMapData(pRegion);
		if (pMapData) {
			pMapData->SetMapName(cName);
		}
		else {
			pMapData = static_cast<TESRegionDataMap*>(TESDataHandler::GetSingleton()->GetRegionDataManager()->ConstructRegionData(REGION_DATA_ID::MAP));
			pMapData->SetMapName(cName);
			pRegion->GetRegionDataList()->AddHead(pMapData);
		}
		arResult.dVal = 1;
	}
	return true;
}

SCRIPT_FN_EXECUTE(GetRegionMapName) {
	TESRegion* pRegion = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRegion) && pRegion && IS_FORM_TYPE(pRegion, TESRegion)) {
		TESRegionDataMap* pMapData = GetMapData(pRegion);
		if (pMapData) 
			g_strInterface->Assign(PASS_COMMAND_ARGS, pMapData->GetMapName());
	}
	return true;
}

SCRIPT_FN_EXECUTE(GetRegionWeathers) {
	arResult.Reset();
	TESRegion* pRegion = nullptr;
	NVSEArrayVar* pArray = g_arrInterface->CreateArray(nullptr, 0, apScript);
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRegion) && pRegion && IS_FORM_TYPE(pRegion, TESRegion)) {
		TESRegionDataWeather* pWeatherData = GetWeatherData(pRegion);
		if (pWeatherData) {
			auto pIter = pWeatherData->kWeatherList.GetHead();
			while (pIter && !pIter->IsEmpty()) {
				WeatherEntry* pEntry = pIter->GetItem();
				if (pEntry) {
					g_arrInterface->AppendElement(pArray, NVSEArrayElement(pEntry->pWeather));
					if (Script::GetConsoleOuput())
						Interface::PrintLine(pEntry->pWeather->GetFormEditorID());
				}
				pIter = pIter->GetNext();
			}
		}
	}
	g_arrInterface->AssignCommandResult(pArray, arResult);
	return true;
}

SCRIPT_FN_EXECUTE(ClearRegionWeathers) {
	arResult.Reset();
	TESRegion* pRegion = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRegion) && pRegion && IS_FORM_TYPE(pRegion, TESRegion)) {
		TESRegionDataWeather* pWeatherData = GetWeatherData(pRegion);
		if (pWeatherData) {
			pWeatherData->kWeatherList.FlushList();
			arResult.dVal = 1;
		}
	}
	return true;
}

SCRIPT_FN_EXECUTE(GetRegionWeatherOverride) {
	TESRegion* pRegion = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRegion) && pRegion && IS_FORM_TYPE(pRegion, TESRegion)) {
		TESRegionDataWeather* pWeatherData = GetWeatherData(pRegion);
		if (pWeatherData) {
			arResult.dVal = pWeatherData->bOverride;
			if (Script::GetConsoleOuput()) {
				Interface::PrintLine("GetRegionWeatherOverride >> %.f", arResult);
			}
		}
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetRegionWeatherOverride) {
	TESRegion* pRegion = nullptr;
	int bOverride = -1;
	arResult.Reset();
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRegion, &bOverride) && pRegion && IS_FORM_TYPE(pRegion, TESRegion)) {
		TESRegionDataWeather* weatherData = GetWeatherData(pRegion);
		if (weatherData) {
			weatherData->bOverride = bOverride;
			arResult.dVal = 1;
		}
	}
	return true;
}

SCRIPT_FN_EXECUTE(GetRegionWeatherPriority) {
	TESRegion* pRegion = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRegion) && pRegion && IS_FORM_TYPE(pRegion, TESRegion)) {
		TESRegionDataWeather* pWeatherData = GetWeatherData(pRegion);
		if (pWeatherData) {
			arResult.dVal = pWeatherData->GetPriority();
			if (Script::GetConsoleOuput()) {
				Interface::PrintLine("GetRegionWeatherPriority >> %.f", arResult);
			}
		}
	}
	return true;
}

SCRIPT_FN_EXECUTE(SetRegionWeatherPriority) {
	TESRegion* pRegion = nullptr;
	int32_t iPriority = -1;
	arResult.Reset();
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRegion, &iPriority) && pRegion && IS_FORM_TYPE(pRegion, TESRegion) && iPriority >= 0 && iPriority <= 100) {
		TESRegionDataWeather* pWeatherData = GetWeatherData(pRegion);
		if (pWeatherData) {
			pWeatherData->SetPriority(iPriority);
			arResult.dVal = 1;
		}
	}
	return true;
}

SCRIPT_FN_EXECUTE(IsWeatherInRegion) {
	arResult.Reset();
	TESRegion* pRegion = nullptr;
	TESWeather* pWeather = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRegion, &pWeather) && pRegion && IS_FORM_TYPE(pRegion, TESRegion) && pWeather && IS_FORM_TYPE(pWeather, TESWeather)) {
		TESRegionDataWeather* pWeatherData = GetWeatherData(pRegion);
		if (pWeatherData) {
			auto pIter = pWeatherData->kWeatherList.GetHead();
			while (pIter && !pIter->IsEmpty()) {
				WeatherEntry* pEntry = pIter->GetItem();
				if (pEntry && pEntry->pWeather == pWeather) {
					if (Script::GetConsoleOuput())
						Interface::PrintLine("The weather is found in Region Data");

					arResult.dVal = 1;
					return true;
				}

				pIter = pIter->GetNext();
			}
			if (Script::GetConsoleOuput())
				Interface::PrintLine("The weather is NOT found in Region Data");
		}
	}
	return true;
}

SCRIPT_FN_EXECUTE(RemoveRegionWeather) {
	arResult.Reset();
	TESRegion* pRegion = nullptr;
	TESWeather* pWeather = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRegion, &pWeather) && pRegion && IS_FORM_TYPE(pRegion, TESRegion) && pWeather && IS_FORM_TYPE(pWeather, TESWeather)) {
		TESRegionDataWeather* pWeatherData = GetWeatherData(pRegion);
		if (pWeatherData) {
			auto pIter = pWeatherData->kWeatherList.GetHead();
			while (pIter && !pIter->IsEmpty()) {
				WeatherEntry* pEntry = pIter->GetItem();
				if (pEntry && pEntry->pWeather == pWeather) {
					pIter->RemoveHead();
					if (Script::GetConsoleOuput())
						Interface::PrintLine("The weather is removed from Region Data");
					arResult.dVal = 1;
					return true;
				}

				pIter = pIter->GetNext();
			}
			if (Script::GetConsoleOuput())
				Interface::PrintLine("The pWeather is NOT found in Region Data");
		}
	}
	return true;
}

SCRIPT_FN_EXECUTE(AddRegionWeather) {
	arResult.Reset();
	TESRegion* pRegion = nullptr;
	TESWeather* pWeather = nullptr;
	uint32_t uiChance = 0;
	TESGlobal* pChanceVar = nullptr;
	if (ExtractArgsEx(EXTRACT_ARGS_EX, &pRegion, &pWeather, &uiChance, &pChanceVar) && pRegion && IS_FORM_TYPE(pRegion, TESRegion) && pWeather && IS_FORM_TYPE(pWeather, TESWeather)) {
		TESRegionDataWeather* pWeatherData = GetWeatherData(pRegion);
		if (pWeatherData) {
			auto pIter = pWeatherData->kWeatherList.GetHead();
			while (pIter && !pIter->IsEmpty()) {
				WeatherEntry* pEntry = pIter->GetItem();
				if (pEntry && pEntry->pWeather == pWeather)
					return true;

				pIter = pIter->GetNext();
			}

			WeatherEntry* pEntry = BSMemory::malloc<WeatherEntry>();
			pEntry->uiChance = uiChance;
			pEntry->pChanceVar = pChanceVar;
			pEntry->pWeather = pWeather;
			pWeatherData->kWeatherList.AddHead(pEntry);
			arResult.dVal = 1;
		}
	}
	return true;
}