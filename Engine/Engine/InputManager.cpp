#include "InputManager.h"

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
