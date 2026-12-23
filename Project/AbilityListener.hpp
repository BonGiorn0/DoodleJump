#include "Player.hpp"
#include "Ability.hpp"
#include "Observer.hpp"

#ifndef ABILITY_LISTNER_H
#define ABILITY_LISTNER_H

class AbilityListener : public Observer
{
private:
    bool _abilityIsPicked;
    Vec2 _speedBoost;
    float _durationTime;
    size_t _startTime;
    Sprite *_abilitySprite;
    bool _isShield;
public:
    AbilityListener(/* args */);
    ~AbilityListener();

    void listen(void *ability) override;
    void giveAbility(Player &player);
    bool abilityIsPicked();
};

#endif