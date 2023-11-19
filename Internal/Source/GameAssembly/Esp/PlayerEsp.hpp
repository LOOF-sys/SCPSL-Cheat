#if (!INCLUDED_INTO_MAIN)
#include "..\..\Source.hpp"
#include "sdk/il2cpp_sdk.hpp"
#endif
#include "..\..\Interface\D2D\Color.hpp"
#include "..\..\Interface\D2D\DXUtils.hpp"

class __declspec(uuid("92c18e89-8eae-4e52-b6b0-edbffabfb74a")) PlayerESP : public Feature {
public:
	void Start() override;
	void UpdateWithPlr(ReferenceHub*, bool) override;

	static void Render(CustomRenderTarget*, UINT w, UINT h);

	void OnDisable() override;

	Color* espColor = new Color(0, 255, 255);
	bool debugMode = false;
};