
#include "PSOResource.h"

namespace PSO
{
ID3D11DepthStencilState* SimpleDSS = nullptr;
ID3D11DepthStencilState* DepthGizmoDSS = nullptr;
ID3D11DepthStencilState* NoDepthGizmoDSS = nullptr;

ID3D11DepthStencilState* OutlinerMaskDSS = nullptr; 
ID3D11DepthStencilState* OutlinerDrawDSS = nullptr; 

ID3D11RasterizerState* RasterizerState = nullptr;
ID3D11RasterizerState* GizmoCullBackRSS =nullptr;
ID3D11RasterizerState* GizmoCullNoneRSS = nullptr;
ID3D11RasterizerState* GridTerrainRasterizerState = nullptr;
ID3D11RasterizerState* OutlinerDrawRSS = nullptr;
ID3D11RasterizerState* OutlinerMaskRSS = nullptr;

ID3D11InputLayout* SimpleInputLayout= nullptr;

ID3D11VertexShader* SimpleVS= nullptr;
ID3D11VertexShader* OutlinerVS= nullptr;
ID3D11VertexShader* GridTerrainVS = nullptr;

ID3D11PixelShader* SimplePS = nullptr;
ID3D11PixelShader* PickingPS = nullptr;
ID3D11PixelShader* GridTerrainPS = nullptr;
ID3D11PixelShader* GizmoColorPS = nullptr;
ID3D11PixelShader* OutlinerPS = nullptr;

CPipelineStateObject* SimplePSO = nullptr;
CPipelineStateObject* PickingPSO= nullptr; 
CPipelineStateObject* GizmoWorldAxisPSO = nullptr;
CPipelineStateObject* GizmoTransformPSO = nullptr;
CPipelineStateObject* GridTerrainPSO = nullptr;
CPipelineStateObject* OutlinerMaskPSO = nullptr; 
CPipelineStateObject* OutlinerDrawPSO = nullptr; 

ID3D11BlendState* GridTerrainBlendState = nullptr;

void InitDSS()
{
	D3D11_DEPTH_STENCIL_DESC desc = {};
	desc.DepthEnable = true;
	desc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
	desc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	desc.StencilEnable = false;
	D3DUtil::CreateDepthStencilState(&SimpleDSS,desc);

	D3D11_DEPTH_STENCIL_DESC depthGizmoDesc = {};
	depthGizmoDesc.DepthEnable = true;
	depthGizmoDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
	depthGizmoDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ALL;
	depthGizmoDesc.StencilEnable = false;
	D3DUtil::CreateDepthStencilState(&DepthGizmoDSS,depthGizmoDesc);

	D3D11_DEPTH_STENCIL_DESC noDepthGizmoDesc = {};
	noDepthGizmoDesc.DepthEnable = false;
	noDepthGizmoDesc.StencilEnable = false;
	D3DUtil::CreateDepthStencilState(&NoDepthGizmoDSS,noDepthGizmoDesc);

	D3D11_DEPTH_STENCIL_DESC outlinerMaskDesc = {};
	outlinerMaskDesc.DepthEnable = true;
	outlinerMaskDesc.DepthFunc = D3D11_COMPARISON_LESS_EQUAL;
	outlinerMaskDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;

	outlinerMaskDesc.StencilEnable = true;
	outlinerMaskDesc.StencilReadMask  = 0xFF;
	outlinerMaskDesc.StencilWriteMask = 0xFF;

	outlinerMaskDesc.FrontFace.StencilFailOp		= D3D11_STENCIL_OP_KEEP;	// 스텐실 테스트가 실패할 때 / 기존 스텐실 유지
	outlinerMaskDesc.FrontFace.StencilDepthFailOp	= D3D11_STENCIL_OP_KEEP;	// 스텐실 테스트 통과, 깊이 테스트 실패 / 기존 스텐실 유지
	outlinerMaskDesc.FrontFace.StencilPassOp		= D3D11_STENCIL_OP_REPLACE;	// 스텐실 테스트와 깊이 테스트가 둘 다 통과할 때 / 스텐실 + 1
	outlinerMaskDesc.FrontFace.StencilFunc			= D3D11_COMPARISON_ALWAYS;	

	outlinerMaskDesc.BackFace = outlinerMaskDesc.FrontFace;

	D3DUtil::CreateDepthStencilState(&OutlinerMaskDSS, outlinerMaskDesc);

	D3D11_DEPTH_STENCIL_DESC outlinerDrawDesc = {};
	outlinerDrawDesc.DepthEnable	= TRUE;
	outlinerDrawDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
	outlinerDrawDesc.DepthFunc		= D3D11_COMPARISON_LESS_EQUAL;

	outlinerDrawDesc.StencilEnable = TRUE;
	outlinerDrawDesc.StencilReadMask = 0xFF;
	outlinerDrawDesc.StencilWriteMask = 0x00;
	 
	outlinerDrawDesc.FrontFace.StencilFailOp      = D3D11_STENCIL_OP_KEEP;
	outlinerDrawDesc.FrontFace.StencilDepthFailOp = D3D11_STENCIL_OP_KEEP;
	outlinerDrawDesc.FrontFace.StencilPassOp      = D3D11_STENCIL_OP_KEEP;
	outlinerDrawDesc.FrontFace.StencilFunc        = D3D11_COMPARISON_NOT_EQUAL; // ref stencil이 아닌 곳에 그리기

	outlinerDrawDesc.BackFace = outlinerDrawDesc.FrontFace;
	D3DUtil::CreateDepthStencilState(&OutlinerDrawDSS,outlinerDrawDesc);
}
void InitRasterizerState()
{
	D3D11_RASTERIZER_DESC desc = {};
	desc.CullMode = D3D11_CULL_BACK;
	desc.FillMode = D3D11_FILL_SOLID;
	desc.FrontCounterClockwise = false;
	D3DUtil::CreateRasterizerState(&RasterizerState, desc);
	D3DUtil::CreateRasterizerState(&GizmoCullBackRSS, desc);
	D3DUtil::CreateRasterizerState(&OutlinerDrawRSS,desc);

	//D3D11_RASTERIZER_DESC descWire= {};
	//descWire.CullMode = D3D11_CULL_BACK;
	//descWire.FillMode = D3D11_FILL_WIREFRAME;

	D3D11_RASTERIZER_DESC cullNoneDesc = {};
	cullNoneDesc.FillMode              = D3D11_FILL_SOLID;
	cullNoneDesc.CullMode              = D3D11_CULL_NONE;
	cullNoneDesc.FrontCounterClockwise = false;
	D3DUtil::CreateRasterizerState(&GizmoCullNoneRSS,desc);

	D3D11_RASTERIZER_DESC gridTerrainDesc = {};
	gridTerrainDesc.CullMode = D3D11_CULL_NONE;
	gridTerrainDesc.FillMode = D3D11_FILL_SOLID;
	gridTerrainDesc.FrontCounterClockwise = false;
	D3DUtil::CreateRasterizerState(&GridTerrainRasterizerState,gridTerrainDesc);

	D3D11_RASTERIZER_DESC frontCullDesc = {};
	frontCullDesc.CullMode = D3D11_CULL_FRONT;
	frontCullDesc.FillMode = D3D11_FILL_SOLID;
	//D3DUtil::CreateRasterizerState(&OutlinerMaskRSS,desc);
	//D3DUtil::CreateRasterizerState(&OutlinerMaskRSS,frontCullDesc);

	D3D11_BLEND_DESC blendStateDescription = {};
	blendStateDescription.RenderTarget[0].BlendEnable           = TRUE;
	blendStateDescription.RenderTarget[0].SrcBlend              = D3D11_BLEND_SRC_ALPHA;
	blendStateDescription.RenderTarget[0].DestBlend             = D3D11_BLEND_INV_SRC_ALPHA;
	blendStateDescription.RenderTarget[0].BlendOp               = D3D11_BLEND_OP_ADD;
	blendStateDescription.RenderTarget[0].SrcBlendAlpha         = D3D11_BLEND_ONE;
	blendStateDescription.RenderTarget[0].DestBlendAlpha        = D3D11_BLEND_ZERO;
	blendStateDescription.RenderTarget[0].BlendOpAlpha          = D3D11_BLEND_OP_ADD;
	blendStateDescription.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
	D3DUtil::CreateBlendState(&GridTerrainBlendState,blendStateDescription);
}
void InitShader()
{
	D3DUtil::CreateVSAndInputLayout(L"ShaderW0.hlsl",&SimpleVS,&SimpleInputLayout);
	D3DUtil::CreatePS(L"ShaderW0.hlsl",&SimplePS);
	D3DUtil::CreatePS(L"PickingPS.hlsl",&PickingPS);
	D3DUtil::CreateVSAndInputLayout(L"GridTerrainVS.hlsl",&GridTerrainVS,&SimpleInputLayout);
	D3DUtil::CreatePS(L"GridTerrainPS.hlsl",&GridTerrainPS);
	D3DUtil::CreatePS(L"GizmoColorPS.hlsl",&GizmoColorPS);
	D3DUtil::CreateVSAndInputLayout(L"OutlinerVS.hlsl",&OutlinerVS,&SimpleInputLayout);
	D3DUtil::CreatePS(L"OutlinerPS.hlsl",&OutlinerPS);
}
void InitPSO()
{
	SimplePSO = new CPipelineStateObject();
	SimplePSO->RasterizerState = RasterizerState;
	SimplePSO->Inputlayout = SimpleInputLayout;
	SimplePSO->VS = SimpleVS;
	SimplePSO->PS = SimplePS;
	SimplePSO->DepthStencilState = SimpleDSS;
	SimplePSO->StencilRef = 1;

	PickingPSO = new CPipelineStateObject();
	PickingPSO->RasterizerState = RasterizerState;
	PickingPSO->Inputlayout = SimpleInputLayout;
	PickingPSO->VS = SimpleVS;
	PickingPSO->PS = PickingPS;
	PickingPSO->DepthStencilState = SimpleDSS;

	GizmoWorldAxisPSO = new CPipelineStateObject();
	GizmoWorldAxisPSO->RasterizerState = GizmoCullNoneRSS;
	GizmoWorldAxisPSO->Topology = D3D11_PRIMITIVE_TOPOLOGY_LINELIST;
	GizmoWorldAxisPSO->Inputlayout = SimpleInputLayout;
	GizmoWorldAxisPSO->VS = SimpleVS;
	GizmoWorldAxisPSO->PS = SimplePS;
	GizmoWorldAxisPSO->DepthStencilState = DepthGizmoDSS;

	GizmoTransformPSO = new CPipelineStateObject();
	GizmoTransformPSO->RasterizerState = GizmoCullBackRSS;
	GizmoTransformPSO->Inputlayout = SimpleInputLayout;
	GizmoTransformPSO->VS = SimpleVS;
	GizmoTransformPSO->PS = GizmoColorPS;
	GizmoTransformPSO->DepthStencilState = DepthGizmoDSS;

	GridTerrainPSO = new CPipelineStateObject();
	GridTerrainPSO->RasterizerState = GridTerrainRasterizerState;
	GridTerrainPSO->Inputlayout = SimpleInputLayout;
	GridTerrainPSO->VS = GridTerrainVS;
	GridTerrainPSO->PS = GridTerrainPS;
	GridTerrainPSO->DepthStencilState = SimpleDSS;
	GridTerrainPSO->BlendState = GridTerrainBlendState;
	 
	OutlinerMaskPSO = new CPipelineStateObject();
	OutlinerMaskPSO->Inputlayout = SimpleInputLayout;
	OutlinerMaskPSO->RasterizerState = RasterizerState;
	OutlinerMaskPSO->VS = SimpleVS;
	OutlinerMaskPSO->PS = OutlinerPS;
	OutlinerMaskPSO->DepthStencilState = OutlinerMaskDSS;
	OutlinerMaskPSO->StencilRef = 1;


	OutlinerDrawPSO = new CPipelineStateObject();
	OutlinerDrawPSO->Inputlayout = SimpleInputLayout;
	OutlinerDrawPSO->RasterizerState = OutlinerDrawRSS;
	OutlinerDrawPSO->VS = OutlinerVS;
	OutlinerDrawPSO->PS = OutlinerPS;
	OutlinerDrawPSO->DepthStencilState = OutlinerDrawDSS;   
	OutlinerDrawPSO->StencilRef = 1;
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
	OutlinerPS->Release();

	GridTerrainBlendState->Release();

	delete SimplePSO;
	delete PickingPSO;
	delete GridTerrainPSO;

}
}
