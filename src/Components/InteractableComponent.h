#pragma once

struct InteractableComponent
{
    //Defines size of interactable box
    //This box acts as a collider but to check if an object can be interacted with
    //Does not affect physics at all and can be placed separate from a collider
    raylib::Vector2 offset_;
    raylib::Vector2 size_;

    InteractableComponent(
        raylib::Vector2 size = raylib::Vector2(0, 0),
        raylib::Vector2 offset = raylib::Vector2(0,0)
    )
        : size_(size), offset_(offset)
    {
    }
};
