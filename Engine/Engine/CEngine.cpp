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
#include "InputGlobal.h"

//Editer Redner
#include "GeometryVertexBufferManager.h" 
#include "FRay.h"
 
extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam); 
CEngine* CEngine::gpCEngine = nullptr; 
  


#pragma region MainLoop
void CEngine::Load()
{
	D3DUtil::CreateCBuffer(&CommonCBuffer,sizeof(FCommonConstantBuffer));
	D3DUtil::CreateCBuffer(&ModelCBuffer,sizeof(FCommonConstantBuffer));
	D3DUtil::CreateCBuffer(&PickingCBuffer,sizeof(FObjectPicking));
	PSO::InitPSOResource();
	CSceneManager::Ins->Init();
	CSceneManager::Ins->LoadScene(CSceneManager::Ins->GetCurSceneName());
}

 
bool CEngine::bFourView = false;

void CEngine::Render()
{
	DeviceContext->ClearRenderTargetView(FrameBufferRTV,ClearColor);
	DeviceContext->ClearDepthStencilView(DepthStencilView,D3D11_CLEAR_DEPTH,1.0f,0);
	DeviceContext->OMSetRenderTargets(1,&FrameBufferRTV,DepthStencilView);

	//먼저렌더링해야함
	RenderEditor();

	RenderActors(); 
} 

