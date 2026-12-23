#include "Projectile.hpp"
#include <algorithm>

Projectile::Projectile(float x, float y)
    : Hitbox(x, y, 0, 0), _speed(0), _direction(0 , 0)
{
}

Projectile::~Projectile()
{
}

void Projectile::draw()
{
    drawSprite(_sprite, _pos._x, _pos._y);
}

void Projectile::moveDown(float deltaTime)
{
    _pos._y += _moveDownSpeed * deltaTime;
}

void Projectile::loadTexture(std::string spritePath)
{
    _sprite = createSprite(spritePath.c_str());

    int w, h;
    getSpriteSize(_sprite, w, h);
    _size = Vec2(w , h);

}

void Projectile::move(float deltaTime)
{
    _pos._x += _direction._x * _speed * deltaTime;
    _pos._y += _direction._y * _speed * deltaTime;
    _flyDistance += std::abs(_direction._x * _speed * deltaTime);
    _flyDistance += std::abs(_direction._y * _speed * deltaTime);

    int w, h;
    getScreenSize(w, h);
    if(_pos._x > w)
        _pos._x -= w;
    if(_pos._x < 0)
        _pos._x += w;
    if(_pos._y > h)
        _pos._y -= h;
    if(_pos._y < 0)
        _pos._y += h;
}

Vec2 Projectile::getSpeed() const {
    return _speed;
}

Vec2 Projectile::getDirection() const {
    return _direction;
}

Sprite* Projectile::getSprite() const {
    return _sprite;
}

size_t Projectile::getFlyDistance() const
{
    return _flyDistance;
}

void Projectile::setMoveDownSpeed(int moveDownSpeed)
{
    _moveDownSpeed = moveDownSpeed;
}

// Setters
void Projectile::setSpeed(int speed) {
    _speed = speed;
}

void Projectile::setDirection(const Vec2& direction) {
    _direction = direction;
}

void Projectile::setSprite(Sprite* sprite) {
    _sprite = sprite;
    int w, h;
    getSpriteSize(_sprite, w, h);
    setSize({w, h});
}
