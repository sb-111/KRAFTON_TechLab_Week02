#pragma once

#include "Typedef.h"
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>

#include "CScene.h"
#include "FVector.h"
#include "Log.h"

using namespace std;

enum class EComponentType
{
	USceneComponent = 0,
	UCamera = 1,
};
class CSceneManager
{
public:
	const static string UScenePositionNameKey;
	const static string USceneRotationNameKey;
	const static string USceneScaleNameKey;
	const static FString ActorNameKey;
	const static FString USceneComponentNameKey;
	const static FString CurSceneNameKey;
	const static FString SceneNamesKey;
	const static FString SceneFolderPath;
	const static FString SceneManagerInfoPath;
	const static FString DefaultSceneName;

	static CSceneManager* Ins;

private:
	FString CurSceneName;
	TArray<FString> SceneNames;
	CScene Scene;

public:

	void Init();
	const FString& GetCurSceneName() const
	{
		return CurSceneName;
	}
	const FString* GetSceneNames(int& size) const
	{
		size = SceneNames.size();
		return SceneNames.data();
	}
	bool CreateScene(const string& sceneName);
	bool LoadScene(const string& sceneName);
	bool SaveScene();
	bool RemoveScene();

	CScene& GetScene()
	{
		return Scene;
	}

private:
	void LoadSceneManagerInfo();
	void SaveSceneManagerInfo();
	bool CheckExistSceneFileName(const FString& sceneName);
	bool CheckExistSceneFilePath(const FString& sceneFilePath);

	static string GetSceneFilePath(const FString& sceneName);
};