#include "pch.h"
#include "Player.h"

#include "Controller/PlayerController.h"
#include "World/Level.h"

#include "Component/MovementComponent.h"
#include "Component/MeshComponent.h"
#include "Component/CameraComponent.h"
#include "Component/AABBCollisionComponent.h"
#include "Component/SphereCollisionComponent.h"
#include "Component/StaticMeshComponent.h"

#include "Common/LogManager.h"

#include "Core/TimeManager.h"



bool Player::Init(int32 id, const FVector3D& pos, const FVector3D& scale, const FRotator& rot)
{
    Pawn::Init(id, pos, scale, rot);

    //컨트롤러를 생성(PlayerController로)
    _controller = GetLevel()->SpawnActor<PlayerController>(pos, scale, rot);
    
    //컨트롤러가 조종하는 대상을 지정
    _controller->SetPawn(This<Player>());

    Ptr<StaticMeshComponent> meshComp = CreateSceneComponent<StaticMeshComponent>("Mesh");
   /* meshComp->SetMesh("Triangle");
    meshComp->SetShader("ColorMeshShader");*/
    meshComp->SetMesh("TexRect");
    meshComp->AddTexture(0, "muzi", 0);

    //루트컴포넌트를 지정한다.
    SetRootComponent(meshComp);

    //meshComp->SetOpacity(0, 0.3f);

   /* Ptr<MeshComponent> t1 = CreateSceneComponent<MeshComponent>("t1");
    t1->AttachToComponent(_root);

    Ptr<MeshComponent> t2 = CreateSceneComponent<MeshComponent>("t2");
    t2->AttachToComponent(t1);

    auto foundComp  = FindSceneComponent("t2");*/

    //InputComponent를 가져온다.
    Ptr<InputComponent> inputComp = GetController<PlayerController>()->GetInputComponent();

    //MoveContext를 있으면 가져오고 없으면 만들어서 가져온다.
    auto moveContext = InputSystem::Instance().FindOrAddInputContext("DEFAULT_CONTEXT");
    
    //MoveRight 액션을 있으면 가져오고 없으면 만들어서 가져온다.
    auto moveRight = InputSystem::Instance().FindOrAddInputAction("MOVE_RIGHT");
    auto moveleft = InputSystem::Instance().FindOrAddInputAction("MOVE_LEFT");
    auto moveUp = InputSystem::Instance().FindOrAddInputAction("MOVE_UP");
    auto moveDown = InputSystem::Instance().FindOrAddInputAction("MOVE_DOWN");
    auto change = InputSystem::Instance().FindOrAddInputAction("change");


    //MoveContext 에 MoveRight 액션을 키보드 D키와 함께 바인딩한다.
    moveContext->BindInputAction(moveRight, 'D');
    moveContext->BindInputAction(moveleft, 'A');
    moveContext->BindInputAction(moveUp, 'W');
    moveContext->BindInputAction(moveDown, 'S');
    moveContext->BindInputAction(change, '1');

    //InputComponent에 MoveContext를 등록한다.
    inputComp->AddInputContext("DEFAULT_CONTEXT");
    
    //InputComponent에 등록된 컨텍스트와 그 안에 액션에 따른 함수를 등록해준다.
    //누르고 있을때, Player 클래스의 MoveRight 함수를 호출해준다.
    inputComp->BindAction(moveContext->GetName(), moveRight->GetName(), INPUT_TYPE::HOLD, this, &Player::MoveRight);
    inputComp->BindAction(moveContext->GetName(), moveRight->GetName(), INPUT_TYPE::UP, this, &Player::MoveStop);

    inputComp->BindAction(moveContext->GetName(), moveUp->GetName(), INPUT_TYPE::HOLD, this, &Player::MoveUp);
    inputComp->BindAction(moveContext->GetName(), moveUp->GetName(), INPUT_TYPE::UP, this, &Player::MoveStop);

    inputComp->BindAction(moveContext->GetName(), moveDown->GetName(), INPUT_TYPE::HOLD, this, &Player::MoveDown);
    inputComp->BindAction(moveContext->GetName(), moveDown->GetName(), INPUT_TYPE::UP, this, &Player::MoveStop);

    inputComp->BindAction(moveContext->GetName(), moveleft->GetName(), INPUT_TYPE::HOLD, this, &Player::MoveLeft);
    inputComp->BindAction(moveContext->GetName(), moveleft->GetName(), INPUT_TYPE::UP, this, &Player::MoveStop);

    inputComp->BindAction(moveContext->GetName(), change->GetName(), INPUT_TYPE::DOWN, [](float time)
        {
            auto Context = InputSystem::Instance().FindOrAddInputContext("DEFAULT_CONTEXT");
            Context->ChangeInputActionKey("MOVE_RIGHT", VK_RIGHT);
            Context->ChangeInputActionKey("MOVE_LEFT", VK_LEFT);
        });


    //MovementComponent 생성한다.
    _movement = CreateActorComponent<MovementComponent>("Movement");
    _movement->SetUpdateComponent(_root);

    _movement->SetSpeed(100.f);

    //폰트 랜더링 --> 폰트 그리기(글자 출력)

    //1초마다 반복
    _timerID = TimeManager::Instance().SetTimer(1.f, true, []()
        {
            /*FVector2D mousePos = InputSystem::Instance().GetMousePos();
            LogManager::Instance().Info("Mouse Pos : ", (int)mousePos._x, mousePos._y);

            FVector2D mouseWorldPos = InputSystem::Instance().GetMouseWorldPos();
            LogManager::Instance().Info("mouseWorldPos : ", (int)mouseWorldPos._x, (int)mouseWorldPos._y);

            FVector2D mouseMove = InputSystem::Instance().GetMouseMove();
            LogManager::Instance().Info("mouseMove : ", (int)mouseMove._x, (int)mouseMove._y);*/
        });


    //카메라  생성
    _camera = CreateSceneComponent<CameraComponent>("Cam");

    //카메라 컴포넌트를 루트컴포넌트의 자식 컴포넌트로 붙힌다.
    _camera->AttachToComponent(_root);

    _col = CreateSceneComponent<AABBCollisionComponent>("AABB");
    _col->SetBoxSize(300.f, 300.f);
    _col->AttachToComponent(_root);
    _col->SetCollisionProfile("Player");

    _col->SetCollisionCallBack(eCollisionState::COLLISION_STATE_BLOCK, this, &Player::BlockCallBack);

    //_col->SetCollisionCallBack(eCollisionState::COLLISION_STATE_OVERLAP, this, &Player::OverlapCallBack);

    //_col->SetCollisionCallBack(eCollisionState::COLLISION_STATE_RELEASE, this, &Player::ReleaseCallBack);

    //_colSphere = CreateSceneComponent<SphereCollisionComponent>("Sphere");
    //_colSphere->SetRedius(150.f);
    //_colSphere->AttachToComponent(_root);
    //_colSphere->SetCollisionProfile("Player");

    return true;
}

