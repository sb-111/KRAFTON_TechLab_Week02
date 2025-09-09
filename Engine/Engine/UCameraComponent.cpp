#pragma once

#include "Log.h"
#include "UCameraComponent.h"
#include "InputManager.h"
#include "MathUtil.h"

UCameraComponent::UCameraComponent()
	: Up(FVector::UP)
	,Front(FVector::FRONT)
	,Right(FVector::RIGHT)
	,Yaw(0.0f)
	,Pitch(0.0f)
	,Position{0.0f,0.0f,-10.0f}
	,MoveSpeed(0.2f)
	,Fov(30.0f)
	,Near(0.1f)
	,Far(100.0f)
	,RotationSpeed(1.0f)
{ }

void UCameraComponent::Init(ID3D11DeviceContext * context)
{
	D3DUtil::CreateCBufferUpdate(context, &ViewProjectionCBuffer,ViewProjectionCBufferData,sizeof(FCommonConstantBuffer));
}

void UCameraComponent::UpdateAngleAndDirection(float mouseX,float mouseY,const D3D11_VIEWPORT& viewportInfo)
{
	if(!InputManager::Get().IsMouseDrag(MouseButton::Right))
	{
		BEnableMouseDownStart = true;
		return;
	}
	//else if(mouseX < viewportInfo.TopLeftX || mouseX > viewportInfo.TopLeftX + viewportInfo.Width || mouseY < viewportInfo.TopLeftY ||mouseY > viewportInfo.TopLeftY + viewportInfo.Height) // 마우스 위치가 viewport를 벗어나면
	//{
	//	return;
	//}

	if(BEnableMouseDownStart) // 마우스 우클릭 최초 시작
	{
		if(mouseX < viewportInfo.TopLeftX || mouseX > viewportInfo.TopLeftX + viewportInfo.Width || mouseY < viewportInfo.TopLeftY ||mouseY > viewportInfo.TopLeftY + viewportInfo.Height) // 마우스 위치가 viewport를 벗어나면
		{
			return;
		}
		BEnableMouseDownStart = false;
		
		/*PreMouseNdcX = mouseX * 2.0f / screenWidth - 1.0f;
		PreMouseNdcY = -mouseY * 2.0f / screenWidth + 1.0f;*/

		PreMouseNdcX = (mouseX - viewportInfo.TopLeftX) / viewportInfo.Width * 2.0f - 1.0f;
		PreMouseNdcY = (mouseY - viewportInfo.TopLeftY) / viewportInfo.Height * 2.0f - 1.0f;
		PreMouseNdcY *= -1.0f;
	}

	MouseNdcX = (mouseX - viewportInfo.TopLeftX) / viewportInfo.Width * 2.0f - 1.0f;
	MouseNdcY = (mouseY - viewportInfo.TopLeftY) / viewportInfo.Height * 2.0f - 1.0f;
	MouseNdcY *= -1.0f;

	MouseNdcX = MathUtil::Clamp(-1.0f,1.0f,MouseNdcX);
	MouseNdcY = MathUtil::Clamp(-1.0f,1.0f,MouseNdcY);

	const float mouseNdcXDelta = MouseNdcX - PreMouseNdcX; // -2 ~2
	const float mouseNdcYDelta = MouseNdcY - PreMouseNdcY; // -2 ~ 2

	const float pitchDelta = -mouseNdcYDelta * 0.5f * 90.0f * RotationSpeed;
	const float yawDelta = mouseNdcXDelta * 0.5f * 360.0f * RotationSpeed;

	
	Pitch += pitchDelta;
	Yaw += yawDelta;
	
	Pitch = MathUtil::Clamp(-90.0f,90.0f,Pitch);
	Yaw = MathUtil::Clamp(-360.0f,360.0f,Yaw);

	UpdateAngleAndDirectionByRotation(Pitch,Yaw, 0.0f);

	PreMouseNdcX = MouseNdcX;
	PreMouseNdcY = MouseNdcY;
}