void CEngine::RenderActors()
{ 
	DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	DeviceContext->VSSetConstantBuffers(COMMON_CBUFFER,1,&CommonCBuffer);
	DeviceContext->VSSetConstantBuffers(PICKING_CBUFFER,1,&PickingCBuffer);
	DeviceContext->PSSetConstantBuffers(PICKING_CBUFFER,1,&PickingCBuffer); 

 	if(!bFourView)
	{
		RenderPersp();
	} 
	else
	{
		RenderOrtho();
	}
}
void CEngine::RenderOrtho()
{
	const float W = ViewportInfo.Width;
	const float H = ViewportInfo.Height;

	D3D11_VIEWPORT vp[4] = {};
	vp[0] = {0.0f,0.0f,W / 2.0f,H / 2.0f,0.0f,1.0f};
	vp[1] = {W / 2.0f,0.0f,W / 2.0f,H / 2.0f,0.0f,1.0f};
	vp[2] = {0.0f,H / 2.0f,W / 2.0f,H /2.0f,0.0f,1.0f};
	vp[3] = {W / 2.0f,H / 2.0f,W / 2.0f,H /2.0f,0.0f,1.0f};

	auto Ortho = [&](float w,float h)
	{
		const float ratio = w / h;
		const float halfH = h * 0.5f;
		const float halfW = w * 0.5f;

		return  FMatrix::MakeOrthographicMatrix(-halfW,halfW,-halfH,halfH,0.1f,100.0f);
	};

	auto Persp = [&](float fovy,float ratio,float zNear,float zFar)
	{
		return FMatrix::MakePerspectiveMatrix(fovy,ratio,zNear,zFar);
	};


	const FVector eyeTop    = {0,10,0};  // XZ 보기
	const FVector atTop		= FVector::DOWN;
	const FVector upTop     = {0,0,1};

	const FVector eyeFront  = {0,0,-10}; // XY 보기
	const FVector atFront	= FVector::FRONT;
	const FVector upFront   = {0,1,0};

	const FVector eyeRight  = {10,0,0};  // YZ 보기
	const FVector atRight	= FVector::LEFT;
	const FVector upRight	= {0,1,0};
	  

	// camera
	CameraComponent.UpdateAndSetVPData(DeviceContext,ViewportInfo.Width,ViewportInfo.Height);
	//D3DUtil::CBufferUpdate(DeviceContext,CommonCBuffer,CameraComponent.ViewProjectionCBufferData);
	CEngine::gpCEngine->GetDeviceContext()->VSSetConstantBuffers(1,1,CameraComponent.GetCBuffer());
	FVector eye = CameraComponent.GetPosition();
	FVector at = CameraComponent.GetFront();
	FVector up = CameraComponent.GetUp();

	FCommonConstantBuffer commonCBufferData;

	for(int i = 0; i < 4; i++)
	{
		switch(i)
		{
		case 0:
		{
			commonCBufferData.View = FMatrix::MakeLookAt(eyeFront,atFront,upFront);

			//cam TODO    
			float fovY = (PI * 0.5f);
			float D = (eye.Length() - 0.1f);
			float halfH = D * tanf(fovY * 0.5f);
			float halfW = halfH * (vp[0].Width / vp[0].Height);

			commonCBufferData.Perspective = Ortho(halfW * 2,halfH * 2);
		}
		break;

		case 1:
		{
			commonCBufferData.View = FMatrix::MakeLookAt(eyeTop,atTop,upTop);

			float fovY = (PI * 0.5f);
			float D = (eye.Length() - 0.1f);
			float halfH = D * tanf(fovY * 0.5f);
			float halfW = halfH * (vp[0].Width / vp[0].Height);

			commonCBufferData.Perspective = Ortho(halfW * 2,halfH * 2);
		}
		break;

		case 2:
		{
			commonCBufferData.View = FMatrix::MakeLookAt(eyeRight,atRight,upRight);

			float fovY = (PI * 0.5f);
			float D = (eye.Length() - 0.1f);
			float halfH = D * tanf(fovY * 0.5f);
			float halfW = halfH * (vp[0].Width / vp[0].Height);

			commonCBufferData.Perspective = Ortho(halfW * 2.0f,halfH * 2.0f);
		}
		break;

		case 3:
		{
			commonCBufferData.View = FMatrix::MakeLookAt(eye,at,up);

			commonCBufferData.Perspective = Persp(90.0f,1.0f,0.1f,100.0f);
		}
		break;

		default:
		break;
		}

		D3DUtil::CBufferUpdate(DeviceContext,CommonCBuffer,commonCBufferData);

		DeviceContext->VSSetConstantBuffers(1,1,&CommonCBuffer);
		DeviceContext->VSSetConstantBuffers(PICKING_CBUFFER,1,&PickingCBuffer);

		DeviceContext->PSSetConstantBuffers(PICKING_CBUFFER,1,&PickingCBuffer);

		DeviceContext->RSSetViewports(1,&vp[i]);
		// for문 돌면서 actor 그리기 
		UINT offset = 0;
		DeviceContext->IASetVertexBuffers(0,1,&CubeVertexBuffer,&Stride,&offset);
		CSceneManager::Ins->GetScene().RenderScene(PSO::SimplePSO);
	} 
}
void CEngine::RenderPersp()
{
	// 뷰포트 분리 -- 작업자 : sb
	uint32 screenWidth = 1920;
	uint32 screenHeight = 1080;
	D3D11_VIEWPORT sceneViewPort = {};
	sceneViewPort.TopLeftX = 300.0f;
	sceneViewPort.TopLeftY = 0.0f;
	sceneViewPort.Width = static_cast<float>(screenWidth - 300);
	sceneViewPort.Height = static_cast<float>(screenHeight - 300);
	sceneViewPort.MinDepth = 0.0f;
	sceneViewPort.MaxDepth = 1.0f;

	// camera
	CameraComponent.UpdateAndSetVPData(DeviceContext,ViewportInfo.Width,ViewportInfo.Height);
	//D3DUtil::CBufferUpdate(DeviceContext,CommonCBuffer,CameraComponent.ViewProjectionCBufferData);
	CEngine::gpCEngine->GetDeviceContext()->VSSetConstantBuffers(1,1,CameraComponent.GetCBuffer());
	FVector eye = CameraComponent.GetPosition();
	FVector at = CameraComponent.GetFront();
	FVector up = CameraComponent.GetUp();

	DeviceContext->VSSetConstantBuffers(PICKING_CBUFFER,1,&PickingCBuffer);

	DeviceContext->PSSetConstantBuffers(PICKING_CBUFFER,1,&PickingCBuffer);
	DeviceContext->RSSetViewports(1,&ViewportInfo);

	// for문 돌면서 actor 그리기 
	UINT offset = 0;
	DeviceContext->IASetVertexBuffers(0,1,&CubeVertexBuffer,&Stride,&offset);
	CSceneManager::Ins->GetScene().RenderScene(PSO::SimplePSO);
}
void CEngine::RenderEditor()
{

	DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_LINELIST); 
	 
	D3D11_VIEWPORT oldVP = ViewportInfo;

	const float gizmoSize = 120.0f;
	const float gizmoMargin = 12.0f;

	D3D11_VIEWPORT gizmoVP = ViewportInfo;
	gizmoVP.TopLeftX = oldVP.TopLeftX + oldVP.Width - gizmoSize - gizmoMargin;
	gizmoVP.TopLeftY = oldVP.TopLeftY + gizmoMargin;
	gizmoVP.Width    = gizmoSize;
	gizmoVP.Height   = gizmoSize;
	gizmoVP.MinDepth = 0.0f;
	gizmoVP.MaxDepth = 1.0f;
	
	D3D11_RECT scissor = {
		(LONG)gizmoVP.TopLeftX,(LONG)gizmoVP.TopLeftY,
		(LONG)(gizmoVP.TopLeftX + gizmoVP.Width),
		(LONG)(gizmoVP.TopLeftY + gizmoVP.Height)
	};
	DeviceContext->RSSetViewports(1,&gizmoVP);
	DeviceContext->RSSetScissorRects(1,&scissor); 
	
	DeviceContext->VSSetConstantBuffers(0,1,&ModelCBuffer); 
	DeviceContext->VSSetConstantBuffers(1,1,&CommonCBuffer); 


	FMatrix modelMat = FMatrix(
	FVector4(1,0,0,0),
	FVector4(0,1,0,0),
	FVector4(0,0,1,0),
	FVector4(0,0,0,1)
	);
	//FModelCBuffer buffer = modelMat.Model = modelMat;
	

	D3DUtil::CBufferUpdate(CEngine::gpCEngine->GetDeviceContext(),ModelCBuffer,modelMat);
	  
	FCommonConstantBuffer commonCBufferData;
	{ 
		FVector eye = CameraComponent.GetPosition(); 
		FVector at = CameraComponent.GetFront();  
		FVector up = CameraComponent.GetUp(); 

		// camera->world 회전(R), world->view 회전은 R^T
		FMatrix rot = FMatrix::MakeLookAtWithoutTranslation(eye,at,up);  
		const float d = 50.0f;
		FMatrix Tview = FMatrix::MakeTranslationMatrix(FVector4(0.0f,0.0f,+d , 0.0f));
		 
		commonCBufferData.View = rot * Tview;
		float aspect = ViewportInfo.Width / ViewportInfo.Height;
		commonCBufferData.Perspective = FMatrix::MakePerspectiveMatrix(CameraComponent.GetFOV(),aspect, 0.1f, 100.0f);
 
		D3DUtil::CBufferUpdate(DeviceContext,CommonCBuffer,commonCBufferData);
	}

	UINT stride = sizeof(FVertex);
	UINT offset = 0; 

	PSO::AxisPSO->SetRenderState(); 

	ID3D11Buffer* axisBuffer = GeometryVertexBufferManager::GetInstance().GetAxisVertexBuffer();
	gpCEngine->GetDeviceContext()->IASetVertexBuffers(0,1,&axisBuffer,&stride,&offset); 
	gpCEngine->GetDeviceContext()->Draw(6,0);
	 
	//DeviceContext->RSSetState(nullptr);
	//DeviceContext->RSSetViewports(1,&oldVP);
	//DeviceContext->OMSetDepthStencilState(nullptr,0);
	//DeviceContext->OMSetBlendState(nullptr,nullptr,0xFFFFFFFF); 
}
 
