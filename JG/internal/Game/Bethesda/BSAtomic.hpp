#pragma once

template<class T>
concept BSAtomicValue = std::integral<T> || std::is_enum_v<T>;

template<class T, class SIZE>
concept BSAtomicValueSized = sizeof(T) == sizeof(SIZE) && BSAtomicValue<T>;

// GAME - 0x40B460
#pragma region Increment

template<BSAtomicValueSized<uint8_t> T>
SPEC_INLINE T BSAtomicIncrement(T& arValue) { 
	return (T)_InterlockedExchangeAdd8(reinterpret_cast<volatile char*>(&arValue), 1);
}

template<BSAtomicValueSized<uint16_t> T>
SPEC_INLINE T BSAtomicIncrement(T& arValue) { 
	return (T)_InterlockedIncrement16(reinterpret_cast<volatile short*>(&arValue)); 
}

template<BSAtomicValueSized<uint32_t> T>
SPEC_INLINE T BSAtomicIncrement(T& arValue) { 
	return (T)_InterlockedIncrement(reinterpret_cast<volatile long*>(&arValue)); 
}

#pragma endregion

// GAME - 0x4019A0
#pragma region Decrement

template<BSAtomicValueSized<uint8_t> T>
SPEC_INLINE T BSAtomicDecrement(T& arValue) {
	return (T)_InterlockedExchangeAdd8(reinterpret_cast<volatile char*>(&arValue), -1);
}

template<BSAtomicValueSized<uint16_t> T>
SPEC_INLINE T BSAtomicDecrement(T& arValue) {
	return (T)_InterlockedDecrement16(reinterpret_cast<volatile short*>(&arValue));
}

template<BSAtomicValueSized<uint32_t> T>
SPEC_INLINE T BSAtomicDecrement(T& arValue) {
	return (T)_InterlockedDecrement(reinterpret_cast<volatile long*>(&arValue)); 
}

#pragma endregion

// GAME - 0x868770
#pragma region Exchange

template<BSAtomicValueSized<uint8_t> T>
SPEC_INLINE T BSAtomicAssign(T& arDestination, std::type_identity_t<T> aNewValue) {
	return (T)_InterlockedExchange8(reinterpret_cast<volatile short*>(&arDestination), aNewValue);
}

template<BSAtomicValueSized<uint16_t> T>
SPEC_INLINE T BSAtomicAssign(T& arDestination, std::type_identity_t<T> aNewValue) {
	return (T)_InterlockedExchange16(reinterpret_cast<volatile short*>(&arDestination), aNewValue);
}

template<BSAtomicValueSized<uint32_t> T>
SPEC_INLINE T BSAtomicAssign(T& arDestination, std::type_identity_t<T> aNewValue) {
	return (T)_InterlockedExchange(reinterpret_cast<volatile long*>(&arDestination), aNewValue);
}

#pragma endregion

// GAME - 0x43B460
#pragma region CompareExchange

template<BSAtomicValueSized<uint8_t> T>
SPEC_INLINE T BSAtomicCompareExchange(T& arDestination, std::type_identity_t<T> aCompare, std::type_identity_t<T> aValue) {
	return (T)_InterlockedCompareExchange8(reinterpret_cast<volatile char*>(&arDestination), aValue, aCompare); 
}

template<BSAtomicValueSized<uint16_t> T>
SPEC_INLINE T BSAtomicCompareExchange(T& arDestination, std::type_identity_t<T> aCompare, std::type_identity_t<T> aValue) {
	return (T)_InterlockedCompareExchange16(reinterpret_cast<volatile short*>(&arDestination), aValue, aCompare);
}

template<BSAtomicValueSized<uint32_t> T>
SPEC_INLINE T BSAtomicCompareExchange(T& arDestination, std::type_identity_t<T> aCompare, std::type_identity_t<T> aValue) {
	return (T)_InterlockedCompareExchange(reinterpret_cast<volatile long*>(&arDestination), aValue, aCompare);
}

#pragma endregion

// GAME - 0x4491C0
template<BSAtomicValue T>
SPEC_INLINE bool CompareAndSwapEx(T& arDestination, std::type_identity_t<T> aValue, std::type_identity_t<T> aCompare) {
	return BSAtomicCompareExchange(arDestination, aCompare, aValue) == aCompare;
}