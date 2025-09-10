#define UE_LOG(fmt, ...) ConsoleWindow::GetInstance().AddLog(fmt, ##__VA_ARGS__)

#include "CEngine.h"
#include "ConsoleWindow.h"

#include <windows.h>

// D3D libraries
#pragma comment(lib, "user32")
#pragma comment(lib, "d3d11")
#pragma comment(lib, "d3dcompiler")	

// D3D headers 
#include <d3d11.h>
#include <d3dcompiler.h>	

#include "FVertex.h"
#include "FVector.h"

//input
#include "InputManager.h"

//Editer Redner
#include "GeometryVertexBufferManager.h" 
#include "FRay.h"

#include "ResourcesManager.h"

extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hwnd,UINT msg,WPARAM wParam,LPARAM lParam);
CEngine* CEngine::gpCEngine = nullptr;

const FVector eyeTop    = {0,10,0};  // XZ 보기
const FVector atTop		= {0,-1,0};
const FVector upTop     = {0,0,1};

const FVector eyeFront  = {0,0,-10}; // XY 보기
const FVector atFront	= {0,0,1};
const FVector upFront   = {0,1,0};

const FVector eyeRight  = {10,0,0};  // YZ 보기
const FVector atRight	= {-1,0,0};
const FVector upRight	= {0,1,0};

const float gizmoSize = 120.0f;
const float gizmoMargin = 12.0f;

#pragma region MainLoop
void CEngine::Load()
{
	D3DUtil::CreateCBuffer(&CommonCBuffer,sizeof(FCommonConstantBuffer));
	D3DUtil::CreateCBuffer(&ModelCBuffer,sizeof(FCommonConstantBuffer));
	D3DUtil::CreateCBuffer(&GridCBuffer,sizeof(FGridConstBuffer));
	D3DUtil::CreateCBuffer(&PickingCBuffer,sizeof(FObjectPicking));
	PSO::InitPSOResource();
	
	GeometryVertexBufferManager::Ins->LoadMeshes();	
	ResourcesManager::Ins->Init();
	ResourcesManager::Ins->GetTexture(L".\\grid1.png");
	ResourcesManager::Ins->GetTexture(L".\\noise.png");

	GeometryVertexBufferManager::Ins->LoadMeshes();
	
	WorldAxisGizmo = new CGizmo(GeometryVertexBufferManager::Ins->GetMesh(GeometryVertexBufferManager::AxisGizmoMeshID),PSO::GizmoWorldAxisPSO);
	TranslateGizmoX = new CSelectableGizmo(GeometryVertexBufferManager::Ins->GetMesh(GeometryVertexBufferManager::ArrowGizmoMeshID),PSO::GizmoTransformPSO, EAxis::X);
	TranslateGizmoY = new CSelectableGizmo(GeometryVertexBufferManager::Ins->GetMesh(GeometryVertexBufferManager::ArrowGizmoMeshID),PSO::GizmoTransformPSO, EAxis::Y);
	TranslateGizmoZ = new CSelectableGizmo(GeometryVertexBufferManager::Ins->GetMesh(GeometryVertexBufferManager::ArrowGizmoMeshID),PSO::GizmoTransformPSO, EAxis::Z);
	RotationGizmoX = new CSelectableGizmo(GeometryVertexBufferManager::Ins->GetMesh(GeometryVertexBufferManager::RotationGizmoMeshID),PSO::GizmoTransformPSO, EAxis::X);
	RotationGizmoY = new CSelectableGizmo(GeometryVertexBufferManager::Ins->GetMesh(GeometryVertexBufferManager::RotationGizmoMeshID),PSO::GizmoTransformPSO, EAxis::Y);
	RotationGizmoZ = new CSelectableGizmo(GeometryVertexBufferManager::Ins->GetMesh(GeometryVertexBufferManager::RotationGizmoMeshID),PSO::GizmoTransformPSO, EAxis::Z);
	ScaleGizmoX = new CSelectableGizmo(GeometryVertexBufferManager::Ins->GetMesh(GeometryVertexBufferManager::ScaleGizmoMeshID),PSO::GizmoTransformPSO,EAxis::X);
	ScaleGizmoY = new CSelectableGizmo(GeometryVertexBufferManager::Ins->GetMesh(GeometryVertexBufferManager::ScaleGizmoMeshID),PSO::GizmoTransformPSO, EAxis::Y);
	ScaleGizmoZ = new CSelectableGizmo(GeometryVertexBufferManager::Ins->GetMesh(GeometryVertexBufferManager::ScaleGizmoMeshID),PSO::GizmoTransformPSO, EAxis::Z);
	
	CSceneManager::Ins->Init();
	CSceneManager::Ins->LoadScene(CSceneManager::Ins->GetCurSceneName()); //가장 마지막
}