void UCameraComponent::UpdateAngleAndDirectionByRotation(float pitch,float yaw, float roll)
{ 
	const FMatrix rotationM =FQuat::MakeRotationMatrix(FVector(1,0,0),pitch) *
		FQuat::MakeRotationMatrix(FVector(0,1,0),yaw) *
		FQuat::MakeRotationMatrix(FVector(0,0,1),roll);
		 

	//FMatrix rotationXM = FMatrix::MakeRotationXMatrix(pitch);
	//FMatrix rotationYM = FMatrix::MakeRotationYMatrix(yaw);
	//FMatrix rotationZM = FMatrix::MakeRotationZMatrix(roll); 
	//const FMatrix rotationM = rotationXM * rotationYM * rotationZM;

	FVector4 front4 = FVector4::FRONT * rotationM;
	FVector4 up4 = FVector4::UP * rotationM;
	
	Front = front4.ToFVector();
	Up = up4.ToFVector();
	Right = Up.Cross(Front);

	Pitch = pitch;
	Yaw = yaw;
	Roll = roll;
}

void UCameraComponent::UpdatePositionByKey()
{
	if(InputManager::Get().IsKeyPressed('W'))
	{
		Position += MoveSpeed * Front;
	}
	if(InputManager::Get().IsKeyPressed('A'))
	{
		Position += MoveSpeed * Right * -1.0f;
	}
	if(InputManager::Get().IsKeyPressed('S'))
	{
		Position += MoveSpeed * Front * -1.0f;
	}
	if(InputManager::Get().IsKeyPressed('D'))
	{
		Position += MoveSpeed * Right;
	}

	if(InputManager::Get().IsKeyPressed('E'))
	{
		Position.Y += MoveSpeed;
	}
	if(InputManager::Get().IsKeyPressed('Q'))
	{
		Position.Y -= MoveSpeed;
	}
}
FCommonConstantBuffer UCameraComponent::GetCommonCBuffer(float width, float height)
{
	FCommonConstantBuffer data;

	data.View = FMatrix::MakeLookAt(Position, Front, Up);
	float aspectRatio = width / height;
	data.Perspective = FMatrix::MakePerspectiveMatrix(Fov,aspectRatio,0.1f,100.0f);
	// 이건 업데이트에서 해야하는데
	// UpdateAngleAndDirection(mouseX,mouseY,screenWidth,screenHeight);
	//UpdatePositionByKey();
	return data;
}

FCommonConstantBuffer UCameraComponent::GetCommonCBuffer()
{
	FCommonConstantBuffer data;

	data.View = FMatrix::MakeLookAt(Position,Front,Up);
	float aspectRatio = ScreenWidth / ScreenHeight;
	data.Perspective = FMatrix::MakePerspectiveMatrix(Fov,aspectRatio,0.1f,100.0f);
	// 이건 업데이트에서 해야하는데
	// UpdateAngleAndDirection(mouseX,mouseY,screenWidth,screenHeight);
	//UpdatePositionByKey();
	return data;
}

FMatrix UCameraComponent::GetViewMat() const
{
	return FMatrix::MakeLookAt(Position,Front,Up);
}
FMatrix UCameraComponent::GetPerspectiveMat() const
{
	return  FMatrix::MakePerspectiveMatrix(Fov,ScreenWidth / ScreenHeight,0.1f,100.0f);
}
//void UCameraComponent::UpdateAndSetVPData(ID3D11DeviceContext* context, float screenWidth,float screenHeight)
//{
//	float mouseX = InputManager::Get().GetX();
//	float mouseY = InputManager::Get().GetY();
//
//	UpdateAngleAndDirection(mouseX,mouseY,screenWidth,screenHeight);
//	UpdatePositionByKey();
//
//	FVector eye = Position;
//	FVector at = Front;
//	FVector up = Up;
//
//	ViewProjectionCBufferData.View = FMatrix::MakeLookAt(eye,at,up);
//	ViewProjectionCBufferData.Perspective = FMatrix::MakePerspectiveMatrix(Fov,1.0f,0.1f,100.0f);
//	//commonCBufferData.Perspective = FMatrix::MakeOrthographicMatrix(-10,10,-10,10,0.1f,100.0f);
//
//
//	D3DUtil::CBufferUpdate(context,ViewProjectionCBuffer,ViewProjectionCBufferData);
//
//	//context->VSSetConstantBuffers(1,1,&ViewProjectionCBuffer);
//}

FMatrix UCameraComponent::GetOrthoMatrix(float left,float right,float botton,float top) const
{
	return FMatrix::MakeOrthographicMatrix(-left,right,-botton,top,Near,Far);
}
FMatrix UCameraComponent::GetPerspectiveMatrix(float ratio) const
{
	return FMatrix::MakePerspectiveMatrix(Fov,ratio,Near,Far);
}
