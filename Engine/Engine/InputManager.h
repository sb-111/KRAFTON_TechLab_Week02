#pragma once
#include <Windows.h>
#include <windowsx.h> 
#include "FVector.h" 
#include "CUIManager.h"

#include "Log.h"

inline UINT VKeyToIdx(WPARAM wParam) { return static_cast<UINT>(wParam) & 0xFF; } 

enum class MouseButton
{
	Left = 0,
	Middle = 1,
	Right = 2,
};

struct Mouse
{ 
	FVector CurPos;
	FVector PrevPos;

	bool LeftDown = false;
	bool RightDown = false;
	bool MiddelDown = false;

	bool PrevLeftDown = false;
	bool PrevRightDown = false;
	bool PrevMiddleDown = false;
};

struct KeyBoard
{
	bool Keys[256] = {false};
	bool PrevKeys[256] = {false};
	  
};

class InputManager
{
public:
	inline void ProcessMessage(UINT msg,WPARAM wParam,LPARAM lParam)
	{
		static InputManager  instance;
		return instance;		
	}

	void ProcessMessage(UINT msg,WPARAM,LPARAM lParam);
	inline int GetX() {	return mouse.CurPos.X; 	}
	inline int GetY() {	return mouse.CurPos.Y; 	}

	inline bool IsMouseDown(MouseButton button) const
	{
		switch(button)
		{
		case MouseButton::Right:
		{
			return mouse.RightDown && !mouse.PrevRightDown;
		}
		break;
		
		case MouseButton::Left:
		{
			return mouse.LeftDown && !mouse.PrevLeftDown;
		}
		break;

		}
	}

	// 마우스 버튼 상태 (계속 눌려있는 상태)
	inline bool IsMouseDrag(MouseButton button) const
	{
		switch(button)
		{
		
		case MouseButton::Left:
		return mouse.LeftDown && mouse.PrevLeftDown;

		case MouseButton::Right:
		return mouse.RightDown && mouse.PrevRightDown;
		
		case MouseButton::Middle:
		return mouse.MiddelDown && mouse.PrevMiddleDown;
		
		}
		
		return false;
	}
	 
	// 마우스 버튼이 방금 떼어졌는지 (한 프레임만)
	inline bool IsMouseUp(MouseButton button) const
	{
		switch(button)
		{
		case MouseButton::Left: 
		return !mouse.LeftDown && mouse.PrevLeftDown;

		case MouseButton::Right:
		return !mouse.RightDown && mouse.PrevRightDown;

		case MouseButton::Middle:
		return !mouse.MiddelDown && mouse.PrevMiddleDown;
		}
		return false;
	}

	#pragma endregion


	#pragma region

	inline bool IsKeyDown(int vk) const
	{
		return keyboard.Keys[VKeyToIdx(vk)] && !keyboard.PrevKeys[VKeyToIdx(vk)];
	}

	inline bool IsKeyPressed(int vk) const
	{
		return keyboard.Keys[VKeyToIdx(vk)] && keyboard.PrevKeys[VKeyToIdx(vk)];
	}

	inline bool IsKeyUp(int vk) const
	{
		return !keyboard.Keys[VKeyToIdx(vk)];
	}

	#pragma endregion
	
	void EndFrame();

public:
	Mouse mouse;
	KeyBoard keyboard;

};

