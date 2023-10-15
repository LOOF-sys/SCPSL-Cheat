#include "Explorer.hpp"
using namespace Explorer;

std::vector<PTREE_NODE> HostTreeNodes = {};
std::vector<TEXT_LABEL>* ViewedProperties = nullptr;

namespace Explorer
{
	TEXT_LABEL CreateTextLabel(LPCSTR Text, std::vector<TEXT_LABEL>* Properties)
	{
		TEXT_LABEL Label = {};
		Label.Text = Text;
		if (Properties)
		{
			Label.PropertiesEnabled = true;
			Label.Properties = Properties;
		}
		return Label;
	}

	PTREE_NODE CreateHostTreeNode(LPCSTR Name, std::vector<TEXT_LABEL>* TextLabels)
	{
		auto Tree = (PTREE_NODE)VirtualAlloc(nullptr, sizeof(TREE_NODE), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
		Tree->Name = Name;
		Tree->TextLabels = TextLabels;
		Tree->Flink = Tree;
		Tree->Blink = Tree;
		Tree->TreeExpanded = true; // for compatability but this isnt actually used in determining that
		HostTreeNodes.push_back(Tree);
		return Tree;
	}

	PTREE_NODE CreateTreeNode(PTREE_NODE HostTree, LPCSTR Name, std::vector<TEXT_LABEL>* TextLabels)
	{
		auto Tree = (PTREE_NODE)VirtualAlloc(nullptr, sizeof(TREE_NODE), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
		Tree->Name = Name;
		Tree->TextLabels = TextLabels;
		if (HostTree->Blink == HostTree) // no tree nodes are present
		{
			Tree->Blink = HostTree;
			Tree->Flink = HostTree;
			HostTree->Flink = Tree;
			HostTree->Blink = Tree;
			return Tree;
		}
		Tree->Flink = HostTree;
		Tree->Blink = HostTree->Blink;
		HostTree->Blink->Flink = Tree;
		HostTree->Blink = Tree;
		return Tree;
	}

	PTREE_NODE InsertTreeNode(PTREE_NODE Blink, LPCSTR Name, std::vector<TEXT_LABEL>* TextLabels)
	{
		auto Tree = (PTREE_NODE)VirtualAlloc(nullptr, sizeof(TREE_NODE), MEM_COMMIT | MEM_RESERVE, PAGE_READWRITE);
		Tree->Name = Name;
		Tree->TextLabels = TextLabels;
		Tree->Blink = Blink;
		Tree->Flink = Blink->Flink;
		Blink->Flink->Blink = Tree;
		Blink->Flink = Tree;
		return Tree;
	}

	bool DiscardTree(PTREE_NODE HostTree)
	{
		PTREE_NODE Tree = HostTree->Blink;
		while (Tree != HostTree)
		{
			Tree = HostTree->Blink;
			VirtualFree(Tree->Flink, 0, MEM_RELEASE);
		}
		return VirtualFree(Tree, 0, MEM_RELEASE);
	}

	bool RemoveTreeNode(PTREE_NODE Tree)
	{
		Tree->Blink->Flink = Tree->Flink;
		Tree->Flink->Blink = Tree->Blink;
		return VirtualFree(Tree, 0, MEM_RELEASE);
	}

	void RenderTreeView()
	{
		if (ImGui::Begin("Explorer"))
		{
			for (uint64_t i = 0; i < HostTreeNodes.size(); i++)
			{
				PTREE_NODE Host = HostTreeNodes[i];
				if (!Host) continue;
				if (ImGui::TreeNode(Host->Name))
				{
					if (Host->TextLabels)
					{
						for (uint64_t LabelIdx = 0; LabelIdx < Host->TextLabels->size(); LabelIdx++)
						{
							TEXT_LABEL Label = (*Host->TextLabels)[LabelIdx];
							ImGui::Text(Label.Text);
							ImGui::SameLine();
							if (Label.PropertiesEnabled) if (ImGui::SmallButton("Properties")) ViewedProperties = Label.Properties;
						}
					}

					uint64_t Trees = 0;
					for (PTREE_NODE Tree = Host->Flink; Tree != Host && Tree->Blink->TreeExpanded; Tree = Tree->Flink)
					{
						if (Tree->TreeExpanded = ImGui::TreeNode(Tree->Name)) ++Trees;
						{
							if (!Tree->TextLabels) continue;
							for (uint64_t LabelIdx = 0; LabelIdx < Tree->TextLabels->size(); LabelIdx++)
							{
								TEXT_LABEL Label = (*Tree->TextLabels)[LabelIdx];
								ImGui::Text(Label.Text);
								ImGui::SameLine();
								if (Label.PropertiesEnabled) if (ImGui::SmallButton("Properties")) ViewedProperties = Label.Properties;
							}
						}
					}
					while (Trees) { ImGui::TreePop(); --Trees; }
					ImGui::TreePop();
				}
			}
		}
		ImGui::End();

		if (ImGui::Begin("Properties"))
		{
			if (!ViewedProperties)
			{
				ImGui::Text("No properties are currently being viewed");
				ImGui::End();
				return;
			}
			for (uint64_t i = 0; i < ViewedProperties->size(); i++) ImGui::Text((*ViewedProperties)[i].Text);
		}
		ImGui::End();
	}
}