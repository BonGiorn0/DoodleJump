
#include "game.hpp"
/* Test Framework realization */
void MyFramework::PreInit(int& width, int& height, bool& fullscreen)
{
	width = (int)_screenSize._x;
	height = (int)_screenSize._y;
	fullscreen = false;
}

bool MyFramework::Init() {
	
	//_platforms.reserve(MAX_PLATFORM_COUNT);
	/*for(int i = 0; i < MAX_PLATFORM_COUNT; i++)
		_platforms.push_back(Platform());
	for(auto &platform : _platforms)
		platform.loadTexture("data/GreenPlatform.png");*/
	_maxPlatformCount = _screenSize._x / MIN_DISTANCE_BETWEEN_PLATFORMS +
						_screenSize._y / MIN_DISTANCE_BETWEEN_PLATFORMS + 5;
	_minPlatformCount = _screenSize._x / MAX_HEIGHT_BETWEEN_PLATFORMS +
						_screenSize._y / MAX_HEIGHT_BETWEEN_PLATFORMS + 5;
	_protoProjectile.setSpeed(PLAYER_PROJECTILE_SPEED);
	_protoProjectile.loadTexture("data/projectile.png");
	_platforms.push_back(Platform());
	_platforms[0].setPosition(Vec2(300, 750));
	_platforms[0].loadTexture("data/GreenPlatform.png");
	spawnPlatforms(1, _maxPlatformCount, 0, _screenSize._y - 100);
	_player.loadTextures("data/lik-puca@2x.png", "./data/lik-njuska@2x.png");
	_player.setSpeed(Vec2(INIT_X_SPEED, INIT_Y_SPEED));
	_bgSprite = createSprite("data/bck@2x.png");
	_scoreSprite = createSprite("data/score_label.png");
	_platformCountSprite = createSprite("data/platforms_label.png");
	_abilities.push_back(Ability(Vec2(INIT_X_SPEED, -1000), 10, false));
	_abilities.push_back(Ability(Vec2(INIT_X_SPEED, -900), 5, false));
	_abilities.push_back(Ability(Vec2(INIT_X_SPEED, -800), 5, true));
	_abilities.push_back(Ability(Vec2(0, 0), 0, false));
	_abilities[Jetpack].setSprite(createSprite("data/jetpack_ability.png"));
	_abilities[Propeller].setSprite(createSprite("data/propeller_ability.png"));
	_abilities[Shield].setSprite(createSprite("data/shield_ability.png"));
	_abilities[None].setSprite(createSprite("data/shield_ability.png"));
	for(auto &ability: _abilities)
		ability.setPosition({-300, 0});

	for (size_t i = 0; i < 10; i++)
	{
		std::string digitSpritePath("data/digit" + std::to_string(i) + ".png");
		_digits.push_back(createSprite(digitSpritePath.c_str()));
	}
    _turret = Turret(Vec2(-60, _screenSize._y - 150), &_turretProjectiles); 
	_turret.setSprite(createSprite("data/coconut_cannon.png"));

	//_monsterSprite = createSprite("data/monster.png");
	return true;
}

void MyFramework::Close() {

}

