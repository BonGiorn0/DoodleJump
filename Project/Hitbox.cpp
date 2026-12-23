
#include "Hitbox.hpp"

Hitbox::Hitbox(float posX, float posY, float sizeX, float sizeY)
    : _pos(posX, posY), _size(sizeX, sizeY) {}

Hitbox::~Hitbox() {}

// AABB collision method
bool Hitbox::checkCollision(const Hitbox& other) const {
    // Check for collision along X-axis
    bool collisionX = _pos._x + _size._x > other.getPosition()._x &&
                      other.getPosition()._x + other.getSize()._x > _pos._x;

    // Check for collision along Y-axis
    bool collisionY = _pos._y + _size._y > other.getPosition()._y &&
                      other.getPosition()._y + other.getSize()._y > _pos._y;

    // Collision occurred if both X and Y collisions happened
    return collisionX && collisionY;
}

// Getters
Vec2 Hitbox::getPosition() const {
    return _pos;
}

Vec2 Hitbox::getSize() const {
    return _size;
}

void Hitbox::setPosition(const Vec2& pos) {
    _pos = pos;
}

void Hitbox::setSize(const Vec2& size) {
    _size = size;
}
