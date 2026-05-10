#include "pch.h"
#include "JudgementActor.h"
#include "Component/SphereCollisionComponent.h"//공충돌 컴포넌트 
#include "Component/MeshComponent.h"//이미지 출력 컴포넌트



JudgementActor::JudgementActor()
{
}

JudgementActor::~JudgementActor()
{
}

bool JudgementActor::Init(int32 id, const FVector3D& pos, const FVector3D& scale, const FRotator& rot)
{
    
    Actor::Init(id, pos, scale, rot);
    //부모 Init먼저 호출-> 기본 루트 컴포넌트 세팅됨
    _col = CreateSceneComponent<SphereCollisionComponent>("JudgeCol");
    //충돌 감지용 구체  생성->총알이 닿으면 OnOverlap호출됨
    _mesh = CreateSceneComponent<MeshComponent>("JudgeMesh");
    //화면에 
    _col->SetRedius(50.f);//판정원 크기
    _col->AttachToComponent(_root);//root는 척추같으 느낌SceneComponent가 공간을 차지하는 부품
    //ActorComponent가 기능만 있는 부품
    //충돌체를 루트(중시)에 붙인다.
    //=판정원이 움직이면 충돌체도 같이 움직임
    _col->SetCollisionProfile("Judge");//이 충돌체는 Judge프로파일 사용
    _col->SetCollisionCallBack(eCollisionState::COLLISION_STATE_OVERLAP/*enum소속값. 겹쳤을때 이걸 선택.*/, this/*이 JudgementActor자신*/, &JudgementActor::OnOverlap);//겹쳤을때 OnOverlap 함수 불러줘
    //정리하면언제?-> 겹쳤을때. 누가?->나. 뭐할거야?->OnOverlap함수 실행
    return true;//준비됐어?라고 하면 응!이라고 지금은 해놓은거
}

void JudgementActor::Tick(float deltaTime)
{
    Actor::Tick(deltaTime);
}

void JudgementActor::Render(float deltaTime)
{
    Actor::Render(deltaTime);
}

void JudgementActor::Destroy()
{
    Actor::Destroy();
}

void JudgementActor::OnOverlap(Weak<class CollisionComponent> dest)
{
}
