#pragma once
#include "CSceneManager.h"
#include "Json.hpp" //무조건 cpp에 있어야함
#include "CEngine.h"
#include "UCubeComponent.h"
#include "UPlaneComponent.h"
#include "USphereComponent.h"
//씬매니저 json 정보구조
//CurSceneName : ""
//SceneNames : ["", "", ""]

//Actor에서 URootComponent부터 DFS로 생성
// 	FVector RelativeLocation;
//	FVector RelativeRotation;
//	FVector RelativeScale3D;
//씬 정보구조
//Actors
//	USceneComponent
//		type : 
//		pos : x, y, z
//		rot : x, y, z
//		scale : x, y, z
//	USceneComponent
//		type : 
//		pos : x, y, z 
//		rot : x, y, z
//		scale : x, y, z
//		USceneComponent
//			type : 
//			pos: x, y, z
//			rot : x, y, z
//			scale : x, y, z

using namespace json;

const string EComponentTypeNameKey = "EComponentType";
const string CSceneManager::UScenePositionNameKey = "RelativeLocation";
const string CSceneManager::USceneRotationNameKey = "RelativeRotation";
const string CSceneManager::USceneScaleNameKey = "RelativeScale3D";
const string CSceneManager::ActorNameKey = "Actors";
const string CSceneManager::USceneComponentNameKey = "USceneComponent";
const string CSceneManager::CurSceneNameKey = "CurSceneName";
const string CSceneManager::SceneNamesKey = "SceneNames";
const string CSceneManager::SceneFolderPath = ".\\Scene\\";
const string CSceneManager::SceneManagerInfoPath = ".\\Scene\\SceneManagerInfo.txt";
const string CSceneManager::DefaultSceneName = "DefaultScene";
const string CSceneManager::TypeName = "Type";

CSceneManager* CSceneManager::Ins = nullptr;

void CSceneManager::Init()
{
	LoadSceneManagerInfo();
}



bool CSceneManager::CreateScene(const string& sceneName)
{
	string sceneFilePath = GetSceneFilePath(sceneName);
	if(CheckExistSceneFilePath(sceneFilePath) == true)
	{
		UE_LOG(("File already exists. FilePath : " + sceneFilePath).c_str());
		return false;
	}

	//씬 기본 JSON
	JSON sceneJson;
	JSON cameraJson;
	cameraJson = CSceneManager::USceneComponentNameKey;
	cameraJson[CSceneManager::USceneComponentNameKey][EComponentTypeNameKey] = (int)EComponentType::UCamera;
	cameraJson[CSceneManager::USceneComponentNameKey][CSceneManager::UScenePositionNameKey] = json::Array(0.0f, 0.0f, -10.0f);
	cameraJson[CSceneManager::USceneComponentNameKey][CSceneManager::USceneRotationNameKey] = json::Array(0.0f,0.0f,0.0f,1.0f);
	cameraJson[CSceneManager::USceneComponentNameKey][CSceneManager::USceneScaleNameKey] = json::Array(1.0f,1.0f,1.0f);
	cameraJson[CSceneManager::USceneComponentNameKey][CSceneManager::TypeName] = "UCamera";
	JSON actorJson;
	actorJson = CSceneManager::USceneComponentNameKey;
	actorJson[CSceneManager::USceneComponentNameKey][EComponentTypeNameKey] = (int)EComponentType::UCubeComponent;
	actorJson[CSceneManager::USceneComponentNameKey][CSceneManager::UScenePositionNameKey] = json::Array(0.0f,0.0f,0.0f);
	actorJson[CSceneManager::USceneComponentNameKey][CSceneManager::USceneRotationNameKey] = json::Array(0.0f,0.0f,0.0f,1.0f);
	actorJson[CSceneManager::USceneComponentNameKey][CSceneManager::USceneScaleNameKey] = json::Array(1.0f,1.0f,1.0f);
	cameraJson[CSceneManager::USceneComponentNameKey][CSceneManager::TypeName] = "UCubeComponent";
	sceneJson.append(cameraJson);
	sceneJson.append(actorJson);

	//씬 파일 생성 및 기본 JSON 입력
	ofstream createSceneFileSteam(sceneFilePath);
	createSceneFileSteam << sceneJson;
	createSceneFileSteam.close();
	SceneNames.push_back(sceneName);
	SaveSceneManagerInfo();
	UE_LOG(("Create Scene Success. FilePath : " + sceneFilePath).c_str());
	return true;
}

