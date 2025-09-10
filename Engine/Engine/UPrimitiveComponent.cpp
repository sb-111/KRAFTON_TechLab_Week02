
#include "UPrimitiveComponent.h"
#include "CEngine.h"

void UPrimitiveComponent::Render(bool usePso)
{ 
	if(usePso)
	{
		pPSO->SetRenderState();
	}
	CEngine::gpCEngine->GetDeviceContext()->VSSetConstantBuffers(MODEL_CBUFFER,1,&ConstantBuffer);
	pMesh->Draw();
}

