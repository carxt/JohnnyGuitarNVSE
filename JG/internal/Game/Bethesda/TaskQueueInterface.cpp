#include "TaskQueueInterface.hpp"

// GAME - 0x4537B0
TaskQueueInterface* TaskQueueInterface::GetSingleton() {
	return *reinterpret_cast<TaskQueueInterface**>(0x11DF1A8);
}

// GAME - 0x87ACB0
void TaskQueueInterface::QueueBiped3DDetach(NiAVObject* apObject) {
	ThisCall(0x87ACB0, this, apObject);
}

// GAME - 0x87AC00
void TaskQueueInterface::QueueNodeAttach(NiAVObject* apObject, NiNode* apNewParent, bool abFirst, bool abUpdateProperties) {
	ThisCall(0x87AC00, this, apObject, apNewParent, abFirst, abUpdateProperties);
}

// GAME - 0x87AC60
void TaskQueueInterface::QueueNodeDetach(NiAVObject* apObject) {
	ThisCall(0x87AC60, this, apObject);
}
