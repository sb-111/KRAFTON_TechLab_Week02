#include "USceneComponent.h"
#include "CEngine.h"

USceneComponent::USceneComponent()
{
	ClassPrivate = StaticClass();
}

USceneComponent::~USceneComponent()
{}

//USceneComponent::USceneComponent(AActor* owner): UActorComponent(owner)
//{
//	D3DUtil::CreateCBuffer(&TransformCBuffer,sizeof(FMatrix));
//
//}

//USceneComponent::~USceneComponent()
//{
//	TransformCBuffer->Release();
//}

void USceneComponent::AttachToComponent(USceneComponent* parent)
{
	// 1. 부모의 자식 목록에서 나를 지움
	if (ParentComponent)
	{
		ParentComponent->ChildComponents.erase(
			std::remove(ParentComponent->ChildComponents.begin(), ParentComponent->ChildComponents.end(), this), 
			ParentComponent->ChildComponents.end());
	} 

	// 2. 새 부모 설정
	ParentComponent = parent;

	// 3. 부모의 자식 목록에 나를 추가
	if (parent)
	{
		ParentComponent->ChildComponents.push_back(this);
		// 자신의 model matrix 및 자식의 model matrix 갱신
		UpdateModelMatrix();
	}
}

void USceneComponent::SetRelativeLocation(FVector relativeLocation)
{
	RelativeLocation = relativeLocation;
	UpdateModelMatrix();
}

void USceneComponent::SetRelativeRotation(FVector relativeRotaition)
{
	RelativeRotation = relativeRotaition;
	UpdateModelMatrix();
}

void USceneComponent::SetRelativeScale3D(FVector relativeScale3D)
{
	RelativeScale3D = relativeScale3D;
	UpdateModelMatrix();
}

FVector USceneComponent::GetRelativeLocation()
{
	return RelativeLocation;
}

FVector USceneComponent::GetRelativeRotation()
{
	return RelativeRotation;
}

FVector USceneComponent::GetRelativeScale3D()
{
	return RelativeScale3D;
}

FVector USceneComponent::GetForward()
{
	FMatrix rotMat =
		FQuat::MakeRotationMatrix(FVector(1,0,0),RelativeRotation.X)*
		FQuat::MakeRotationMatrix(FVector(0,1,0),RelativeRotation.Y)*
		FQuat::MakeRotationMatrix(FVector(0,0,1),RelativeRotation.Z);

	return FVector(rotMat.M[2][0],rotMat.M[2][1],rotMat.M[2][2]);
}

FVector USceneComponent::GetRight()
{
	FMatrix rotMat =
		FQuat::MakeRotationMatrix(FVector(1,0,0),RelativeRotation.X)*
		FQuat::MakeRotationMatrix(FVector(0,1,0),RelativeRotation.Y)*
		FQuat::MakeRotationMatrix(FVector(0,0,1),RelativeRotation.Z);

	return FVector(rotMat.M[0][0],rotMat.M[0][1],rotMat.M[0][2]);
}

FVector USceneComponent::GetUp()
{
	FMatrix rotMat =
		FQuat::MakeRotationMatrix(FVector(1,0,0),RelativeRotation.X)*
		FQuat::MakeRotationMatrix(FVector(0,1,0),RelativeRotation.Y)*
		FQuat::MakeRotationMatrix(FVector(0,0,1),RelativeRotation.Z);

	return FVector(rotMat.M[1][0],rotMat.M[1][1],rotMat.M[1][2]);
}

FVector USceneComponent::GetWorldLocation()
{
	// Model Mat는 스케일 * 회전 * 이동이 다 고려된 변환
	// 여기서 이동성분만 뽑은게 컴포넌트의 월드 위치라고 할 수 있다.
	return FVector(ModelMatrix.M[3][0],ModelMatrix.M[3][1],ModelMatrix.M[3][2]);
}

