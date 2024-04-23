#include "../../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* NetworkClient::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS("Mirror.dll"));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("Mirror"), I2CHS("NetworkClient"));
	if (m_cKlass) {
		//MOVE THIS
		/*Il2CppWrapMethod* send1 = m_cKlass->GetMethod("Send", 2);
		std::cout << "Send vmeth: 0x" << std::hex << send1->vMethodPtr << std::endl;

		RGCTXData* rgctx = send1->rgctx_data;
		std::cout << "Send rgctx: 0x" << std::hex << rgctx << std::endl;
		std::cout << "Send rgctx_data: 0x" << std::hex << rgctx->rgctxData << std::endl;
		std::cout << "Send rgctx_method: 0x" << std::hex << rgctx->method << std::endl;

		std::cout << "Send generic_method: 0x" << std::hex << send1->genericMethod << std::endl;

		std::cout << "Send is_generic: " << (send1->IsGeneric() ? "Yes" : "No") << std::endl;
		std::cout << "Send is_inflated: " << (send1->IsInflated() ? "Yes" : "No") << std::endl;*/
	}

	return m_cKlass;
}

bool NetworkClient::IsActive() {
	static Il2CppWrapProperty* isActive = GetClass()->GetProperty(I2CHS("active"));
	return isActive->GetValueAs<bool>(nullptr);
}