void CEngine::Render()
{
	DeviceContext->ClearRenderTargetView(FrameBufferRTV,ClearColor);
	DeviceContext->ClearDepthStencilView(DepthStencilView,D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f,0);
	DeviceContext->OMSetRenderTargets(1,&FrameBufferRTV,DepthStencilView);
	DeviceContext->RSSetViewports(1,&ViewportInfo); 

	if(!bFourView)
	{
		FCommonConstantBuffer commonCBuffer = CameraComponent.GetCommonCBuffer();
		D3DUtil::CBufferUpdate(DeviceContext,CommonCBuffer,commonCBuffer);
		DeviceContext->VSSetConstantBuffers(PICKING_CBUFFER,1,&PickingCBuffer);
		DeviceContext->PSSetConstantBuffers(PICKING_CBUFFER,1,&PickingCBuffer);
		DeviceContext->VSSetConstantBuffers(COMMON_CBUFFER,1,&CommonCBuffer);

		int mouseX = InputManager::Get().GetX(); // 클라이언트 크기 기준
		int mouseY = InputManager::Get().GetY();

		D3D11_VIEWPORT vp = ViewportInfo;
		// 뷰포트 내부 클릭인지 확인
		if(mouseX >= vp.TopLeftX && mouseX < vp.TopLeftX + vp.Width
			&& mouseY >= vp.TopLeftY && mouseY < vp.TopLeftY + vp.Height)
		{
			//상태 백업
			ID3D11RenderTargetView* oldRTV = nullptr;
			ID3D11DepthStencilView* oldDSV = nullptr;
			DeviceContext->OMGetRenderTargets(1,&oldRTV,&oldDSV);
		
			DeviceContext->OMSetRenderTargets(1,&PickingRTV,PickingDSV);
			DeviceContext->ClearRenderTargetView(PickingRTV,PickingClearColor);
			DeviceContext->ClearDepthStencilView(PickingDSV,D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL,1.0f,0);

			DeviceContext->RSSetViewports(1,&vp);

			CSceneManager::Ins->GetScene().RenderScenePSO(PSO::PickingPSO);
			RenderGizmos(true);

			D3DUtil::GetMouseTexBuffer(PickingStagingTex,PickingTex,PickID,(uint32)mouseX,(uint32)mouseY);
			// 6) 상태 복원
			DeviceContext->OMSetRenderTargets(1,&oldRTV,oldDSV);
			oldRTV->Release();
			oldDSV->Release();
		}

		// 아웃 라이너 먼저 stencil 그리기 
		CSceneManager::Ins->GetScene().RenderScenePSO(PSO::OutlinerMaskPSO);
		//씬 오브젝트 그리기
		CSceneManager::Ins->GetScene().RenderScene(); 
		ResourcesManager::Ins->BindPixelShader(0, L".\\grid1.png");
		CSceneManager::Ins->GetScene().RenderScenePickedOutliner(PSO::OutlinerDrawPSO);

		// 격자 평면(Grid Terrain) 후에 기즈모로 통합되서 보류
		UINT stride = sizeof(FVertex);
		UINT offset = 0;
		PSO::GridTerrainPSO->SetRenderState();
		ID3D11Buffer* girdTerrainVertexBuffer = GeometryVertexBufferManager::Ins->GetMesh(GeometryVertexBufferManager::PlaneMeshID)->VertexBuffer;
		DeviceContext->IASetVertexBuffers(0,1,&girdTerrainVertexBuffer,&stride,&offset);
		FMatrix modelMat = FMatrix::MakeScaleMatrix(20.0f) * FMatrix::MakeTranslationMatrix(FVector4(CameraComponent.GetPosition().X,0.0f, CameraComponent.GetPosition().Z,1.0f));
		DeviceContext->VSSetConstantBuffers(0,1,&ModelCBuffer);
		D3DUtil::CBufferUpdate(DeviceContext,ModelCBuffer,modelMat);
		FGridConstBuffer gridBuffer;
		gridBuffer.CamPos = FVector4(CameraComponent.GetPosition(),1.0f);
		D3DUtil::CBufferUpdate(DeviceContext,GridCBuffer, gridBuffer); 
		DeviceContext->PSSetConstantBuffers(0,1,&GridCBuffer); 
		ResourcesManager::Ins->BindPixelShader(0, L".\\grid1.png"); 
		DeviceContext->Draw(6,0);

		RenderGizmos(false);
	}
	else
	{
		FVector eye = CameraComponent.GetPosition();
		FVector at = CameraComponent.GetFront();
		FVector up = CameraComponent.GetUp();

		FCommonConstantBuffer commonCBufferData;

		float fovY = CameraComponent.GetFOV() * PI / 180.f;
		float D = (eye.Length() - CameraComponent.GetNear());
		float halfH = D * tanf(fovY * 0.5f); //월드상 카메라 높이 길이
		float halfW = halfH * (FourViewportInfo[0].Width / FourViewportInfo[0].Height);
		FMatrix orthoMat = CameraComponent.GetOrthoMatrix(halfW,halfW,halfH,halfH);
		for(int i = 0; i < 4; i++)
		{
			if(i < 3)
			{
				switch(i)
				{
				case 0: //front
				commonCBufferData.View = FMatrix::MakeLookAt(eyeFront,atFront,upFront);
				break;
				case 1: //top
				commonCBufferData.View = FMatrix::MakeLookAt(eyeTop,atTop,upTop);
				break;
				case 2: //right
				commonCBufferData.View = FMatrix::MakeLookAt(eyeRight,atRight,upRight);
				break;
				}
				commonCBufferData.Perspective = orthoMat;

			} else
			{
				commonCBufferData = CameraComponent.GetCommonCBuffer();
			}

			D3DUtil::CBufferUpdate(DeviceContext,CommonCBuffer,commonCBufferData);
			DeviceContext->VSSetConstantBuffers(COMMON_CBUFFER,1,&CommonCBuffer);
			DeviceContext->RSSetViewports(1,&FourViewportInfo[i]);
			CSceneManager::Ins->GetScene().RenderScene();
		}
	}
}

