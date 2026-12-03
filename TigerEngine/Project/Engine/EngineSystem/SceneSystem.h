#pragma once
#include "pch.h"
#include "../Scene/Scene.h"
#include <map>
#include <vector>
#include "System/Singleton.h"

class SceneSystem : public Singleton<SceneSystem>
{
public:
    SceneSystem(token) {};
    ~SceneSystem() = default;

    void LoadSavedScenes();
    void CheckSceneChange();
    void BeforUpdate();
    void UpdateScene(float deltaTime);
    void FixedUpdateScene(float deltaTime);
    void LateUpdateScene(float deltaTime);

	std::shared_ptr<Scene> GetSceneByIndex(int index);
	void AddScene();
	void AddScene(const std::shared_ptr<Scene>& scene);
	std::shared_ptr<Scene> GetCurrentScene();

    int GetSceneCount();
    void ChangeSceneByIndex(int index);
    void RequestSceneLoad(const std::string& path);

    bool isSceneChanging = false;

private:
	std::map<int, std::shared_ptr<Scene>> scenes;
	std::shared_ptr<Scene> currentScene{};

    std::map<int, std::string> unloadedScenePaths;
    std::string pendingScenePath;
    int nextSceneIndex = -1;
    int currSceneIndex = -1;
};

namespace SceneUtil
{
    inline GameObject* GetObjectByName(std::string name) { return SceneSystem::Instance().GetCurrentScene()->GetGameObjectByName(name); }
    inline GameObject* CreateGameObject(std::string name = "nonamed") { return SceneSystem::Instance().GetCurrentScene()->AddGameObjectByName(name); }
    inline std::vector<GameObject*> GetObjectsByName(const std::string& name) { return SceneSystem::Instance().GetCurrentScene()->GetGameObjectsByName(name); }
}