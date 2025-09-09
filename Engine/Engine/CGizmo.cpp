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
	FMatrix modelMat = FMatrix::MakeModelMatrix(Position,Rotation,Scale);
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),ModelCBuffer,modelMat);
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),GizmoColorCBuffer,Color);
	CEngine::gpCEngine->GetDeviceContext()->VSSetConstantBuffers(MODEL_CBUFFER,1,&ModelCBuffer);
	CEngine::gpCEngine->GetDeviceContext()->PSSetConstantBuffers(GIZMOCOLOR_CBUFFER,1,&GizmoColorCBuffer);
	pMesh->Draw();
}


