#include "pch.h"
#include "Level.h"
#include "TagManager.h"
#include "CameraManager.h"

#include "Collision/CollisionManager.h"

#include "Object/TestActor.h"
#include "Object/Player.h"
#include "Object/Monster.h"

#include "Component/CameraComponent.h"
#include "Component/CollisionComponent.h"

#include "Common/LogManager.h"

/*
* 
여기서 갤러그 만들기
1. 적비행기 처음에 5기 나옴
2. 없어지면 다시 5기
3. 보스는 유도미사일 발사(5초 후에 터짐)

플레이어 쏜 총알 반경(거리) 1 안에 적이 있으면
적은 없어짐

적이 쏜 총알 반경(거리) 1안에 있으면 플레이어 피 -1

모든 오브젝트의 z 포지션은 10

*/

Level::Level()
{
}

Level::~Level()
{
}

bool Level::Init(const std::string& path)
{
    _tagManager = New<TagManager>();
    _tagManager->Init();

    _cameraManager = New<CameraManager>();
    _cameraManager->Init();

    _collisionManager = New<CollisionManager>();
    _collisionManager->Init();

    //todo : level save & load
    
    //FVector3D scale = FVector3D(300.f, 300.f, 300.f);
    //FVector3D pos = FVector3D(10.f, 0.f, 11.f);
    //FRotator rot = FRotator(0.f, 0.f, 0.f);
    //Ptr<Player> t1 = SpawnActor<Player>(pos, scale, rot);
    //t1->AddTags("Player", "Human");

    //FVector3D scale1 = FVector3D(300.f, 300.f, 300.f);
    //FVector3D pos1 = FVector3D(-500.f, 5.f, 11.f);
    //FRotator rot1 = FRotator(0.f, 0.f, 0.f);
    //Ptr<Monster> m1 = SpawnActor<Monster>(pos1, scale1, rot1);
    //m1->AddTags("Monster", "Human");
    //m1->SetTarget(t1);

   /* FVector3D scale2 = FVector3D(1.f, 1.f, 1.f);
    FVector3D pos2 = FVector3D(10.f, 0.f, 10.f);
    FRotator rot2 = FRotator(0.f, 0.f, 0.f);
    Ptr<TestActor> t2 = SpawnActor<TestActor>(pos2, scale2, rot2);
    t2->AddTags("Monster", "Human");

    FVector3D scale3 = FVector3D(1.f, 1.f, 1.f);
    FVector3D pos3 = FVector3D(10.f, 10.f, 10.f);
    FRotator rot3 = FRotator(0.f, 0.f, 0.f);
    Ptr<TestActor> t3 = SpawnActor<TestActor>(pos3, scale3, rot3);
    t3->AddTags("Monster", "Dragon");


    std::vector<Ptr<Actor>> v;
    FindActors("Player", v);

    std::vector<Ptr<Actor>> v2;
    FindActors("Monster", v2);

    std::vector<Ptr<Actor>> v3;
    FindActors("Human", v3);

    std::vector<Ptr<Actor>> v4;
    FindActors("Dragon", v4);

    Ptr<TestActor> foundActor = FindActor<TestActor>(2);
    Ptr<Actor> foundActor2 = FindActor(2);*/

    return true;
}

void Level::Tick(float deltaTime)
{
    //지울 액터들
    for (auto it : _removeActors)
    {
        Ptr<Actor> actor = FindActor<Actor>(it);
        if (nullptr == actor)
            continue;

        DeleteTag(actor);

        DESTROY(actor)
        //actor->Destroy();
        //Delete(actor);

        //현재 활성화 목록에서 지운다.
        _actors.erase(it);
    }

    _removeActors.clear();

    for (auto& it : _actors)
    {
        if (!it.second->IsActive())
        {
            RemoveActor(it.first);
            continue;
        }

        if (!it.second->IsEnable())
            continue;

        it.second->Tick(deltaTime);
    }
}

void Level::Collision(float deltaTime)
{
    _collisionManager->Collision(deltaTime);

    for (auto& it : _actors)
    {
        if (!it.second->IsActive())
        {
            RemoveActor(it.first);
            continue;
        }

        if (!it.second->IsEnable())
            continue;

        //액터의 매개변수가 deltaTime인
        //collision 함수는 충돌 후처리 함수라고 볼 수 있다.
        it.second->Collision(deltaTime);
    }
}

void Level::Render(float deltaTime)
{
    for (auto& it : _actors)
    {
        if (!it.second->IsActive())
        {
            RemoveActor(it.first);
            continue;
        }

        if (!it.second->IsEnable())
            continue;

        it.second->Render(deltaTime);
    }
}

void Level::Destroy()
{
    for (auto& it : _actors)
    {
        DESTROY(it.second)
        //it.second->Destroy();
        //Delete(it.second);
    }

    _actors.clear();
}

void Level::AddTag(const std::string& tag, int32 id)
{
    _tagManager->Add(tag, id);
}

void Level::DeleteTag(Ptr<class Actor> actor)
{
    if (actor->_tags.size() < 1)
        return;

    for (auto& it : actor->_tags)
        _tagManager->Erase(it, actor->_id);
}

void Level::SetMainCamera(Ptr<class CameraComponent> camera)
{
    _cameraManager->SetMainCamera(camera);
}

Ptr<class CameraComponent> Level::GetMainCamera() const
{
    return _cameraManager->GetMainCamera();
}

const FMatrix& Level::GetViewMatrix() const
{
    return _cameraManager->GetViewMatrix();
}

const FMatrix& Level::GetProjMatrix() const
{
    return _cameraManager->GetProjMatrix();
}

const FVector3D& Level::GetCameraWorldPos() const
{
    return _cameraManager->GetCameraWorldPos();
}

void Level::AddCollision(std::pair<int32, int32>& colID, Ptr<CollisionComponent> comp)
{
    _collisionManager->Insert(colID, comp);
}

void Level::RemoveCollision(std::pair<int32, int32>& colID)
{
    _collisionManager->Remove(colID);
}

Ptr<class CollisionComponent> Level::FindCollider(std::pair<int32, int32>& colID)
{
    return _collisionManager->FindCollider(colID);
}

Ptr<Actor> Level::FindActor(int32 id)
{
    auto it = _actors.find(id);
    if (_actors.end() == it)
        return nullptr;

    return it->second;
}

void Level::FindActors(const std::string & tag, OUT std::vector<Ptr<class Actor>>&outArr)
{
    std::vector<int32> actorIDs;
    _tagManager->GetActorIDs(tag, actorIDs);

    if (actorIDs.size() < 1)
        return;

    for (auto i : actorIDs)
    {
        Ptr<Actor> actor = FindActor(i);
        if (nullptr == actor)
            continue;

        outArr.push_back(actor);
    }
}

void Level::RemoveActor(int32 id)
{
    _removeActors.push_back(id);
}