void CEngine::RenderGizmos(bool isMousePickingDraw)
{ 
	if(isMousePickingDraw)
	{
		DeviceContext->ClearDepthStencilView(PickingDSV,D3D11_CLEAR_DEPTH,1.0f,0);
	} else
	{
		DeviceContext->ClearDepthStencilView(DepthStencilView,D3D11_CLEAR_DEPTH,1.0f,0);
	}

	if(PickedPrimitive!= nullptr)
	{
		switch(TransformGizmoMode)
		{
		case ETransformGizmo::Translate:
		TranslateGizmoX->SetTranslationGizmo(PickedPrimitive);
		TranslateGizmoY->SetTranslationGizmo(PickedPrimitive);
		TranslateGizmoZ->SetTranslationGizmo(PickedPrimitive);

		if(isMousePickingDraw)
		{
			TranslateGizmoX->RenderPSO(PSO::PickingPSO);
			TranslateGizmoY->RenderPSO(PSO::PickingPSO);
			TranslateGizmoZ->RenderPSO(PSO::PickingPSO);
		} else
		{
			TranslateGizmoX->Render();
			TranslateGizmoY->Render();
			TranslateGizmoZ->Render();
		}
		break;

		case ETransformGizmo::Rotation:
		RotationGizmoX->SetRotationGizmo(PickedPrimitive);
		RotationGizmoY->SetRotationGizmo(PickedPrimitive);
		RotationGizmoZ->SetRotationGizmo(PickedPrimitive);

		if(isMousePickingDraw)
		{
			RotationGizmoX->RenderPSO(PSO::PickingPSO);
			RotationGizmoY->RenderPSO(PSO::PickingPSO);
			RotationGizmoZ->RenderPSO(PSO::PickingPSO);
		} else
		{
			RotationGizmoX->Render();
			RotationGizmoY->Render();
			RotationGizmoZ->Render();
		}
		break;

		case ETransformGizmo::Scale:
		ScaleGizmoX->SetScaleGizmo(PickedPrimitive);
			ScaleGizmoY->SetScaleGizmo(PickedPrimitive);
			ScaleGizmoZ->SetScaleGizmo(PickedPrimitive);

			if(isMousePickingDraw)
			{
				ScaleGizmoX->RenderPSO(PSO::PickingPSO);
				ScaleGizmoY->RenderPSO(PSO::PickingPSO);
				ScaleGizmoZ->RenderPSO(PSO::PickingPSO);
			} else
			{
				ScaleGizmoX->Render();
				ScaleGizmoY->Render();
				ScaleGizmoZ->Render();
			}
		break;

		case ETransformGizmo::Count:
		break;

		default:
		break;
		}
		
		 

	} 

	if(isMousePickingDraw == false)
	{
		//월드 축
		DeviceContext->RSSetViewports(1,&AxisViewportInfo);
		FCommonConstantBuffer commonCBufferData;
		{
			// camera->world 회전(R), world->view 회전은 R^T
			FMatrix rot = FMatrix::MakeLookAtWithoutTranslation(CameraComponent.GetFront(),CameraComponent.GetUp());
			const float d = 50.0f;
			FMatrix Tview = FMatrix::MakeTranslationMatrix(FVector4(0.0f,0.0f,+d,0.0f));

			commonCBufferData.View = rot * Tview;
			commonCBufferData.Perspective = CameraComponent.GetPerspectiveMat();
			WorldAxisGizmo->SetScale(FVector(4,4,4));
			D3DUtil::CBufferUpdate(DeviceContext,CommonCBuffer,commonCBufferData);
			WorldAxisGizmo->Render();

		}
	} 
} 

bool CEngine::Run()
{
	//UE_LOG("hi");
	bool bIsExit = false;
	Load();
	// Main Loop 
	while(bIsExit == false)
	{ 
		MSG msg;

		//�޽��� ť���� msg�� �������� ť���� ������ 
		while(PeekMessageW(&msg,NULL,0,0,PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);

			if(msg.message == WM_QUIT)
			{
				bIsExit = true;
				break;
			}
		}

		Update(ImGui::GetIO().DeltaTime); // Update
		Render(); // Render
		CUIManager::Ins->DrawGUI();
		InputManager::Get().EndFrame();

		SwapChain->Present(1,0); // ȭ�� ǥ��
	}

	return true;
}
#pragma endregion

#pragma region MousePicking

void CEngine::CreatePickTargets()
{
	if(PickingTex)
	{
		PickingTex->Release();
	}
	if(PickingStagingTex)
	{
		PickingStagingTex->Release();
	}
	if(PickingRTV)
	{
		PickingRTV->Release();
	}
	if(PickingSRV)
	{
		PickingSRV->Release();
	}
	//write용 texture
	D3D11_TEXTURE2D_DESC td{};
	td.Width = WindowWidth;
	td.Height = WindowHeight;
	td.MipLevels = 1;
	td.ArraySize = 1;
	td.Format = DXGI_FORMAT_R32_UINT;
	td.SampleDesc.Count = 1; // MUST OFF MSAA
	td.Usage = D3D11_USAGE_DEFAULT;
	td.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
	Device->CreateTexture2D(&td,nullptr,&PickingTex);

	// read용 texture 
	td.BindFlags = 0;
	td.Usage = D3D11_USAGE_STAGING;
	td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
	Device->CreateTexture2D(&td,nullptr,&PickingStagingTex);

	// RTV
	D3D11_RENDER_TARGET_VIEW_DESC rtvDesc{};
	rtvDesc.Format = td.Format; 
	rtvDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
	Device->CreateRenderTargetView(PickingTex,&rtvDesc,&PickingRTV);

	// SRV
	D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc{};
	srvDesc.Format = td.Format;
	srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	srvDesc.Texture2D.MipLevels = 1;
	Device->CreateShaderResourceView(PickingTex,&srvDesc,&PickingSRV);

}

void CEngine::CreatePickDepth()
{
	if(PickDepthTex)
	{
		PickDepthTex->Release();
	}
	if(PickingDSV)
	{
		PickingDSV->Release();
	}
	D3D11_TEXTURE2D_DESC td{};
	td.Width = (UINT)WindowWidth;
	td.Height = (UINT)WindowHeight;
	td.MipLevels = 1;
	td.ArraySize = 1;
	td.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	td.SampleDesc.Count = 1;
	td.Usage = D3D11_USAGE_DEFAULT;
	td.BindFlags = D3D11_BIND_DEPTH_STENCIL;

	Device->CreateTexture2D(&td,nullptr,&PickDepthTex);

	D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc{};
	dsvDesc.Format = td.Format;
	dsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
	Device->CreateDepthStencilView(PickDepthTex ,&dsvDesc,&PickingDSV);
}