bool MyFramework::Tick() {
	drawSprite(_bgSprite, 0, 0);
	//drawTestBackground();
	float timeElapsed = (getTickCount() - _prevElapsed) / 1000;

	if(_keyIsPressed)
		_player.moveSideway(timeElapsed, _moveRight);

	for(auto &platform : _platforms){

		bool playerIsAbovePlatform = 
			_player.getPosition()._y + _player.getSize()._y < 
			platform.getPosition()._y + platform.getSize()._y / 3;

		if(playerIsAbovePlatform && _player.getSpeed()._y > 0 &&
			_player.checkCollision(platform)){
			_player.setSpeed(Vec2(INIT_X_SPEED, INIT_Y_SPEED));
			_platformCount++;
			break;
		}
	}

	for (auto projIt = _projectiles.begin(); projIt != _projectiles.end(); ){
		bool projDeleted = false;
		for (auto monIt = _monsters.begin(); monIt != _monsters.end();){
			if (projIt->checkCollision(*monIt)){
				projIt = _projectiles.erase(projIt);
				monIt = _monsters.erase(monIt);
				projDeleted = true;
				_killCount++;
			}
			else{
				++monIt;
			}
		}
		if(!projDeleted)
			++projIt;
	}
	//for (auto projIt = _projectiles.begin(); projIt != _projectiles.end();){}

	if(_player.getSpeed()._y < 0 && _player.getPosition()._y < GO_UP_LINE){
		_player.setPosition(Vec2(
			_player.getPosition()._x, GO_UP_LINE));
		for(auto &platform : _platforms){
			platform.setSpeed(Vec2(0, 0) - _player.getSpeed());
			platform.moveDown(timeElapsed);
			platform.setSpeed(Vec2(0,0));
		}
		for(auto &monster : _monsters){
			monster.setSpeed(Vec2(0, 0) - _player.getSpeed());
			monster.moveDown(timeElapsed);
			monster.setSpeed(Vec2(0,0));
		}
		for(auto &ability : _abilities){
			ability.setSpeed(Vec2(0, 0) - _player.getSpeed());
			ability.moveDown(timeElapsed);
			ability.setSpeed(Vec2(0,0));
		}
		/*for(auto &projectile : _projectiles){
			projectile.setMoveDownSpeed(- _player.getSpeed()._y);
			projectile.moveDown(timeElapsed);
			projectile.setMoveDownSpeed(0);
		}*/
		for(auto &projectile : _turretProjectiles){
			projectile.setMoveDownSpeed(- _player.getSpeed()._y);
			projectile.moveDown(timeElapsed);
			projectile.setMoveDownSpeed(0);
		}
		calcScore(timeElapsed);

	}

	destroyPlatforms();
    int platformCount = _maxPlatformCount - _score / 1000;
    if(platformCount < _minPlatformCount)
        platformCount = _minPlatformCount;
	spawnPlatforms(_platforms.size(), platformCount, -1000, 0);

		
	_player.fallDown(timeElapsed);

	_protoProjectile.setPosition(Vec2(
		_player.getPosition()._x + _player.getSize()._x / 2,
		_player.getPosition()._y + _player.getSize()._y * 0.333));

	for (auto &projectile : _projectiles)
	{
		projectile.move(timeElapsed);
	}

    float fireRate = 7.f - float(_score / 5000);
    if(fireRate < 3.f)
        fireRate = 3.f;
	if(_turret.getTimeSinceLastShot() > fireRate){
		_turret.ShootAt(_player);
	}


	for (auto &projectile : _turretProjectiles)
	{
		projectile.move(timeElapsed);
	}
	for (auto &projectile : _turretProjectiles)
	{
		if(_player.checkCollision(projectile) && !_player.isImune())
			GameOver();
	}
	

	destroyProjectiles(_projectiles, 800);
	destroyProjectiles(_turretProjectiles, 1000);
	destroyMonsters();

	for(auto &ability : _abilities)
		if(_player.checkCollision(ability)){
			ability.notify(_abilityListener);
			ability.setPosition({-300,0});
		}
	
	if(_abilityListener.abilityIsPicked()){
		_abilityListener.giveAbility(_player);
	}

	for (auto it = _monsters.begin(); it != _monsters.end();){
		if(_player.checkCollision(*it)){

		bool playerIsAboveMonster = 
			_player.getSpeed()._y > 0 &&
			_player.getPosition()._y + _player.getSize()._y < 
			it->getPosition()._y + it->getSize()._y / 3;

			if(!_player.isImune() && !playerIsAboveMonster){
				GameOver();
				break;
			}else{
				_player.setSpeed({INIT_X_SPEED, INIT_Y_SPEED});
				it = _monsters.erase(it);
			}
		}else{
			++it;
		}
	}

	for (auto &platform : _platforms)
	{
		if((platform.getPosition()._y > 0) && 
			platform.isDissapearing() && !platform.isSeen()){
			platform.startVisibilityCount();
			platform.setIsSeen(true);
		}

	}
	

	if(_player.getPosition()._y > _screenSize._y)
		GameOver();
	

	for(auto &platform : _platforms){
		if(platform.isDissapearing() && platform.getTimeSinceLastSeen() > 2.f){
			continue;
		}
		platform.draw();
	}
	for(auto &monster : _monsters)
		monster.draw();
	_player.draw();
	for (auto &projectile : _projectiles)
		projectile.draw();
	drawScore();
	drawPlatformCount();
	for(auto &ability : _abilities)
		ability.draw();
	_turret.draw();
	for (auto &projectile : _turretProjectiles)
		projectile.draw();

	_prevElapsed = getTickCount();
	return false;
}

void MyFramework::onMouseMove(int x, int y, int xrelative, int yrelative) {
	_protoProjectile.setDirection
	(
		(Vec2(x, y) - _protoProjectile.getPosition()).normalize()
	);


}

void MyFramework::onMouseButtonClick(FRMouseButton button, bool isReleased) {
	_projectiles.push_back(_protoProjectile);

}

void MyFramework::onKeyPressed(FRKey k) {
	_keyIsPressed = true;
	if(k == FRKey::RIGHT)
		_moveRight = true;
	else if(k == FRKey::LEFT)
		_moveRight = false;
	else
	{
		_keyIsPressed = false;
	}
	//std::cout << "ch" << '\n';
}

void MyFramework::onKeyReleased(FRKey k) {
	_keyIsPressed = false;
	if(k == FRKey::RIGHT)
		_moveRight = false;
	else if(k == FRKey::LEFT)
		_moveRight = true;
	//std::cout << "fr" << '\n';
}

const char* MyFramework::GetTitle()
{
	return "Arcanoid";
}

