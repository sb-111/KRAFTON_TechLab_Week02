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

//ImGui
#include "ImGui/imgui.h"
#include "ImGui/imgui_internal.h"
#include "ImGui/imgui_impl_dx11.h"
#include "imGui/imgui_impl_win32.h"

#include "FVertex.h"
#include "FVector.h"

//input
#include "InputManager.h"
 
//�׽�Ʈ��
FVertex triangle_vertices[] =
{
	{  {0.0f,  1.0f, 0.0f},  {1.0f, 0.0f, 0.0f, 1.0f} }, // Top vertex (red)
	{  {1.0f, -1.0f, 0.0f},  {0.0f, 1.0f, 0.0f, 1.0f} }, // Bottom-right vertex (green)
	{ {-1.0f, -1.0f, 0.0f},  {0.0f, 0.0f, 1.0f, 1.0f} }  // Bottom-left vertex (blue)
};

//TODO 
FVertex cube_vertices[] =
{
	// +X (Right, red)
	{ {+1, -1, -1}, {1,0,0,1} }, { {+1, +1, -1}, {1,0,0,1} }, { {+1, +1, +1}, {1,0,0,1} },
	{ {+1, -1, -1}, {1,0,0,1} }, { {+1, +1, +1}, {1,0,0,1} }, { {+1, -1, +1}, {1,0,0,1} },

	// -X (Left, green)
	{ {-1, -1, +1}, {0,1,0,1} }, { {-1, +1, +1}, {0,1,0,1} }, { {-1, +1, -1}, {0,1,0,1} },
	{ {-1, -1, +1}, {0,1,0,1} }, { {-1, +1, -1}, {0,1,0,1} }, { {-1, -1, -1}, {0,1,0,1} },

	// +Y (Top, blue)
	{ {-1, +1, -1}, {0,0,1,1} }, { {-1, +1, +1}, {0,0,1,1} }, { {+1, +1, +1}, {0,0,1,1} },
	{ {-1, +1, -1}, {0,0,1,1} }, { {+1, +1, +1}, {0,0,1,1} }, { {+1, +1, -1}, {0,0,1,1} },

	// -Y (Bottom, yellow)
	{ {-1, -1, +1}, {1,1,0,1} }, { {-1, -1, -1}, {1,1,0,1} }, { {+1, -1, -1}, {1,1,0,1} },
	{ {-1, -1, +1}, {1,1,0,1} }, { {+1, -1, -1}, {1,1,0,1} }, { {+1, -1, +1}, {1,1,0,1} },

	// +Z (Front, magenta)
	{ {-1, -1, +1}, {1,0,1,1} }, { {+1, -1, +1}, {1,0,1,1} }, { {+1, +1, +1}, {1,0,1,1} },
	{ {-1, -1, +1}, {1,0,1,1} }, { {+1, +1, +1}, {1,0,1,1} }, { {-1, +1, +1}, {1,0,1,1} },

	// -Z (Back, cyan)
	{ {+1, -1, -1}, {0,1,1,1} }, { {-1, -1, -1}, {0,1,1,1} }, { {-1, +1, -1}, {0,1,1,1} },
	{ {+1, -1, -1}, {0,1,1,1} }, { {-1, +1, -1}, {0,1,1,1} }, { {+1, +1, -1}, {0,1,1,1} },
};
 
// 정점 4개 (사각형)
FVertex quad_vertices[] =
{
	
	{{-1.0f,1.0f,1.0f},{1.0f,0.0f,0.0f,1.0f}}, // Top-left (red)
	{{1.0f,1.0f,1.0f},{0.0f,1.0f,0.0f,1.0f}}, // Top-right (green)
	{{1.0f,-1.0f,1.0f},{0.0f,0.0f,1.0f,1.0f}}, // Bottom-right (blue)

	{{1.0f,-1.0f,1.0f},{0.0f,0.0f,1.0f,1.0f}}, // Bottom-right (blue)
	{{-1.0f,-1.0f,1.0f},{1.0f,1.0f,0.0f,1.0f}},  // Bottom-left (yellow)
	{{-1.0f,1.0f,1.0f},{1.0f,0.0f,0.0f,1.0f}}, // Top-left (red)
};
////////////Have to move to Camera.h////////////

