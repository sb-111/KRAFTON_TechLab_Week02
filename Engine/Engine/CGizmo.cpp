#include "CGizmo.h"
#include "CEngine.h"

CGizmo::CGizmo(CMesh* pmesh,CPipelineStateObject* pso)
{
	pMesh = pmesh;
	PSO = pso;
	D3DUtil::CreateCBuffer(&ModelCBuffer,sizeof(FModelCBuffer));
	D3DUtil::CreateCBuffer(&GizmoColorCBuffer,sizeof(FGizmoColorCBuffer));
}
CGizmo::~CGizmo()
{
	ModelCBuffer->Release();
	GizmoColorCBuffer->Release();
}
void CGizmo::Render()
{
	PSO->SetRenderState();
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),ModelCBuffer,GetModelMat());
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),GizmoColorCBuffer,Color);
	CEngine::gpCEngine->GetDeviceContext()->VSSetConstantBuffers(MODEL_CBUFFER,1,&ModelCBuffer);
	CEngine::gpCEngine->GetDeviceContext()->PSSetConstantBuffers(GIZMOCOLOR_CBUFFER,1,&GizmoColorCBuffer);
	pMesh->Draw();
}
void CGizmo::RenderPSO(CPipelineStateObject* pso)
{
	pso->SetRenderState();
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),ModelCBuffer,GetModelMat());
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),GizmoColorCBuffer,Color);
	CEngine::gpCEngine->GetDeviceContext()->VSSetConstantBuffers(MODEL_CBUFFER,1,&ModelCBuffer);
	CEngine::gpCEngine->GetDeviceContext()->PSSetConstantBuffers(GIZMOCOLOR_CBUFFER,1,&GizmoColorCBuffer);
	pMesh->Draw();
}
const FMatrix& CGizmo::GetModelMat()
{
	if(bIsDirty == true)
	{
		bIsDirty = false;
		ModelMat = FMatrix::MakeModelMatrix(Position,FQuat::QuatToEulerXYZ(Rotation),Scale);
	}
	return ModelMat;
}