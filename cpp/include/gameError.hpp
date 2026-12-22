#pragma once

#include <stdexcept>
#include <string>

namespace tbs
{

class GameError : public std::runtime_error
{
public:
    explicit GameError(const std::string& message)
        : std::runtime_error{ message }
        {}
};

class NotEnoughMana : public GameError
{
public:
    NotEnoughMana(int current, int cost)
        : GameError{ "недостаточно маны: " + std::to_string(current)
                     + " < " + std::to_string(cost) }
        {}
};

class TargetOutOfRange : public GameError
{
public:
    TargetOutOfRange(double distance, double range)
        : GameError{ "цель вне дальности: " + std::to_string(distance)
                     + " > " + std::to_string(range) }
        {}
};

class InvalidTarget : public GameError
{
public:
    explicit InvalidTarget(const std::string& reason)
        : GameError{ "недопустимая цель: " + reason }
        {}
};

class SameAbilityTwice : public GameError
{
public:
    explicit SameAbilityTwice(const std::string& name)
        : GameError{ "нельзя применять «" + name + "» дважды подряд" }
        {}
};

class HeroCannotAct : public GameError
{
public:
    explicit HeroCannotAct(const std::string& reason)
        : GameError{ "герой не может действовать: " + reason }
        {}
};

class InvalidLevelFile : public GameError
{
public:
    explicit InvalidLevelFile(const std::string& reason)
        : GameError{ "некорректный файл уровня: " + reason }
        {}
};

}  //namespace tbs