struct Ray
{
	FVector Origin ;
	FVector Dir;
};

Ray ScreenToRay(int mouseX,int mouseY,
				const FMatrix& invView,const FMatrix& invProj,
				float viewportW,float viewportH, FVector& outNear, FVector& outFar)
{
	auto ndc = [&](float x,float y,float z)
	{
		float nx = 2.0f * (x / viewportW) - 1.0f;
		float ny = 1.0f - 2.0f * (y / viewportH);

		return FVector4(nx,ny,z,1.0f);
	};

	FVector4 pNear = ndc((float)mouseX, (float)mouseY, 0.0f);
	FVector4 pFar = ndc((float)mouseX,(float)mouseY,1.0f);
	    
	auto Unproject = [&](FVector4 p)
	{
		FVector4 v = p *invProj;  
		FVector4 w = v * invView;
		w /= w.W;
		return FVector(w.X,w.Y,w.Z);
	};

	FVector nearWS = Unproject(pNear);
	FVector farWS = Unproject(pFar);

	outNear = nearWS;
	outFar = farWS;

	Ray r;
	r.Origin = nearWS;
	r.Dir = (farWS - nearWS);
	r.Dir.Normalize();
	
	return r; 
}

bool RayPlaneHit(const Ray& r,const FVector& p0, FVector& N,FVector& outHit, float& outT)
{
	// normal dot ( p - p )  
	N.Normalize();

	float denom = N.Dot(r.Dir);
	
	if(abs(denom) < 1e-10) return false;
	
	float dew =(p0 - r.Origin).Dot(N);

	float t = dew / denom;
	if(t < 0.0f) return false;
	
	outHit = r.Origin + r.Dir * t;
	outT = t;

	return true;
}
//
//bool RayPlaneHit(const Ray& r, const FVector& p0, FVector& N, FVector& outHit, float& outT)
//{
//    N.Normalize();
//    float denom = N.Dot(r.Dir);
//    
//    if(abs(denom) < 1e-10) return false;
//    
//    float planeD = N.Dot(p0);        // 평면까지의 거리
//    float t = (planeD - N.Dot(r.Origin)) / denom;
//    if(t < 0.0f) return false;
//    
//    outHit = r.Origin + r.Dir * t;
//    outT = t;
//    return true;
//}

////////////////////////////////////////////////
 
extern LRESULT ImGui_ImplWin32_WndProcHandler(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam); 
CEngine* CEngine::gpCEngine = nullptr; 

InputManager gInput = InputManager::Get();

LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	return CEngine::gpCEngine->MsgProc(hWnd, message, wParam, lParam);
}

LRESULT CEngine::MsgProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
	if (ImGui_ImplWin32_WndProcHandler(hWnd, message, wParam, lParam))
	{
		return true;
	}
	 
	gInput.ProcessMessage(message,wParam,lParam);
	
	switch (message)
	{
	case WM_DESTROY:
		// signal the the app should quit
		PostQuitMessage(0);
		break;
	default:
		return DefWindowProc(hWnd, message, wParam, lParam);
	}

	return 0;
}


CEngine::CEngine()
{
	//PCurrentScene = new CScene();
	gpCEngine = this;
	  
}

CEngine::~CEngine()
{
	gpCEngine = nullptr;

	//delete PCurrentScene; 
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();

	Release();
}

