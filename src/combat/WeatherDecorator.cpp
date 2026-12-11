#include "WeatherDecorator.h"
#include <algorithm>

WeatherDecorator::WeatherDecorator(std::unique_ptr<CombatStats> wrapped, WeatherType weather)
    : CombatDecorator(std::move(wrapped)), m_weather(weather) {}

int WeatherDecorator::getAttack() const {
    int base = m_wrapped->getAttack();
    if (m_weather == WeatherType::Rain) {
        return std::max(0, base - 1);
    }
    return base;
}

int WeatherDecorator::getDefense() const {
    return m_wrapped->getDefense();
}

int WeatherDecorator::getAttackRange() const {
    int base = m_wrapped->getAttackRange();
    if (m_weather == WeatherType::Rain && base > 1) {
        return base - 1;
    }
    return base;
}