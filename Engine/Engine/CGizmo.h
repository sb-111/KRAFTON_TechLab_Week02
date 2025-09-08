#pragma once

#include "FVector.h"
#include "FMatrix.h"
#include "D3DUtil.h"
#include "PipelineStateObject.h"
#include "GeometryVertexBufferManager.h"
#include "FConstant.h"

class CGizmo
{
public:
	CGizmo(CMesh* pmesh);



	const FVector& GetPosition() const
	{
		return Position;
	}
	void SetPosition(const FVector& pos)
	{
		Position = pos;
	}
	const FVector& GetRotation() const
	{
		return Rotation;
	}
	void SetRotation(const FVector& rot)
	{
		Rotation = rot;
	}
	const FVector& GetScale() const
	{
		return Scale;
	}
	void SetScale(const FVector& scale)
	{
		Scale = scale;
	}

protected:
	CMesh* pMesh;
	FVector Position;
	FVector Rotation;
	FVector Scale;
	ID3D11Buffer* ModelCBuffer;
	

	virtual void Render();

};