bool CEngine::Init(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{
	if(!InitWindow(hInstance, hPrevInstance, lpCmdLine, nShowCmd))
		return false;
	if (!InitD3D())
		return false;
	if (!InitImGui())
		return false; 

	return true;
}
void CEngine::Load()
{
	D3DUtil::CreateCBuffer(&CommonCBuffer,sizeof(FCommonConstantBuffer));
	D3DUtil::CreateCBuffer(&PickingCBuffer,sizeof(FObjectPicking)); 
	SceneManager = new CSceneManager();
	PSO::InitPSOResource();
}


FVector modelPos;
FVector modelRot;
FVector modelScale = FVector(1,1,1);

static bool bFourView = true;

void CEngine::UpdateGUI()
{
	//UE_LOG("%d",PickTest);

	//cam
	ImGui::SliderFloat3("camPos (x,y,z)",&CamPos.X,-10,10);
	ImGui::SliderFloat3("camRot(x,y,z)",&CamRot.X,-10,10);

	ImGui::Text("%d",PickActorID);
	if(PickedActor != nullptr)
	{
		FVector pos = PickedActor->GetRootComponent()->GetRelativeLocation();
		FVector rot = PickedActor->GetRootComponent()->GetRelativeRotation();
		FVector scale = PickedActor->GetRootComponent()->GetRelativeScale3D();

		//transform
		ImGui::SliderFloat3("modelPos (x,y,z)",&pos.X,-4.0f,4.0f,"%.3f");
		ImGui::SliderFloat3("modelRot(x,y,z)",&rot.X,-180.0f,180.0f,"%.3f");
		ImGui::SliderFloat3("modelScale(x,y,z)",&scale.X,-4.0f,4.0f,"%.3f");

		PickedActor->GetRootComponent()->SetRelativeLocation(pos);
		PickedActor->GetRootComponent()->SetRelativeRotation(rot);
		PickedActor->GetRootComponent()->SetRelativeScale3D(scale);
	}
	

	//SceneEditor
	//오브젝트 생성
	//오브젝트 제거
	//씬 변경
	//씬 생성
	//씬 제거
	if(ImGui::Button("Create Actor"))
	{
		SceneManager->GetScene().CreateActor();
	}
	if(ImGui::Button("Remove Actor"))
	{
		SceneManager->GetScene().DestroyActor();
	}

	if(ImGui::Button("Save Scene"))
	{
		SceneManager->SaveScene();
	}
	
	if(ImGui::Button("Create Scene"))
	{

	}
	if(ImGui::Button("Remove Scene"))
	{


	}
	ImGui::Begin("Viewport Mode");
	ImGui::Checkbox("4 Viewports (Ortho+Persp)",&bFourView);
	ImGui::End();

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

			if (msg.message == WM_QUIT)
			{
				bIsExit = true;
				break;
			}
		} 

		Update(ImGui::GetIO().DeltaTime); // Update

		Render(); // Render
		  
		//basic movement  

		// ImGui Update
		ImGui_ImplDX11_NewFrame();
		ImGui_ImplWin32_NewFrame();
		ImGui::NewFrame();

		// ImGui UI ��Ʈ�� �߰��� ImGui::NewFrame()�� ImGui::Render() ���̿�
		ImGui::Begin("Jungle Property Window");
		ImGui::Text("Hello Jungle World!");

		UpdateGUI(); // �߰������� ����� GUI

        bool bConsoleDraw = true;
		ConsoleWindow::GetInstance().Draw("Example: Console", &bConsoleDraw);

		ImGui::End(); 
		ImGui::Render();

		ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

		gInput.EndFrame();
		SwapChain->Present(1, 0); 
	}

	return true;
}
 
bool CEngine::InitWindow(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nShowCmd)
{ 
	WCHAR WindowClass[] = L"JungleWindowClass";
	 
	WCHAR Title[] = L"Game Tech Lab";
	 
	WNDCLASSW wndClass = { 0, WndProc, 0, 0, 0, 0, 0, 0, 0, WindowClass };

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
	 
	//CreateVertexBuffer(triangle_vertices, sizeof(triangle_vertices));
	CreateVertexBuffer(cube_vertices, &CubeVertexBuffer, sizeof(cube_vertices));
	CreateVertexBuffer(quad_vertices, &QuadVertexBuffer, sizeof(quad_vertices)); 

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
	ImGui_ImplDX11_Init(Device, DeviceContext);

	return true;
}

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
	SceneManager->GetScene().RenderPickingScene();  
	 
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

