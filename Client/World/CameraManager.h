#pragma once
#include "Core/Object.h"

class CameraManager : public Object
{
public:
    CameraManager() = default;
    virtual ~CameraManager() = default;
    CameraManager(const CameraManager&) = delete;
    CameraManager(CameraManager&&) = delete;
    CameraManager operator = (const CameraManager&) = delete;
    CameraManager operator = (CameraManager&&) = delete;

private:
    Ptr<class CameraComponent> _mainCamera; //화면을 비출 메인 카메라
    
    //todo : 카메라 목록

public:
    bool Init();
    void SetMainCamera(Ptr<class CameraComponent> camera);
    Ptr<class CameraComponent> GetMainCamera() const;
    const FMatrix& GetViewMatrix() const;
    const FMatrix& GetProjMatrix() const;
    const FVector3D& GetCameraWorldPos() const;
    
public:
    virtual void Destroy() override;

};

