#include "ResourcesManager.h"
 
#include <vector>
#include <wincodec.h>
#pragma comment(lib, "windowscodecs.lib")   

#include "CEngine.h"

//TODO: Sampler를 어떻게 설정할지 생각해보자, texture당 1개 sampler로 실수할수도있다
ResourcesManager* ResourcesManager::Ins = nullptr;

void ResourcesManager::Init()
{  
}

FTexture * ResourcesManager::GetTexture(const std::wstring path)
{
	auto it = CachedTextures.find(path);
	if(it != CachedTextures.end()) return &it->second;

	FTexture newTexture{};
	if(SUCCEEDED(LoadTextureWIC(path,newTexture)))
	{
		return &CachedTextures.find(path)->second;

	}
	return nullptr;
}

void ResourcesManager::BindVertexShader(UINT slot,const std::wstring & path)
{
	auto tex = GetTexture(path);

	if(tex && tex->SRV)
	{
		ID3D11ShaderResourceView* srv = tex->SRV; 


		CEngine::gpCEngine->GetDeviceContext()->VSSetShaderResources(slot,1,&srv);

		if(tex->Sampler)
		{
			ID3D11SamplerState* sampler = tex->Sampler;
			CEngine::gpCEngine->GetDeviceContext()->VSSetSamplers(slot,1,&sampler);
		}
	} 
} 

void ResourcesManager::BindPixelShader(UINT slot,const std::wstring & path)
{
	auto tex = GetTexture(path);

	if(tex && tex->SRV)
	{
		ID3D11ShaderResourceView* srv = tex->SRV;

		CEngine::gpCEngine->GetDeviceContext()->PSSetShaderResources(slot,1,&srv);

		if(tex->Sampler)
		{
			ID3D11SamplerState* sampler = tex->Sampler;
			CEngine::gpCEngine->GetDeviceContext()->PSSetSamplers(slot,1,&sampler);
		}
	}
}

HRESULT ResourcesManager::LoadTextureWIC(const std::wstring path, FTexture& outTexture)
{ 
	IWICImagingFactory* factory = nullptr; IWICBitmapDecoder* decoder = nullptr;
	IWICBitmapFrameDecode* frame = nullptr; IWICFormatConverter* converter = nullptr;
	HRESULT hr = CoCreateInstance(CLSID_WICImagingFactory,nullptr,CLSCTX_INPROC_SERVER,
		IID_PPV_ARGS(&factory));
	if(FAILED(hr)) return hr;
	hr = factory->CreateDecoderFromFilename(path.c_str(),nullptr,GENERIC_READ,WICDecodeMetadataCacheOnLoad,&decoder);
	if(SUCCEEDED(hr)) hr = decoder->GetFrame(0,&frame);
	if(SUCCEEDED(hr)) hr = factory->CreateFormatConverter(&converter);
	if(SUCCEEDED(hr)) hr = converter->Initialize(frame,GUID_WICPixelFormat32bppRGBA,
		WICBitmapDitherTypeNone,nullptr,0.0f,WICBitmapPaletteTypeCustom);
	UINT w = 0,h = 0; if(SUCCEEDED(hr)) {
		frame->GetSize(&w,&h);
	}
	std::vector<uint8_t> pixels; pixels.resize(w * h * 4);
	if(SUCCEEDED(hr)) hr = converter->CopyPixels(nullptr,w * 4,(UINT)pixels.size(),pixels.data());
	if(SUCCEEDED(hr))
	{
		D3D11_TEXTURE2D_DESC td{}; 
		td.Width = w; 
		td.Height = h; 
		td.MipLevels = 1; 
		td.ArraySize = 1;
		td.Format = DXGI_FORMAT_R8G8B8A8_UNORM; 
		td.SampleDesc.Count = 1;
		td.Usage = D3D11_USAGE_IMMUTABLE; 
		td.BindFlags = D3D11_BIND_SHADER_RESOURCE;
		D3D11_SUBRESOURCE_DATA srd{pixels.data(),(UINT)(w * 4),0};
		ID3D11Texture2D* tex = nullptr; 
		hr = CEngine::gpCEngine->GetDevice()->CreateTexture2D(&td,&srd,&tex);
		if(SUCCEEDED(hr))
		{
			D3D11_SHADER_RESOURCE_VIEW_DESC sd{};
			sd.Format = td.Format; sd.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
			sd.Texture2D.MipLevels = 1;
			hr = CEngine::gpCEngine->GetDevice()->CreateShaderResourceView(tex,&sd, &outTexture.SRV);
			tex->Release();
		}
	}
	CreateSampler(outTexture);

	CachedTextures.emplace(path,outTexture);

	if(converter) converter->Release();
	if(frame) frame->Release();
	if(decoder) decoder->Release();
	if(factory) factory->Release();
	return hr;
}

void ResourcesManager::CreateSampler(FTexture & texture) const
{ 
	D3D11_SAMPLER_DESC samplerDesc{};
	samplerDesc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
	samplerDesc.AddressU = D3D11_TEXTURE_ADDRESS_MIRROR;
	samplerDesc.AddressV = D3D11_TEXTURE_ADDRESS_MIRROR;
	samplerDesc.AddressW = D3D11_TEXTURE_ADDRESS_MIRROR;
 	samplerDesc.MinLOD = 0; 
	samplerDesc.MaxLOD = D3D11_FLOAT32_MAX;
	samplerDesc.ComparisonFunc = D3D11_COMPARISON_NEVER;

	ID3D11SamplerState* sampler;
	CEngine::gpCEngine->GetDevice()->CreateSamplerState(&samplerDesc, &sampler);

	texture.Sampler = sampler;
}
