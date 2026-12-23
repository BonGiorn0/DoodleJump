#include "Turret.hpp"

Turret::Turret()
    : _pos(0,0), _projectiles(NULL), _ticksSinceLastShot(getTickCount())
{
}

Turret::Turret(Vec2 pos, std::vector<Projectile> *projectiles)
    : _pos(pos), _projectiles(projectiles), _ticksSinceLastShot(getTickCount())
{
}

Turret &Turret::operator=(const Turret &other){
    _pos = other._pos;
    _size = _size;
    _ticksSinceLastShot = other._ticksSinceLastShot;
    _projectiles = other._projectiles;
    return *this;
}

Turret::~Turret()
    
{
}

void Turret::draw()
{
    drawSprite(_sprite, _pos._x, _pos._y);
    int w, h;
    getSpriteSize(_sprite, w, h);
    _size = Vec2(w, h);
}

void Turret::ShootAt(const Player &player)
{
    Vec2 newPos = _pos + Vec2(180, 70);
    Projectile proj(newPos._x, newPos._y);
    proj.setSprite(createSprite("data/coconut_projectile.png"));
    proj.setSpeed(500);
    proj.setDirection((player.getPosition() - newPos).normalize());

    _projectiles->push_back(proj);
    _ticksSinceLastShot = getTickCount();

}

void Turret::setSprite(Sprite *sprite)
{
    _sprite = sprite;
}

float Turret::getTimeSinceLastShot()
{
    return float(getTickCount() - _ticksSinceLastShot) / 1000;
}
