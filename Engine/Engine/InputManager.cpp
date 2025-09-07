#include "InputManager.h"

void InputManager::EndFrame()
{ 
    mouse.PrevPos        = mouse.CurPos;
    mouse.PrevLeftDown   = mouse.LeftDown;
    mouse.PrevRightDown  = mouse.RightDown;
    mouse.PrevMiddleDown = mouse.MiddelDown;
}
