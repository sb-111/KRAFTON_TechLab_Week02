#pragma once
#include <Windows.h>
#include <windowsx.h> 
#include "FVector.h" 
#include "CUIManager.h"

#include "Log.h"
enum class MouseButton
{
	Left = 0,
	Middle = 1,
	Right = 2,
};

struct Mouse
{
	Mouse();
	FVector CurPos;
	FVector PrevPos;

	bool LeftDown = false;
	bool RightDown = false;
	bool MiddelDown = false;
};

class InputManager
{
public:

	static InputManager& Get()
	{
		static InputManager  instance;
		return instance;		
	}

	void ProcessMessage(UINT msg,WPARAM,LPARAM lParam);
	inline int GetX() {	return mouse.CurPos.X; 	}
	inline int GetY() {	return mouse.CurPos.Y; 	}

	bool IsDown(MouseButton button) const;

public:
	Mouse mouse;

};

