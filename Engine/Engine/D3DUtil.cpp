#include "D3DUtil.h"
#include "CEngine.h"
#include "InputManager.h"
#include "MathUtil.h"

void D3DUtil::GetMouseTexBuffer(ID3D11Texture2D* stagingTex,ID3D11Texture2D* tex, uint32& data, uint32 pickX, uint32 pickY)
{
	//D3D11_BOX box = InputManager::Get().GetMouseBox();
	D3D11_BOX box = {};
	uint32 windowWidth = CEngine::gpCEngine->GetWindowWidth();
	uint32 windowHeight = CEngine::gpCEngine->GetWindowHeight();
	box.left = MathUtil::Clamp<uint32>(0, windowWidth-2, pickX);
	box.top = MathUtil::Clamp<uint32>(0,windowHeight-2,pickY);
	box.right = box.left + 1;
	box.bottom = box.top + 1;
	box.front = 0;
	box.back = 1;

	CEngine::gpCEngine->GetDeviceContext()->CopySubresourceRegion(stagingTex,0,0,0,0,tex,0,&box);

	D3D11_MAPPED_SUBRESOURCE mapped{};
	HRESULT hr = CEngine::gpCEngine->GetDeviceContext()->Map(stagingTex,0,D3D11_MAP_READ,0,&mapped);
	if(hr == DXGI_ERROR_DEVICE_REMOVED)
	{
		// 구체적인 원인을 HRESULT로 받아옴
		HRESULT reason = CEngine::gpCEngine->GetDevice()->GetDeviceRemovedReason();
		UE_LOG("GPU device was removed! Reason: 0x%08X",reason);
		//return;
	}
	// 행 pitch 고려: 1픽셀만 읽으므로 첫 DWORD
	uint32 picked = *(uint32*)mapped.pData;

	CEngine::gpCEngine->GetDeviceContext()->Unmap(stagingTex,0);

	data = picked;
}

void D3DUtil::CreateCBuffer(ID3D11Buffer** cBuffer,UINT size)
{
	D3D11_BUFFER_DESC constantbufferdesc = {};
	constantbufferdesc.ByteWidth = size + 0xf & 0xfffffff0; // ensure constant buffer size is multiple of 16 bytes(+가 먼저 계산됨)
	constantbufferdesc.Usage = D3D11_USAGE_DYNAMIC; // will be updated from CPU every frame
	constantbufferdesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
	constantbufferdesc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
	CEngine::gpCEngine->GetDevice()->CreateBuffer(&constantbufferdesc,nullptr,cBuffer);
}
void D3DUtil::CreateDepthStencilState(ID3D11DepthStencilState** dss, D3D11_DEPTH_STENCIL_DESC& desc)
{
	CEngine::gpCEngine->GetDevice()->CreateDepthStencilState(&desc,dss);
}

void D3DUtil::CreateRasterizerState(ID3D11RasterizerState** rasterizerState,D3D11_RASTERIZER_DESC& desc)
{
	CEngine::gpCEngine->GetDevice()->CreateRasterizerState(&desc,rasterizerState);
}
void D3DUtil::CreateVertexBuffer(const FVertex* vertices,ID3D11Buffer** vertexBuffer,UINT byteWidth)
{
	D3D11_BUFFER_DESC vertexbufferdesc = {};
	vertexbufferdesc.ByteWidth = byteWidth;
	vertexbufferdesc.Usage = D3D11_USAGE_IMMUTABLE; // will never be updated 
	vertexbufferdesc.BindFlags = D3D11_BIND_VERTEX_BUFFER;

	D3D11_SUBRESOURCE_DATA vertexbufferSRD = {vertices};

	CEngine::gpCEngine->GetDevice()->CreateBuffer(&vertexbufferdesc,&vertexbufferSRD,vertexBuffer);

}
void D3DUtil::CreateIndexBuffer(const UINT* indices,ID3D11Buffer** indexBuffer, UINT byteWidth)
{
	D3D11_BUFFER_DESC bufferDesc = {};
	bufferDesc.ByteWidth = byteWidth;
	bufferDesc.Usage = D3D11_USAGE_IMMUTABLE; // will never be updated 
	bufferDesc.BindFlags = D3D11_BIND_INDEX_BUFFER;

	D3D11_SUBRESOURCE_DATA bufferSRD = {indices};

	CEngine::gpCEngine->GetDevice()->CreateBuffer(&bufferDesc,&bufferSRD,indexBuffer);
}

void D3DUtil::CreateBlendState(ID3D11BlendState ** blendState,D3D11_BLEND_DESC& desc)
{
	CEngine::gpCEngine->GetDevice()->CreateBlendState(&desc,blendState);
}

void D3DUtil::CreateVSAndInputLayout(const wstring& filePath,ID3D11VertexShader** vs,ID3D11InputLayout** inputLayout)
{
	ID3DBlob* vsCSO;
	HRESULT hResult = D3DCompileFromFile(filePath.c_str(),nullptr,nullptr,"mainVS","vs_5_0",D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION,0,&vsCSO,nullptr);
	if(FAILED(hResult))
	{
		cout<<"CreateVSAndInputLayout Failed"<<endl;
		return;
	}
	CEngine::gpCEngine->GetDevice()->CreateVertexShader(vsCSO->GetBufferPointer(),vsCSO->GetBufferSize(),nullptr,vs);
	D3D11_INPUT_ELEMENT_DESC layout[] =
	{
		{"POSITION",0,DXGI_FORMAT_R32G32B32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
		{"COLOR",0,DXGI_FORMAT_R32G32B32A32_FLOAT,0,12,D3D11_INPUT_PER_VERTEX_DATA,0},
		/*{ "TEXCOORD", 0, DXGI_FORMAT_R32G32_FLOAT, 0, 28, D3D11_INPUT_PER_VERTEX_DATA, 0 }*/
	};
	CEngine::gpCEngine->GetDevice()->CreateInputLayout(layout,ARRAYSIZE(layout),
		vsCSO->GetBufferPointer(),vsCSO->GetBufferSize(),inputLayout);
	vsCSO->Release();
}
void D3DUtil::CreatePS(const wstring& filePath,ID3D11PixelShader** ps)
{
	ID3DBlob* psCSO;
	D3DCompileFromFile(filePath.c_str(),nullptr,nullptr,"mainPS","ps_5_0",D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION,0,&psCSO,nullptr);
	CEngine::gpCEngine->GetDevice()->CreatePixelShader(psCSO->GetBufferPointer(),psCSO->GetBufferSize(),nullptr,ps);
	psCSO->Release();
}