#include "CUIManager.h"
#include "Log.h"
#include "CEngine.h"
#include "CHeapManager.h"
#include "UObject.h"
#include "UCubeComponent.h"
#include "USphereComponent.h"
#include "UPlaneComponent.h"

const FString ActorName[] = {"Cube","Sphere","ParentTest"};
CUIManager* CUIManager::Ins = nullptr;

void CUIManager::DrawInspector()
{
	
	ImGui::Begin("Inspector");
	//UE_LOG("%d",PickTest);

	//Heap And ObjCount
	FString memSizeStr = "HeapMemory Size : " + to_string(CHeapManager::AllocMemory);
	FString memCountStr = "HeapMemory Count : " + to_string(CHeapManager::AllocCount);
	FString objCountStr = "UObject Count : " + to_string(UObject::GetUObjectCount());
	ImGui::Text(memSizeStr.c_str());
	ImGui::Text(memCountStr.c_str());
	ImGui::Text(objCountStr.c_str());

	//cam
	ImGui::Text("Cam Edit");
	float fov = CEngine::gpCEngine->CameraComponent.GetFOV();
	FVector camPos = CEngine::gpCEngine->CameraComponent.GetPosition();
	FVector camRot = CEngine::gpCEngine->CameraComponent.GetEulerDegree();
	if(ImGui::SliderFloat("FOV",&fov,10.0f,90.0f,"%.3f"))
	{
		CEngine::gpCEngine->CameraComponent.SetFOV(fov);
	}
	if(ImGui::SliderFloat3("camPos (x,y,z)",&camPos.X,-10,10))
	{
		CEngine::gpCEngine->CameraComponent.SetPosition(camPos);
	}
	if(ImGui::SliderFloat3("camRot(x,y,z)",&camRot.X,-10,10))
	{
		CEngine::gpCEngine->CameraComponent.SetEulerDegree(camRot);
	}
	 
	//Transform
	ImGui::Dummy(ImVec2(0.0f,20.0f));
	ImGui::Text("Transform Edit");
	FString pickIDText = "PickID : "+ to_string(CEngine::gpCEngine->GetPickID());
	ImGui::Text(pickIDText.c_str());
	UPrimitiveComponent* pickedPrimitive = CEngine::gpCEngine->GetPickedPrimitive();
	if(pickedPrimitive != nullptr)
	{
		FVector pos = pickedPrimitive->GetRelativeLocation();
		FVector rot = pickedPrimitive->GetRelativeEulerDegree();
		FVector originRot = rot;
		FVector scale = pickedPrimitive->GetRelativeScale3D();

		//transform
		ImGui::DragFloat3("modelPos (x,y,z)",&pos.X);
		ImGui::DragFloat3("modelRot(x,y,z)",&rot.X);
		ImGui::DragFloat3("modelScale(x,y,z)",&scale.X);

		if(rot.X!= originRot.X)
		{
			//해당 각도만큼 right로 회전
			pickedPrimitive->AddRotationAxisDegree(pickedPrimitive->GetRight(),rot.X - originRot.X);
		}
		if(rot.Y!= originRot.Y)
		{
			//해당 각도만큼 right로 회전
			pickedPrimitive->AddRotationAxisDegree(pickedPrimitive->GetUp(),rot.Y - originRot.Y);
		}
		if(rot.Z!= originRot.Z)
		{
			//해당 각도만큼 right로 회전
			pickedPrimitive->AddRotationAxisDegree(pickedPrimitive->GetForward(),rot.Z - originRot.Z);
		}
		pickedPrimitive->SetRelativeLocation(pos);
		pickedPrimitive->SetRelativeScale3D(scale);
	}

	CScene& curScene = CSceneManager::Ins->GetScene();
	ImGui::Dummy(ImVec2(0.0f,20.0f));
	ImGui::Text("Actor Edit");
	if(ImGui::Button("Create Cube"))
	{
		curScene.CreateActor<UCubeComponent>();
	}
	if(ImGui::Button("Create Sphere"))
	{
		curScene.CreateActor<USphereComponent>();
		//curScene.TestCreateSphere();
	}
	if(ImGui::Button("Create Plane"))
	{
		curScene.CreateActor<UPlaneComponent>();
	}
	if(ImGui::Button("Create Parent"))
	{
		curScene.TestCreateTestParent();
	}
	if(pickedPrimitive != nullptr)
	{
		if(ImGui::Button("Remove Actor"))
		{
			curScene.DestroySceneComponent(pickedPrimitive);
		}
	}

	ImGui::Dummy(ImVec2(0.0f,20.0f));
	ImGui::Text("Scene Edit");
	FString sceneNameText = "CurSceneName : " + CSceneManager::Ins->GetCurSceneName();
	ImGui::Text(sceneNameText.c_str());


	//씬 매니저에서 씬 목록정보 가져오고
	//현재 씬 이름 가져오고
	//씬 추가 시 목록정보에 추가되야하고
	//씬 제거 시 목록 정보에서 제거되어야하고 현재 씬일경우 현재 씬 클리어 처리
	//씬이 없어도 돌아가도록 만들 필요가 있네
	int sceneNameCount = 0;
	const FString* sceneNames = CSceneManager::Ins->GetSceneNames(sceneNameCount);
	static std::string selectedSceneName = CSceneManager::Ins->GetCurSceneName();
	if(ImGui::BeginCombo("Scene Inven",selectedSceneName.c_str()))
	{
		for(int i=0;i<sceneNameCount;i++)
		{
			bool isSelected = selectedSceneName == sceneNames[i].c_str();
			if(ImGui::Selectable(sceneNames[i].c_str(),isSelected))
			{
				selectedSceneName = sceneNames[i].c_str();
			}
			if(isSelected)
			{
				ImGui::SetItemDefaultFocus();
			}
		}
		ImGui::EndCombo();
	}

	static char SceneNameBuf[128] = "";
	ImGui::InputText("Create Scene Name",SceneNameBuf,IM_ARRAYSIZE(SceneNameBuf));
	if(ImGui::Button("Save Scene"))
	{
		CSceneManager::Ins->SaveScene();
	}
	if(ImGui::Button("Load Scene"))
	{
		CSceneManager::Ins->LoadScene(selectedSceneName);
	}
	if(ImGui::Button("Create Scene"))
	{
		if(SceneNameBuf[0] =='\0')
		{
			UE_LOG("Create Scene Name is Empty");
		} else
		{
			CSceneManager::Ins->CreateScene(SceneNameBuf);
		}
	}
	if(ImGui::Button("Remove Scene"))
	{
		CSceneManager::Ins->RemoveScene();
		selectedSceneName = CSceneManager::Ins->GetCurSceneName();
	}


	ImGui::Dummy(ImVec2(0.0f,20.0f));
	ImGui::Checkbox("4 Viewports (Ortho+Persp)",&CEngine::gpCEngine->bFourView);

	InspectorPos = ImGui::GetWindowPos();
	InspectorSize = ImGui::GetWindowSize();

}

