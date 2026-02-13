void LevelManager::addLevel(LevelFactory factory)
{
    levels.push_back(factory);
}

LevelDefinition LevelManager::createLevel(int index) const
{
    return levels.at(index)();
}

int LevelManager::getLevelCount() const
{
    return levels.size();
}
