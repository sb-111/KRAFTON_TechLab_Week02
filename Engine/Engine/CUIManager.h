#pragma once
//ImGui
#include "ImGui/imgui.h"
#include "ImGui/imgui_internal.h"
#include "ImGui/imgui_impl_dx11.h"
#include "imGui/imgui_impl_win32.h"

class CUIManager
{

public:
	static CUIManager* Ins;
private:
	ImVec2 InspectorSize;
	ImVec2 InspectorPos;
	ImVec2 ConsoleSize;
	ImVec2 ConsolePos;
public:
	void DrawGUI();
	bool IsMouseInGUI(float mouseX,float mouseY);

private:
	void DrawInspector();
	void DrawConsole();
	bool CheckAABB(ImVec2& pos,ImVec2& min,ImVec2& max);
};