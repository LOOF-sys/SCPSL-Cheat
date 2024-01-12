#include "../../Source.hpp"

void PlayerGetter::Start() {}
void PlayerGetter::TestFunc() {
	if (!i2c_ctx->Attach()) {
#if !PRODUCTION
		logger->Error("Attach failed");
#endif // !PRODUCTION

		return;
	}

	/*ReferenceHub* local = ReferenceHub::GetLocalHub();
	PlayerRoleManager* mngr = local->GetRoleManager();
	PlayerRoleBase* role = mngr->GetRole();

	Il2CppWrapClass* klass = (Il2CppWrapClass*)role->klass;

	uint16_t cnt = klass->GetVTCount();
	VirtualInvokeData* vtable = &klass->vtable;//klass->GetVTable();
	std::cout << "Klass: 0x" << std::hex << klass << std::endl;
	std::cout << "VTable Addr: 0x" << std::hex << &klass->vtable << std::endl;
	std::cout << "Fixed Addr: 0x" << std::hex << vtable << std::endl;
	std::cout << "VTable[" << cnt << "]: {" << std::endl;

	for (uint16_t i = 0; i < cnt; i++) {
		VirtualInvokeData data = vtable[i];
		
		std::cout << "\t[Ptr: 0x" << std::hex << data.methodPtr << ", method: 0x" << std::hex << data.method << "]" << std::endl;
	}

	std::cout << "};" << std::endl;*/
}