#pragma once
#include <Windows.h>
#include <windowsx.h> 
#include "FVector.h" 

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
		switch(msg)
		{
		case WM_MOUSEMOVE:
		{
			mouse.CurPos.X = GET_X_LPARAM(lParam);
			mouse.CurPos.Y = GET_Y_LPARAM(lParam);

			//UE_LOG("%.2f %.2f",mouse.CurPos.X,mouse.CurPos.Y);
		}
		break;

		case WM_LBUTTONDOWN:
		{
			mouse.LeftDown = true;
		}
		break;

		case WM_RBUTTONDOWN:
		{
			mouse.RightDown = true;
		}
		break;
		case WM_MBUTTONDOWN:
		{
			mouse.MiddelDown = true;
		}
		break;
		case WM_LBUTTONUP:
		{
			mouse.LeftDown = false;
		}
		break;
		case WM_RBUTTONUP:
		{
			mouse.RightDown = false;
		}
		case WM_MBUTTONUP:
		{
			mouse.MiddelDown = false;
		}
		case WM_KEYDOWN:
		case WM_SYSKEYDOWN:
		{
			const UINT vk = VKeyToIdx(wParam); 
			keyboard.Keys[vk] = true;
		}
		break;

		case WM_KEYUP:
		case WM_SYSKEYUP:
		{
			const UINT vk = VKeyToIdx(wParam);
			keyboard.Keys[vk] = false;
		}
		break;
		}
	}

	#pragma region Mouse
	static InputManager& Get()
	{
		static InputManager  instance;
		return instance;		
	}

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