#pragma endregion
#pragma region WindowMessage
void CEngine::ChangeScreenSize(int screenWidth, int screenHeight)
{
	WindowWidth = screenWidth;
	WindowHeight = screenHeight;
	// ImGui는 자체적으로 디바이스 객체들(RTV 포함) 리소스 먼저 해제해야함
	ImGui_ImplDX11_InvalidateDeviceObjects();

	DeviceContext->OMSetRenderTargets(0,nullptr,nullptr);

	// 1. release references to swap chain's buffers : RTV, DSV
	ULONG refCount;
	refCount = DepthStencilTex->Release();
	DepthStencilTex = nullptr;
	if(refCount>0)
	{
		UE_LOG("DepthStencilTex exists!");
	}
	ULONG r1=  FrameBufferRTV->Release();
	//refCount = FrameBufferRTV->Release();
	FrameBufferRTV = nullptr;
	if(r1>0)
	{
		UE_LOG("FrameBufferRTV exists!: %d",r1);
	}
	ULONG r2 = DepthStencilView->Release();
	//refCount = DepthStencilView->Release();
	DepthStencilView = nullptr;
	if(r2>0)
	{
		UE_LOG("DepthStencilView exists!: %d",r2);
	}
	// 2. automatically choose the width and height to match the client rect for HWND
	HRESULT hr;
	hr = SwapChain->ResizeBuffers(0,screenWidth,screenHeight,DXGI_FORMAT_UNKNOWN,0); // width, height 변경
	if(hr != S_OK)
	{
		UE_LOG("Failed resizing Swapchain's buffer!");
	}

	// 3. Get resized buffer from swapchain 
	ID3D11Texture2D* backBuffer = nullptr;
	hr = SwapChain->GetBuffer(0,__uuidof(ID3D11Texture2D),(void**)&backBuffer);
	if(hr != S_OK)
	{
		UE_LOG("Failed getting Swapchain's buffer!");
	}

	// 4. Create RTV using frame buffer(back buffer)
	D3D11_RENDER_TARGET_VIEW_DESC framebufferRTVdesc = {};
	framebufferRTVdesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM_SRGB;
	framebufferRTVdesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
	hr= Device->CreateRenderTargetView(backBuffer,&framebufferRTVdesc,&FrameBufferRTV);
	backBuffer->Release(); // RTV를 위해 얻어온 백버퍼 해제
	if(hr != S_OK)
	{
		UE_LOG("Failed creating RTV");
	}

	// 5. Create DepthStencilTexture
	D3D11_TEXTURE2D_DESC depthDesc = {};
	depthDesc.Width = screenWidth; // 변경된 창크기에 맞춤
	depthDesc.Height = screenHeight;
	depthDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	depthDesc.Usage = D3D11_USAGE_DEFAULT;
	depthDesc.BindFlags = D3D11_BIND_DEPTH_STENCIL;
	depthDesc.MipLevels = 1;
	depthDesc.ArraySize = 1;
	depthDesc.SampleDesc.Count = 1;
	depthDesc.SampleDesc.Quality = 0;
	hr = Device->CreateTexture2D(&depthDesc,nullptr,&DepthStencilTex);
	if(hr != S_OK)
	{
		UE_LOG("Failed creating DepthStencilTexture");
	}
	// 6. Create DepthStencilView
	D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc ={};
	depthStencilViewDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
	depthStencilViewDesc.Texture2D.MipSlice = 0;
	hr = Device->CreateDepthStencilView(DepthStencilTex,&depthStencilViewDesc,&DepthStencilView);
	if(hr != S_OK)
	{
		UE_LOG("Failed creating DepthStencilView");
	}
	// 7. Set RenderTarget using RTV, DSV
	DeviceContext->OMSetRenderTargets(1,&FrameBufferRTV,DepthStencilView);

	// 피킹용 리소스 윈도우 사이즈에 맞게 재조정
	CreatePickTargets();

	CreatePickDepth();


	ImGui_ImplDX11_CreateDeviceObjects();

	// 뷰포트 크기 재조정 후 카메라에 적용
	const float newViewportTopLeftX = screenWidth * ViewportLeftMarginRatio;
	const float newViewportTopLeftY = screenHeight * ViewportTopMarginRatio;
	const float W = screenWidth * ViewportWidthRatio;
	const float H = screenHeight * ViewportHeightRatio;

	ViewportInfo.TopLeftX = newViewportTopLeftX;
	ViewportInfo.TopLeftY = newViewportTopLeftY;
	ViewportInfo.Width = W;
	ViewportInfo.Height = H;
	ViewportInfo.MinDepth = 0;
	ViewportInfo.MaxDepth = 1;
	
	FourViewportInfo[0] = {newViewportTopLeftX,newViewportTopLeftY,W / 2.0f,H / 2.0f,0.0f,1.0f};
	FourViewportInfo[1] = {newViewportTopLeftX + W / 2.0f,newViewportTopLeftY,W / 2.0f,H / 2.0f,0.0f,1.0f};
	FourViewportInfo[2] = {newViewportTopLeftX,newViewportTopLeftY + H / 2.0f,W / 2.0f,H / 2.0f,0.0f,1.0f};
	FourViewportInfo[3] = {newViewportTopLeftX + W / 2.0f,newViewportTopLeftY + H / 2.0f,W / 2.0f,H / 2.0f,0.0f,1.0f};

	AxisViewportInfo = ViewportInfo;
	AxisViewportInfo.TopLeftX = ViewportInfo.TopLeftX + ViewportInfo.Width - gizmoSize - gizmoMargin;
	AxisViewportInfo.TopLeftY = ViewportInfo.TopLeftY + gizmoMargin;
	AxisViewportInfo.Width    = gizmoSize;
	AxisViewportInfo.Height   = gizmoSize;

	CameraComponent.SetScreenSize(ViewportInfo.Width, ViewportInfo.Height);
	//DeviceContext->RSSetViewports();
	//InitScreenSize();
}
LRESULT CALLBACK WndProc(HWND hWnd,UINT message,WPARAM wParam,LPARAM lParam)
{
	return CEngine::gpCEngine->MsgProc(hWnd,message,wParam,lParam);
}
LRESULT CEngine::MsgProc(HWND hWnd,UINT message,WPARAM wParam,LPARAM lParam)
{
	if(ImGui_ImplWin32_WndProcHandler(hWnd,message,wParam,lParam))
	{
		return true;
	}
	InputManager::Get().ProcessMessage(message,wParam,lParam);
	switch(message)
	{
	case WM_DESTROY:
	// signal the the app should quit
	PostQuitMessage(0);
	break;
	case WM_SIZE:
	if(SwapChain)
	{
		uint32 width = LOWORD(lParam);
		uint32 height = HIWORD(lParam);
		if(width > 0 && height > 0)
		{
			// 실제 리사이즈는 메인 루프에 맡기고, 요청 플래그만 설정
			bShouldResize = true;
			WindowWidth = width; 
			WindowHeight = height;
		}
	}
	break;
	/*case WM_EXITSIZEMOVE:
	if(SwapChain)
	{
		ChangeScreenSize(WindowWidth,WindowHeight);
	}*/
	break;

	default:
	return DefWindowProc(hWnd,message,wParam,lParam);
	}
	return 0;
}

FVector TranslatePlaneMouseStartPos;
FVector TranslationGizmoDragStartObjPos;
FVector RotationPlaneMouseStartPos;
float RotationMulSign;

