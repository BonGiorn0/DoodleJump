#include "Player.hpp"
#include "Projectile.hpp"
#include <vector>

class Turret
{
private:
    Vec2 _pos;
    Vec2 _size;
    Sprite *_sprite;
    size_t _ticksSinceLastShot;
    std::vector<Projectile> *_projectiles;

public:
    Turret();
    Turret &operator=(const Turret &other);
    Turret(Vec2 pos, std::vector<Projectile> *projectiles);
    ~Turret();
    void draw();
    void ShootAt(const Player &player);
    void setSprite(Sprite *sprite);
    float getTimeSinceLastShot();
};