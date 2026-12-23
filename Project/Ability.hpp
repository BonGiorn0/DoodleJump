#include "../Framework/inc/Framework.h"
#include "Hitbox.hpp"
#include "Observer.hpp"

#ifndef ABILITY_H
#define ABILITY_H

class Ability : public Hitbox
{
protected:
    Vec2 _speed;
    Vec2 _speedBoost;
    float _durationTime;
    Sprite *_sprite;
    bool _isShield;
public:
    Ability(/* args */);
    Ability(Vec2 speedBoost, float duration, bool isShield);
    ~Ability();

    void notify(Observer &al);
    void draw();
    void moveDown(float deltaTime); 

    // Getters
    Vec2 getSpeedBoost() const; 
    size_t getDurationTime() const;
    Sprite *getSprite() const;
    bool isShield() const;
    
    // Setters
    void setSprite(Sprite *sprite);
    void setSpeed(const Vec2 &speed);
    void setSpeedBoost(const Vec2& speedBoost);
    void setDurationTime(float durationTime);
    void setIsShield(bool shield); // Setter for isShield

};

#endif