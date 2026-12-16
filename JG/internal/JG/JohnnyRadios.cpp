#include "JohnnyRadios.hpp"
#include "Bethesda/TESObjectREFR.hpp"
#include "Bethesda/FalloutRadio.hpp"

#include <unordered_set>

namespace JohnnyRadios {

	using FormIDSet = std::unordered_set<FormID>;

	static uint64_t ullTimer = GetTickCount64();
	static FormIDSet* pAvailableRadios;

	void Reset() {
		if (pAvailableRadios)
			pAvailableRadios->clear();
	}

	void Update() {
		BSSimpleList<TESObjectREFR*>* pIter = FalloutRadio::GetDiscoveredStationsList();
		if (pIter && !pIter->IsEmpty()) {
			if (!pAvailableRadios)
				pAvailableRadios = new FormIDSet();

			if (pAvailableRadios->empty() || (GetTickCount64() - ullTimer) > 1000) {
				ullTimer = GetTickCount64();

				pAvailableRadios->clear();
				pAvailableRadios->insert(0);

				while (pIter && !pIter->IsEmpty()) {
					TESObjectREFR* pRef = pIter->GetItem();
					if (pRef && !pRef->GetTemporary()) [[likely]]
						pAvailableRadios->insert(pRef->GetFormID());
					pIter = pIter->GetNext();
				}
			}
		}
	}

	bool __fastcall IsAvailable(FormID auiFormID) {
		return pAvailableRadios && pAvailableRadios->contains(auiFormID);
	}

}