bool CSceneManager::LoadScene(const string& sceneName)
{
	string sceneFilePath = GetSceneFilePath(sceneName);
	if(CheckExistSceneFilePath(sceneFilePath) == false)
	{
		UE_LOG(("Scene File None. FilePath : " + sceneFilePath).c_str());
		return false;
	}
	ifstream sceneReadStream(sceneFilePath);
	if (sceneReadStream.is_open())
	{
		stringstream ss;
		ss << sceneReadStream.rdbuf();
		JSON sceneInfoJson = JSON::Load(ss.str());

		Scene.ClearScene();
		CurSceneName = sceneName;
		SaveSceneManagerInfo();
		for(auto& j : sceneInfoJson.ArrayRange())
		{
			int componentType = j[USceneComponentNameKey][EComponentTypeNameKey].ToInt();
			EComponentType type = (EComponentType)(componentType);

			JSON positionJson = j[USceneComponentNameKey][UScenePositionNameKey];
			JSON rotationJson = j[USceneComponentNameKey][USceneRotationNameKey];
			JSON scaleJson = j[USceneComponentNameKey][USceneScaleNameKey];
			cout<<j[USceneComponentNameKey][EComponentTypeNameKey]<<endl;
			cout<<positionJson<<endl;
			cout<<positionJson[2]<<endl;
			FVector pos;
			FQuaternion rot;
			FVector scale;
			pos.X = positionJson[0].ToFloat();
			pos.Y = positionJson[1].ToFloat();
			pos.Z = positionJson[2].ToFloat();
			rot.X = rotationJson[0].ToFloat();
			rot.Y = rotationJson[1].ToFloat();
			rot.Z = rotationJson[2].ToFloat();
			rot.W = rotationJson[3].ToFloat();
			scale.X = scaleJson[0].ToFloat();
			scale.Y = scaleJson[1].ToFloat();
			scale.Z = scaleJson[2].ToFloat();
			switch(type)
			{
			case EComponentType::UCubeComponent:
			{
				AActor* actor = Scene.CreateActor<UCubeComponent>();
				actor->GetRootComponent()->SetRelativeLocation(pos);
				actor->GetRootComponent()->SetRotation(rot);
				actor->GetRootComponent()->SetRelativeScale3D(scale);
			}
			break;
			case EComponentType::USphereComponent:
			{
				AActor* actor = Scene.CreateActor<USphereComponent>();
				actor->GetRootComponent()->SetRelativeLocation(pos);
				actor->GetRootComponent()->SetRotation(rot);
				actor->GetRootComponent()->SetRelativeScale3D(scale);
			}
			break;
			case EComponentType::UPlaneComponent:
			{
				AActor* actor = Scene.CreateActor<UPlaneComponent>();
				actor->GetRootComponent()->SetRelativeLocation(pos);
				actor->GetRootComponent()->SetRotation(rot);
				actor->GetRootComponent()->SetRelativeScale3D(scale);
			}
			break;
			case EComponentType::UCamera:
			{
				CEngine::gpCEngine->CameraComponent.SetPosition(pos);
				CEngine::gpCEngine->CameraComponent.SetRotation(rot);
			}
			break;
			}
		}

		UE_LOG(("Scene Open Success. SceneName : " + sceneName).c_str());

		return true;
	}
	else
	{
		UE_LOG(("Scene Open Failed. FilePath : " + sceneFilePath).c_str());
		return false;
	}
}
bool CSceneManager::SaveScene()
{
	//씬 기본 JSON
	FVector camPos = CEngine::gpCEngine->CEngine::gpCEngine->CameraComponent.GetPosition();
	FQuaternion camRot = CEngine::gpCEngine->CEngine::gpCEngine->CameraComponent.GetRotation();

	JSON sceneJson;
	JSON cameraJson;
	cameraJson = CSceneManager::USceneComponentNameKey;
	cameraJson[CSceneManager::USceneComponentNameKey][EComponentTypeNameKey] = (int)EComponentType::UCamera;
	cameraJson[CSceneManager::USceneComponentNameKey][CSceneManager::UScenePositionNameKey] = json::Array(camPos.X,camPos.Y,camPos.Z);
	cameraJson[CSceneManager::USceneComponentNameKey][CSceneManager::USceneRotationNameKey] = json::Array(camRot.X,camRot.Y,camRot.Z, camRot.W);
	cameraJson[CSceneManager::USceneComponentNameKey][CSceneManager::USceneScaleNameKey] = json::Array(1.0f,1.0f,1.0f);
	cameraJson[CSceneManager::USceneComponentNameKey][CSceneManager::TypeName] = "UCamera"; // 저장이 되는 코드
	sceneJson.append(cameraJson);
	int actorCount=0;
	const AActor*const* actorArray = Scene.GetActorsArray(actorCount);
	
	for(int i=0;i<actorCount;i++)
	{
		JSON actorJson;
		FVector pos = actorArray[i]->GetRootComponent()->GetRelativeLocation();
		FQuaternion rot =  actorArray[i]->GetRootComponent()->GetRelativeQuaternion();
		FVector scale = actorArray[i]->GetRootComponent()->GetRelativeScale3D();
		actorJson = CSceneManager::USceneComponentNameKey;
		actorJson[CSceneManager::USceneComponentNameKey][EComponentTypeNameKey] = (int)actorArray[i]->GetRootComponent()->GetClass()->GetEType();
		actorJson[CSceneManager::USceneComponentNameKey][CSceneManager::UScenePositionNameKey] = json::Array(pos.X,pos.Y,pos.Z);
		actorJson[CSceneManager::USceneComponentNameKey][CSceneManager::USceneRotationNameKey] = json::Array(rot.X,rot.Y,rot.Z, rot.W);
		actorJson[CSceneManager::USceneComponentNameKey][CSceneManager::USceneScaleNameKey] = json::Array(scale.X,scale.Y,scale.Z);
		const FString typeName = actorArray[i]->GetRootComponent()->GetClass()->GetName();
		const char* typeNameCStr = typeName.c_str();
		actorJson[CSceneManager::USceneComponentNameKey][CSceneManager::TypeName] = typeNameCStr; // 저장이 안되는 코드
		sceneJson.append(actorJson);
	}

	
	ofstream createSceneFileSteam(GetSceneFilePath(CurSceneName));
	createSceneFileSteam << sceneJson;
	createSceneFileSteam.close();
	
	return true;
}