// 미완성
FVector USceneComponent::GetWorldRotation()
{
	FVector rotation;
	FMatrix rotationMatrix;
	FVector worldScale = GetWorldScale3D();
	rotationMatrix = ModelMatrix;
	// 변환된 X축 기저에서 스케일 제거
	rotationMatrix.M[0][0] /= worldScale.X;
	rotationMatrix.M[0][1] /= worldScale.X;
	rotationMatrix.M[0][2] /= worldScale.X;
	// 변환된 Y축 기저에서 스케일 제거
	rotationMatrix.M[1][0] /= worldScale.Y;
	rotationMatrix.M[1][1] /= worldScale.Y;
	rotationMatrix.M[1][2] /= worldScale.Y;
	// 변환된 Z축 기저에서 스케일 제거
	rotationMatrix.M[2][0] /= worldScale.Z;
	rotationMatrix.M[2][1] /= worldScale.Z;
	rotationMatrix.M[2][2] /= worldScale.Z;

	

	return rotation;
}

FVector USceneComponent::GetWorldScale3D()
{
	FVector scale;
	scale.X = FVector(ModelMatrix.M[0][0],ModelMatrix.M[0][1],ModelMatrix.M[0][2]).Length(); // 변환된 기저의 X축 크기
	scale.Y = FVector(ModelMatrix.M[1][0],ModelMatrix.M[1][1],ModelMatrix.M[1][2]).Length(); // 변환된 기저의 Y축 크기
	scale.X = FVector(ModelMatrix.M[2][0],ModelMatrix.M[2][1],ModelMatrix.M[2][2]).Length(); // 변환된 기저의 Z축 크기
	return scale;
}

FMatrix USceneComponent::GetModelMatrix()
{ 
	return ModelMatrix;
}

// 언제 호출되어야 하는가
// 1. 컴포넌트 자체가 움직일 때 
// 2. 다른 컴포넌트에 자식으로 부착될 때
void USceneComponent::UpdateModelMatrix()
{
	// 상대 Transform으로 상대 행렬 구하기
	// Calculate relative matrix(transform matrix) using relative transform
	FMatrix rotationMatrix = FQuat::MakeRotationMatrix(FVector(1,0,0), RelativeRotation.X)
		*  FQuat::MakeRotationMatrix(FVector(0,1,0),RelativeRotation.Y)
		* FQuat::MakeRotationMatrix(FVector(0,0,1),RelativeRotation.Z);

	FMatrix relativeMatrix = FMatrix::MakeScaleMatrix(RelativeScale3D.X, RelativeScale3D.Y, RelativeScale3D.Z)
		* rotationMatrix
		* FMatrix::MakeTranslationMatrix({ RelativeLocation.X, RelativeLocation.Y, RelativeLocation.Z, 1 });  
	
	if (!ParentComponent)
	{
		// 부모가 없으면
		// 나의 Model Matrix = 계산한 상대 행렬
		// my model matrix is just relative matrix calculated 
		ModelMatrix = relativeMatrix; 
	}
	else
	{
		// 부모 있으면
		// 나의 Model Matrix = 계산한 상대 행렬 * 부모의 Model Matrix
		// my model matrix is relative matrix * parent's model matrix
		ModelMatrix = relativeMatrix * ParentComponent->GetModelMatrix();
		
	}
	// 자식 컴포넌트에 부모의 Model Matrix 변경됨을 전파
	for (USceneComponent* child : ChildComponents)
	{
		child->UpdateModelMatrix();
	} 
}             

void USceneComponent::UpdateModelMatrix(FMatrix modelMatrix)
{
	// 상대 Transform으로 상대 행렬 구하기
	// Calculate relative matrix(transform matrix) using relative transform
	FMatrix relativeMatrix = modelMatrix;
	if(!ParentComponent)
	{
		// 부모가 없으면
		// 나의 Model Matrix = 계산한 상대 행렬
		// my model matrix is just relative matrix calculated 
		ModelMatrix = relativeMatrix;
	} else
	{
		// 부모 있으면
		// 나의 Model Matrix = 계산한 상대 행렬 * 부모의 Model Matrix
		// my model matrix is relative matrix * parent's model matrix
		ModelMatrix = relativeMatrix * ParentComponent->GetModelMatrix();

	}
	// 자식 컴포넌트에 부모의 Model Matrix 변경됨을 전파
	for(USceneComponent* child : ChildComponents)
	{
		child->UpdateModelMatrix();
	} 
}

//void USceneComponent::Render()
//{
//	FMatrix modelMat = GetModelMatrix();
//	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),TransformCBuffer, modelMat);
//	CEngine::gpCEngine->GetDeviceContext()->VSSetConstantBuffers(0,1,&TransformCBuffer);
//	CEngine::gpCEngine->GetDeviceContext()->Draw(36, 0);
//}