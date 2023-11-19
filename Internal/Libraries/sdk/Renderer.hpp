#if (!INCLUDED_INTO_MAIN)
#include "..\Source\Source.hpp"
#include "sdk/Include.hpp"
#endif
#include "Bounds.hpp"

class Renderer : public Component {
public:
	static Il2CppWrapClass* GetClass();

	Bounds GetBounds();
	bool IsVisible();

	//TODO: Extend this class with more functions
};
void RDSetIl2CppContext(Il2CppContext* Context);