FVector CEngine::GetRotationPlaneMousePos(int viewportMouseX,int viewportMouseY,USceneComponent* selectObj)
{
	FVector eye = CameraComponent.GetPosition();
	FVector at = CameraComponent.GetFront();
	FVector up = CameraComponent.GetUp();
	float _Near = CameraComponent.GetNear();
	float _Far = CameraComponent.GetFar();
	float aspectRatio = ViewportInfo.Width / ViewportInfo.Height;
	FMatrix viewMatrix = FMatrix::MakeLookAt(eye,at,up);
	FMatrix projMatrix = FMatrix::MakePerspectiveMatrix(CameraComponent.GetFOV(),aspectRatio,_Near,_Far);
	FMatrix invView;
	viewMatrix.Inverse(invView);
	FMatrix invProj;
	projMatrix.Inverse(invProj);
	FVector outNearPlane = FVector(0.0f,0.0f,0.0f);
	FVector outFarPlane = FVector(0.0f,0.0f,0.0f);
	FVector camPos = CameraComponent.GetPosition();
	FVector objPos = PickedPrimitive->GetRelativeLocation();
	FVector vCam2Obj = objPos - camPos;
	FVector vLocalAxis;
	//거리 짧으면 취소
	switch(SelectedGizmo->GetAxis())
	{
	case EAxis::X:
	vLocalAxis = PickedPrimitive->GetRight();
	break;
	case EAxis::Y:
	vLocalAxis = PickedPrimitive->GetUp();
	break;
	case EAxis::Z:
	vLocalAxis = PickedPrimitive->GetForward();
	break;
	}
	vCam2Obj.Normalize();
	float dot = vLocalAxis.Dot(vCam2Obj);
	
	if(abs(dot) < 1e-10)
	{
		RotationMulSign = 0;
	} 
	else
	{
		RotationMulSign = vLocalAxis.Dot(vCam2Obj) < 0 ? 1 : -1;
	}
	 
	FRay mouseRay = FRay::ScreenToRay(viewportMouseX,viewportMouseY,invView,invProj,ViewportInfo.Width,ViewportInfo.Height,outNearPlane,outFarPlane);
	FVector outHitPos;
	float outT = 0; //이건뭐지?
	if(FRay::RayPlaneHit(mouseRay,objPos,vLocalAxis,outHitPos,outT))
	{
		return outHitPos;
	}
	return FVector::ZERO;
}

FVector CEngine::GetTranslatePlaneMousePos(int viewportMouseX,int viewportMouseY,USceneComponent* selectObj)
{
	//VCam2Obj카메라에서 오브젝트까지의 벡터
	//VObjAxis
	//VUp = VObjAxis X VCam2Obj 외적벡터
	//VUp X VObjAxis 벡터를 법선으로 하고 오브젝트 위치를 지나는 평면 생성
	//클릭 시작한 위치 평면에 투영시키고 
	//현재 마우스 위치 평면에 투영시켜서 벡터생성 VMouseMoveInPlane
	//VMouseMoveInPlane이 움직인 벡터 VObjAxis에 정사영 하면 거리 나옴
	FVector eye = CameraComponent.GetPosition();
	FVector at = CameraComponent.GetFront();
	FVector up = CameraComponent.GetUp();
	float _Near = CameraComponent.GetNear();
	float _Far = CameraComponent.GetFar();
	float aspectRatio = ViewportInfo.Width / ViewportInfo.Height;
	FMatrix viewMatrix = FMatrix::MakeLookAt(eye,at,up);
	FMatrix projMatrix = FMatrix::MakePerspectiveMatrix(CameraComponent.GetFOV(),aspectRatio,_Near,_Far);
	FMatrix invView;
	viewMatrix.Inverse(invView);
	FMatrix invProj;
	projMatrix.Inverse(invProj);
	FVector outNearPlane = FVector(0.0f,0.0f,0.0f);

	FVector outFarPlane = FVector(0.0f,0.0f,0.0f);
	FVector camPos = CameraComponent.GetPosition();
	FVector objPos = PickedPrimitive->GetRelativeLocation();
	FVector vCam2Obj = objPos - camPos;
	FVector vLocalAxis;
	//거리 짧으면 취소
	switch(SelectedGizmo->GetAxis())
	{
	case EAxis::X:
	vLocalAxis = PickedPrimitive->GetRight();
	break;
	case EAxis::Y:
	vLocalAxis = PickedPrimitive->GetUp();
	break;
	case EAxis::Z:
	vLocalAxis = PickedPrimitive->GetForward();
	break;
	}
	FVector vUp = vCam2Obj.Cross(vLocalAxis);
	vUp.Normalize();
	FVector vPlaneNormal = vUp.Cross(vLocalAxis);
	FRay mouseRay = FRay::ScreenToRay(viewportMouseX,viewportMouseY,invView,invProj,ViewportInfo.Width,ViewportInfo.Height,outNearPlane,outFarPlane); 

	FVector outHitPos;
	float outT = 0; //이건뭐지?
	if(FRay::RayPlaneHit(mouseRay,objPos,vPlaneNormal,outHitPos,outT))
	{
		return outHitPos;
	}
	return FVector::ZERO;
}

