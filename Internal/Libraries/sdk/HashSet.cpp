#include "il2cpp_sdk.hpp"

#include <map>

struct HSData {
public:
	int version;
	void* arr;
	size_t cnt;
};
static std::map<HashSet*, HSData*> cache;

void HashSet::ClearCache() {
	for (auto [hs, data] : cache)
		delete data;

	cache.clear();
}

void HashSet::AddCache(void* arr, size_t cnt) {
	HSData* data = cache[this];
	if (data) {
		if (data->arr)
			delete[] data->arr;

		data->version = GetFieldValue<int>(i2cHashStr("_version"));
		data->arr = arr;
		data->cnt = cnt;
	}
	else {
		data = new HSData();

		data->version = GetFieldValue<int>(i2cHashStr("_version"));
		data->arr = arr;
		data->cnt = cnt;

		cache[this] = data;
	}
}
bool HashSet::IsCached(void** arr_out, size_t* cnt) {
	HSData* data = cache[this];
	if (!data)
		return false;

	int version = GetFieldValue<int>(i2cHashStr("_version"));
	if (data->version == version) {
		*arr_out = data->arr;
		*cnt = data->cnt;

		return true;
	}

	return false;
}