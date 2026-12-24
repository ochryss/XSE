#include "Component.h"
#include "Entity.h"
#include <algorithm>

namespace xse {
    Component::Component() {
        // TODO
    }

    void Component::Destroy() {
        if (!entity) return;
        scene->DestroyEntity(entity);
    }

    void Component::Remove() {
        if (!entity) return;

        auto& componentList = entity->components;
        auto it = std::find(componentList.begin(), componentList.end(), this);

        if (it != componentList.end())
            componentList.erase(it);

        delete this;
    }
}