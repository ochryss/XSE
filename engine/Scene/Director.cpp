#include "Director.h"
#include "Scene.h"
#include <algorithm>
#include <string>

namespace xse {
    Director::Director() {
        deltaTime = 0;
        framePercent = 0;
    }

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
        deltaTime = 1.0/60.0;
        framePercent = 1;

        // Scenes with low SortDepth updates earlier
        std::stable_sort(m_Scenes.begin(), m_Scenes.end(), [](const Scene* a, const Scene* b) {
            return a->SortDepth < b->SortDepth;
        });

        for (int i = 0; i<m_Scenes.size(); i++) {
            auto& scene = m_Scenes[i];
            if (!scene->deleted) {
                scene->AlwaysUpdate();
                if (!scene->paused) {
                    scene->Update();
                }
            }
        }

        for (int i = 0; i<m_Scenes.size(); i++) {
            if (m_Scenes[i]->deleted) {
                delete m_Scenes[i];
                m_Scenes.erase(m_Scenes.begin()+i);
                i--;
            }
        }
    }

    void Director::UnlockedUpdate(double deltaTime_) {
        deltaTime = deltaTime_;
        framePercent = 1;

        // Scenes with low SortDepth updates earlier
        std::stable_sort(m_Scenes.begin(), m_Scenes.end(), [](const Scene* a, const Scene* b) {
            return a->SortDepth < b->SortDepth;
        });

        for (int i = 0; i<m_Scenes.size(); i++) {
            auto& scene = m_Scenes[i];
            if (!scene->deleted) {
                scene->AlwaysUnlockedUpdate(deltaTime_);
                if (!scene->paused) {
                    scene->UnlockedUpdate(deltaTime_);
                }
            }
        }
    }

    void Director::Render(double deltaTime_, double framePercent_) {
        deltaTime = deltaTime_;
        framePercent = framePercent_;

        // Scenes with high SortDepth renders earlier
        std::stable_sort(m_Scenes.begin(), m_Scenes.end(), [](const Scene* a, const Scene* b) {
            return a->SortDepth > b->SortDepth;
        });

        for (Scene* scene : m_Scenes) {
            if (!scene->hidden) {
                scene->Render(deltaTime, framePercent);
            }
        }
    }
}