#include "pch.h"
#include "Monster.h"
#include "Bullet.h"
#include "RotBullet.h"
#include "Player.h"

#include "Core/TimeManager.h"
#include "Component/MeshComponent.h"
#include "Component/AABBCollisionComponent.h"
#include "Component/SphereCollisionComponent.h"
#include "Component/StaticMeshComponent.h"


#include "World/Level.h"

#include "Common/LogManager.h"

bool Monster::Init(int32 id, const FVector3D& pos, const FVector3D& scale, const FRotator& rot)
{
    Actor::Init(id, pos, scale, rot);

    Ptr<StaticMeshComponent> meshComp = CreateSceneComponent<StaticMeshComponent>("Mesh");
    //meshComp->SetMesh("Triangle");
    //meshComp->SetShader("ColorMeshShader");

    meshComp->SetMesh("TexRect");
    meshComp->AddTexture(0, "apeach", 0);

    SetRootComponent(meshComp);

    meshComp->SetRenderLayer("Monster");

    ////3초에 한번씩 플레이어 방향으로 총알 발사하기
    //_bulletTimer = TimeManager::Instance().SetTimer(1.f, true, this, &Monster::Fire);

    ////_rotBulletTimer = TimeManager::Instance().SetTimer(3.f, true, this, &Monster::RotBulletFire);

    ///*TimeManager::Instance().SetTimer(10.f, false, []()
    //    {
    //        LogManager::Instance().Debug("10초 후 실행하고 종료되는 타이머");
    //    });*/

    //Weak<Monster> mine = This<Monster>();
    /*TimeManager::Instance().SetTimer(15.f, false, [mine]()
        {
            Ptr<Monster> monster = Lock<Monster>(mine);
            if (nullptr == monster)
                return;

            float dela = TimeManager::Instance().GetDeltaTime();

            monster->Test(dela);
        });*/
    
  /*  _col = CreateSceneComponent<AABBCollisionComponent>("AABB");
    _col->SetBoxSize(300.f, 300.f);
    _col->AttachToComponent(_root);
    _col->SetCollisionProfile("Monster");
    _col->SetCollisionCallBack(eCollisionState::COLLISION_STATE_BLOCK, this, &Monster::BlockCallback);*/

    _colSphere = CreateSceneComponent<SphereCollisionComponent>("Sphere");
    _colSphere->SetRedius(150.f);
    _colSphere->AttachToComponent(_root);
    _colSphere->SetCollisionProfile("Monster");
    /*_colSphere->SetCollisionCallBack(eCollisionState::COLLISION_STATE_BLOCK, this, &Monster::BlockCallback);*/

    return true;
}

void Monster::Tick(float deltaTime)
{
    Actor::Tick(deltaTime);
}

void Monster::Collision(float deltaTime)
{
    Actor::Collision(deltaTime);
}

void Monster::Render(float deltaTime)
{
    Actor::Render(deltaTime);
}

void Monster::Destroy()
{
    Actor::Destroy();

    TimeManager::Instance().RemoveTimer(_bulletTimer);
    TimeManager::Instance().RemoveTimer(_rotBulletTimer);
}

void Monster::SetTarget(Ptr<class Player> player)
{
    _target = player;
}

void Monster::Fire()
{
    //총알 생성 및 총알 나가야 할 위치를 지정해준다.
    //속도랑
    Ptr<Level> level = GetLevel();
    if (nullptr == level)
        return;

    //LogManager::Instance().Debug("Monster Fire..!");

    Ptr<Bullet> bullet = level->SpawnActor<Bullet>(GetWorldPosition(), GetWorldScale() / 2, GetWorldRotation());

    //Ptr<Player> player = level->FindActor()
    FVector3D targetPos = Lock<Player>(_target)->GetWorldPosition();
    FVector3D pos = GetWorldPosition();

    bullet->SetDir(targetPos - pos);
    bullet->SetSpeed(15);
}

void Monster::RotBulletFire()
{
    //총알 생성 및 총알 나가야 할 위치를 지정해준다.
   //속도랑
    Ptr<Level> level = GetLevel();
    if (nullptr == level)
        return;

    //LogManager::Instance().Debug("Monster Fire..!");

    Ptr<RotBullet> bullet = level->SpawnActor<RotBullet>(GetWorldPosition(), GetWorldScale() / 2, GetWorldRotation());

    //Ptr<Player> player = level->FindActor()
    FVector3D targetPos = Lock<Player>(_target)->GetWorldPosition();
    FVector3D pos = GetWorldPosition();

    bullet->SetDir(targetPos - pos);
    bullet->SetSpeed(10);
}

void Monster::Test(float deltaTime)
{
    //LogManager::Instance().Debug("Test Call back..! ", deltaTime);
}

void Monster::BlockCallback(Weak<CollisionComponent> comp)
{
    Ptr<Level> level = GetLevel();
    if (nullptr == level)
        return;

    level->RemoveActor(_id);
}

