#include "Director.h"
#include "Core/Logger.h"
#include "SDL3/SDL_stdinc.h"
#include "SDL3/SDL_timer.h"
#include "Scene.h"
#include <algorithm>
#include <string>

namespace xse {
    Director::Director() {}
    Director::~Director() {
        for (Scene* scene : m_Scenes) {
            delete scene;
        }

        m_Scenes.clear();
    }

    Scene* Director::CreateScene(std::string name, double sortDepth) {
        Scene* scene = new Scene();
        scene->name = name;
        scene->SortDepth = sortDepth;
        scene->director = this;

        m_Scenes.push_back(scene);
        return scene;
    }

    Scene* Director::FindScene(std::string name) {
        for (Scene* scene : m_Scenes) {
            if (scene->name == name)
                return scene;
        }

        return nullptr;
    }

    void Director::Update() {
        // Scenes with low SortDepth updates earlier
        std::stable_sort(m_Scenes.begin(), m_Scenes.end(), [](const Scene* a, const Scene* b) {
            return a->SortDepth < b->SortDepth;
        });

        for (Scene* scene : m_Scenes) {
            scene->always_update();
            if (!scene->paused) {
                scene->update();
            }
        }
    }

    void Director::UnlockedUpdate(double deltaTime) {
        // Scenes with low SortDepth updates earlier
        std::stable_sort(m_Scenes.begin(), m_Scenes.end(), [](const Scene* a, const Scene* b) {
            return a->SortDepth < b->SortDepth;
        });

        for (Scene* scene : m_Scenes) {
            scene->always_unlocked_update(deltaTime);
            if (!scene->paused) {
                scene->unlocked_update(deltaTime);
            }
        }
    }

    void Director::Render(double deltaTime) {
        // Scenes with high SortDepth renders earlier
        std::stable_sort(m_Scenes.begin(), m_Scenes.end(), [](const Scene* a, const Scene* b) {
            return a->SortDepth > b->SortDepth;
        });

        for (Scene* scene : m_Scenes) {
            if (!scene->hidden) {
                scene->render(deltaTime);
            }
        }
    }
}