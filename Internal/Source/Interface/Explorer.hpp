#include <iostream>
#include <vector>
#include <windows.h>
#include "imgui/imgui.h"
#include "imgui/imgui_internal.h"
#include "imgui/imgui_impl_dx11.h"
#include "imgui/imgui_impl_win32.h"

namespace Explorer
{
	// example
	typedef struct LINKED_LIST
	{
		LINKED_LIST* Flink;
		LINKED_LIST* Blink;
	} *PLINKED_LIST;

	typedef struct TEXT_LABEL
	{
		LPCSTR Text;
		bool PropertiesEnabled;
		std::vector<TEXT_LABEL>* Properties;
	} *PTEXT_LABEL;

	typedef struct TREE_NODE
	{
		TREE_NODE* Flink;
		TREE_NODE* Blink;
		LPCSTR Name;
		bool TreeExpanded;
		std::vector<TEXT_LABEL>* TextLabels;
	} *PTREE_NODE;

	TEXT_LABEL CreateTextLabel(LPCSTR Text, std::vector<TEXT_LABEL>* Properties = nullptr);
	PTREE_NODE CreateHostTreeNode(LPCSTR Name, std::vector<TEXT_LABEL>* TextLabels = nullptr);
	PTREE_NODE CreateTreeNode(PTREE_NODE HostTree, LPCSTR Name, std::vector<TEXT_LABEL>* TextLabels = nullptr);
	PTREE_NODE InsertTreeNode(PTREE_NODE Blink, LPCSTR Name, std::vector<TEXT_LABEL>* TextLabels = nullptr);
	bool RemoveTreeNode(PTREE_NODE Tree);
	void RenderTreeView();
}