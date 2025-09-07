#pragma once

#include "Log.h"
#include "UCameraComponent.h"
//#include "CEngine.h"
#include "InputManager.h"

#include <algorithm>
#include <DirectXMath.h>

UCameraComponent::UCameraComponent()
{
	Up = FVector::UP;
	Front = FVector::FRONT;
	Right = FVector::RIGHT;

	Yaw = 0.0f;
	Pitch = 0.0f;

	Position = {0.0f,0.0f,-10.0f};
	MoveSpeed = 0.2f;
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

	//UE_LOG("MouseNdcX: %.2f, MouseNdcY: %.2f",MouseNdcX, MouseNdcY);

	/*Yaw = MouseNdcX * DirectX::XM_2PI;
	Pitch = MouseNdcY * DirectX::XM_PIDIV2;*/

	const float MouseNdcXDelta = MouseNdcX - PreMouseNdcX;
	const float MouseNdcYDelta = MouseNdcY - PreMouseNdcY;

	const float YawDelta = MouseNdcXDelta * 360.0f;
	const float PitchDelta = -MouseNdcYDelta * 90.0f;
	//UE_LOG("YawDelta: %.2f, PitchDelta: %.2f",YawDelta,PitchDelta);

	Yaw += YawDelta;
	Pitch += PitchDelta;

	/*Yaw = MouseNdcX * 360.0f;
	Pitch = MouseNdcY * 90.0f;*/
	UE_LOG("yaw: %.2f, pitch: %.2f",Yaw,Pitch);

	SetDirectionByRotation(Pitch,Yaw, 0.0f);

	PreMouseNdcX = MouseNdcX;
	PreMouseNdcY = MouseNdcY;

	//Up은 그냥 FVector::UP로 고정

	//todo: 아직 할거 남음
}

void UCameraComponent::SetDirectionByRotation(float pitch,float yaw, float roll)
{
	FMatrix rotationYM = FMatrix::MakeRotationYMatrix(yaw);
	//rotationYMTranspose.Transpose();

	FMatrix rotationXM = FMatrix::MakeRotationXMatrix(pitch);
	//rotationXMTranspose.Transpose(); // -z방향 바라보면 반대로 회전함

	/*const FVector4 front4OnlyYawRoation = FVector4::FRONT * rotationYMTranspose;
	const FVector4 Front4 = front4OnlyYawRoation * rotationXMTranspose;*/
	
	FMatrix rotationZM = FMatrix::MakeRotationZMatrix(roll);

	// 아래 코드 쓰면, 잘 작동. 위 코드 쓰면 -z방향 바라봤을 때, 위아래 회전이 반대가 됨. 아니 근데 위는 안되고, 아래는 잘되는 이유가 뭐야 도대체?
	const FVector4 front4Pitch = FVector4::FRONT * rotationXM;
	const FVector4 Front4PitchYaw = front4Pitch * rotationYM;
	const FVector4 front4PitchYawRoll = Front4PitchYaw * rotationZM;
	//const FVector4 Front4 = front4OnlyPitchRoation;

	FVector4 up4 = FVector4::UP * rotationXM;
	up4 = up4 * rotationYM;
	up4 = up4 * rotationZM;
	Up = up4.ToFVector();

	Front = front4PitchYawRoll.ToFVector();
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