bool CEngine::Run()
{
	//UE_LOG("hi");

	bool bIsExit = false;
	Load();
	// Main Loop 
	while (bIsExit == false)
	{

		MSG msg;

		//�޽��� ť���� msg�� �������� ť���� ������ 
		while (PeekMessageW(&msg, NULL, 0, 0, PM_REMOVE))
		{
			TranslateMessage(&msg);
			DispatchMessage(&msg);

			/*float mouseX = gInput.GetX();
			float mouseY = gInput.GetY();
			UE_LOG("%.2f, %.2f",mouseX,mouseY);*/

			if (msg.message == WM_QUIT)
			{
				bIsExit = true;
				break;
			}
		} 

		Update(ImGui::GetIO().DeltaTime); // Update
		Render(); // Render
		CUIManager::Ins->DrawGUI();
		InputManager::Get().EndFrame();

		SwapChain->Present(1, 0); // ȭ�� ǥ��
	}

	return true;
}
#pragma endregion

void CEngine::CreateDeviceAndSwapChain(HWND hWindow)
{
	// �����ϴ� Direct3D ��� ������ ����
	D3D_FEATURE_LEVEL featurelevels[] = { D3D_FEATURE_LEVEL_11_0 };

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
	D3D11CreateDeviceAndSwapChain(nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr,
		D3D11_CREATE_DEVICE_BGRA_SUPPORT | D3D11_CREATE_DEVICE_DEBUG,
		featurelevels, ARRAYSIZE(featurelevels), D3D11_SDK_VERSION,
		&swapchaindesc, &SwapChain, &Device, nullptr, &DeviceContext);

	// ������ ���� ü���� ���� ��������
	SwapChain->GetDesc(&swapchaindesc);

	// ����Ʈ ���� ����
	ViewportInfo = { 0.0f, 0.0f, (float)swapchaindesc.BufferDesc.Width, (float)swapchaindesc.BufferDesc.Height, 0.0f, 1.0f };
}

