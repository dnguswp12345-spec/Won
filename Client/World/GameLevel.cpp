#include "pch.h"
#include "GameLevel.h"
#include "Object/JudgementActor.h"
#include "Object/BulletActor.h"
#include "Object/CameraActor.h"

bool GameLevel::Init(const std::string& path)
{
	if (!Level::Init(path))
		return false;

	SpawnActor<CameraActor>(
		FVector3D(0.f, 0.f, -500.f),//위치
		FVector3D(1.f, 1.f, 1.f),//크기
		FRotator(0.f, 0.f, 0.f)//회전
	);

	_judgement = SpawnActor<JudgementActor>
		(
		
		FVector3D(0.f, 0.f, 0.f),//위치
		FVector3D(1.f, 1.f, 1.f),//크기
		FRotator (0.f,0.f,0.f)//회전
		);
	Ptr<BulletActor>bullet = SpawnActor<BulletActor>(
		//총알 테스트
		FVector3D(300.f, 0.f, 0.f),//위치
		FVector3D(1.f, 1.f, 1.f),//크기
		FRotator(0.f, 0.f, 0.f)//회전
	);
	bullet->SetDir(FVector3D(-1.f, 0.f, 0.f));
	bullet->SetSpeed(100.f);


	return true;
}

void GameLevel::Tick(float deltaTime)
{
	Level::Tick(deltaTime);
}

void GameLevel::Render(float deltaTime)
{
	Level::Render(deltaTime);
}
