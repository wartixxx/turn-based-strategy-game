#pragma once

#include <string_view>

namespace tbs
{

enum class EffectType
{
    ePoison,
    eStun,
    eWeakness,
    eRoots,
};

[[nodiscard]] inline std::string_view ToString(EffectType type)
{
    switch (type)
    {
    case EffectType::ePoison:
        return "отравление";
    case EffectType::eStun:
        return "оглушение";
    case EffectType::eWeakness:
        return "бессилие";
    case EffectType::eRoots:
        return "оковы";
    }
    return "неизвестный эффект";
}

}  //namespace tbs