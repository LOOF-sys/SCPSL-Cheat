#pragma once

class HashSet : public Il2CppWrapObject {
public:
	template<typename T>
	struct Slot {
		int hashCode;
		int next;
		T value;
	};

	static void ClearCache();

	// This won't really work if GetValues is used multiple times from different locations
	bool HasChanged() {
		void* tmp = nullptr;
		size_t tmp_s = 0;
		return !IsCached(&tmp, &tmp_s); // If the value is cached we know it has changed
	}

	template<typename T>
	T* GetValues(size_t* cnt) {
		if (!cnt)
			return nullptr;

		void* cached_arr = nullptr;
		if (IsCached(&cached_arr, cnt))
			return (T*)cached_arr;

		Il2CppWrapArray* _arr = nullptr;
		_arr = GetFieldValue<Il2CppWrapArray*>(I2CHS("_slots"));
		int lastIdx = GetFieldValue<int>(I2CHS("_lastIndex"));

		std::vector<Slot<T>> slots;
		for (int i = 0; i < lastIdx; i++) {
			Slot<T> slot = _arr->GetValue<Slot<T>>(i, Slot<T>());
			if (slot.hashCode >= 0)
				slots.push_back(slot);
		}

		*cnt = slots.size();
		if (!*cnt)
			return nullptr;

		T* result = new T[*cnt];
		size_t cntr = 0;
		for (Slot<T> slot : slots)
			result[cntr++] = slot.value;

		AddCache(result, *cnt); // This will also overwrite the data in that cache
		return result;
	}

private:
	bool IsCached(void** out_arr, size_t* cnt);
	void AddCache(void* arr, size_t cnt);
};