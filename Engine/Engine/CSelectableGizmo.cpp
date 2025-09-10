#include "CSelectableGizmo.h"
#include "CEngine.h"
TArray<CSelectableGizmo*> CSelectableGizmo::GUSelectableGizmo;

void CSelectableGizmo::SetTransformGizmoX(USceneComponent* sceneCompo)
{
	FVector pickedPos = sceneCompo->GetRelativeLocation();
	FVector pickedRot = sceneCompo->GetRelativeRotation();
	FMatrix viewMat = CEngine::gpCEngine->CameraComponent.GetViewMat();
	FVector4 viewPos = FVector4(pickedPos,1) * viewMat;
	float d = 1 / tanf(CEngine::gpCEngine->CameraComponent.GetFOV() * 0.5f * ToRadian);
	float scaleMulValue = viewPos.Z / d * 0.2f;
	FVector pickedScale = FVector(scaleMulValue,scaleMulValue,scaleMulValue);
	SetScale(pickedScale);

	SetPosition(sceneCompo->GetRelativeLocation());
	FVector objRot = sceneCompo->GetRelativeRotation();
	FMatrix rotMat =  
	FQuat::MakeRotationMatrix(FVector(1,0,0),objRot.X)*
		FQuat::MakeRotationMatrix(FVector(0,1,0),objRot.Y)*
		FQuat::MakeRotationMatrix(FVector(0,0,1),objRot.Z);

	FVector Up = FVector(rotMat.M[1][0],rotMat.M[1][1],rotMat.M[1][2]);
	FQuat quat = FQuat::EulerToQuat(sceneCompo->GetRelativeRotation());
	FVector testRot = FQuat::QuatToEulerXYZ(quat);

	quat = quat.FromAxisAngle(Up,90);
	FVector testRot2 = FQuat::QuatToEulerXYZ(quat);
	//quat.EulerToQuat()
	SetRotation(quat);
	SetColor(FVector4(1,0,0,1));
}

void CSelectableGizmo::SetTransformGizmoY(USceneComponent* sceneCompo)
{
	FVector pickedPos = sceneCompo->GetRelativeLocation();
	FVector pickedRot = sceneCompo->GetRelativeRotation();
	FMatrix viewMat = CEngine::gpCEngine->CameraComponent.GetViewMat();
	FVector4 viewPos = FVector4(pickedPos,1) * viewMat;
	float d = 1 / tanf(CEngine::gpCEngine->CameraComponent.GetFOV() * 0.5f * ToRadian);
	float scaleMulValue = viewPos.Z / d * 0.2f;
	FVector pickedScale = FVector(scaleMulValue,scaleMulValue,scaleMulValue);
	SetScale(pickedScale);

	SetPosition(sceneCompo->GetRelativeLocation());
	FVector objRot = sceneCompo->GetRelativeRotation();
	FMatrix rotMat = FMatrix::MakeEulerMatrix(objRot);
	FVector right = FVector(rotMat.M[0][0],rotMat.M[0][1],rotMat.M[0][2]);
	FQuat quat = FQuat::EulerToQuat(sceneCompo->GetRelativeRotation());
	quat = quat.FromAxisAngle(right,-90);

	//quat.EulerToQuat()
	SetRotation(quat);
	SetColor(FVector4(0,1,0,1));

}

void CSelectableGizmo::SetTransformGizmoZ(USceneComponent* sceneCompo)
{
	FVector pickedPos = sceneCompo->GetRelativeLocation();
	FVector pickedRot = sceneCompo->GetRelativeRotation();
	FMatrix viewMat = CEngine::gpCEngine->CameraComponent.GetViewMat();
	FVector4 viewPos = FVector4(pickedPos,1) * viewMat;
	float d = 1 / tanf(CEngine::gpCEngine->CameraComponent.GetFOV() * 0.5f * ToRadian);
	float scaleMulValue = viewPos.Z / d * 0.2f;
	FVector pickedScale = FVector(scaleMulValue,scaleMulValue,scaleMulValue);
	SetScale(pickedScale);
	SetPosition(sceneCompo->GetRelativeLocation());
	FQuat quat = FQuat::EulerToQuat(sceneCompo->GetRelativeRotation());
	SetRotation(quat);
	SetColor(FVector4(0,0,1,1)); 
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