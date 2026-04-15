#include "pch.h"
#include "CameraActor.h"
#include "Component/CameraComponent.h"
#include "World/Level.h"



CameraActor::CameraActor()
{
}

CameraActor::~CameraActor()
{
}

bool CameraActor::Init(int32 id, const FVector3D& pos, const FVector3D& scale, const FRotator& rot)
{
    Actor::Init(id, pos, scale, rot);

    Ptr<CameraComponent>cam = CreateSceneComponent<CameraComponent>("Cam");
    cam->AttachToComponent(_root);

    Ptr<Level>level = GetLevel();
    if (level)
        level->SetMainCamera(cam);


    return true;
}

void CameraActor::Destroy()
{
    Actor::Destroy();
}
