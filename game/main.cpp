#include "Event/Event.h"
#include "Event/KeyboardEvent.h"
#include "Input/Input.h"
#include "Input/InputType.h"
#include "Scene/Component.h"
#include "Scene/Entity.h"
#include "Scene/Scene.h"
#include "Utils/BenchmarkSystem.h"
#include "XSE.h"

#include "Benchmark/DebugComponent.h"
#include <cassert>
#include <string>
#include <vector>
using namespace xse;

namespace game {
    class GameTest : public Application {
        public:
            Scene* benchmarkScene;
            BenchmarkSystem System{{
                .initialAmount = 10'000,
                .linearIncrement = 0,
                .maximumAmount = 500'000
            }};

        public:
            GameTest(ApplicationSpecification spec) : Application(spec) {}

            void OnInitialization() override {
                Director* director = GetDirector();

                benchmarkScene = director->CreateScene("ECS TEST", 2);
                System.Start(benchmarkScene);

                Scene* debugScene = director->CreateScene("DEBUG SCENE", 1);
                debugScene->Create<DebugComponent>("ECS TEST");
            }

            void OnUpdate() override {
                if (benchmarkScene->paused) return;
                System.Update();
            }

            void OnEvent(Event &event) override {
                EventDispatcher dispatcher(event);

                dispatcher.Dispatch<WindowCloseEvent>([this](WindowCloseEvent& e) {
                    Terminate();
                });

                dispatcher.Dispatch<KeyPressEvent>([this](KeyPressEvent& e) {
                    switch (e.GetKey()) {
                        case xse::KeyCode::Enter: {
                            assert(benchmarkScene);
                            benchmarkScene->paused = !benchmarkScene->paused;
                            break;
                        }
                        default: break;
                    }
                });
            }
    };
}

Application* xse::CreateApplication(int argc, char **argv) {
    return new game::GameTest({
        .title = "Test"
    });
}