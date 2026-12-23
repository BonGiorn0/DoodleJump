#include "Monster.hpp"

Monster::Monster(float x, float y)
    :Hitbox(x, y, 0, 0), _speed(0, 0), _sprite(NULL)
{
}

Monster::~Monster()
{
    //destroySprite(_sprite);
    _sprite = NULL;
}

void Monster::moveDown(float deltaTime)
{
    _pos._y += _speed._y * deltaTime;
}


void Monster::setTexture(Sprite *sprite)
{
    _sprite = sprite;

    int w, h;
    getSpriteSize(_sprite, w, h);
    _size = Vec2(w , h);

}

void Monster::draw()
{
    drawSprite(_sprite, _pos._x, _pos._y);
}

void Monster::setSpeed(const Vec2 &speed)
{
    _speed = speed;
}