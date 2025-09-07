#pragma once

#include "Log.h"
#include "UCameraComponent.h"
#include "InputManager.h"


UCameraComponent::UCameraComponent()
{
	Up = FVector::UP;
	Front = FVector::FRONT;
	Right = FVector::RIGHT;

	Yaw = 0.0f;
	Pitch = 0.0f;

	Position = {0.0f,0.0f,-10.0f};
	MoveSpeed = 0.2f;

	Fov = 30.0f;
}

void UCameraComponent::UpdateAngleAndDirection(int mouseX,int mouseY, float screenWidth, float screenHeight)
{
	if(!InputManager::Get().IsDown(MouseButton::Right))
	{
		BEnableMouseDownStart = true;
		return;
	}

	if(BEnableMouseDownStart)
	{
		BEnableMouseDownStart = false;
		
		PreMouseNdcX = mouseX * 2.0f / screenWidth - 1.0f;
		PreMouseNdcY = -mouseY * 2.0f / screenWidth + 1.0f;
	}

	MouseNdcX = mouseX * 2.0f / screenWidth - 1.0f;
	MouseNdcY = -mouseY * 2.0f / screenWidth + 1.0f;

	if(MouseNdcX < -1.0f)
	{
		MouseNdcX = -1.0;
	}
	else if(MouseNdcX > 1.0f)
	{
		MouseNdcX = 1.0;
	}

	if(MouseNdcY < -1.0f)
	{
		MouseNdcY = -1.0;
	} 
	else if(MouseNdcY > 1.0f)
	{
		MouseNdcY = 1.0;
	}

	const float MouseNdcXDelta = MouseNdcX - PreMouseNdcX;
	const float MouseNdcYDelta = MouseNdcY - PreMouseNdcY;

	const float YawDelta = MouseNdcXDelta * 360.0f;
	const float PitchDelta = -MouseNdcYDelta * 90.0f;

	Yaw += YawDelta;
	Pitch += PitchDelta;

	SetDirectionByRotation(Pitch,Yaw, 0.0f);

	PreMouseNdcX = MouseNdcX;
	PreMouseNdcY = MouseNdcY;
}

void UCameraComponent::SetDirectionByRotation(float pitch,float yaw, float roll)
{
	FMatrix rotationXM = FMatrix::MakeRotationXMatrix(pitch);
	FMatrix rotationYM = FMatrix::MakeRotationYMatrix(yaw);
	FMatrix rotationZM = FMatrix::MakeRotationZMatrix(roll);

	const FMatrix rotationM = rotationXM * rotationYM * rotationZM;

	FVector4 front4 = FVector4::FRONT * rotationM;
	FVector4 up4 = FVector4::UP * rotationM;
	
	Front = front4.ToFVector();
	Up = up4.ToFVector();
	Right = Up.Cross(Front);

	Pitch = pitch;
	Yaw = yaw;
	Roll = roll;
}

void UCameraComponent::UpdatePosition()
{
	if(InputManager::Get().IsKeyDown(KeyButton::W))
	{
		Position += MoveSpeed * Front;
	}
	if(InputManager::Get().IsKeyDown(KeyButton::A))
	{
		Position += MoveSpeed * Right * -1.0f;
	}
	if(InputManager::Get().IsKeyDown(KeyButton::S))
	{
		Position += MoveSpeed * Front * -1.0f;
	}
	if(InputManager::Get().IsKeyDown(KeyButton::D))
	{
		Position += MoveSpeed * Right;
	}
}
