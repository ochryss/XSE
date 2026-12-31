#include "Component.h"
#include "Entity.h"
#include "Scene.h"
#include "Director.h"

namespace xse {
    Component::Component() {
        // TODO
    }

    double Component::DeltaTime() {
        return director->deltaTime;
    }

    double Component::FramePercent() {
        return director->framePercent;
    }

    double Component::TimeScale() {
        return timescale;
    }

    Scene* Component::GetScene(std::string name) {
        return director->FindScene(name);
    }

    void Component::Destroy() {
        if (!entity) return;
        scene->DestroyEntity(entity);
    }

    void Component::Remove() {
        scene->DestroyComponent(this);
    }
}