#include "AbilityListener.hpp"
#include <iostream>

AbilityListener::AbilityListener(/* args */)
    : _abilityIsPicked(false), _speedBoost(0,0), _durationTime(0), _startTime(0)
{
}

AbilityListener::~AbilityListener()
{
}

void AbilityListener::listen(void *ability)
{
    Ability *tmp = (Ability *)ability;
    _speedBoost = tmp->getSpeedBoost();
    _durationTime = tmp->getDurationTime();
    _startTime = getTickCount();
    _isShield = tmp->isShield();
    _abilitySprite = tmp->getSprite();
    _abilityIsPicked = true;
    std::cout << "listened successfuly\n";

}

void AbilityListener::giveAbility(Player &player){
    if(float(getTickCount() - _startTime) / 1000 < _durationTime){
        std::cout << "shaa";
        Vec2 prevSpeed = player.getSpeed();
        if(!_isShield)
            player.setSpeed(Vec2(prevSpeed._x, _speedBoost._y));
        drawSprite(_abilitySprite, player.getPosition()._x, player.getPosition()._y - 50);
        player.setImune(true);
    }else{
        std::cout << "wuu";
        player.setImune(false);
        _abilityIsPicked = false;
    }

}

bool AbilityListener::abilityIsPicked()
{
    return _abilityIsPicked;
}
