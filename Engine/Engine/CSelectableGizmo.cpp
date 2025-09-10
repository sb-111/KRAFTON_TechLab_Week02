#include "CSelectableGizmo.h"
#include "CEngine.h"
TArray<CSelectableGizmo*> CSelectableGizmo::GUSelectableGizmo;

void CSelectableGizmo::SetTranslationGizmo(USceneComponent* sceneCompo)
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
	FQuat quat;
	switch(Axis)
	{
	case EAxis::X:
	{
		FVector Up = FVector(rotMat.M[1][0],rotMat.M[1][1],rotMat.M[1][2]);
		quat = FQuat::EulerToQuat(sceneCompo->GetRelativeRotation());
		quat = quat.FromAxisAngle(Up,90);
		SetColor(FVector4(1,0,0,1));
	}
	break;
	case EAxis::Y:
	{
		FVector right = FVector(rotMat.M[0][0],rotMat.M[0][1],rotMat.M[0][2]);
		quat = FQuat::EulerToQuat(sceneCompo->GetRelativeRotation());
		quat = quat.FromAxisAngle(right,-90);
		SetColor(FVector4(0,1,0,1));
	}
	break;
	case EAxis::Z:
		SetColor(FVector4(0,0,1,1));
	break;
	}
	SetRotation(quat);
}
void CSelectableGizmo::SetRotationGizmo(USceneComponent * sceneCompo)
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
	FQuat quat;
	FMatrix rotMat =
		FQuat::MakeRotationMatrix(FVector(1,0,0),objRot.X)*
		FQuat::MakeRotationMatrix(FVector(0,1,0),objRot.Y)*
		FQuat::MakeRotationMatrix(FVector(0,0,1),objRot.Z);
	switch(Axis)
	{
	case EAxis::X:
	{
		SetColor(FVector4(1,0,0,1));
	}
	break;
	case EAxis::Y:
	{
		FVector Right = FVector(rotMat.M[2][0],rotMat.M[2][1],rotMat.M[2][2]);
		quat = FQuat::EulerToQuat(sceneCompo->GetRelativeRotation());
		quat = quat.FromAxisAngle(Right,90);
		SetColor(FVector4(0,1,0,1));
	}
	break;
	case EAxis::Z: 
	{
		FVector Up = FVector(rotMat.M[1][0],rotMat.M[1][1],rotMat.M[1][2]);
		quat = FQuat::EulerToQuat(sceneCompo->GetRelativeRotation());
		quat = quat.FromAxisAngle(Up,-90); 
		SetColor(FVector4(0,0,1,1));
	}
	break;
	}
	SetRotation(quat);
}
void CSelectableGizmo::SetScaleGizmo(USceneComponent * sceneCompo)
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
	FQuat quat;
	FMatrix rotMat =
		FQuat::MakeRotationMatrix(FVector(1,0,0),objRot.X)*
		FQuat::MakeRotationMatrix(FVector(0,1,0),objRot.Y)*
		FQuat::MakeRotationMatrix(FVector(0,0,1),objRot.Z);
	switch(Axis)
	{
	case EAxis::X:
	{ 
		SetColor(FVector4(1,0,0,1));
	}
	break;
	case EAxis::Y:
	{
		FVector Right = FVector(rotMat.M[2][0],rotMat.M[2][1],rotMat.M[2][2]);
		quat = FQuat::EulerToQuat(sceneCompo->GetRelativeRotation());
		quat = quat.FromAxisAngle(Right,90);
		SetColor(FVector4(0,1,0,1));
	}
	break;
	case EAxis::Z:
	{

		FVector Up = FVector(rotMat.M[1][0],rotMat.M[1][1],rotMat.M[1][2]);
		quat = FQuat::EulerToQuat(sceneCompo->GetRelativeRotation());
		quat = quat.FromAxisAngle(Up,-90);
		SetColor(FVector4(0,0,1,1));
	}
	break;
	}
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