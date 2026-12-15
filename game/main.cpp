#include "Math/Vector2.h"
#include "XSE.h"

#include "Benchmark/BenchmarkComponent.h"
#include "Benchmark/DebugComponent.h"
#include <string>
using namespace xse;

namespace game {
    class GameTest : public Application {
        private:
            int m_BenchmarkCount = 1'000;

        public:
            GameTest(ApplicationSpecification spec) : Application(spec) {}

            void OnInitialization() override {
                Director* director = GetDirector();

                for (int i = 1; i <= m_BenchmarkCount; i++) {
                    Scene* scene = director->CreateScene("ECS TEST", 2);
                        for (int j = 1; j <= m_BenchmarkCount; j++) {
                        float speed = ((float)j/m_BenchmarkCount);

                        scene->Create<BenchmarkComponent>(
                            Vector2(0, 0),
                            Vector2(speed, speed)
                        );
                    }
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