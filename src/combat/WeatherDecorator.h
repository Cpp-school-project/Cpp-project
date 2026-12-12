#ifndef ANTWAR_WEATHERDECORATOR_H
#define ANTWAR_WEATHERDECORATOR_H

#include "CombatDecorator.h"
#include "map/WeatherType.h"

class WeatherDecorator : public CombatDecorator {
private:
    WeatherType m_weather;

public:
    WeatherDecorator(std::unique_ptr<CombatStats> wrapped, WeatherType weather);

    int getAttack() const override;
    int getDefense() const override;
    int getAttackRange() const override;
};

#endif // ANTWAR_WEATHERDECORATOR_H