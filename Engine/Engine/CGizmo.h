#pragma once

#include "FQuaternion.h"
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
		bIsDirty = true;
		Position = pos;
	}
	const FQuaternion& GetRotation() const
	{
		return Rotation;
	}
	void SetEuler(const FVector& eulerDegree)
	{
		bIsDirty = true;
		Rotation = FQuaternion::EulerToQuaternion(eulerDegree);
	}
	void SetRotation(const FQuaternion& quat)
	{
		bIsDirty = true;
		Rotation = quat;
	}
	const FVector& GetScale() const
	{
		return Scale;
	}
	void SetScale(const FVector& scale)
	{
		bIsDirty = true;
		Scale = scale;
	}
	void SetColor(const FVector4& color)
	{
		Color = color;
	}
	virtual void Render();
	virtual void RenderPSO(CPipelineStateObject* pso);
	const FMatrix& GetModelMat();

protected:
	CMesh* pMesh;
	CPipelineStateObject* PSO;
	FVector Position = FVector::ZERO;
	FQuaternion Rotation = FQuaternion::Identity;
	FVector Scale = FVector::ONE;
	FVector4 Color;
	FMatrix ModelMat;
	bool bIsDirty = true;
	ID3D11Buffer* ModelCBuffer;
	ID3D11Buffer* GizmoColorCBuffer;
	


};