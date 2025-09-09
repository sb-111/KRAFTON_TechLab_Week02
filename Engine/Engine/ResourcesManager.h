#pragma once

// D3D libraries
#pragma comment(lib, "user32")
#pragma comment(lib, "d3d11")
#pragma comment(lib, "d3dcompiler")	

// D3D headers
#include <d3d11.h>
#include <d3dcompiler.h>	

#include <string> 
#include "Typedef.h"


struct FTexture
{
	D3D11_TEXTURE2D_DESC Desc {};
	ID3D11Resource* Resource;
	ID3D11ShaderResourceView* SRV;
	ID3D11SamplerState* Sampler;
};

class ResourcesManager
{
public:
	void Init();

	FTexture* GetTexture(const std::wstring path);
	
	void BindVertexShader(UINT slot,const std::wstring& path);
	void BindPixelShader(UINT slot,const std::wstring& path);

	HRESULT LoadTextureWIC(const std::wstring path, FTexture& outTexture);

	void CreateSampler(FTexture& texture) const;

public:
	TMap<std::wstring,FTexture> CachedTextures; 
	  
public:
	static ResourcesManager* Ins;

};

