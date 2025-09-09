#pragma once
#include "FVector.h"
#include "FMatrix.h"
#include "FConstant.h"
#include "D3DUtil.h"

class UCameraComponent
{
public:
	UCameraComponent();
	//~UCameraComponent();

	void Init(ID3D11DeviceContext* context);

	void UpdateAngleAndDirection(float mouseX,float mouseY,const D3D11_VIEWPORT& viewportInfo);

	void UpdateAngleAndDirectionByRotation(float pitch, float yaw, float roll);

	void UpdatePositionByKey();

	void UpdateAndSetVPData(ID3D11DeviceContext* context, float screenWidth,float screenHeight);


	FMatrix GetOrthoMatrix(float left,float right,float botton,float top) const;
	FMatrix GetPerspectiveMatrix(float ratio) const;

	FVector GetUp() const
	{
		return Up;
	}
	FVector GetRight() const
	{
		return Right;
	}
	FVector GetFront() const
	{
		return Front;
	}
	FVector GetPosition() const
	{
		return Position;
	}

	float GetFOV() const
	{
		return Fov;
	}

	float GetNear() const
	{
		return Near;
	}
	float GetFar() const
	{
		return Far;
	}
	FVector GetRotation() const
	{
		FVector rotation = {Pitch,Yaw,Roll};
		return rotation;
	}

	ID3D11Buffer** GetCBuffer()
	{
		return &ViewProjectionCBuffer;
	}

	/*FCommonConstantBuffer& GetVPCBufferData()
	{
		return VPCBufferData;
	}*/

	void SetPosition(const FVector& pos)
	{
		Position = pos;
	}
	void SetRotation(const FVector& rot)
	{
		Pitch = rot.X;
		Yaw = rot.Y;
		Roll = rot.Z;
	}

	void SetFOV(const float fov)
	{
		Fov = fov;
	}
	void SetScreenSize(const float screenWidth,const float screenHeight)
	{
		ScreenWidth = screenWidth;
		ScreenHeight = screenHeight;
	}
	FCommonConstantBuffer GetCommonCBuffer(float width,float height);
	FCommonConstantBuffer GetCommonCBuffer();

	FMatrix GetViewMat() const;
	FMatrix GetPerspectiveMat() const;

private:
	bool BEnableMouseDownStart;

	float PreMouseNdcX;
	float PreMouseNdcY;

	float MouseNdcX;
	float MouseNdcY;

	// Camera의 회전각도
	float Yaw; // y축
	float Pitch; // x축
	float Roll; // z축

	// 카메라가 바라보는 방향 기준에서 각 방향
	FVector Up;
	FVector Right;
	FVector Front;

	// 카메라 월드 위치
	FVector Position;

	float MoveSpeed;
	float Fov;
	float Near;
	float Far;

	float RotationSpeed;

	float ScreenWidth;
	float ScreenHeight;

	FCommonConstantBuffer ViewProjectionCBufferData;
	ID3D11Buffer* ViewProjectionCBuffer = nullptr; // 구조 자체를 바꿔야 해서 나중에 수정
};