void CEngine::Update(float deltaTime)
{
	if(gInput.IsMouseDown(MouseButton::Left))
	{
		if(PickActorID != 0)
		{
			PickedActor = SceneManager->GetScene().SceneActors[PickActorID - 1];
		}
	}

	static int selectedActorIndex = 0;
	static bool isPickingDragging = false; 
	static FVector initPos = FVector(0.0f,0.0f,0.0f);
	static FVector initHit = FVector(0.0f,0.0f,0.0f);
	static FVector initNear = FVector(0.0f,0.0f,0.0f); 
	static FVector initFar = FVector(0.0f,0.0f,0.0f);    
	static FVector initRatio = FVector(0.0f, 0.0f, 0.0f);
	static FVector fixPos = FVector(0.0f,0.0f,0.0f);

	static FVector dragOffset; // 오브젝트 중심과 클릭 지점의 오프셋
	static FVector dragPlaneNormal = FVector(0,0,-1); // 드래그할 평면의 법선벡터

	// 현재 카메라 행렬 계산 (Render()에서 사용하는 것과 동일)
	FVector eye = FVector(0,0,-10);
	FVector at = FVector::FRONT;
	FVector up = {0.0f,1.0f,0.0f};
	FMatrix viewMatrix = FMatrix::MakeLookAt(eye,at,up);
	FMatrix projMatrix = FMatrix::MakePerspectiveMatrix(90.0f,1.0f,0.1f,100.0f); 
	//FMatrix projMatrix = FMatrix::MakeOrthographicMatrix(-10, 10, -10, 10, 0.1f, 100.0f); 
	
	FMatrix invView; 
	viewMatrix.Inverse(invView);
	FMatrix invProj; 
	projMatrix.Inverse(invProj);

	//Translation
	#pragma region Translation
	// 마우스 클릭으로 오브젝트 선택 (피킹)
	if(gInput.IsMouseDown(MouseButton::Left))
	{
		PickActorID = RenderPickIDAndRead(gInput.GetX(), gInput.GetY()); 
		if(PickActorID > 0)
		{
			isPickingDragging = true;

			auto* rootComponent = SceneManager->GetScene().SceneActors[PickActorID - 1]->GetRootComponent();
			modelPos = rootComponent->GetRelativeLocation();
			 
			FVector outNear;
			Ray mouseRay = ScreenToRay(gInput.GetX(), gInput.GetY(), invView, invProj,
									 ViewportInfo.Width, ViewportInfo.Height, initNear, initFar);
			 
			float t;
			if(RayPlaneHit(mouseRay, modelPos, dragPlaneNormal,initHit, t))
			{
				initPos = modelPos; // initHit;
				dragOffset = FVector(0.0f, 0.0f, 0.0f);//  modelPos - initHit; 
				initRatio = (initHit - initNear) / (initFar - initNear);   
			}
		}
	}

	// 마우스 드래그로 오브젝트 이동
	if(gInput.IsMouseDrag(MouseButton::Left) && isPickingDragging &&
		SceneManager && selectedActorIndex < SceneManager->GetScene().SceneActors.size())
	{

		// 선택된 액터의 현재 Transform을 GUI 변수에 로드
		auto* rootComponent = SceneManager->GetScene().SceneActors[PickActorID - 1]->GetRootComponent();
		 
		// world 좌표 발생
		FVector curNear;
		FVector curFar;
		Ray mouseRay = ScreenToRay(gInput.GetX(),gInput.GetY(),invView,invProj,
								 ViewportInfo.Width,ViewportInfo.Height,curNear,curFar);

		FVector moveOffset = (curFar - curNear);
		FVector newPos = curNear + moveOffset * initRatio ;

		if(gInput.IsKeyDown('X') || gInput.IsKeyDown('Y') || gInput.IsKeyDown('Z'))
		{
			fixPos = newPos;
		} 

		if(gInput.IsKeyPressed('X') || gInput.IsKeyPressed('Y') || gInput.IsKeyPressed('Z'))
		{
			char axis = 0;
			
			if(gInput.IsKeyPressed('X'))
			{
				axis = 'X';
			}
			if(gInput.IsKeyPressed('Y'))
			{
				axis = 'Y';	
			}
			if(gInput.IsKeyPressed('Z'))
			{
				axis = 'Z';
			}
			switch(axis)
			{
			case 'X':
			{
				newPos.Y = fixPos.Y;
				newPos.Z = fixPos.Z;
			}
			break;

			case 'Y':
			{
				newPos.X = fixPos.X;
				newPos.Z = fixPos.Z; 
			}
			break;
			case 'Z':
			{ 
				newPos.X = fixPos.X;
				newPos.Y = fixPos.Y;
			}
			break;
			}
		}

		rootComponent->SetRelativeLocation(newPos);  
	}
	 
	if(gInput.IsMouseUp(MouseButton::Left))
	{
		//PickActorID = RenderPickIDAndRead(-1, -1);
		isPickingDragging = false;
	} 
	#pragma endregion Translation
	

	//Rotation  
	if(gInput.IsMouseDown(MouseButton::Right))
	{
		PickActorID = RenderPickIDAndRead(gInput.GetX(),gInput.GetY());
		if(PickActorID > 0)
		{
			isPickingDragging = true;

			auto* rootComponent = SceneManager->GetScene().SceneActors[PickActorID - 1]->GetRootComponent();
			modelPos = rootComponent->GetRelativeLocation();

			FVector outNear;
			Ray mouseRay = ScreenToRay(gInput.GetX(),gInput.GetY(),invView,invProj,
									 ViewportInfo.Width,ViewportInfo.Height,initNear,initFar);

			float t;
			if(RayPlaneHit(mouseRay,modelPos,dragPlaneNormal,initHit,t))
			{
				initPos = modelPos; // initHit;
				dragOffset = FVector(0.0f,0.0f,0.0f);//  modelPos - initHit; 
				initRatio = (initHit - initNear) / (initFar - initNear);
			}
		}
	}

	// 마우스 드래그로 오브젝트 회전
	if(gInput.IsMouseDrag(MouseButton::Right) && isPickingDragging &&
		SceneManager && selectedActorIndex < SceneManager->GetScene().SceneActors.size())
	{

		// 선택된 액터의 현재 Transform을 GUI 변수에 로드
		auto* rootComponent = SceneManager->GetScene().SceneActors[PickActorID - 1]->GetRootComponent();

		// world 좌표 발생
		FVector curNear;
		FVector curFar;
		Ray mouseRay = ScreenToRay(gInput.GetX(),gInput.GetY(),invView,invProj,
								 ViewportInfo.Width,ViewportInfo.Height,curNear,curFar);

		FVector moveOffset = (curFar - curNear);
		FVector newPos = curNear + moveOffset * initRatio ;
		 
		rootComponent->SetRelativeLocation(newPos);
	}

	if(gInput.IsMouseUp(MouseButton::Right))
	{
		//PickActorID = RenderPickIDAndRead(-1, -1);
		isPickingDragging = false;
	}


}

