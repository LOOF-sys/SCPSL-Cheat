#include "il2cpp_sdk.hpp"

static Il2CppWrapClass* NetworkClientClass = nullptr;
Il2CppContext* NetworkContext = nullptr;

void NWSetIl2CppContext(Il2CppContext* Context)
{
	NetworkContext = Context;
}

Il2CppWrapClass* NetworkClient::GetClass() {
	if (NetworkClientClass)
		return NetworkClientClass;

	Il2CppWrapImage* img = NetworkContext->GetImage(I2CHS("Mirror.dll"));
	if (!img)
		return nullptr;

	NetworkClientClass = img->GetClass(I2CHS("Mirror"), I2CHS("NetworkClient"));
	return NetworkClientClass;
}

bool NetworkClient::IsActive() {
	static Il2CppWrapProperty* isActive = GetClass()->GetProperty(I2CHS("active"));
	return isActive->GetValueAs<bool>(nullptr);
}