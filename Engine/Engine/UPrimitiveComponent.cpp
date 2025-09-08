
#include "UPrimitiveComponent.h"
#include "CEngine.h"

void UPrimitiveComponent::Render()
{
	CEngine::gpCEngine->GetDeviceContext()->VSSetConstantBuffers(0,1,&ConstantBuffer);
	pMesh->Draw();
}