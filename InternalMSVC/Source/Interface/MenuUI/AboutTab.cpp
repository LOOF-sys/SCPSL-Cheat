#include "../../Source.hpp"

#include "TabBase.hpp"
#include "AboutTab.hpp"

void AboutTab::Init() {
	Name = "About";
}

void AboutTab::Draw(DRAW_ARGS) {
    ImGui::Text("Cypher | AC & UI | discord: wcypher");
    ImGui::Text("GamingMonkey420 | UI & Features | discord: fapboss");

    MenuUI::AddSpacing();

    if (ImGui::Button("Copy invite"))
        ImGui::SetClipboardText("https://discord.gg/FwRSDhh985");
}