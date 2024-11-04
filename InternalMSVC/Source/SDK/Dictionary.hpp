#pragma once

class Dictionary : public Il2CppWrapObject {
public:
	template<typename TK, typename TV>
	struct Slot {
		int hashCode;
		int next;
		TK key;
		TV val;
	};

	template<typename TK, typename TV>
	bool TryGetValue(TK i_key, TV* o_val) {
		if (!o_val)
			return false;

		Il2CppWrapArray* _arr = nullptr;
		_arr = GetFieldValue<Il2CppWrapArray*>(I2CHS("_entries"));

		std::cout << "Arr-le: " << std::dec << (int)_arr->max_len << std::endl;

		for (size_t i = 0; i < _arr->max_len; i++) {
			Slot<TK, TV> slot = _arr->GetValue<Slot<TK, TV>>(i, Slot<TK, TV>());
			/*if (slot.key == i_key) {
				*o_val = slot.val;
				return true;
			}*/
		}

		return false;
	}
};