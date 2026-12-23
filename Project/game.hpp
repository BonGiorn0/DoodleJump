#include "../Framework/inc/Framework.h"
#include "Player.hpp"
#include "Platform.hpp"
#include "Projectile.hpp"
#include "Monster.hpp"
#include "AbilityListener.hpp"
#include "Turret.hpp"
#include "RandomFunction.hpp"

#include <iostream>
#include <vector>
#include <algorithm>

enum AbilityType{
	Jetpack,
	Propeller,
	Shield,
	None
};

constexpr const int MAX_PLATFORM_COUNT = 13;
constexpr const int GO_UP_LINE = 400;
constexpr const int INIT_Y_SPEED = -1100;
constexpr const int INIT_X_SPEED = 500;
constexpr const int PLAYER_PROJECTILE_SPEED = 800;
constexpr const int TURRET_PROJECTILE_SPEED = 500;
constexpr const int MIN_DISTANCE_BETWEEN_PLATFORMS = 150;
constexpr const int MAX_HEIGHT_BETWEEN_PLATFORMS = 300;

class MyFramework : public Framework {

public:

	virtual void PreInit(int& width, int& height, bool& fullscreen);
	virtual bool Init();
	virtual void Close();
	virtual bool Tick();
	virtual void onMouseMove(int x, int y, int xrelative, int yrelative);
	virtual void onMouseButtonClick(FRMouseButton button, bool isReleased);
	virtual void onKeyPressed(FRKey k);
	virtual void onKeyReleased(FRKey k);
	virtual const char* GetTitle() override;

	void spawnPlatforms(size_t start, size_t platformCount, int upperY, int lowerY);
	void destroyPlatforms();
	void destroyProjectiles(std::vector<Projectile> &projectiles, size_t distance);
	void spawnMonster();
	void destroyMonsters();
	void calcScore(float deltaTime);
	void writeNumber(size_t number, float x, float y);
	void drawScore();
	void drawPlatformCount();
	void GameOver();
	void setScreenSize(int width, int height);


private:
	Vec2 _screenSize;
	//Sprite *_monsterSprite;
	Player _player;
	Projectile _protoProjectile;
	AbilityListener _abilityListener;
	std::vector<Projectile> _turretProjectiles;
	Turret _turret; 
	std::vector<Ability> _abilities;
	std::vector<Platform> _platforms;
	std::vector<Projectile> _projectiles;
	std::vector<Monster> _monsters;
	std::vector<Sprite *> _digits;
	Sprite *_bgSprite; 
	Sprite *_scoreSprite; 
	Sprite *_platformCountSprite; 
	size_t _score;
	size_t _killCount;
	size_t _platformCount;
	bool _keyIsPressed = false;
	bool _moveRight = false;
	float _prevElapsed;
	int _maxPlatformCount;
	int _minPlatformCount;
};
