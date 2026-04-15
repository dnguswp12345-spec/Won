#pragma once
#include "Object/Actor.h"
#include "Controller/Controller.h"

//액터를 상속받은 클래스
//_controller 를 멤버변수로 가지고 있는 클래스
class Pawn : public Actor
{
public:
    Pawn();
    virtual ~Pawn();

protected:
    Ptr<Controller> _controller;

public:
    virtual bool Init(int32 id, const FVector3D& pos, const FVector3D& scale, const FRotator& rot);
    virtual void Tick(float deltaTime);
    virtual void Collision(float deltaTime);
    virtual void Render(float deltaTime);

    virtual void Destroy() override;

public:
    void SetController(Ptr<Controller> ctrl);
    
    template<typename T>
    Ptr<T> GetController() const
    {
        return Cast<Controller, T>(_controller);
    }
};

