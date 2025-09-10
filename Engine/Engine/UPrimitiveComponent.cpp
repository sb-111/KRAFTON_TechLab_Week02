
#include "UPrimitiveComponent.h"
#include "CEngine.h"
UPrimitiveComponent::UPrimitiveComponent()
{
	//ClassPrivate = StaticClass();
	D3DUtil::CreateCBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),&ConstantBuffer,GetModelMatrix(),sizeof(FModelCBuffer));
}
void UPrimitiveComponent::UpdateConstantBuffer()
{
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),ConstantBuffer,GetModelMatrix());
}
void UPrimitiveComponent::Render(bool usePso)
{ 
	if(usePso)
	{
		pPSO->SetRenderState();
	}
	if(pMesh != nullptr)
	{
		CEngine::gpCEngine->GetDeviceContext()->VSSetConstantBuffers(MODEL_CBUFFER,1,&ConstantBuffer);
		pMesh->Draw();
	}
}

