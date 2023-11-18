#include "Source.hpp"

#pragma region 

HMODULE m_mdlUnityPlayer = 0;
HMODULE m_mdlGameAssembly = 0;

Il2CppContext* m_ctxInstance = nullptr;
Il2CppDomain* m_ptrDomain = nullptr;
// We dont need to delete this as its added to m_vArrays
Il2CppWrapImage** m_arrImages = nullptr; 

std::map<uint64_t, uint64_t> m_mExports;
std::map<uint64_t, Il2CppWrapImage*> m_mImages;
std::vector<void*> m_vArrays;

#pragma endregion

namespace Functions
{
	HMODULE GetModuleHandleA(LPCSTR ModuleName);
	HMODULE GetModuleHandleW(LPCWSTR ModuleName);
	PVOID GetProcAddress(HMODULE Module, LPCSTR RoutineName);
}

Il2CppContext::Il2CppContext(HMODULE gameAssembly, uint64_t expStart, uint64_t expEnd) {
	if (m_ctxInstance) {
		delete this;
		return;
	}

	size_t matches = 0;
	uint64_t* arr = Memory::ScanForPattern(m_mdlUnityPlayer, "48 8D 15 ? ? ? ?", &matches);
	for (size_t i = 0; i < matches; i++) {
		uint64_t addr = arr[i];

		// Check if the addr is inside LoadIl2Cpp function
		if (addr < expStart || addr > expEnd)
			continue;

		hdes data;
		hde_disasm(addr, data);

		char* exportName = (char*)(addr + data.len + data.disp.disp32);

		//NOTE: Not searching for a mov first, cause these can be arguments
		// Searching for call
		while (data.opcode != 0xE8) {
			addr += data.len;
			hde_disasm(addr, data);
		}

		// Get instruction after call
		addr += data.len;
		hde_disasm(addr, data);
		if (data.opcode != 0x89) {
#if _DEBUG
			std::cout << "Didn't find [mov <" << exportName << ">, rax] instruction" << std::endl;
#endif

			continue;
		}

		addr += data.len + data.disp.disp32;
		m_mExports[i2cHashStr(exportName)] = *(uint64_t*)addr;
	}

	// Clear the scan results
	delete[] arr;
}

INLINE Il2CppContext* Il2CppContext::GetInstance() {
	return m_ctxInstance;
}
Il2CppContext* Il2CppContext::CreateContext(int* sCode, fGetModuleHandle getMdl) {
	// To put it straight, someone is a retard
	// Dont even need to set code for that lol
	if (!getMdl)
		return nullptr;

	// Using unityplayer to get il2cpp exports and GameAssembly
	// To mitigate GetProcAddress detections
	m_mdlUnityPlayer = getMdl("UnityPlayer.dll");
	m_mdlGameAssembly = getMdl("GameAssembly.dll");
	if (!m_mdlUnityPlayer || !m_mdlGameAssembly)
	{
		if (sCode) *sCode = 1;
		return nullptr;
	}
	
	uint64_t start = Memory::ScanForPattern(m_mdlUnityPlayer, "48 83 EC ? 33 D2 E8 ? ? ? ? 48 89 05 ? ? ? ?");
	if (!start)
		start = Memory::ScanForPattern(m_mdlUnityPlayer, "E8 ? ? ? ? 48 89 05 ? ? ? ? 48 85 C0 75 05");
	if (!start) {
		if (sCode)
			*sCode = 2;
		return nullptr;
	}

	uint64_t end = Memory::ScanForPattern(m_mdlUnityPlayer, "48 C7 83 ? ? ? ? ? ? ? ? B0 01");
	if (!end)
		end = Memory::ScanForPattern(m_mdlUnityPlayer, "48 8D 0D ? ? ? ? E8 ? ? ? ? 48 8B 5C 24 ? B0 01 48");
	if (!end) {
		if (sCode)
			*sCode = 3;
		return nullptr;
	}

	uint64_t addr = start;
	hdes data;
	hde_disasm(addr, data);

	// Read instructions until we find 0x89 [mov]
	while (data.opcode != 0x89 /*mov*/) {
		addr += data.len;
		hde_disasm(addr, data);
	}

	uint64_t* gIl2CppMdl = (uint64_t*)(addr + data.len + data.disp.disp32);
	if (sCode)
		*sCode = 0;
	return m_ctxInstance = new Il2CppContext((HMODULE)*gIl2CppMdl, start, end);
}

INLINE HMODULE Il2CppContext::GetUnityPlayer() {
	return m_mdlUnityPlayer;
}
INLINE HMODULE Il2CppContext::GetGameAssembly() {
	return m_mdlGameAssembly;
}

INLINE size_t Il2CppContext::GetExportCount() {
	return m_mExports.size();
}
INLINE std::map<uint64_t, uint64_t> Il2CppContext::GetExports() {
	return m_mExports;
}
INLINE void* Il2CppContext::GetExport(LPCSTR FunctionName) {
	return Functions::GetProcAddress(m_mdlGameAssembly, FunctionName);
}

INLINE bool Il2CppContext::I2CInit(const char* dmName) {
	static auto init = getExport(this, il2cpp_init);
	if (!init)
		return false;

	return (bool)init(dmName);
}
INLINE Il2CppDomain* Il2CppContext::GetDomain() {
	if (m_ptrDomain)
		return m_ptrDomain;

	static auto getDom = getExport(this, il2cpp_domain_get);
	if (!getDom)
		return nullptr;

	return m_ptrDomain = getDom();
}
INLINE bool Il2CppContext::Attach() {
	static auto attach = getExport(m_ctxInstance, il2cpp_thread_attach);
	if (!attach)
		return false;

	Il2CppDomain* dmn = GetDomain();
	if (!dmn)
		return false;

	if (!attach(dmn))
		return false;

	return true;
}

