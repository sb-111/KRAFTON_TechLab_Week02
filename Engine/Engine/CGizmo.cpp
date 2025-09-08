#include "CGizmo.h"
#include "CEngine.h"

CGizmo::CGizmo(CMesh* pmesh)
{
	pMesh = pmesh;
	D3DUtil::CreateCBuffer(&ModelCBuffer,sizeof(FModelCBuffer));
}
void CGizmo::Render()
{
	FMatrix modelMat = FMatrix::MakeModelMatrix(Position,Rotation,Scale);
	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),ModelCBuffer,modelMat);
	CEngine::gpCEngine->GetDeviceContext()->VSSetConstantBuffers(0,1,&ModelCBuffer);
	pMesh->Draw();
}
