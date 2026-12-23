#include "../Framework/inc/Framework.h"
#include "Hitbox.hpp"

class Monster : public Hitbox
{
private:
    Vec2 _speed;
    Sprite *_sprite;
public:
    void moveDown(float deltaTime); 
    void setTexture(Sprite *sprite);
    void draw();
    void setSpeed(const Vec2 &speed);
    Monster(float x = 0, float y = 0);
    ~Monster();
};