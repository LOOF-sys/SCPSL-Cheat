#pragma once

namespace D3DUtils {
	enum Status {
		UnknownError = -1,
		NotSupportedError = -2,
		ModuleNotFound = -3,

		AlreadyInitializedError = -4,
		NotInitializedError = -5,

		Success = 0
	};

	Status Init();
	void Shutdown();

	Status Bind(uint16_t idx, void* func, void** orig);
	void Unbind(uint16_t idx);

	uint64_t* GetMethodsTable();
}