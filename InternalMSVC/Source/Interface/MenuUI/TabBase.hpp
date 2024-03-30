#pragma once

#define DRAW_ARGS ImDrawList* draw, ImVec2 pos, ImVec2 size, ImVec2 csize

class Tab {
public:
	const char* Name = nullptr;

	int selectedTab = 0;
	int subTabsCnt = 0;
	const char** subTabs = nullptr;

	virtual void Init() {}
	virtual void Draw(DRAW_ARGS) {}
};