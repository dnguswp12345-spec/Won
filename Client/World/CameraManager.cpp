#include "pch.h"
#include "CameraManager.h"
#include "Component/CameraComponent.h"

bool CameraManager::Init()
{
    //todo create Main Camera?
    
    return true;
}

void CameraManager::SetMainCamera(Ptr<class CameraComponent> camera)
{
    _mainCamera = camera;
}

Ptr<class CameraComponent> CameraManager::GetMainCamera() const
{
    return _mainCamera;
}

const FMatrix& CameraManager::GetViewMatrix() const
{
    return _mainCamera->GetViewMatrix();
}

const FMatrix& CameraManager::GetProjMatrix() const
{
    return _mainCamera->GetProjMatrix();
}

const FVector3D& CameraManager::GetCameraWorldPos() const
{
    return _mainCamera->GetWorldPosition();
}

void CameraManager::Destroy()
{
    //
}
