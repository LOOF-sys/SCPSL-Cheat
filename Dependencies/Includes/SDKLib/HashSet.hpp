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

	template<typename T>
	T* GetValues(size_t* cnt) {
		if (!cnt)
			return nullptr;

		void* cached_arr = nullptr;
		if (IsCached(&cached_arr, cnt))
			return (T*)cached_arr;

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

		T* result = new T[*cnt];
		size_t cntr = 0;
		for (Slot<T> slot : slots)
			result[cntr++] = slot.value;

		AddCache(result, *cnt); // This will also overwrite the data in that cache
		return result;
	}

private:
	void AddCache(void* arr, size_t cnt);
	bool IsCached(void** out_arr, size_t* cnt);
};