void CEngine::Render()
{
	//CommonConstantBuffer
	DeviceContext->ClearRenderTargetView(FrameBufferRTV,ClearColor);
	DeviceContext->ClearDepthStencilView(DepthStencilView,D3D11_CLEAR_DEPTH,1.0f,0);
	DeviceContext->OMSetRenderTargets(1,&FrameBufferRTV,DepthStencilView);
	DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

	const float W = ViewportInfo.Width;
	const float H = ViewportInfo.Height;

	D3D11_VIEWPORT vp[4] = {};
	vp[0] = {0.0f, 0.0f,			W / 2.0f, H / 2.0f, 0.0f, 1.0f};
	vp[1] = {W / 2.0f, 0.0f,		W / 2.0f, H / 2.0f, 0.0f, 1.0f};
	vp[2] = {0.0f, H / 2.0f,		W / 2.0f, H /2.0f, 0.0f, 1.0f};
	vp[3] = {W / 2.0f, H / 2.0f,	W / 2.0f, H /2.0f, 0.0f, 1.0f};
	 
	FVector eye = FVector(0,0,-10);
	FVector at = FVector::FRONT;
	FVector up = {0.0f,1.0f,0.0f};
	
	const FVector eyeTop    = {0,10,0};  // XZ 보기
	const FVector atTop		= FVector::DOWN;
	const FVector upTop     = {0,0,1};

	const FVector eyeFront  = {0,0,-10}; // XY 보기
	const FVector atFront	= FVector::FRONT;
	const FVector upFront   = {0,1,0};

	const FVector eyeRight  = {10,0,0};  // YZ 보기
	const FVector atRight	= FVector::LEFT;
	const FVector upRight	= {0,1,0};

	auto Ortho = [&](float w,float h)
	{
		const float ratio = w / h;
		const float halfH = h * 0.5f;
		const float halfW = w * 0.5f;

		return  FMatrix::MakeOrthographicMatrix(-halfW, halfW, -halfH,halfH, 0.1f,100.0f);
	};

	auto Persp = [&](float fovy, float ratio, float zNear, float zFar)
	{
		return FMatrix::MakePerspectiveMatrix(fovy, ratio, zNear, zFar);
	};

	FCommonConstantBuffer commonCBufferData;
	if(!bFourView)
	{
		commonCBufferData.View = FMatrix::MakeLookAt(eye,at,up);
		commonCBufferData.Perspective = Persp(90.0f, 1.0f,0.1f,100.0f); 
		//commonCBufferData.Perspective = FMatrix::MakeOrthographicMatrix(-10,10,-10,10,0.1f,100.0f);

		D3DUtil::CBufferUpdate(DeviceContext,CommonCBuffer,commonCBufferData);

		DeviceContext->VSSetConstantBuffers(1,1,&CommonCBuffer);
		DeviceContext->VSSetConstantBuffers(PICKING_CBUFFER,1,&PickingCBuffer);

		DeviceContext->PSSetConstantBuffers(PICKING_CBUFFER,1,&PickingCBuffer);

		//DeviceContext->OMSetRenderTargets(1,&FrameBufferRTV,DepthStencilView); 
		//DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
		DeviceContext->RSSetViewports(1,&ViewportInfo);

		// for문 돌면서 actor 그리기 
		UINT offset = 0;
		DeviceContext->IASetVertexBuffers(0,1,&CubeVertexBuffer,&Stride,&offset);
		SceneManager->GetScene().RenderScene();
	}
	else
	{
		for(int i = 0; i < 4; i++)
		{
			switch(i)
			{
			case 0:
			{
				commonCBufferData.View = FMatrix::MakeLookAt(eyeFront, atFront,upFront);
				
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

				commonCBufferData.Perspective = Ortho(halfW * 2.0f, halfH * 2.0f);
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

			//DeviceContext->OMSetRenderTargets(1,&FrameBufferRTV,DepthStencilView); 
			//DeviceContext->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);

			DeviceContext->RSSetViewports(1,&vp[i]);
			// for문 돌면서 actor 그리기 
			UINT offset = 0;
			DeviceContext->IASetVertexBuffers(0,1,&CubeVertexBuffer,&Stride,&offset);
			SceneManager->GetScene().RenderScene();
		}


	}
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