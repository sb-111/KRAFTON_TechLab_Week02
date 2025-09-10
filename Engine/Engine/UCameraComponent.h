#pragma once
#include "FQuaternion.h"
#include "FConstant.h"
#include "D3DUtil.h"

class UCameraComponent
{
public:
	UCameraComponent();
	//~UCameraComponent();

	void Init(ID3D11DeviceContext* context);

	void UpdateAngleAndDirection(float mouseX,float mouseY,const D3D11_VIEWPORT& viewportInfo);
	void UpdatePositionByKey();
	void UpdateViewMatrix();
	void UpdatePerspectiveMatrix();

	FVector GetUp()
	{
		if(bIsViewDirty == true)
		{
			UpdateViewMatrix();
		}
		return Up;
	}
	FVector GetRight()
	{
		if(bIsViewDirty == true)
		{
			UpdateViewMatrix();
		}
		return Right;
	}
	FVector GetFront()
	{
		if(bIsViewDirty == true)
		{
			UpdateViewMatrix();
		}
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
	FQuaternion GetRotation() const
	{
		return Rotation;
	}
	FVector GetEulerDegree() 
	{
		return Rotation.ToEulerDegree();
	}

	void SetPosition(const FVector& pos)
	{
		bIsViewDirty = true;
		Position = pos;
	}
	void SetEulerDegree(const FVector& rot)
	{
		bIsViewDirty = true;
		Rotation = FQuaternion::EulerToQuaternion(rot);

	}
	void SetRotation(const FQuaternion& quat)
	{
		bIsViewDirty = true;
		Rotation = quat;
	}

	void SetFOV(const float fov)
	{
		bIsPerspectiveDirty = true;
		Fov = fov;
	}
	void SetScreenSize(const float screenWidth,const float screenHeight)
	{
		// 뷰포트 사이즈 바뀌었을 때도 더티플래그 설정
		bIsPerspectiveDirty = true;
		ScreenWidth = screenWidth;
		ScreenHeight = screenHeight;
	}

	FCommonConstantBuffer GetCommonCBuffer();

	const FMatrix& GetViewMat();
	const FMatrix& GetPerspectiveMat();
	FMatrix GetOrthoMatrix(float left,float right,float botton,float top) const;

private:
	bool BEnableMouseDownStart;

	float PreMouseNdcX;
	float PreMouseNdcY;

	float MouseNdcX;
	float MouseNdcY;

	// 카메라가 바라보는 방향 기준에서 각 방향
	FVector Up;
	FVector Right;
	FVector Front;

	// 카메라 월드 위치
	FVector Position;
	FQuaternion Rotation;

	float MoveSpeed;
	float Fov;
	float Near;
	float Far;

	FMatrix ViewMatrix;
	FMatrix PerspectiveMatrix;
	bool bIsViewDirty = true;
	bool bIsPerspectiveDirty = true;

	float RotationSpeed;

	float ScreenWidth;
	float ScreenHeight;

	FCommonConstantBuffer ViewProjectionCBufferData;
};