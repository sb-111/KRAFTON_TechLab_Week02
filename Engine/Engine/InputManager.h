#pragma once
#include <Windows.h>
#include <windowsx.h> 
#include "FVector.h" 
#include "CUIManager.h"
#include "Typedef.h"
#include "D3DUtil.h"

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
	static InputManager& Get()
	{  
		static InputManager instance;
		return instance;
	}
	 
	void ProcessMessage(UINT msg,WPARAM wParam,LPARAM lParam);
	 
	inline int GetX() {	return mouse.CurPos.X; 	}
	inline int GetY() {	return mouse.CurPos.Y; 	}

	bool IsMouseDown(MouseButton button) const;
	 
	// 마우스 버튼 상태 (계속 눌려있는 상태)
	bool IsMouseDrag(MouseButton button) const;

	// 마우스 버튼이 방금 떼어졌는지 (한 프레임만)
	bool IsMouseUp(MouseButton button) const;

	D3D11_BOX GetMouseBox();
	#pragma endregion


	#pragma region

	bool IsKeyDown(int vk) const;

	bool IsKeyPressed(int vk) const;

	bool IsKeyUp(int vk) const;

	#pragma endregion
	
	void EndFrame();

public:
	Mouse mouse;
	KeyBoard keyboard;

};

