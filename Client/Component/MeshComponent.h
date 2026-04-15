#pragma once
#include "SceneComponent.h"

#include <vector>

class MeshComponent : public SceneComponent
{
public:
    MeshComponent();
    virtual ~MeshComponent();

protected:
    std::vector<Ptr<class Material>> _materialSlots;

public:
    virtual bool Init(int32 id, const std::string& name, Ptr<class Actor> owner) override;
    virtual void Tick(float deltaTime) override;
    virtual void Collision(float deltaTiem) override;
    virtual void Render(float deltaTime) override;

    virtual void Destroy() override;
};

