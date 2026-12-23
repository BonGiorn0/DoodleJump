#include "Vec2.hpp"

#ifndef HITBOX_H
#define HITBOX_H

class Hitbox {
protected:
    Vec2 _pos;
    Vec2 _size;

public:
    Hitbox(float posX, float posY, float sizeX, float sizeY);
    ~Hitbox();

    // AABB collision method
    bool checkCollision(const Hitbox& other) const;

    // Getters
    Vec2 getPosition() const;
    Vec2 getSize() const;

    void setPosition(const Vec2& pos);
    void setSize(const Vec2& size);
};

#endif // HITBOX_H
