#include "SceneSystem.h"
#include "../Util/PathHelper.h"
#include <algorithm>

namespace fs = std::filesystem;

void SceneSystem::LoadSavedScenes()
{
    auto sceneDir = PathHelper::FindDirectory("Assets/Scenes");
    if (!sceneDir) return;

    std::vector<fs::path> sceneFiles;
    for (const auto& entry : fs::directory_iterator(*sceneDir))
    {
        if (!entry.is_regular_file()) continue;
        if (entry.path().extension() == ".json")
        {
            sceneFiles.push_back(entry.path());
        }
    }

    std::sort(sceneFiles.begin(), sceneFiles.end());
    for (const auto& path : sceneFiles)
    {
        unloadedScenePaths.emplace(GetSceneCount(), path.string());
        AddScene();
    }
}

void SceneSystem::CheckSceneChange()
{
    if (!pendingScenePath.empty() && currentScene)
    {
        auto path = std::move(pendingScenePath);
        pendingScenePath.clear();
        currentScene->LoadToJson(path);
        return;
    }

    if (nextSceneIndex != currSceneIndex) // 씬 전환 감지
    {
        auto it = scenes.find(nextSceneIndex);
        if (it == scenes.end()) return;

        const int previousIndex = currSceneIndex;
        auto previousScene = currentScene;
        if (previousIndex != -1 && previousScene)
            previousScene->CloseScene();

        currSceneIndex = it->first;
        currentScene = it->second;
        const auto path = unloadedScenePaths.find(currSceneIndex);
        if (path != unloadedScenePaths.end())
        {
            if (!currentScene->LoadToJson(path->second))
            {
                currSceneIndex = previousIndex;
                currentScene = previousScene;
                if (previousIndex != -1 && currentScene)
                    currentScene->OpenScene();
                nextSceneIndex = currSceneIndex;
                return;
            }
            unloadedScenePaths.erase(path);
        }
        else
        {
            currentScene->OpenScene();
        }
    }
}

void SceneSystem::BeforUpdate()
{
    if (scenes.empty()) return;
    if (!currentScene) return;

    currentScene->CheckDestroy();
}

void SceneSystem::UpdateScene(float deltaTime)
{
    if (scenes.empty()) return; // 씬 없어서 터지는거 방지
    if (!currentScene) return;

    currentScene->OnUpdate(deltaTime);
}

void SceneSystem::FixedUpdateScene(float deltaTime)
{
    if (scenes.empty()) return; // 씬 없어서 터지는거 방지
    if (!currentScene) return;

    currentScene->OnFixedUpdate(deltaTime);
}

void SceneSystem::LateUpdateScene(float deltaTime)
{
    if (scenes.empty()) return; // 씬 없어서 터지는거 방지
    if (!currentScene) return;

    currentScene->OnLateUpdate(deltaTime);
}

std::shared_ptr<Scene> SceneSystem::GetSceneByIndex(int index)
{
    return scenes.find(index)->second;
}

void SceneSystem::AddScene()
{
    AddScene(std::make_shared<Scene>());
}

void SceneSystem::AddScene(const std::shared_ptr<Scene>& scene)
{
    if (!scene) return;
    scenes.insert({static_cast<int>(scenes.size()), scene});
    if (!currentScene) currentScene = scene;
}

std::shared_ptr<Scene> SceneSystem::GetCurrentScene()
{
    return currentScene;
}

int SceneSystem::GetSceneCount()
{
    return static_cast<int>(scenes.size());
}

void SceneSystem::ChangeSceneByIndex(int index)
{
    if (index < 0 || index >= GetSceneCount()) return;

    pendingScenePath.clear();
    nextSceneIndex = index;
}

void SceneSystem::RequestSceneLoad(const std::string& path)
{
    if (path.empty()) return;

    nextSceneIndex = currSceneIndex;
    pendingScenePath = path;
}