void CEngine::Update(float deltaTime)
{
	if(InputManager::Get().IsKeyDown(VK_SPACE))
	{
		int next = ((int)TransformGizmoMode + 1) % (int)ETransformGizmo::Count;
		TransformGizmoMode = (ETransformGizmo)next; 
		
		switch(next)
		{
		case 0:
		UE_LOG("Translation");
		break;
		case 1:
		UE_LOG("Rotation");
		break;
		case 2:
		UE_LOG("Scale");
		break; 
		}
	}

	int mouseX = InputManager::Get().GetX();
	int mouseY = InputManager::Get().GetY();
	int viewportMouseX = mouseX - ViewportInfo.TopLeftX;
	int viewportMouseY = mouseY - ViewportInfo.TopLeftY;
	//UE_LOG((to_string(viewportMouseX) +" "  + to_string(viewportMouseY)).c_str());
	CameraComponent.UpdateAngleAndDirection(mouseX,mouseY,ViewportInfo);
	CameraComponent.UpdatePositionByKey();

	FVector eye = CameraComponent.GetPosition();
	FVector at = CameraComponent.GetFront();
	FVector up = CameraComponent.GetUp();
	float _Near = CameraComponent.GetNear();
	float _Far = CameraComponent.GetFar();
	float aspectRatio = ViewportInfo.Width / ViewportInfo.Height;
	FMatrix viewMatrix = FMatrix::MakeLookAt(eye,at,up);
	FMatrix projMatrix = FMatrix::MakePerspectiveMatrix(CameraComponent.GetFOV(),aspectRatio,_Near, _Far);
	FMatrix invView;
	viewMatrix.Inverse(invView);
	FMatrix invProj;
	projMatrix.Inverse(invProj);
	FVector outInitNear = FVector(0.0f,0.0f,0.0f);
	FVector outInitFar = FVector(0.0f,0.0f,0.0f);

	static FVector initMousePos = FVector(0,0,0);
	static FVector initScale;
	static FVector initLocalAxis;
	//클릭 시
	//빈공간 클릭인지 확인 = 선택된 오브젝트 제거
	//오브젝트 클릭인지 확인 = 선택된 오브젝트 해당 오브젝트로 변경
	//기즈모 클릭인지 확인 = 선택된 오브젝트 유지하며 기즈모 클릭상태로 변경
	 
	static FQuaternion initRotation;

	bool somethingSelected = false;
	if(bGizmoDraging && InputManager::Get().IsMouseUp(MouseButton::Left))
	{
		bGizmoDraging = false;
		SelectedGizmo = nullptr;
	}
	if(InputManager::Get().IsMouseDown(MouseButton::Left))
	{
		if(PickID != 0)
		{
			if(UObject::FindObject(PickID) != nullptr)
			{
				PickedPrimitiveID = PickID;
				PickedPrimitive = CSceneManager::Ins->GetScene().GetPrimitiveComponent(PickID);
				somethingSelected = true;
				initScale = PickedPrimitive->GetRelativeScale3D();
			}
			else
			{
				SelectedGizmo = CSelectableGizmo::FindGizmo(PickID);
				if(SelectedGizmo!= nullptr)  
				{
					bGizmoDraging = true;
					DragStartScreenPos.X = mouseX;
					DragStartScreenPos.Y = mouseY;
					somethingSelected = true;
					TranslatePlaneMouseStartPos = GetTranslatePlaneMousePos(viewportMouseX,viewportMouseY,PickedPrimitive);
					RotationPlaneMouseStartPos = GetRotationPlaneMousePos(viewportMouseX,viewportMouseY,PickedPrimitive);
					//UE_LOG("%.2f %.2f %.2f",RotationPlaneMouseStartPos.X,RotationPlaneMouseStartPos.Y,RotationPlaneMouseStartPos.Z);
					TranslationGizmoDragStartObjPos = PickedPrimitive->GetRelativeLocation();
                    
					initScale = PickedPrimitive->GetRelativeScale3D();
					switch(SelectedGizmo->GetAxis())
					{
					case EAxis::X:
					{
						initLocalAxis = PickedPrimitive->GetRight();
					}
					break;
					case EAxis::Y:
					{
						initLocalAxis = PickedPrimitive->GetUp();
					}
					break;
					case EAxis::Z:
					{
						initLocalAxis = PickedPrimitive->GetForward();
					} 
					break;
					}
				}
			}
		} 

		if(somethingSelected == false)
		{
			PickedPrimitiveID = PickID;
			PickedPrimitive = nullptr;
			SelectedGizmo = nullptr;
		}
	}

	if(UObject::FindObject(PickedPrimitiveID) == nullptr)
	{
		PickedPrimitive = nullptr;
		bGizmoDraging = false;
		SelectedGizmo = nullptr;
	} 

	if(InputManager::Get().IsMouseUp(MouseButton::Left))
	{
		bGizmoDraging = false;
	}

	if(bGizmoDraging)
	{
		switch(TransformGizmoMode)
		{
		case ETransformGizmo::Translate:
		{
			FVector curTranslatePlaneMousePos = GetTranslatePlaneMousePos(viewportMouseX,viewportMouseY,PickedPrimitive);
			FVector mouseMoveDisInPlane = curTranslatePlaneMousePos - TranslatePlaneMouseStartPos;

			float moveDis = initLocalAxis.Dot(mouseMoveDisInPlane);
			FVector objMovePos = TranslationGizmoDragStartObjPos + initLocalAxis * moveDis;
			PickedPrimitive->SetRelativeLocation(objMovePos);
		}
		break;
			case ETransformGizmo::Rotation:
			{
				FVector curRotationPlaneMousePos = GetRotationPlaneMousePos(viewportMouseX,viewportMouseY,PickedPrimitive); // 이동한 위치
				FVector mouseMoveDisInPlane = curRotationPlaneMousePos - RotationPlaneMouseStartPos;
				RotationPlaneMouseStartPos = curRotationPlaneMousePos;
				//float sign = mouseMoveDisInPlane.X < 0? -1: 1;
				
				FVector4 pos = FVector4( PickedPrimitive->GetWorldLocation(), 1.0f);
				FVector dir = (CameraComponent.GetPosition() - FVector(pos.X, pos.Y, pos.Z));
				dir.Normalize();

				
				//initLocalAxis.Normalize();
				FVector target = initLocalAxis.Cross(dir);
				target.Normalize();

				float t = mouseMoveDisInPlane.Dot(target);
				//UE_LOG("t : %.2f",t);
				//UE_LOG("target: %.2f",target.Length());
				UE_LOG("mouse: %.2f, %.2f %.2f",curRotationPlaneMousePos.X ,curRotationPlaneMousePos.Y,curRotationPlaneMousePos.Z);
				FVector clickToOrigin =  PickedPrimitive->GetWorldLocation()- curRotationPlaneMousePos;
				clickToOrigin.Normalize();

				float sign = clickToOrigin.Dot(dir);

				t = 2 * t * -sign; 
				
				FVector4 screenHitPos = pos * PickedPrimitive->GetModelMatrix() * CameraComponent.GetViewMat() * CameraComponent.GetPerspectiveMat();
				screenHitPos.X  /= screenHitPos.W;
				screenHitPos.Y  /= screenHitPos.W;
			
				screenHitPos.X += 1;
				screenHitPos.Y += 1;
				screenHitPos.X *= 0.5f;
				screenHitPos.Y *= 0.5f;

				screenHitPos.X *= WindowWidth;
				screenHitPos.Y *= WindowHeight;
				
				 
				//UE_LOG("%.2f",test);
				//initLocalAxis 

				//UE_LOG("%.2f",initLocalAxis.Length());

				//float dist = mouseMoveDisInPlane.Length();
				//dist = dist < 0.1f ? 0.1f : dist;

				float moveDis = sign * t * RotationMulSign;
				//PickedPrimitive->AddRotationAxisDegree(initLocalAxis,moveDis * 60.0f * RotationMulSign);
				PickedPrimitive->AddRotationAxisDegree(initLocalAxis, t *20.0f);
			}
		break;

			case ETransformGizmo::Scale:
			{
				FVector curTranslatePlaneMousePos = GetTranslatePlaneMousePos(viewportMouseX,viewportMouseY,PickedPrimitive);
				FVector mouseWorldPos = (curTranslatePlaneMousePos - TranslatePlaneMouseStartPos);
				switch(SelectedGizmo->GetAxis())
				{
				case EAxis::X:
				{
					PickedPrimitive->SetRelativeScale3D(initScale + FVector(mouseWorldPos.X, 0,0));
					FVector debugLocation = PickedPrimitive->GetRelativeLocation();
				}
				break;

				case EAxis::Y:
				{
					PickedPrimitive->SetRelativeScale3D(initScale + FVector(0,mouseWorldPos.Y,0));
					FVector debugLocation = PickedPrimitive->GetRelativeLocation(); 
				}
				break;
				case EAxis::Z:
				{ 
					PickedPrimitive->SetRelativeScale3D(initScale + FVector(0,0,mouseWorldPos.Z));
					FVector debugLocation = PickedPrimitive->GetRelativeLocation();
				}
				break;

				}
				
			}
		break;
		}
	}
	if(bShouldResize)
	{
		bShouldResize = false;
		ChangeScreenSize(WindowWidth,WindowHeight);
	}
}

