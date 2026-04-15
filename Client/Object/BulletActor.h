#pragma once
#include "Actor.h"


class BulletActor:public Actor
{
public:
	BulletActor();
	~BulletActor();

private:
	Ptr<class SphereCollisionComponent> _col;
	Ptr<class MeshComponent> _mesh;
	Ptr<class MovementComponent> _movement;
	int32 _timerID = -1;


public:

	virtual bool Init(int32 id, const FVector3D& pos, const FVector3D& scale, const FRotator& rot)override;
	virtual void Tick(float deltaTime)override;//매프레임당 어떤 움직임이 있을지(위치/상태) 계산
	virtual void Collision(float deltaTime)override;//충돌 처리
	virtual void Render(float deltaTime)override;//그위치에 그려.GPU에 그리기 명령//렌더링파이프라인 실행
	virtual void Destroy() override;
	void SetDir(const FVector3D& dir);//날아갈 방향
	void SetSpeed(float speed);//속도

};

