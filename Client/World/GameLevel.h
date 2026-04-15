#pragma once
#include<string>
#include "World/Level.h"
#include "Object/JudgementActor.h"


class GameLevel :public Level
{
private:
	Ptr<class JudgementActor> _judgement;
public:
	virtual bool Init(const std::string& path)override;
	virtual void Tick(float deltaTime);
	virtual void Render(float deltaTime);

};