#pragma endregion
#pragma region Create Release
CEngine::CEngine()
{
	gpCEngine = this;
}
CEngine::~CEngine()
{
	gpCEngine = nullptr;
	if(CUIManager::Ins != nullptr)
	{
		delete CUIManager::Ins;
	}
	if(CSceneManager::Ins != nullptr)
	{
		delete CSceneManager::Ins;
	}
	//delete PCurrentScene; 
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();

	Release();
}

void CEngine::Release()
{
	GeometryVertexBufferManager::Ins->Release();
	PSO::ReleasePSOResource();
	DeviceContext->OMSetRenderTargets(0,nullptr,nullptr);
	delete WorldAxisGizmo;
	delete TranslateGizmoX;
	delete TranslateGizmoY;
	delete TranslateGizmoZ;
	delete RotationGizmoX;
	delete RotationGizmoY;
	delete RotationGizmoZ;
	delete ScaleGizmoX;
	delete ScaleGizmoY;
	delete ScaleGizmoZ;

	/*if(FrameBuffer)
	{
		//FrameBuffer->Release();
		FrameBuffer = nullptr;
	}*/
	if(FrameBufferRTV)
	{
		FrameBufferRTV->Release();
		FrameBufferRTV = nullptr;
	}

	if(DeviceContext)
	{
		DeviceContext->Flush(); // �����ִ� GPU ���� ����
	}

	if(SwapChain)
	{
		SwapChain->Release();
		SwapChain = nullptr;
	}

	if(Device)
	{
		Device->Release();
		Device = nullptr;
	}

	if(DeviceContext)
	{
		DeviceContext->Release();
		DeviceContext = nullptr;
	}

	/*PickID_SRV);
	PickID_RTV);
	PickIDTex);
	PickID_Staging);
	PickDepth_DSV);
	PickDepthTex);
	PickID_PixelShader);
	PickID_CB);

	DepthByuffERDSV
	DepthBuffer
	*/

}
#pragma endregion
#pragma region Init
bool CEngine::Init(HINSTANCE hInstance,HINSTANCE hPrevInstance,LPSTR lpCmdLine,int nShowCmd)
{
	if(!InitWindow(hInstance,hPrevInstance,lpCmdLine,nShowCmd))
		return false;
	if(!InitD3D())
		return false;
	if(!InitImGui())
		return false;

	CSceneManager::Ins = new CSceneManager();
	CUIManager::Ins = new CUIManager();
	CameraComponent.Init(DeviceContext);
	GeometryVertexBufferManager::Ins = new GeometryVertexBufferManager();

	ResourcesManager::Ins = new ResourcesManager();
	InitScreenSize();
	//ChangeScreenSize(ViewportInfo.Width,ViewportInfo.Height);

	return true;
}
bool CEngine::InitWindow(HINSTANCE hInstance,HINSTANCE hPrevInstance,LPSTR lpCmdLine,int nShowCmd)
{
	WCHAR WindowClass[] = L"JungleWindowClass";

	WCHAR Title[] = L"Game Tech Lab";

	WNDCLASSW wndClass = {0,WndProc,0,0,0,0,0,0,0,WindowClass};

	// ������ Ŭ���� ���
	RegisterClassW(&wndClass);

	DWORD style = WS_OVERLAPPEDWINDOW;   // 보더/타이틀 유지
	DWORD ex    = 0;

	RECT rc = {0,0,WindowWidth,WindowHeight};             // 원하는 "클라이언트" 크기
	AdjustWindowRectEx(&rc,style,FALSE,ex);  // 외곽 크기로 보정
	int W = rc.right - rc.left;
	int H = rc.bottom - rc.top;

	HWnd = CreateWindowExW(
		ex,WindowClass,Title,style | WS_VISIBLE,
		CW_USEDEFAULT,CW_USEDEFAULT,W,H,
		nullptr,nullptr,hInstance,nullptr);

	return true;
}

bool CEngine::InitD3D()
{
	// DeviceAndSwapChain
	CreateDeviceAndSwapChain(HWnd);
	CreateFrameBuffer();

	//Picking Setting
	CreatePickTargets();
	CreatePickDepth();
	return true;
}

