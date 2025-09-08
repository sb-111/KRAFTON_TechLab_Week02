
#include "PSOResource.h"

namespace PSO
{
ID3D11DepthStencilState* SimpleDSS = nullptr;
ID3D11DepthStencilState* GizmoDSS = nullptr;

ID3D11RasterizerState* RasterizerState = nullptr;
ID3D11RasterizerState* GizmoRasterizerState = nullptr;
ID3D11RasterizerState* GridTerrainRasterizerState = nullptr;

ID3D11InputLayout* SimpleInputLayout= nullptr;

ID3D11VertexShader* SimpleVS= nullptr;
ID3D11VertexShader* GridTerrainVS = nullptr;

ID3D11PixelShader* SimplePS= nullptr;
ID3D11PixelShader* PickingPS= nullptr;
ID3D11PixelShader* GridTerrainPS= nullptr;

CPipelineStateObject* SimplePSO = nullptr;
CPipelineStateObject* PickingPSO= nullptr; 
CPipelineStateObject* GizmoPSO = nullptr;
CPipelineStateObject* GridTerrainPSO = nullptr;


void InitDSS()
{
	D3D11_DEPTH_STENCIL_DESC desc = {};
	desc.DepthEnable = true;
	desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
	desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	desc.StencilEnable = false;
	D3DUtil::CreateDepthStencilState(&SimpleDSS,desc);

	D3D11_DEPTH_STENCIL_DESC GizmoDesc = {};
	GizmoDesc.DepthEnable = true;
	GizmoDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
	GizmoDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	GizmoDesc.StencilEnable = false;
	D3DUtil::CreateDepthStencilState(&GizmoDSS, GizmoDesc); 
}
void InitRasterizerState()
{
	D3D11_RASTERIZER_DESC desc = {};
	desc.CullMode = D3D11_CULL_BACK;
	desc.FillMode = D3D11_FILL_SOLID;
	desc.FrontCounterClockwise = false;
	D3DUtil::CreateRasterizerState(&RasterizerState, desc);

	D3D11_RASTERIZER_DESC GizmoDesc = {};
 	GizmoDesc.FillMode              = D3D11_FILL_SOLID;
	GizmoDesc.CullMode              = D3D11_CULL_NONE;
	GizmoDesc.ScissorEnable         = TRUE;    
	//GizmoDesc.MultisampleEnable     = TRUE;     
	//GizmoDesc.AntialiasedLineEnable = TRUE;     
	D3DUtil::CreateRasterizerState(&GizmoRasterizerState, GizmoDesc);

	D3D11_RASTERIZER_DESC gridTerrainDesc = {};
	gridTerrainDesc.CullMode = D3D11_CULL_NONE;
	gridTerrainDesc.FillMode = D3D11_FILL_SOLID;
	gridTerrainDesc.FrontCounterClockwise = false;
	D3DUtil::CreateRasterizerState(&GridTerrainRasterizerState,gridTerrainDesc);
}
void InitShader()
{
	D3DUtil::CreateVSAndInputLayout(L"ShaderW0.hlsl",&SimpleVS,&SimpleInputLayout);
	D3DUtil::CreatePS(L"ShaderW0.hlsl",&SimplePS);
	D3DUtil::CreatePS(L"PickingPS.hlsl",&PickingPS);
	D3DUtil::CreateVSAndInputLayout(L"GridTerrainVS.hlsl",&GridTerrainVS,&SimpleInputLayout);
	D3DUtil::CreatePS(L"GridTerrainPS.hlsl",&GridTerrainPS);
}
void InitPSO()
{
	SimplePSO = new CPipelineStateObject();
	SimplePSO->RasterizerState = RasterizerState;
	SimplePSO->Inputlayout = SimpleInputLayout;
	SimplePSO->VS = SimpleVS;
	SimplePSO->PS = SimplePS;
	SimplePSO->DepthStencilState = SimpleDSS;

	PickingPSO = new CPipelineStateObject();
	PickingPSO->RasterizerState = RasterizerState;
	PickingPSO->Inputlayout = SimpleInputLayout;
	PickingPSO->VS = SimpleVS;
	PickingPSO->PS = PickingPS;
	PickingPSO->DepthStencilState = SimpleDSS;

	GizmoPSO = new CPipelineStateObject();
	GizmoPSO->RasterizerState = GizmoRasterizerState;
	GizmoPSO->Inputlayout = SimpleInputLayout;
	GizmoPSO->VS = SimpleVS;
	GizmoPSO->PS = SimplePS;
	GizmoPSO->DepthStencilState = GizmoDSS;

	GridTerrainPSO = new CPipelineStateObject();
	GridTerrainPSO->RasterizerState = GridTerrainRasterizerState;
	GridTerrainPSO->Inputlayout = SimpleInputLayout;
	GridTerrainPSO->VS = GridTerrainVS;
	GridTerrainPSO->PS = GridTerrainPS;
	GridTerrainPSO->DepthStencilState = SimpleDSS;
}

void InitPSOResource()
{
	InitDSS();
	InitRasterizerState();
	InitShader();
	InitPSO();
}
void ReleasePSOResource()
{
	SimpleDSS->Release();

	RasterizerState->Release();
	SimpleInputLayout->Release();
	SimpleVS->Release();

	SimplePS->Release();
	PickingPS->Release();
	GridTerrainPS->Release();


	delete SimplePSO;
	delete PickingPSO;
	delete GridTerrainPSO;

}
}
