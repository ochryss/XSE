#include "Math/Color.h"
#include "Math/Vector2.h"
#include "Scene/Entity.h"
#include "XSE.h"

#include "Benchmark/BenchmarkComponent.h"
#include "Benchmark/DebugComponent.h"
#include <string>
using namespace xse;

namespace game {
    class GameTest : public Application {
        private:
            int m_BenchmarkCount = 100'000;

        public:
            GameTest(ApplicationSpecification spec) : Application(spec) {}

            void OnInitialization() override {
                Director* director = GetDirector();

                Scene* scene = director->CreateScene("ECS TEST", 2);
                Entity* controller = scene->CreateEntity();
                for (int j = 1; j <= m_BenchmarkCount; j++) {
                    float speed = ((float)j/m_BenchmarkCount);

                    scene->CreateComponent<BenchmarkComponent>(controller,
                        Vector2(0, 0),
                        Vector2(speed, speed),
                        Colors::White
                    );
                }
                
                Scene* debugScene = director->CreateScene("DEBUG SCENE", 1);
                debugScene->Create<DebugComponent>("ECS TEST");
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