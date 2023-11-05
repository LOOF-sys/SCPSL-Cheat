#pragma once

class HashSet : public Il2CppWrapObject {
public:
	template<typename T>
	struct Slot {
		int hashCode;
		int next;
		T value;
	};

	template<typename T>
	T* GetValues(size_t* cnt, T* arr = nullptr) {
		if (!cnt)
			return nullptr;

		Il2CppWrapArray* _arr = nullptr;
		_arr = GetFieldValue<Il2CppWrapArray*>(i2cHashStr("_slots"));
		int lastIdx = GetFieldValue<int>(i2cHashStr("_lastIndex"));

		std::vector<Slot<T>> slots;
		for (int i = 0; i < lastIdx; i++) {
			Slot<T> slot = _arr->GetValue<Slot<T>>(i, Slot<T>());
			if (slot.hashCode >= 0)
				slots.push_back(slot);
		}

		*cnt = slots.size();
		if (!*cnt)
			return nullptr;

		T* result = (!arr ? new T[*cnt] : arr);
		size_t cntr = 0;
		for (Slot<T> slot : slots)
			result[cntr++] = slot.value;

		return result;
	}
};