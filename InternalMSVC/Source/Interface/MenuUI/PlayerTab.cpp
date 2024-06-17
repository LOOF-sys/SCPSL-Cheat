#include "../../Source.hpp"

#include "TabBase.hpp"
#include "PlayerTab.hpp"

#pragma region Functions

bool BeginPlayer(const char* plrName, const ImVec2& size_arg) {
	ImGuiWindow* wnd = ImGui::GetCurrentWindow();
	if (wnd->SkipItems)
		return false;

	const ImGuiTreeNodeFlags flags = ImGuiTreeNodeFlags_CollapsingHeader;

	ImGuiID id = wnd->GetID(plrName);
	ImGuiContext* ctx = ImGui::GetCurrentContext();
	const ImGuiStyle& style = ctx->Style;
	const ImVec2 padding = ImVec2(style.FramePadding.x, ImMin(wnd->DC.CurrLineTextBaseOffset, style.FramePadding.y));
	const ImVec2 label_size = ImGui::CalcTextSize(plrName);
	const float frame_h = ImMax(ImMin(wnd->DC.CurrLineSize.y, ctx->FontSize + style.FramePadding.y * 2), label_size.y + padding.y * 2);
	
	ImRect frame_bb;
	frame_bb.Min.x = wnd->DC.CursorPos.x;
	frame_bb.Min.y = wnd->DC.CursorPos.y;
	frame_bb.Max.x = wnd->DC.CursorPos.x + size_arg.x;
	frame_bb.Max.y = wnd->DC.CursorPos.y + ImMax(frame_h, size_arg.y);

	ImRect interact_bb = frame_bb;
	bool is_open = ImGui::TreeNodeUpdateNextOpen(id, flags);
	bool item_add = ImGui::ItemAdd(interact_bb, id);
	ctx->LastItemData.StatusFlags |= ImGuiItemStatusFlags_HasDisplayRect;
	ctx->LastItemData.DisplayRect = frame_bb;

	if (!item_add) {
		if (is_open && !(flags & ImGuiTreeNodeFlags_NoTreePushOnOpen))
			ImGui::TreePushOverrideID(id);

		return is_open;
	}

	ImGuiButtonFlags button_flags = ImGuiTreeNodeFlags_None;
	button_flags |= ImGuiButtonFlags_PressedOnDragDropHold;
	button_flags |= ImGuiButtonFlags_PressedOnClick;

	bool selected = (flags & ImGuiTreeNodeFlags_Selected) != 0;
	const bool was_selected = selected;

	bool hovered, held;
	bool pressed = ImGui::ButtonBehavior(interact_bb, id, &hovered, &held, button_flags);
	bool toggled = false;

	if (pressed && ctx->DragDropHoldJustPressedId != id) {
		if (ctx->NavActivateId == id)
			toggled = true;
	}
	else if (pressed && ctx->DragDropHoldJustPressedId == id) {
		if (!is_open)
			toggled = true;
	}

	if (ctx->NavId == id && ctx->NavMoveDir == ImGuiDir_Left && is_open) {
		toggled = true;
		ImGui::NavMoveRequestCancel();
	}
	if (ctx->NavId == id && ctx->NavMoveDir == ImGuiDir_Right && !is_open) {
		toggled = true;
		ImGui::NavMoveRequestCancel();
	}

	if (toggled) {
		is_open = !is_open;
		wnd->DC.StateStorage->SetInt(id, is_open);
		ctx->LastItemData.StatusFlags |= ImGuiItemStatusFlags_ToggledOpen;
	}

	if (selected == was_selected)
		ctx->LastItemData.StatusFlags |= ImGuiItemStatusFlags_ToggledSelection;


	const ImU32 text_col = ImGui::GetColorU32(ImGuiCol_Text);
	const ImU32 bg_col = ImGui::GetColorU32((held && hovered) ? ImGuiCol_HeaderActive : hovered ? ImGuiCol_HeaderHovered : ImGuiCol_Header);

	ImGui::RenderFrame(frame_bb.Min, frame_bb.Max, bg_col, true, style.FrameRounding);
	ImGui::RenderNavHighlight(frame_bb, id, ImGuiNavHighlightFlags_TypeThin);
	ImGui::RenderArrow(wnd->DrawList, ImVec2(wnd->DC.CursorPos.x, wnd->DC.CursorPos.y), text_col, is_open ? ImGuiDir_Down : ImGuiDir_Right, 1.0f);

	if (is_open && !(flags & ImGuiTreeNodeFlags_NoTreePushOnOpen))
		ImGui::TreePushOverrideID(id);

	return is_open;
}

#pragma endregion


void PlayerTab::Init() {
	Name = "Player";
}

void PlayerTab::Draw(DRAW_ARGS) {
#if !PRODUCTION
	static DebugFeature* df = FeatureManager::GetFeature<DebugFeature>();
#endif

	ImVec2 padding = ImVec2(10, 0);
	ImVec2 childSize = ImVec2(csize.x - 5 - padding.x * 3, 50);

	if (ImGui::TreeNodeEx("Cigos", ImGuiTreeNodeFlags_CollapsingHeader)) {


		ImGui::TreePop();
	}

	if (BeginPlayer("Kreten", childSize)) {
		ImGui::TreePop();
	}

	/*ImGui::PushStyleVar(ImGuiStyleVar_ChildBorderSize, 2.f);
	ImGui::PushStyleVar(ImGuiStyleVar_ChildRounding, 5.f);

	ImGui::Dummy(ImVec2(0, padding.x));

	ImGui::Dummy(padding);
	ImGui::SameLine();
	ImGui::BeginChild(wnd->GetID(0xFF0000 | 0), childSize, true);
	ImGui::Button("Cecik");
	ImGui::EndChild();


	ImGui::Dummy(ImVec2(0, padding.x));

	ImGui::Dummy(padding);
	ImGui::SameLine();
	ImGui::BeginChild(wnd->GetID(0xFF0000 | 1), childSize, true);
	ImGui::EndChild();

	ImGui::PopStyleVar(2);*/
}