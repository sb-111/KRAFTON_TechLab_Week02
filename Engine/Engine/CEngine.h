#pragma once

#include <d3d11.h>
#include <windows.h>

#include "CScene.h"
#include "FVertex.h"

#include "FConstant.h"
#include "CSceneManager.h"
#include "PSOResource.h"

#include "CUIManager.h"
#include "UCameraComponent.h"
#include "CSelectableGizmo.h"



#define PICKING_CBUFFER 2
#define COMMON_CBUFFER 1
#define MODEL_CBUFFER 0
#define GIZMOCOLOR_CBUFFER 3


enum class ETransformGizmo
{
	Translate,
	Rotation,
	Scale,
	Count,
};
class CEngine
{
public:
	CEngine();
	~CEngine();

	bool Init(HINSTANCE hInstance,HINSTANCE hPrevInstance,LPSTR lpCmdLine,int nShowCmd);
	bool Run();

	LRESULT MsgProc(HWND hWnd,UINT message,WPARAM wParam,LPARAM lParam);


	ID3D11Device* GetDevice() const
	{
		return Device;
	}
	ID3D11DeviceContext* GetDeviceContext() const
	{
		return DeviceContext;
	}
	ID3D11Buffer* GetPickingCBuffer() const
	{
		return PickingCBuffer;
	}
	UINT GetPickID() const
	{
		return PickID;
	}
	UPrimitiveComponent* GetPickedPrimitive() const
	{
		return PickedPrimitive;
	} 
	//void AddLog(const char* fmt, ...)
	uint32 GetWindowWidth()
	{
		return WindowWidth;
	}
	uint32 GetWindowHeight()
	{
		return WindowHeight;
	}
private:

	bool InitWindow(HINSTANCE hInstance,HINSTANCE hPrevInstance,LPSTR lpCmdLine,int nShowCmd);
	bool InitD3D();
	bool InitImGui();

	void Load();
	void Update(float deltaTime);
	void Render();
	void RenderGizmos(bool isMousePickingDraw = false);

	 
	void Release();

	void CreateDeviceAndSwapChain(HWND hWindow);
	void CreateFrameBuffer();

	//Picking
	void CreatePickTargets();
	void CreatePickDepth();
	void InitScreenSize();
	void ChangeScreenSize(int screenWidth,int screenHeight);
	FVector GetTranslatePlaneMousePos(int viewportMouseX,int viewportMouseY,USceneComponent* obj); 
	FVector GetRotationPlaneMousePos(int viewportMouseX,int viewportMouseY,USceneComponent* obj);

	
private:
	D3D11_VIEWPORT ViewportInfo;
	FLOAT ClearColor[4] = {0x39 / 255.0, 0x2f / 255.0, 0x31 / 255.0,1.0f};
	float PickingClearColor[4] = {0,0,0,0};
	D3D11_VIEWPORT AxisViewportInfo;
	D3D11_VIEWPORT FourViewportInfo[4];
	
	HWND HWnd;
	CScene* PCurrentScene;

	ID3D11Device* Device = nullptr;
	ID3D11DeviceContext* DeviceContext = nullptr;
	IDXGISwapChain* SwapChain = nullptr;
	ID3D11Texture2D* FrameBuffer = nullptr;
	ID3D11RenderTargetView* FrameBufferRTV = nullptr;
	ID3D11Texture2D* DepthStencilTex = nullptr;
	ID3D11DepthStencilView* DepthStencilView = nullptr; 
	
	ID3D11Buffer* CommonCBuffer = nullptr;
	ID3D11Buffer* ModelCBuffer = nullptr;
	ID3D11Buffer* GridCBuffer = nullptr;

	//테스트용 임시
	ID3D11Buffer* CubeVertexBuffer = nullptr;
	ID3D11Buffer* QuadVertexBuffer = nullptr;
	ID3D11Buffer* AxisVertexBuffer = nullptr;
	ID3D11Buffer* TranslateVertexBuffer = nullptr;

	//Picking Test 
	ID3D11Texture2D* PickingTex = nullptr;
	ID3D11Texture2D* PickDepthTex= nullptr;
	ID3D11Texture2D* PickingStagingTex= nullptr;

	ID3D11RenderTargetView* PickingRTV= nullptr;
	ID3D11ShaderResourceView* PickingSRV= nullptr;
	ID3D11DepthStencilView* PickingDSV= nullptr;

	ID3D11Buffer* PickingCBuffer = nullptr;
	uint32 PickID = 0;
	UPrimitiveComponent* PickedPrimitive = nullptr;
	uint32 PickedPrimitiveID = 0;

	bool bShouldResize = false;
	uint32 WindowWidth = 1400;
	uint32 WindowHeight = 1000;
	float ViewportLeftTopX = 400;
	float ViewportLeftTopY = 0;
	float ViewportLeftMarginRatio;
	float ViewportWidthRatio;
	float ViewportTopMarginRatio;
	float ViewportHeightRatio;

public:
	static CEngine* gpCEngine;
	UCameraComponent CameraComponent;
	bool bFourView;
	ETransformGizmo TransformGizmoMode = ETransformGizmo::Translate;
	CSelectableGizmo* SelectedGizmo;
	bool bGizmoDraging = false;
	FVector DragStartScreenPos;
	CGizmo* WorldAxisGizmo = nullptr;
	CSelectableGizmo* TranslateGizmoX= nullptr;
	CSelectableGizmo* TranslateGizmoY= nullptr;
	CSelectableGizmo* TranslateGizmoZ= nullptr;
	CSelectableGizmo* RotationGizmoX= nullptr;
	CSelectableGizmo* RotationGizmoY= nullptr;
	CSelectableGizmo* RotationGizmoZ= nullptr;
	CSelectableGizmo* ScaleGizmoX= nullptr;
	CSelectableGizmo* ScaleGizmoY= nullptr;
	CSelectableGizmo* ScaleGizmoZ= nullptr;;

private:
};

