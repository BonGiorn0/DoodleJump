#include "Player.hpp"

Player::Player() 
    : Hitbox(300, 700, 0, 0), _speed(0, 0), _gunDirection(0, 1)
{
}

Player::~Player()
{
    destroySprite(_bodySprite);
    destroySprite(_gunSprite);
}

void Player::moveSideway(float deltaTime, bool moveRight) {
    int w, h;
    float direction = (moveRight) ? 1.0f : -1.0f;
    _pos._x += _speed._x * direction * deltaTime;
    getScreenSize(w, h);
    if(_pos._x > w){
        _pos._x -= w;
    }
    if(_pos._x + _size._x < 0){
        _pos._x += w;
    }



}

void Player::fallDown(float deltaTime)
{
    _pos._y += _speed._y * deltaTime;
    _speed._y += 1800 * deltaTime;
}

void Player::draw()
{
    drawSprite(_bodySprite, _pos._x, _pos._y);
    drawSprite(_gunSprite, _pos._x + _size._x / 2 - _gunSize._x / 2,
                 _pos._y - _gunSize._y * 0.75);
    //drawSprite(_bodySprite, 0, _gunSize._y);
    //drawSprite(_gunSprite, _size._x / 2 - _gunSize._x, 0);
}

void Player::loadTextures(std::string bodySpritePath, std::string gunSpritePath)
{
    _bodySprite = createSprite(bodySpritePath.c_str());
    _gunSprite = createSprite(gunSpritePath.c_str());

    int w, h;
    getSpriteSize(_bodySprite, w, h);
    _size = Vec2(w , h);

    getSpriteSize(_gunSprite, w, h);
    _gunSize = Vec2(w , h);
}

/* Setters */
void Player::setPosition(const Vec2& pos) {
    _pos = pos;
}

void Player::setSpeed(const Vec2& speed) {
    _speed = speed;
}

void Player::setGunDirection(const Vec2& gunDirection) {
    _gunDirection = gunDirection;
}

void Player::setBodySprite(Sprite* bodySprite) {
    _bodySprite = bodySprite;
}

void Player::setGunSprite(Sprite* gunSprite) {
    _gunSprite = gunSprite;
}

void Player::setImune(bool isImune)
{
    _isImune = isImune;
}

/* Getters */
Vec2 Player::getPosition() const {
    return _pos;
}

Vec2 Player::getSpeed() const {
    return _speed;
}

Vec2 Player::getGunDirection() const {
    return _gunDirection;
}

Sprite* Player::getBodySprite() const {
    return _bodySprite;
}

Sprite* Player::getGunSprite() const {
    return _gunSprite;
}

bool Player::isImune()
{
    return _isImune;
}
