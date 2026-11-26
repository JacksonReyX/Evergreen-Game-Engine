#pragma once
#include "../ECS/ECS.h"
#include "../Components/TextComponent.h"


class TextInteractionSystem : public System {
    public: TextInteractionSystem() {
        requiredComponent<TextComponent>();
    }
};