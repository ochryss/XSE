#include "Data/PlayerComponent.h"
#include "XSE.h"

#include "Data/Data.h"
#include "Data/DebugComponent.h"
#include "Data/PlayerComponent.h"
#include <string>
using namespace xse;

namespace game {
    class GameTest : public Application {
        private:
            PlayerData* m_PlayerData;

        public:
            GameTest(ApplicationSpecification spec) : Application(spec) {}

            void OnInitialization() override {
                Director* director = GetDirector();
                m_PlayerData = new PlayerData({144, 74}, {16, 16}, 0);

                Scene* scene = director->CreateScene("ECS TEST", 2);
                Entity* player = scene->CreateEntity();
                scene->CreateComponent<PlayerComponent>(player, m_PlayerData);

                Scene* debugScene = director->CreateScene("DEBUG SCENE", 1);
                debugScene->Create<DebugComponent>(m_PlayerData);
                debugScene->hidden = true;
            }

            void OnEvent(Event &event) override {
                EventDispatcher dispatcher(event);

                dispatcher.Dispatch<WindowCloseEvent>([this](WindowCloseEvent& e) {
                    Terminate();
                });
            }
    };
}

Application* xse::CreateApplication(int argc, char **argv) {
    return new game::GameTest({
        .title = "Test"
    });
}