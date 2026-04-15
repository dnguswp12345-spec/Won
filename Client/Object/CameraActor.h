#pragma once
#include "Object/Actor.h"


class CameraActor:public Actor
{

public:
	CameraActor();
	~CameraActor();
public:
	virtual bool Init(int32 id, const FVector3D& pos, const FVector3D& scale, const FRotator& rot) override;
	virtual void Destroy()override;
	//Tick,Render,Collision은없어도 됨->카메라는 가만히 있으니까.

};

