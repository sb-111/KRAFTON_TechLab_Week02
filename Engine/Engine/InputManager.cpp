#include "InputManager.h"

int tempaa=0;
Mouse::Mouse()
{
	tempaa++;
}
void InputManager::ProcessMessage(UINT msg,WPARAM,LPARAM lParam)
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

	}
}
bool InputManager::IsDown(MouseButton button) const
{
	switch(button)
	{
	case MouseButton::Right:
	{
		return mouse.RightDown;
	}
	break;

	case MouseButton::Left:
	{
		return mouse.LeftDown;
	}
	break;

	}
}void InputManager::EndFrame()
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