void Player::Tick(float deltaTime)
{
    Pawn::Tick(deltaTime);

  /*  if (_opacity >= 1.f)
        reverse = true;
    else if(_opacity <= 0.1f)
        reverse = false;

    if (reverse)
        _opacity -= deltaTime;
    else
        _opacity += deltaTime;

    Ptr<StaticMeshComponent> mesh = Cast<SceneComponent, StaticMeshComponent>(_root);
    mesh->SetOpacity(0, _opacity);*/
}

void Player::Collision(float deltaTime)
{
    Pawn::Collision(deltaTime);
}

void Player::Render(float deltaTime)
{
    Pawn::Render(deltaTime);
}

void Player::Destroy()
{
    Pawn::Destroy();

    TimeManager::Instance().RemoveTimer(_timerID);
}

void Player::MoveRight(float deltaTime)
{
    _movement->SetMoveAxis(FVector3D::Axis_X);
}

void Player::MoveLeft(float deltaTime)
{
    _movement->SetMoveAxis(-FVector3D::Axis_X);
}

void Player::MoveUp(float deltaTime)
{
    _movement->SetMoveAxis(FVector3D::Axis_Y);
}

void Player::MoveDown(float deltaTime)
{
    _movement->SetMoveAxis(-FVector3D::Axis_Y);
}

void Player::MoveStop(float deltaTime)
{
    _movement->Stop();
}

void Player::BlockCallBack(Weak<class CollisionComponent> dest)
{
    LogManager::Instance().Debug("충돌함..!");
}

void Player::OverlapCallBack(Weak<class CollisionComponent> dest)
{
    LogManager::Instance().Debug("지금 겹쳐있음..!");
}

void Player::ReleaseCallBack(Weak<class CollisionComponent> dest)
{
    LogManager::Instance().Debug("충돌했다가 이제 안합니다..!");
}

