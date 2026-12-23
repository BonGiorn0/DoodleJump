#include "Ability.hpp"

Ability::Ability()
    :Hitbox(0,0,0,0)
{
}

Ability::Ability(Vec2 speedBoost, float duration, bool isShield)
    : Hitbox(0,0,0,0), _speedBoost(speedBoost), 
    _durationTime(duration), _isShield(isShield)
{}

Ability::~Ability()
{
}

void Ability::notify(Observer &al)
{
    al.listen(this);
}


Vec2 Ability::getSpeedBoost() const {
    return _speedBoost;
}

size_t Ability::getDurationTime() const {
    return _durationTime;
}

Sprite *Ability::getSprite() const
{
    return _sprite;
}

void Ability::setSprite(Sprite *sprite){
    _sprite = sprite;
    int w, h;
    getSpriteSize(_sprite, w, h);
    setSize(Vec2(w, h));
}

void Ability::draw(){
    drawSprite(_sprite, _pos._x, _pos._y);
}

void Ability::moveDown(float deltaTime)
{
    _pos._y += _speed._y * deltaTime;
}

void Ability::setSpeedBoost(const Vec2& speedBoost) {
    _speedBoost = speedBoost;
}

void Ability::setSpeed(const Vec2 &speed)
{
    _speed = speed;
}

void Ability::setDurationTime(float durationTime) {
    _durationTime = durationTime;
}

bool Ability::isShield() const {
    return _isShield;
}

// Setter for isShield
void Ability::setIsShield(bool shield) {
    _isShield = shield;
}
