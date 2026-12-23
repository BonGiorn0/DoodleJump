#include "Vec2.hpp"
#include "Hitbox.hpp"
#include "../Framework/inc/Framework.h"
#include <string>

class Platform : public Hitbox
{
private:
    Vec2 _speed;
    Sprite *_sprite;
    bool _isDissapearing = false;
    size_t _ticksSinceLastSeen = -1;
    bool _isSeen;
public:
    Platform(float x = 0, float y = 0);
    ~Platform();

    void loadTexture(std::string SpritePath);
    void draw();
    void moveDown(float deltaTime); 
    void setSpeed(const Vec2& speed);
    void setIsDissapearing(bool isDissapearing);
    void setIsSeen(bool isSeen);
    void startVisibilityCount();
    float getTimeSinceLastSeen(); 
    bool isDissapearing();
    bool isSeen();
    Vec2 getSpeed(); 
};