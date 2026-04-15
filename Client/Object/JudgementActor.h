#pragma once
#include "Actor.h"


class JudgementActor:public Actor
{
public:
	JudgementActor();
	~JudgementActor();

private:
	Ptr<class SphereCollisionComponent> _col;//충돌 감지
	Ptr<class MeshComponent> _mesh;//화면에 보이는 원 
public:
	virtual bool Init(int32 id, const FVector3D& pos, const FVector3D& scale, const FRotator& rot);
	//매프레임마다 초기화
	virtual void Tick(float deltaTime)override;//매프레임마다 위치정함
	virtual void Render(float deltaTime)override;//매프레임마다 이미지 출력
	virtual void Destroy()override;//과정 전체 소멸

	void OnOverlap(Weak<class CollisionComponent>dest);
	// 겹쳤을 때 자동으로 이 함수가 호출됨
	  // 여기서 키 눌렸는지 확인 → Perfect/Miss 판정 
	

};

