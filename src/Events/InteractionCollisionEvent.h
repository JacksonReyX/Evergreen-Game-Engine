#pragma once
#include "../ECS/ECS.h"
#include "../EventBus/Event.h"

class InteractableCollisionEvent : public Event {
public:
    Entity a;
    Entity b;
    InteractableCollisionEvent(Entity a_, Entity b_) : a(a_), b(b_) {}
};