bool CEngine::InitImGui()
{
	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	//io.ConfigFlags |= ImGuiConfigFlags_ViewportsEnable;
	ImGui_ImplWin32_Init(HWnd);
	ImGui_ImplDX11_Init(Device,DeviceContext);

	return true;
}


void CEngine::InitScreenSize()
{
	const float W = ViewportInfo.Width;
	const float H = ViewportInfo.Height;

	AxisViewportInfo = ViewportInfo;
	AxisViewportInfo.TopLeftX = ViewportInfo.TopLeftX + ViewportInfo.Width - gizmoSize - gizmoMargin;
	AxisViewportInfo.TopLeftY = ViewportInfo.TopLeftY + gizmoMargin;
	AxisViewportInfo.Width    = gizmoSize;
	AxisViewportInfo.Height   = gizmoSize;



	FourViewportInfo[0] = {ViewportLeftTopX, ViewportLeftTopY, W / 2.0f, H / 2.0f, 0.0f, 1.0f};
	FourViewportInfo[1] = {ViewportLeftTopX + W / 2.0f, ViewportLeftTopY, W / 2.0f, H / 2.0f, 0.0f, 1.0f};
	FourViewportInfo[2] = {ViewportLeftTopX, ViewportLeftTopY + H / 2.0f, W / 2.0f, H / 2.0f, 0.0f, 1.0f};
	FourViewportInfo[3] = {ViewportLeftTopX + W / 2.0f, ViewportLeftTopY + H / 2.0f, W / 2.0f, H / 2.0f, 0.0f, 1.0f};
}

void CEngine::CreateDeviceAndSwapChain(HWND hWindow)
{
	// �����ϴ� Direct3D ��� ������ ����
	D3D_FEATURE_LEVEL featurelevels[] = {D3D_FEATURE_LEVEL_11_0};

	// ���� ü�� ���� ����ü �ʱ�ȭ
	DXGI_SWAP_CHAIN_DESC swapchaindesc = {};
	swapchaindesc.BufferDesc.Width = 0; // â ũ�⿡ �°� �ڵ����� ����
	swapchaindesc.BufferDesc.Height = 0; // â ũ�⿡ �°� �ڵ����� ����
	swapchaindesc.BufferDesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM; // ���� ����
	swapchaindesc.SampleDesc.Count = 1; // ��Ƽ ���ø� ��Ȱ��ȭ
	swapchaindesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT; // ���� Ÿ������ ���
	swapchaindesc.BufferCount = 2; // ���� ���۸�
	swapchaindesc.OutputWindow = hWindow; // �������� â �ڵ�
	swapchaindesc.Windowed = TRUE; // â ���
	swapchaindesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD; // ���� ���

	// Direct3D ��ġ�� ���� ü���� ����
	D3D11CreateDeviceAndSwapChain(nullptr,D3D_DRIVER_TYPE_HARDWARE,nullptr,
		D3D11_CREATE_DEVICE_BGRA_SUPPORT | D3D11_CREATE_DEVICE_DEBUG,
		featurelevels,ARRAYSIZE(featurelevels),D3D11_SDK_VERSION,
		&swapchaindesc,&SwapChain,&Device,nullptr,&DeviceContext);

	// ������ ���� ü���� ���� ��������
	SwapChain->GetDesc(&swapchaindesc);

	// 뷰포트 설정
	//ViewportInfo = {0.0f,0.0f,(float)swapchaindesc.BufferDesc.Width,(float)swapchaindesc.BufferDesc.Height,0.0f,1.0f};
	float sceneViewWidth = 1000.0f;
	float screenViewHeight = 800.0f;
	float topLeftX = 1400.0f - sceneViewWidth;
	float topLeftY = 0.0f;
	ViewportLeftMarginRatio = topLeftX / WindowWidth;
	ViewportTopMarginRatio = topLeftY / WindowHeight;
	ViewportWidthRatio = sceneViewWidth / WindowWidth;
	ViewportHeightRatio = screenViewHeight / WindowHeight;
	ViewportInfo = {topLeftX,topLeftY,static_cast<float>(sceneViewWidth),static_cast<float>(screenViewHeight),0.0f,1.0f};
	CameraComponent.SetScreenSize(ViewportInfo.Width,ViewportInfo.Height);
}

void CEngine::CreateFrameBuffer()
{
	SwapChain->GetBuffer(0,__uuidof(ID3D11Texture2D),(void**)&FrameBuffer);

	// ���� Ÿ�� �� ����
	D3D11_RENDER_TARGET_VIEW_DESC framebufferRTVdesc = {};
	framebufferRTVdesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM_SRGB; // ���� ����
	framebufferRTVdesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D; // 2D �ؽ�ó

	Device->CreateRenderTargetView(FrameBuffer,&framebufferRTVdesc,&FrameBufferRTV);

	D3D11_TEXTURE2D_DESC frameBufferDesc = {};
	FrameBuffer->GetDesc(&frameBufferDesc);
	// RTV에 백버퍼 참조 넘겨줬으니 무조건 해제하세요!!
	FrameBuffer->Release();

	//Create Depth
	D3D11_TEXTURE2D_DESC depthTex = {};
	depthTex.Width =	frameBufferDesc.Width; // 지금은 백버퍼 사이즈에 맞췄는데, 뷰포트 크기에 맞춰야 하나?
	depthTex.Height = frameBufferDesc.Height;
	depthTex.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	depthTex.Usage = D3D11_USAGE_DEFAULT;
	depthTex.BindFlags =  D3D11_BIND_DEPTH_STENCIL ; //| D3D11_BIND_SHADER_RESOURCE;;
	depthTex.MipLevels = 1;
	depthTex.ArraySize = 1;
	depthTex.SampleDesc.Count = 1;
	depthTex.SampleDesc.Quality = 0;
	HRESULT hResult = Device->CreateTexture2D(&depthTex,nullptr,&DepthStencilTex);

	D3D11_DEPTH_STENCIL_VIEW_DESC depthStencilViewDesc ={};
	depthStencilViewDesc.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	depthStencilViewDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
	depthStencilViewDesc.Texture2D.MipSlice = 0;
	hResult =Device->CreateDepthStencilView(DepthStencilTex,&depthStencilViewDesc,&DepthStencilView);
}

#pragma endregion