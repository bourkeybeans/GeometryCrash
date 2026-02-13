#pragma once
#include <vector>
#include <functional>
#include "LevelDefinition.h"

class LevelManager
{
public:
    using LevelFactory = std::function<LevelDefinition()>;

    void addLevel(LevelFactory factory);
    LevelDefinition createLevel(int index) const;
    int getLevelCount() const;

private:
    std::vector<LevelFactory> levels;
};