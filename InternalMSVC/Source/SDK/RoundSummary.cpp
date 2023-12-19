#include "../Source.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;

Il2CppWrapClass* RoundSummary::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = i2c_ctx->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(NS_EMPTY, I2CHS("RoundSummary"));
	return m_cKlass;
}
RoundSummary* RoundSummary::GetSingleton() {
	static Il2CppWrapField* sin = nullptr;
	if (!sin) {
		auto k = GetClass()->GetField(I2CHS("singleton"));
		if (!k)
			return nullptr;

		sin = k;
	}

	return sin->GetValueAs<RoundSummary*>(nullptr);
}