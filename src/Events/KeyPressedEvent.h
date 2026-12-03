#pragma once
#include "../EventBus/Event.h"
#import "raylib.h"
#include "raylib-cpp.hpp"
#include <SFML/Window.hpp>


class KeyPressedEvent : public Event {
public:

    int pressed_key_;
    GameState* gameState_;

    KeyPressedEvent(int pressed_key, GameState* gameState) : pressed_key_(pressed_key), gameState_(gameState) {}
};