void CEngine::CreateFrameBuffer()
{
 	SwapChain->GetBuffer(0, __uuidof(ID3D11Texture2D), (void**)&FrameBuffer);

	// ���� Ÿ�� �� ����
	D3D11_RENDER_TARGET_VIEW_DESC framebufferRTVdesc = {};
	framebufferRTVdesc.Format = DXGI_FORMAT_B8G8R8A8_UNORM_SRGB; // ���� ����
	framebufferRTVdesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D; // 2D �ؽ�ó

	Device->CreateRenderTargetView(FrameBuffer, &framebufferRTVdesc, &FrameBufferRTV);

	D3D11_TEXTURE2D_DESC frameBufferDesc = {};
	FrameBuffer->GetDesc(&frameBufferDesc); 


	//Create Depth
	D3D11_TEXTURE2D_DESC depthTex = {};
	depthTex.Width =	frameBufferDesc.Width;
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

#pragma region MousePicking

void CEngine::CreatePickTargets()
{
	//write용 texture
	D3D11_TEXTURE2D_DESC td{};
	td.Width = (UINT)ViewportInfo.Width;
	td.Height = (UINT)ViewportInfo.Height;
	td.MipLevels = 1;
	td.ArraySize = 1;
	td.Format = DXGI_FORMAT_R32_UINT;
	td.SampleDesc.Count = 1; // MUST OFF MSAA
	td.Usage = D3D11_USAGE_DEFAULT;
	td.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE; 
	Device->CreateTexture2D(&td, nullptr, &PickingTex);

	// read용 texture 
	td.BindFlags = 0;
	td.Usage = D3D11_USAGE_STAGING;
	td.CPUAccessFlags = D3D11_CPU_ACCESS_READ;
	Device->CreateTexture2D(&td, nullptr, &PickingStagingTex);

	// RTV
	D3D11_RENDER_TARGET_VIEW_DESC rtvDesc{};
	rtvDesc.Format = td.Format;
	rtvDesc.ViewDimension = D3D11_RTV_DIMENSION_TEXTURE2D;
	Device->CreateRenderTargetView(PickingTex, &rtvDesc, &PickingRTV);

	// SRV
	D3D11_SHADER_RESOURCE_VIEW_DESC srvDesc{};
	srvDesc.Format = td.Format;
	srvDesc.ViewDimension = D3D11_SRV_DIMENSION_TEXTURE2D;
	srvDesc.Texture2D.MipLevels = 1;
	Device->CreateShaderResourceView(PickingTex, &srvDesc, &PickingSRV); 
} 

void CEngine::CreatePickDepth()
{
	D3D11_TEXTURE2D_DESC td{};
	td.Width = (UINT)ViewportInfo.Width;
	td.Height = (UINT)ViewportInfo.Height;
	td.MipLevels = 1;
	td.ArraySize = 1;
	td.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
	td.SampleDesc.Count = 1;
	td.Usage = D3D11_USAGE_DEFAULT;
	td.BindFlags = D3D11_BIND_DEPTH_STENCIL;

	Device->CreateTexture2D(&td, nullptr, &PickDepthTex);

	D3D11_DEPTH_STENCIL_VIEW_DESC dsvDesc{};
	dsvDesc.Format = td.Format;
	dsvDesc.ViewDimension = D3D11_DSV_DIMENSION_TEXTURE2D;
	Device->CreateDepthStencilView(PickDepthTex, &dsvDesc, &PickingDSV);	
}

int CEngine::RenderPickIDAndRead(int mouseX, int mouseY)
{
	if(mouseX < 0 || mouseY < 0 || bFourView ) return 0;

	//상태 백업
	ID3D11RenderTargetView* oldRTV = nullptr;
	ID3D11DepthStencilView* oldDSV = nullptr;
	DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	DeviceContext->OMGetRenderTargets(1, &oldRTV, &oldDSV);

	// clear black background
	float clearID[4] = { 0, 0 ,0 , 0 };
	DeviceContext->OMSetRenderTargets(1, &PickingRTV, PickingDSV); 
	DeviceContext->ClearRenderTargetView(PickingRTV, clearID);
	DeviceContext->ClearDepthStencilView(PickingDSV, D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);

	//picking pipeline 
	DeviceContext->RSSetViewports(1, &ViewportInfo);
	DeviceContext->OMSetBlendState(nullptr, nullptr, 0xffffffff);
	  
	FObjectPicking pickingData;
	pickingData.Pick = 0.0f;
	pickingData.ObjectID = 1;
		  
	D3DUtil::CBufferUpdate(DeviceContext, PickingCBuffer, pickingData);
	DeviceContext->PSSetConstantBuffers(0, 1, &PickingCBuffer);
		 
	UINT offset = 0; 
	UINT numVertices = 0;  

	// Draw All Actors For Picking
	CSceneManager::Ins->GetScene().RenderScene(PSO::PickingPSO);
 

    // 5) 1×1만 스테이징으로 복사 → Map
    D3D11_BOX box{};
    box.left   = (UINT)mouseX;
    box.top    = (UINT)mouseY;
    box.front  = 0;
    box.right  = box.left + 1;
    box.bottom = box.top  + 1;
    box.back   = 1;

    DeviceContext->CopySubresourceRegion(PickingStagingTex, 0, 0, 0, 0, PickingTex, 0, &box);

    D3D11_MAPPED_SUBRESOURCE mapped{};
    DeviceContext->Map(PickingStagingTex, 0, D3D11_MAP_READ, 0, &mapped);
    // 행 pitch 고려: 1픽셀만 읽으므로 첫 DWORD
    int picked = *(int*)mapped.pData;
    DeviceContext->Unmap(PickingStagingTex, 0);

    // 6) 상태 복원
    DeviceContext->OMSetRenderTargets(1, &oldRTV, oldDSV);
    if (oldRTV) oldRTV->Release();
    if (oldDSV) oldDSV->Release();

    return picked; // 0 == 히트 없음 
}
#pragma endregion
#pragma region WindowMessage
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
	gInput.ProcessMessage(message,wParam,lParam);
	switch(message)
	{
	case WM_DESTROY:
	// signal the the app should quit
	PostQuitMessage(0);
	break;
	default:
	return DefWindowProc(hWnd,message,wParam,lParam);
	}
	return 0;
}
void CEngine::Update(float deltaTime)
{ 
	if(gInput.IsMouseDown(MouseButton::Left))
	{
		if(PickID != 0)
		{
			PickedPrimitiveID = PickID;
			PickedPrimitive = CSceneManager::Ins->GetScene().GetPrimitiveComponent(PickID);
		}
		else
		{
			PickedPrimitiveID = PickID;
			PickedPrimitive = nullptr;
		}
	}

	if(UObject::FindObject(PickedPrimitiveID) == nullptr)
	{
		PickedPrimitive = nullptr;
	}

	static int selectedActorIndex = 0;
	static bool isPickingDragging = false; 
	static FVector initPos = FVector(0.0f,0.0f,0.0f);
	static FVector4 initScale = FVector4(0.0f,0.0f,0.0f,0.0f);

	static FVector initHit = FVector(0.0f,0.0f,0.0f);
	static FVector initNear = FVector(0.0f,0.0f,0.0f); 
	static FVector initFar = FVector(0.0f,0.0f,0.0f);    
	//static FVector initRatio = FVector(0.0f, 0.0f, 0.0f);
	static float initRatio = 0.0f;

	static FVector fixPos = FVector(0.0f,0.0f,0.0f);

	static FVector dragOffset; // 오브젝트 중심과 클릭 지점의 오프셋
	static FVector dragPlaneNormal = FVector(0,0,-1); // 드래그할 평면의 법선벡터
	 
	FVector eye = CameraComponent.GetPosition(); 
	FVector at = CameraComponent.GetFront(); 
	FVector up = CameraComponent.GetUp();


	FMatrix viewMatrix = FMatrix::MakeLookAt(eye,at,up);
	FMatrix projMatrix = FMatrix::MakePerspectiveMatrix(CameraComponent.GetFOV(),1.0f,0.1f,100.0f);
 	
	FMatrix invView; 
	viewMatrix.Inverse(invView);
	FMatrix invProj; 
	projMatrix.Inverse(invProj);

	////Translation
	//#pragma region Translation
	//// 마우스 클릭으로 오브젝트 선택 (피킹)
	//if(gInput.IsMouseDown(MouseButton::Left))
	//{
	//	PickID = RenderPickIDAndRead(gInput.GetX(), gInput.GetY());
	//	if(PickID > 0)
	//	{
	//		isPickingDragging = true;
	//		auto rootComponent = CSceneManager::Ins->GetScene().GetPrimitiveComponent(PickID)->GetOwner()->GetRootComponent();

	//		FVector modelPos = rootComponent->GetRelativeLocation();
	//		 
	//		FVector outNear;
	//		FRay mouseRay = FRay::ScreenToRay(gInput.GetX(), gInput.GetY(), invView, invProj,
	//								 ViewportInfo.Width, ViewportInfo.Height, initNear, initFar);
	//		 
	//		dragPlaneNormal = CameraComponent.GetPosition() - modelPos;
	//		dragPlaneNormal.Normalize();

	//		float t;
	//		if(FRay::RayPlaneHit(mouseRay, modelPos, dragPlaneNormal,initHit, t))
	//		{
	//			initPos = modelPos; // initHit;
	//			dragOffset = modelPos - initHit;  
	//			initRatio = (initHit - initNear).Length() / (initFar - initNear).Length();   
	//		}
	//	}
	//}

	//// 마우스 드래그로 오브젝트 이동
	//if(gInput.IsMouseDrag(MouseButton::Left) && isPickingDragging )
	//{  
	//	// 선택된 액터의 현재 Transform을 GUI 변수에 로드
	//	auto rootComponent = CSceneManager::Ins->GetScene().GetPrimitiveComponent(PickID)->GetOwner()->GetRootComponent();
	//	 
	//	// world 좌표 발생
	//	FVector curNear;
	//	FVector curFar;
	//	FRay mouseRay = FRay::ScreenToRay(gInput.GetX(),gInput.GetY(),invView,invProj,
	//							 ViewportInfo.Width,ViewportInfo.Height,curNear,curFar);

	//	FVector moveOffset = (curFar - curNear);
	//	FVector newPos = curNear + moveOffset * initRatio ;

	//	if(gInput.IsKeyDown('X') || gInput.IsKeyDown('Y') || gInput.IsKeyDown('Z'))
	//	{
	//		fixPos = newPos;
	//	} 

	//	if(gInput.IsKeyPressed('X') || gInput.IsKeyPressed('Y') || gInput.IsKeyPressed('Z'))
	//	{
	//		char axis = 0;
	//		
	//		if(gInput.IsKeyPressed('X'))
	//		{
	//			axis = 'X';
	//		}
	//		if(gInput.IsKeyPressed('Y'))
	//		{
	//			axis = 'Y';	
	//		}
	//		if(gInput.IsKeyPressed('Z'))
	//		{
	//			axis = 'Z';
	//		}
	//		switch(axis)
	//		{
	//		case 'X':
	//		{
	//			newPos.Y = fixPos.Y;
	//			newPos.Z = fixPos.Z;
	//		}
	//		break;

	//		case 'Y':
	//		{
	//			newPos.X = fixPos.X;
	//			newPos.Z = fixPos.Z; 
	//		}
	//		break;
	//		case 'Z':
	//		{ 
	//			newPos.X = fixPos.X;
	//			newPos.Y = fixPos.Y;
	//		}
	//		break;
	//		}
	//	}

	//	newPos += dragOffset;

	//	rootComponent->SetRelativeLocation(newPos);
	//}
	// 
	//if(gInput.IsMouseUp(MouseButton::Left))
	//{
	//	//PickActorID = RenderPickIDAndRead(-1, -1);
	//	isPickingDragging = false;
	//} 
	//#pragma endregion 


	//Translation
	#pragma region Scaling
	// 마우스 클릭으로 오브젝트 선택 (피킹)
	if(gInput.IsMouseDown(MouseButton::Left) && gInput.IsKeyPressed('V'))
	{
		PickID = RenderPickIDAndRead(gInput.GetX(),gInput.GetY());
		if(PickID > 0)
		{
			isPickingDragging = true;
			auto rootComponent = CSceneManager::Ins->GetScene().GetPrimitiveComponent(PickID)->GetOwner()->GetRootComponent();

			FVector modelPos = rootComponent->GetRelativeLocation();
			FVector4 modelScale = FVector4(rootComponent->GetRelativeScale3D(), 0.0f);
			
			FVector outNear;
			FRay mouseRay = FRay::ScreenToRay(gInput.GetX(),gInput.GetY(),invView,invProj,
									 ViewportInfo.Width,ViewportInfo.Height,initNear,initFar);

			dragPlaneNormal = CameraComponent.GetPosition() - modelPos;
			dragPlaneNormal.Normalize();
			        
			float t;
			if(FRay::RayPlaneHit(mouseRay,modelPos,dragPlaneNormal,initHit, t))
			{
				initPos = modelPos; // initHit;
				initScale = modelScale;

				dragOffset = modelPos - initHit;
				initRatio = (initHit - initNear).Length() / (initFar - initNear).Length();
			}
			 
		}
	}

	// 마우스 드래그로 오브젝트 이동
	if(gInput.IsMouseDrag(MouseButton::Left)  && gInput.IsKeyPressed('V') && isPickingDragging)
	{
		// 선택된 액터의 현재 Transform을 GUI 변수에 로드
		auto rootComponent = CSceneManager::Ins->GetScene().GetPrimitiveComponent(PickID)->GetOwner()->GetRootComponent();

		// world 좌표 발생
		FVector curNear;
		FVector curFar;
		FRay mouseRay = FRay::ScreenToRay(gInput.GetX(),gInput.GetY(),invView,invProj,
								 ViewportInfo.Width,ViewportInfo.Height,curNear,curFar);

		float factor = 1.0f; 
		float t;
		FVector relativeA = initHit - initPos;
		FVector curHit; 
		if(FRay::RayPlaneHit(mouseRay, initPos,dragPlaneNormal,curHit,t))
		{
			FVector relativeB = curHit - initPos;

			float check = (relativeA.Dot(relativeB)) / (relativeA.Dot(relativeA));
			factor = check - 1 ;

			UE_LOG("Factor: %.2f",factor);
			FVector4 axis = FVector4(1.0f,0.0f,0.0f,0.0f);
			// invLocalRotate = local matrix . inverse()
			
			auto rootComponent = CSceneManager::Ins->GetScene().GetPrimitiveComponent(PickID)->GetOwner()->GetRootComponent();
			
		
			FVector modelRot = rootComponent->GetRelativeRotation();
			FMatrix invRot; 
			FMatrix::MakeRotationXMatrix(modelRot.X).Inverse(invRot);

			// FVector weight = axis * invLocalRotate;
			// curScale = initScale + weight * facor ;
			FVector4 weight = axis * invRot;	 
			weight.Normalize();
			if(weight.Length3Squared() < 0)
			{
				weight *= -1.0f;
			}

			float scaleOffset = (curFar - curNear).Length();
			//	FVector newPos = curNear + moveOffset * initRatio ;

			FVector4 newScale = initScale + weight * factor * scaleOffset * initRatio;
			 
			UE_LOG("%.2f",initRatio);

			//UE_LOG("newScale: %.2f, %.2f, %.2f",newScale.X, newScale.Y, newScale.Z); 

			rootComponent->SetRelativeScale3D(FVector(newScale.X,1.0f,1.0f));
		} 
		 
	}

	if(gInput.IsMouseUp(MouseButton::Left) )
	{
		//PickActorID = RenderPickIDAndRead(-1, -1);
		isPickingDragging = false; 
	}
	#pragma endregion
}

