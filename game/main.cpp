#include "Event/KeyboardEvent.h"
#include "Input/InputType.h"
#include "Math/Color.h"
#include "Math/Vector2.h"
#include "Scene/Entity.h"
#include "Scene/Scene.h"
#include "XSE.h"

#include "Benchmark/BenchmarkComponent.h"
#include "Benchmark/DebugComponent.h"
#include <cassert>
#include <string>
using namespace xse;

namespace game {
    class GameTest : public Application {
        public:
            Scene* benchmarkScene;

        public:
            GameTest(ApplicationSpecification spec) : Application(spec) {}

            void OnInitialization() override {
                Director* director = GetDirector();

                benchmarkScene = director->CreateScene("ECS TEST", 2);
                Scene* debugScene = director->CreateScene("DEBUG SCENE", 1);
                debugScene->Create<DebugComponent>("ECS TEST");
            }

            void OnEvent(Event &event) override {
                EventDispatcher dispatcher(event);

                dispatcher.Dispatch<WindowCloseEvent>([this](WindowCloseEvent& e) {
                    Terminate();
                });

                dispatcher.Dispatch<KeyPressEvent>([this](KeyPressEvent& e) {
                    switch (e.GetKey()) {
                        case xse::KeyCode::Enter: {
                            Scene* scene = GetDirector()->FindScene("ECS TEST");
                            assert(scene);

                            scene->paused = !scene->paused;
                            break;
                        }
                        case xse::KeyCode::Insert: {
                            benchmarkScene->Create<BenchmarkComponent>(
                                Vector2(0, 0),
                                Vector2(1, 1),
                                Colors::White
                            );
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