#include "InputManager.h"

InputManager& gInput = InputManager::Get();


void InputManager::ProcessMessage(UINT msg,WPARAM wParam,LPARAM lParam)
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
		if(CUIManager::Ins->IsMouseInGUI(mouse.CurPos.X,mouse.CurPos.Y) == false)
		{
			mouse.LeftDown = true;
		}
		break;
	}
	case WM_LBUTTONUP:
	{
		mouse.LeftDown = false;
		break;
	}

	case WM_RBUTTONDOWN:
	{
		if(CUIManager::Ins->IsMouseInGUI(mouse.CurPos.X,mouse.CurPos.Y) == false)
		{
			mouse.RightDown = true;
		}
		break;
	}
	case WM_RBUTTONUP:
	{
		mouse.RightDown = false;
		break;
	}

	case WM_KEYDOWN:
	{
		keyboard.Keys[VKeyToIdx(wParam)] = true;
		break;
	}
	case WM_KEYUP:
	{
		keyboard.Keys[VKeyToIdx(wParam)] = false;
		break;
	}

	}
}


D3D11_BOX InputManager::GetMouseBox()
{
	D3D11_BOX box = {};
	box.left   = (uint32)mouse.CurPos.X >= 1000 ? 999 : (uint32)mouse.CurPos.X ;
	box.top    = (uint32)mouse.CurPos.Y >= 800  ? 799 : (uint32)mouse.CurPos.Y;
	box.front  = 0;
	box.right  = box.left + 1;
	box.bottom = box.top  + 1;
	box.back   = 1;
	return box;
}
bool InputManager::IsMouseDown(MouseButton button) const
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
bool InputManager::IsMouseDrag(MouseButton button) const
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

bool InputManager::IsMouseUp(MouseButton button) const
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


bool InputManager::IsKeyDown(int vk) const
{
	return keyboard.Keys[VKeyToIdx(vk)] && !keyboard.PrevKeys[VKeyToIdx(vk)];
}

bool InputManager::IsKeyPressed(int vk) const
{
	return keyboard.Keys[VKeyToIdx(vk)] && keyboard.PrevKeys[VKeyToIdx(vk)];
}

bool InputManager::IsKeyUp(int vk) const
{
	return !keyboard.Keys[VKeyToIdx(vk)];
}
void InputManager::EndFrame()
{ 
    mouse.PrevPos        = mouse.CurPos;
    mouse.PrevLeftDown   = mouse.LeftDown;
    mouse.PrevRightDown  = mouse.RightDown;
    mouse.PrevMiddleDown = mouse.MiddelDown;

    for(int i = 0; i < 256; i++)
    {
        keyboard.PrevKeys[i] = keyboard.Keys[i];
    }
}