#pragma endregion
#pragma region Create Release
CEngine::CEngine()
{
	//PCurrentScene = new CScene();
	gpCEngine = this;
	//ConsoleWindow::GetInstance().AddLog("hi");
	Fov = CameraComponent.GetFOV();
	//CameraComponent = UCameraComponent(); // 어차피 디폴트 생성자 호출하므로 노상관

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
	PSO::ReleasePSOResource();
	DeviceContext->OMSetRenderTargets(0, nullptr, nullptr);

	if (FrameBuffer)
	{
		FrameBuffer->Release();
		FrameBuffer = nullptr;
	}
	if (FrameBufferRTV)
	{
		FrameBufferRTV->Release();
		FrameBufferRTV = nullptr;
	}

	if (DeviceContext)
	{
		DeviceContext->Flush(); // �����ִ� GPU ���� ����
	}

	if (SwapChain)
	{
		SwapChain->Release();
		SwapChain = nullptr;
	}

	if (Device)
	{
		Device->Release();
		Device = nullptr;
	}

	if (DeviceContext)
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

	RECT rc = {0,0,1024,1024};             // 원하는 "클라이언트" 크기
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
	ImGui_ImplWin32_Init(HWnd);
	ImGui_ImplDX11_Init(Device,DeviceContext);

	return true;
}

#pragma endregion