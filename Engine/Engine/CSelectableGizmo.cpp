#include "CSelectableGizmo.h"
#include "CEngine.h"
TArray<CSelectableGizmo*> CSelectableGizmo::GUSelectableGizmo;

void CSelectableGizmo::SetTranslationGizmo(USceneComponent* sceneCompo)
{
	FVector pickedPos = sceneCompo->GetRelativeLocation();
	FMatrix viewMat = CEngine::gpCEngine->CameraComponent.GetViewMat();
	FVector4 viewPos = FVector4(pickedPos,1) * viewMat;
	float d = 1 / tanf(CEngine::gpCEngine->CameraComponent.GetFOV() * 0.5f * ToRadian);
	float scaleMulValue = viewPos.Z / d * 0.2f;
	FVector pickedScale = FVector(scaleMulValue,scaleMulValue,scaleMulValue);
	SetScale(pickedScale);
	SetPosition(sceneCompo->GetRelativeLocation());
	FQuaternion objRot = sceneCompo->GetRelativeQuaternion();
	switch(Axis)
	{
	case EAxis::X:
	{
		FVector Up = sceneCompo->GetUp();
		objRot  = FQuaternion::FQuaternion(Up,90)* objRot;
		SetColor(FVector4(1,0,0,1));
	}
	break;
	case EAxis::Y:
	{
		FVector right = sceneCompo->GetRight();
		objRot  = FQuaternion::FQuaternion(right,-90)* objRot;;
		SetColor(FVector4(0,1,0,1));
	}
	break;
	case EAxis::Z:
		SetColor(FVector4(0,0,1,1));
	break;
	}

	SetRotation(objRot);
}
void CSelectableGizmo::SetRotationGizmo(USceneComponent * sceneCompo)
{
	FVector pickedPos = sceneCompo->GetRelativeLocation();
	FMatrix viewMat = CEngine::gpCEngine->CameraComponent.GetViewMat();
	FVector4 viewPos = FVector4(pickedPos,1) * viewMat;
	float d = 1 / tanf(CEngine::gpCEngine->CameraComponent.GetFOV() * 0.5f * ToRadian);
	float scaleMulValue = viewPos.Z / d * 0.2f;
	FVector pickedScale = FVector(scaleMulValue,scaleMulValue,scaleMulValue);
	SetScale(pickedScale);
	SetPosition(sceneCompo->GetRelativeLocation());
	FQuaternion objRot = sceneCompo->GetRelativeQuaternion();
	switch(Axis)
	{
	case EAxis::X:
	{
		SetColor(FVector4(1,0,0,1));
	}
	break;
	case EAxis::Y:
	{
		FVector forward = sceneCompo->GetForward();
		objRot  = FQuaternion::FQuaternion(forward,90)* objRot;;
		SetColor(FVector4(0,1,0,1));
	}
	break;
	case EAxis::Z:
	{
		FVector Up = sceneCompo->GetUp();
		objRot  = FQuaternion::FQuaternion(Up,-90)* objRot;
		SetColor(FVector4(0,0,1,1));
	}
	break;
	}

	SetRotation(objRot);
}
void CSelectableGizmo::SetScaleGizmo(USceneComponent * sceneCompo)
{ 
	FVector pickedPos = sceneCompo->GetRelativeLocation();
	FMatrix viewMat = CEngine::gpCEngine->CameraComponent.GetViewMat();
	FVector4 viewPos = FVector4(pickedPos,1) * viewMat;
	float d = 1 / tanf(CEngine::gpCEngine->CameraComponent.GetFOV() * 0.5f * ToRadian);
	float scaleMulValue = viewPos.Z / d * 0.2f;
	FVector pickedScale = FVector(scaleMulValue,scaleMulValue,scaleMulValue);
	SetScale(pickedScale);
	SetPosition(sceneCompo->GetRelativeLocation());
	FQuaternion objRot = sceneCompo->GetRelativeQuaternion();
	switch(Axis)
	{
	case EAxis::X:
	{
		SetColor(FVector4(1,0,0,1));
	}
	break;
	case EAxis::Y:
	{
		FVector forward = sceneCompo->GetForward();
		objRot  = FQuaternion::FQuaternion(forward,90)* objRot;;
		SetColor(FVector4(0,1,0,1));
	}
	break;
	case EAxis::Z:
	{
		FVector Up = sceneCompo->GetUp();
		objRot  = FQuaternion::FQuaternion(Up,-90)* objRot;
		SetColor(FVector4(0,0,1,1));
	}
	break;
	}

	SetRotation(objRot);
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