void MyFramework::spawnPlatforms(size_t start, size_t platformCount, int upperY, int lowerY){
	int w, h;
	getScreenSize(w, h);
	for(int i = start; i < platformCount; i++){
		bool isDissapearing = probabilityCheck(5 + (float)_score / 500);
		bool hasMonster = probabilityCheck(15) && (_score > 0) && (_killCount < 5);
		_platforms.push_back(Platform());
		if(isDissapearing)
		{
			_platforms[i].loadTexture("data/dissapearing_platform.png");
			_platforms[i].setIsDissapearing(true);
		}
		else
		{
			_platforms[i].loadTexture("data/GreenPlatform.png");
		}
		bool colliding = true;
		bool tooClose = true;
		bool tooHigh = true;
		while(colliding || tooHigh || tooClose){
			_platforms[i].setPosition(
				Vec2(getRandomFloat(0, w - _platforms[i].getSize()._x),
						getRandomFloat(upperY, lowerY)));
			colliding = false;
			tooClose = false;
			tooHigh = true;
			for(int j = 0; j < i; j++){	
				if(_platforms[i].checkCollision(_platforms[j])){
					colliding = true;
				}

				float dist = 
					(_platforms[i].getPosition() - _platforms[j].getPosition()).length();
				if(dist < MIN_DISTANCE_BETWEEN_PLATFORMS){
					tooClose = true;
				}
				float distY = 
					std::abs(_platforms[i].getPosition()._y - _platforms[j].getPosition()._y);
				if(distY < MAX_HEIGHT_BETWEEN_PLATFORMS){
					tooHigh = false;
				}
			}
		}
		if(hasMonster){
			spawnMonster();
			Vec2 newPos
			(
				_platforms[i].getPosition()._x,
				_platforms[i].getPosition()._y - _monsters.back().getSize()._y
			);
			_monsters.back().setPosition(newPos);
		}
		if(_killCount >= 5){
			AbilityType ab = (AbilityType)getRandomInt(0, 2);
			Vec2 newPos
			(
				_platforms[i].getPosition()._x,
				_platforms[i].getPosition()._y - _abilities[ab].getSize()._y
			);
			_abilities[ab].setPosition(newPos);
			_killCount -= 5;
		}
	}
}

void MyFramework::destroyPlatforms(){
	for (auto it = _platforms.begin(); it != _platforms.end();)
	{
		if (it->getPosition()._y > _screenSize._y)
			it = _platforms.erase(it);
		else
			it++;
	}
	
}

void MyFramework::destroyProjectiles(std::vector<Projectile> &projectiles, size_t distance){
	for (auto it = projectiles.begin(); it != projectiles.end();)
	{
        std::cout << "distance: " << it->getFlyDistance() << '\n';
		if (it->getFlyDistance() > distance){
			it = projectiles.erase(it);
        }
		else
			it++;
		
		
	}

};

void MyFramework::spawnMonster(){
	_monsters.push_back(Monster());
	_monsters.back().setTexture(createSprite("data/monster.png"));
}

void MyFramework::destroyMonsters(){
	for (auto it = _monsters.begin(); it != _monsters.end();)
	{
		if (it->getPosition()._y > _screenSize._y)
			it = _monsters.erase(it);
		else
			it++;
	}
	
}

void MyFramework::calcScore(float deltaTime){
	_score -= _player.getSpeed()._y * deltaTime;
}

void MyFramework::writeNumber(size_t number, float x, float y){
	static size_t offset = 0;
	offset = 0;
	if (number > 0)
	{
		size_t digit = number % 10;
		int w, h;
		getSpriteSize(_digits[digit], w, h);
		writeNumber(number / 10, x, y);
		drawSprite(_digits[digit], x + offset, y);
		offset += w;
	}
}

void MyFramework::drawScore(){
	drawSprite(_scoreSprite, 0, 0);
	int w, h;
	getSpriteSize(_scoreSprite, w, h);
	writeNumber(_score, w + 10, 0);

}

void MyFramework::drawPlatformCount(){
	drawSprite(_platformCountSprite, 350, 0);
	int w, h;
	getSpriteSize(_platformCountSprite, w, h);
	writeNumber(_platformCount, w + 350 + 10, 0);

}

void MyFramework::GameOver(){
	_score = 0;
	_platformCount = 0;
	_platforms.clear();
	_monsters.clear();
	_projectiles.clear();
	_turretProjectiles.clear();
    for(auto &ability : _abilities)
        ability.setPosition({-300, 0});
	_platforms.push_back(Platform());
	_platforms[0].setPosition(Vec2(300, 750));
	_abilities[None].notify(_abilityListener);
	_abilityListener.giveAbility(_player);
	_platforms[0].loadTexture("data/GreenPlatform.png");
	spawnPlatforms(1, MAX_PLATFORM_COUNT, 0, 800);
	_player.setPosition({300, 700});
	_player.setSpeed(Vec2(INIT_X_SPEED, INIT_Y_SPEED));
}

void MyFramework::setScreenSize(int width, int height){
	_screenSize._x = width;
	_screenSize._y = height;

}

int main(int argc, char *argv[])
{
	MyFramework *game = new MyFramework;
	int width = 600;
	int height = 1000;
	if(argc > 1){
		width = std::stoi(argv[1]);
		height = std::stoi(argv[2]);
	}
	game->setScreenSize(width, height);
	return run(game);
}
