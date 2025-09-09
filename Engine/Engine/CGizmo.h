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
	CGizmo() = delete;
	CGizmo(CMesh* pmesh, CPipelineStateObject* pso);
	virtual ~CGizmo();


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
	void SetColor(const FVector4& color)
	{
		Color = color;
	}
	virtual void Render();

protected:
	CMesh* pMesh;
	CPipelineStateObject* PSO;
	FVector Position = FVector::ZERO;
	FVector Rotation = FVector::ZERO;
	FVector Scale = FVector::ONE;
	FVector4 Color;
	ID3D11Buffer* ModelCBuffer;
	ID3D11Buffer* GizmoColorCBuffer;
	


};