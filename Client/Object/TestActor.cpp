#include "pch.h"
#include "TestActor.h"
#include "Component/MeshComponent.h"
#include "Component/InputComponent.h"
#include "Component/StaticMeshComponent.h"

TestActor::TestActor()
{}

TestActor::~TestActor()
{}

bool TestActor::Init(int32 id, const FVector3D & pos, const FVector3D & scale, const FRotator & rot)
{
    Actor::Init(id, pos, scale, rot);

    Ptr<StaticMeshComponent> meshComp = CreateSceneComponent<StaticMeshComponent>("Mesh");
    meshComp->SetMesh("TexRect");
    meshComp->AddTexture(0, "apeach", 0);

    SetRootComponent(meshComp);

    return true;
}

void TestActor::Tick(float deltaTime)
{
    Actor::Tick(deltaTime);
}

void TestActor::Collision(float deltaTime)
{
    Actor::Collision(deltaTime);
}

void TestActor::Render(float deltaTime)
{
    Actor::Render(deltaTime);
}

void TestActor::Destroy()
{
    Actor::Destroy();
}
