#include "Platform.hpp"
#include <iostream>

Platform::Platform(float x, float y)
    : Hitbox(x, y, 0, 0), _speed(0, 0)
{
}

Platform::~Platform()
{
    //destroySprite(_sprite);
    _sprite = nullptr;
}


void Platform::loadTexture(std::string spritePath)
{
    _sprite = createSprite(spritePath.c_str());

    int w, h;
    getSpriteSize(_sprite, w, h);
    _size = Vec2(w , h);

}

void Platform::draw()
{
    drawSprite(_sprite, _pos._x, _pos._y);
}

void Platform::moveDown(float deltaTime)
{
    _pos._y += _speed._y * deltaTime;
}


void Platform::setSpeed(const Vec2 &speed)
{
    _speed = speed;
}

void Platform::setIsDissapearing(bool isDissapearing)
{
    _isDissapearing = isDissapearing;
}

void Platform::setIsSeen(bool isSeen)
{
    _isSeen = isSeen;
}

void Platform::startVisibilityCount()
{
    _ticksSinceLastSeen = getTickCount();
}

float Platform::getTimeSinceLastSeen()
{
    return float(getTickCount() - _ticksSinceLastSeen) / 1000;
}

bool Platform::isDissapearing()
{
    return _isDissapearing;
}

bool Platform::isSeen()
{
    return _isSeen;
}

Vec2 Platform::getSpeed()
{
    return _speed;
}
