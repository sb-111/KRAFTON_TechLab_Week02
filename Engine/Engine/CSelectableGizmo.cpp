#include "CSelectableGizmo.h"
#include "CEngine.h"
TArray<CSelectableGizmo*> CSelectableGizmo::GUSelectableGizmo;
void CSelectableGizmo::SetTransformGizmo(USceneComponent* sceneCompo)
{
	SetPosition(sceneCompo->GetRelativeLocation());
	FQuat quat = FQuat::EulerToQuat(sceneCompo->GetRelativeRotation());
	SetRotation(quat);
}

void CSelectableGizmo::Render()
{
	PSO->SetRenderState();
	FObjectPicking pickingData;
	pickingData.Pick = CEngine::gpCEngine->GetPickID();
	pickingData.ObjectID = MousePickID;
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),CEngine::gpCEngine->GetPickingCBuffer(),pickingData);
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),ModelCBuffer,GetModelMat());
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),GizmoColorCBuffer,Color);
	CEngine::gpCEngine->GetDeviceContext()->VSSetConstantBuffers(MODEL_CBUFFER,1,&ModelCBuffer);
	CEngine::gpCEngine->GetDeviceContext()->PSSetConstantBuffers(GIZMOCOLOR_CBUFFER,1,&GizmoColorCBuffer);
	pMesh->Draw();
}
void CSelectableGizmo::RenderPSO(CPipelineStateObject* pso)
{
	pso->SetRenderState();
	FObjectPicking pickingData;
	pickingData.Pick = CEngine::gpCEngine->GetPickID();
	pickingData.ObjectID = MousePickID;
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),CEngine::gpCEngine->GetPickingCBuffer(),pickingData);
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),ModelCBuffer,GetModelMat());
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),GizmoColorCBuffer,Color);
	CEngine::gpCEngine->GetDeviceContext()->VSSetConstantBuffers(MODEL_CBUFFER,1,&ModelCBuffer);
	CEngine::gpCEngine->GetDeviceContext()->PSSetConstantBuffers(GIZMOCOLOR_CBUFFER,1,&GizmoColorCBuffer);
	pMesh->Draw();
}