INLINE void Il2CppContext::ResolveTypes() {
	static Il2CppWrapImage* corlib = GetImage(i2cHashStr("mscorlib.dll"));
	if (!corlib)
		return;

	c_object = corlib->GetClass(i2cHashStr("System"), i2cHashStr("Object"));
	c_void = corlib->GetClass(i2cHashStr("System"), i2cHashStr("Void"));
	c_bool = corlib->GetClass(i2cHashStr("System"), i2cHashStr("Boolean"));
	c_char = corlib->GetClass(i2cHashStr("System"), i2cHashStr("Char"));

	c_byte = corlib->GetClass(i2cHashStr("System"), i2cHashStr("Byte"));
	c_sbyte = corlib->GetClass(i2cHashStr("System"), i2cHashStr("SByte"));

	c_int16 = corlib->GetClass(i2cHashStr("System"), i2cHashStr("Int16"));
	c_uint16 = corlib->GetClass(i2cHashStr("System"), i2cHashStr("UInt16"));

	c_int32 = corlib->GetClass(i2cHashStr("System"), i2cHashStr("Int32"));
	c_uint32 = corlib->GetClass(i2cHashStr("System"), i2cHashStr("UInt32"));

	c_int64 = corlib->GetClass(i2cHashStr("System"), i2cHashStr("Int64"));
	c_uint64 = corlib->GetClass(i2cHashStr("System"), i2cHashStr("UInt64"));

	c_int = corlib->GetClass(i2cHashStr("System"), i2cHashStr("IntPtr"));
	c_uint = corlib->GetClass(i2cHashStr("System"), i2cHashStr("UIntPtr"));

	c_single = corlib->GetClass(i2cHashStr("System"), i2cHashStr("Single"));
	c_double = corlib->GetClass(i2cHashStr("System"), i2cHashStr("Double"));

	c_string = corlib->GetClass(i2cHashStr("System"), i2cHashStr("String"));
	c_enum = corlib->GetClass(i2cHashStr("System"), i2cHashStr("Enum"));
	c_array = corlib->GetClass(i2cHashStr("System"), i2cHashStr("Array"));
	c_delegate = corlib->GetClass(i2cHashStr("System"), i2cHashStr("Delegate"));
	c_multicastdelegate = corlib->GetClass(i2cHashStr("System"), i2cHashStr("MulticastDelegate"));
}

Il2CppWrapImage* Il2CppContext::GetImage(uint64_t id) {
	if (m_mImages.contains(id))
		return m_mImages[id];

	static auto getAsms = getExport(this, il2cpp_domain_get_assemblies);
	static auto getImg = getExport(this, il2cpp_assembly_get_image);

	if (!getAsms || !getImg)
		return nullptr;

	size_t cnt = 0;
	Il2CppAssembly** asms = (Il2CppAssembly**)getAsms(GetDomain(), &cnt);

	Il2CppWrapImage* result = nullptr;
	for (size_t i = 0; i < cnt; i++) {
		Il2CppWrapImage* img = (Il2CppWrapImage*)getImg(asms[i]);
		uint64_t hash = i2cHashStr(img->asmName);

		if (!result && hash == id)
			result = img;
		m_mImages[hash] = img;
	}

	return result;
}
Il2CppWrapImage** Il2CppContext::GetImages(size_t* cnt, bool newArray) {
	if (!cnt)
		return nullptr;
	if (!newArray && m_arrImages) {
		*cnt = m_mImages.size();
		return m_arrImages;
	}

	static auto getAsms = getExport(this, il2cpp_domain_get_assemblies);
	static auto getImg = getExport(this, il2cpp_assembly_get_image);

	if (!getAsms || !getImg)
		return nullptr;

	size_t asmcnt = 0;
	Il2CppAssembly** asms = (Il2CppAssembly**)getAsms(GetDomain(), &asmcnt);

	*cnt = asmcnt;

	Il2CppWrapImage** result = new Il2CppWrapImage*[asmcnt];
	if (!m_arrImages)
		m_arrImages = result;

	m_vArrays.push_back(result);

	if (m_mImages.size() != asmcnt) {
		for (size_t i = 0; i < asmcnt; i++) {
			Il2CppWrapImage* img = (Il2CppWrapImage*)getImg(asms[i]);

			// We can override the values cause they will be the same
			m_mImages[i2cHashStr(img->asmName)] = img;
			result[i] = img;
		}

		return result;
	}

	size_t cntr = 0;
	for (std::map<uint64_t, Il2CppWrapImage*>::iterator it = m_mImages.begin(); it != m_mImages.end(); it++)
		result[cntr++] = it->second;

	return result;
}

void Il2CppContext::Cleanup() {
	for (void* arr : m_vArrays)
		if ((int)arr != 0x8123) {
			delete[] arr;
			arr = nullptr;
		}
		else arr = nullptr;
	m_vArrays.clear();

	m_arrImages = nullptr;

	Il2CppWrapString::Clear();
	Il2CppWrapImage::Clear();
	m_mImages.clear();
}
void Il2CppContext::Dispose() {
	Cleanup();

	m_mdlUnityPlayer = 0;
	m_mdlGameAssembly = 0;

	m_mExports.clear();

	delete m_ctxInstance;
	m_ctxInstance = nullptr;
}