bool CSceneManager::RemoveScene()
{
	if(remove(GetSceneFilePath(CurSceneName).c_str()) == 0)
	{
		UE_LOG(("Remove Scene Success. SceneName : " + CurSceneName).c_str());

		int sceneNameCount = SceneNames.size();
		if(sceneNameCount == 1)
		{
			SceneNames.clear();
			Scene.ClearScene();
			CurSceneName = "";
			SaveSceneManagerInfo();
		}
		else
		{
			bool removed = false;
			for(int i=0;i<sceneNameCount;i++)
			{
				if(removed)
				{
					SceneNames[i - 1] = SceneNames[i];
				}
				if(SceneNames[i] == CurSceneName)
				{
					removed = true;
				}
			}
			SceneNames.resize(sceneNameCount - 1);
			Scene.ClearScene();
			LoadScene(SceneNames[0]);
		}

		return true;
	}
	else
	{
		UE_LOG(("Remove Scene Failed. SceneName : " + CurSceneName).c_str());
		return false;
	}
}

void CSceneManager::LoadSceneManagerInfo()
{
	//씬매니저 정보 적힌 파일 찾기
	ifstream sceneMangerInfoReadStream(SceneManagerInfoPath);
	
	//파일 없을경우
	if(sceneMangerInfoReadStream.is_open() == false)
	{
		//씬매니저 정보 적힌 파일 생성
		ofstream createFileStream(SceneManagerInfoPath);
		JSON sceneManagerInfoJson;

		//씬매니저 정보 초기 데이터 세팅
		sceneManagerInfoJson[CurSceneNameKey] = DefaultSceneName;
		createFileStream.close();
		CurSceneName = DefaultSceneName;
		CreateScene(DefaultSceneName);
	}
	else
	{
		//씬 매니저 정보 읽기
		stringstream ss;
		ss << sceneMangerInfoReadStream.rdbuf();
		JSON sceneManagerInfoJson = JSON::Load(ss.str());
		CurSceneName = sceneManagerInfoJson[CurSceneNameKey].ToString();
		for(auto& j : sceneManagerInfoJson[SceneNamesKey].ArrayRange())
		{
			SceneNames.push_back(j.ToString());
		}
		sceneMangerInfoReadStream.close();


		int sceneNameCount = SceneNames.size();
		if(sceneNameCount <= 0)
		{
			cout << "SceneNameCount is zero" << endl;
			return;
		}

	}
}

void CSceneManager::SaveSceneManagerInfo()
{
	//씬매니저 정보 적힌 파일 찾기
	ofstream sceneMangerInfoWriteStream(SceneManagerInfoPath);

	//파일 없을경우
	if(sceneMangerInfoWriteStream.good() == false)
	{
		UE_LOG(("SceneManagerInfo File Open Error : "+SceneManagerInfoPath).c_str());
		return;
	}

	JSON sceneManagerInfoJson;
	sceneManagerInfoJson[CurSceneNameKey] = CurSceneName;
	JSON sceneNamesJson;
	for(FString& sceneName : SceneNames)
	{
		sceneManagerInfoJson[SceneNamesKey].append(sceneName);
	}
	sceneMangerInfoWriteStream << sceneManagerInfoJson;
	sceneMangerInfoWriteStream.close();
	UE_LOG("SceneManagerInfo File Save");

}
bool CSceneManager::CheckExistSceneFileName(const string& sceneName)
{
	ifstream sceneNamesReadStream(GetSceneFilePath(sceneName));
	return sceneNamesReadStream.good();
}
bool CSceneManager::CheckExistSceneFilePath(const string& sceneFilePath)
{
	ifstream sceneNamesReadStream(sceneFilePath);
	return sceneNamesReadStream.good();
}



string CSceneManager::GetSceneFilePath(const string& sceneName)
{
	string path = SceneFolderPath;
	path.append(sceneName + ".Scene");
	return path;
}
