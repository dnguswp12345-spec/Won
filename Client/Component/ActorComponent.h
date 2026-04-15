#pragma once
#include "Component.h"

class ActorComponent : public Component
{
public:
    ActorComponent();
    virtual ~ActorComponent();


public:
    virtual bool Init(int32 id, const std::string& name, Ptr<class Actor> owner) override;
    virtual void Tick(float deltaTime) override;
    virtual void Destroy() override;
};

