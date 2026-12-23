#include "Vec2.hpp"
#include "Hitbox.hpp"
#include "../Framework/inc/Framework.h"
#include <string>

#ifndef PROJECTILE_H
#define PROJECTILE_H

class Projectile : public Hitbox
{
private:
    float _flyDistance = 0;
    int _speed;
    int _moveDownSpeed;
    Vec2 _direction;
    Sprite *_sprite;
public:
    Projectile(float x = 0 , float y = 0);
    ~Projectile();
    void loadTexture(std::string SpritePath);
    void draw();
    void moveDown(float deltaTime); 

    // Getters
    Vec2 getSpeed() const;
    Vec2 getDirection() const;
    Sprite* getSprite() const;
    size_t getFlyDistance() const;

    // Setters
    void setMoveDownSpeed(int moveDownSpeed);
    void setSpeed(int speed);
    void setDirection(const Vec2& direction);
    void setSprite(Sprite* sprite);

    void move(float deltaTime);
};

#endif