#pragma once
#include "Pawn.h"

//Pawn          ---> Character ---> Player          or  Monster
//[컨트롤러]     ---> [움직임]  ---> [InputComponent]  [AIComponent]

//폰을 상속받은 클래스를 만들고
class Player : public Pawn
{
public:
    Player() = default;
    virtual ~Player() = default;

private:
    Ptr<class MovementComponent> _movement;
    Ptr<class CameraComponent> _camera;
    Ptr<class AABBCollisionComponent> _col;
    Ptr<class SphereCollisionComponent> _colSphere;
    int32 _timerID = -1;

    bool reverse = false;
    float _opacity = 0.f;

public:
    virtual bool Init(int32 id, const FVector3D& pos, const FVector3D& scale, const FRotator& rot);
    virtual void Tick(float deltaTime);
    virtual void Collision(float deltaTime);
    virtual void Render(float deltaTime);

    virtual void Destroy() override;

private:
    void MoveRight(float deltaTime);
    void MoveLeft(float deltaTime);
    void MoveUp(float deltaTime);
    void MoveDown(float deltaTime);
        
    void MoveStop(float deltaTime);

private:
    void BlockCallBack(Weak<class CollisionComponent> dest);
    void OverlapCallBack(Weak<class CollisionComponent> dest);
    void ReleaseCallBack(Weak<class CollisionComponent> dest);
};

