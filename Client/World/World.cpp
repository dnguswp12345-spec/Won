#include "pch.h"
#include "World.h"
#include "Level.h"
#include"World/GameLevel.h"

World::World()
{}

World::~World()
{}

void World::Init(const std::string& name)
{
    //todo save & load

    _curLevel = CreateLevel<GameLevel>(name);

}

void World::Tick(float deltaTime)
{
    if (_curLevel)
        _curLevel->Tick(deltaTime);
}

void World::Collision(float deltaTime)
{
    if (_curLevel)
        _curLevel->Collision(deltaTime);
}

void World::Render(float deltaTime)
{
    if (_curLevel)
        _curLevel->Render(deltaTime);
}

void World::Destroy()
{
    DESTROY(_curLevel)
    DESTROY(_nextLevel)
}

Ptr<class Level> World::GetCurLevel() const
{
    return _curLevel;
}
