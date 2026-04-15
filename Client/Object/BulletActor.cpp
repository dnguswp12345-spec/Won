#include "pch.h"
#include "BulletActor.h"
#include "Component/MeshComponent.h"
#include "Component/MovementComponent.h"
#include "Component/SphereCollisionComponent.h"


#include "Core/TimeManager.h"
#include "World/Level.h"


BulletActor::BulletActor()
{
}
BulletActor::~BulletActor()
{
}


bool BulletActor::Init(int32 id, const FVector3D& pos, const FVector3D& scale, const FRotator& rot)
{
    Actor::Init(id, pos, scale, rot);
    //부모Init먼저->_root 생성됨
    _movement = CreateActorComponent<MovementComponent>("Movement");
    //이동 컴포넌트 생성
    _movement->SetUpdateComponent(_root);
    //이동할때 root기준으로 움직임
    _movement->SetSpeed(100.f);//기본 속도 설정
    _col = CreateSceneComponent<SphereCollisionComponent>("BulletCol");
    _col->SetRedius(30.f);
    //총알충돌크기
    _col->AttachToComponent(_root);
    _col->SetCollisionProfile("Bullet");

    return true;
}

void BulletActor::Tick(float deltaTime)
{
    Actor::Tick(deltaTime);
}

void BulletActor::Collision(float deltaTime)
{
    Actor::Collision(deltaTime);
}

void BulletActor::Render(float deltaTime)
{
    Actor::Render(deltaTime);
}

void BulletActor::Destroy()
{
    Actor::Destroy();
    if (_timerID != -1)
        TimeManager::Instance().RemoveTimer(_timerID);
}

void BulletActor::SetDir(const FVector3D& dir)
{
    if (nullptr==_movement)
        return;

    _movement->SetMoveAxis(dir);
}

void BulletActor::SetSpeed(float speed)
{
    if (nullptr == _movement)
        return;
    _movement->SetSpeed(speed);
}
