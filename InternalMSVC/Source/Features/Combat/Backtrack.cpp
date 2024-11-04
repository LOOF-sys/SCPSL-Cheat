#include "../../Source.hpp"

void Backtrack::UpdateWithPlr(FT_UpdateData plr, bool isLocal) {
	if (!FeatureManager::debugMode)
		return;
	if (!plr.isAlive)
		return;

	plr.hub->GetGameObject()->DontDestroyOnLoad();
}

void Backtrack::OnDisable() {

}

void Backtrack::OnConnect() {

}
void Backtrack::OnDisconnect() {

}