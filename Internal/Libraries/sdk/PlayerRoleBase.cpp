#include "il2cpp_sdk.hpp"
#include "..\..\Source\Interface\D2D\Color.hpp"

static Il2CppWrapClass* m_cKlass = nullptr;
Il2CppContext* PlayerRoleBaseContext = nullptr;

void PRSetIl2CppContext(Il2CppContext* Context)
{
	PlayerRoleBaseContext = Context;
}

Il2CppWrapClass* PlayerRoleBase::GetClass() {
	if (m_cKlass)
		return m_cKlass;

	Il2CppWrapImage* img = PlayerRoleBaseContext->GetImage(I2CHS(IMG_ASMCS));
	if (!img)
		return nullptr;

	m_cKlass = img->GetClass(I2CHS("PlayerRoles"), I2CHS("PlayerRoleBase"));
	return m_cKlass;
}

ERoleType PlayerRoleBase::GetRoleType() {
	VirtualInvokeData data = (&klass->vtable)[5];
	typedef ERoleType(__fastcall* fGetRole)(void*, const MethodInfo*);
	fGetRole meth = (fGetRole)data.methodPtr;

	return meth(this, data.method);

	/*static Il2CppWrapProperty* rti = GetClass()->GetProperty(I2CHS("RoleTypeId"));
	Il2CppWrapMethod* meth = (Il2CppWrapMethod*)rti->get;
	return meth->GetAs<ERoleType(__fastcall*)(void*)>()(this);*/
}
ETeam PlayerRoleBase::GetTeam() {
	VirtualInvokeData data = (&klass->vtable)[6];
	typedef ETeam(__fastcall* fGetTeam)(void*, const MethodInfo*);
	fGetTeam meth = (fGetTeam)data.methodPtr;

	return meth(this, data.method);

	/*static Il2CppWrapProperty* t = GetClass()->GetProperty(I2CHS("Team"));
	Il2CppWrapMethod* meth = (Il2CppWrapMethod*)t->get;
	return meth->GetAs<ETeam(__fastcall*)(void*)>()(this);*/
}
Color PlayerRoleBase::GetRoleColor() {
	VirtualInvokeData data = (&klass->vtable)[7];
	typedef Color(__fastcall* fGetRoleColor)(void*, const MethodInfo*);
	fGetRoleColor meth = (fGetRoleColor)data.methodPtr;

	return meth(this, data.method);

	/*static Il2CppWrapProperty* rc = GetClass()->GetProperty(I2CHS("RoleColor"));
	Il2CppWrapMethod* meth = (Il2CppWrapMethod*)rc->get;
	return meth->GetAs<Color(__fastcall*)(void*)>()(this);*/
}
Il2CppWrapString* PlayerRoleBase::GetRoleName() {
	static Il2CppWrapProperty* rn = GetClass()->GetProperty(I2CHS("RoleName"));
	Il2CppWrapMethod* meth = (Il2CppWrapMethod*)rn->get;
	return meth->GetAs<Il2CppWrapString* (__fastcall*)(void*)>()(this);
}