bool CUIManager::IsMouseInGUI(float mouseX, float mouseY)
{
	ImVec2 inspectorMax = ImVec2(InspectorPos.x + InspectorSize.x, InspectorPos.y + InspectorSize.y);
	ImVec2 consoleMax = ImVec2(ConsolePos.x + ConsoleSize.x,ConsolePos.y + ConsoleSize.y);

	ImVec2 mousePos(mouseX,mouseY);
	if(CheckAABB(mousePos,InspectorPos,inspectorMax))
	{
		return true;
	}
	if(CheckAABB(mousePos,ConsolePos,consoleMax))
	{
		return true;
	}

	return false;
}


void CUIManager::DrawConsole()
{
	bool bConsoleDraw = true;
	ConsoleWindow::GetInstance().Draw("Example: Console",&bConsoleDraw);
	ConsolePos = ConsoleWindow::GetInstance().GetConsoleWindowPos();
	ConsoleSize = ConsoleWindow::GetInstance().GetConsoleWindowSize();
	
}
void CUIManager::DrawGUI()
{
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();

	DrawInspector();
	DrawConsole();

	ImGui::End();
	ImGui::Render();

	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}
bool CUIManager::CheckAABB(ImVec2& pos,ImVec2& min,ImVec2& max)
{
	return !(pos.x < min.x || pos.x > max.x || pos.y < min.y || pos.y > max.y);
}