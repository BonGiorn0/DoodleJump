#include "Hitbox.hpp"
#include "../Framework/inc/Framework.h"
#include <string>

#ifndef PLAYER_H
#define PLAYER_H

class Player : public Hitbox
{
private:
    Vec2 _speed;
    Vec2 _gunDirection;
    Sprite *_bodySprite;
    Sprite *_gunSprite;
    //Vec2 _bodySize;
    Vec2 _gunSize;
    bool _isImune;
public:
    Player();
    ~Player();
    void moveSideway(float deltaTime, bool moveRight);
    void fallDown(float deltaTime);
    void draw();
    void loadTextures(std::string bodySpritePath, std::string gunSpritePath);


    //Setters
    void setPosition(const Vec2& pos);
    void setSpeed(const Vec2& speed);
    void setGunDirection(const Vec2& gunDirection);
    void setBodySprite(Sprite* bodySprite);
    void setGunSprite(Sprite* gunSprite);
    void setImune(bool isImune);

    // Getters
    Vec2 getPosition() const;
    Vec2 getSpeed() const;
    Vec2 getGunDirection() const;
    Sprite* getBodySprite() const;
    Sprite* getGunSprite() const;
    bool isImune();
};

#endif