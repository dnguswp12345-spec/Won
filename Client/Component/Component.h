#pragma once
#include "Core/Object.h"

//컴포넌트 패턴
//부품이라고 볼 수 있다.
//게임 오브젝트의 기능들을 각각의 컴포넌트 라는 단위로 나눠서 관리를 하고
//개발을 진행하는것을 말한다.
//ex) 외형 컴포넌트, 사운드 컴포넌트, 입력 컴포넌트...등등등

//컴포넌트 패턴 장점
//1. 기능별로 컴포넌트를 나눠서 관리하기 때문에 유지보수가 편하다.
//2. 코드 재사용성이 높아진다.

//몬스터, 플레이어
//외형, 움직임, 공격
//몬스터에 외형 구현하고, 움직임 구현하고 공격을 구현
//플레이어 외형 구현하고, 움직임 구현하고 공격을 구현

//상용엔진 중에서 unity, unreal 엔진이 컴포넌트 패턴을 사용하고 있다.

//unreal 에서도 컴포넌트 패턴을  사용하고 있는데.
//언리얼은 컴포넌트를 크게 2가지 컴포넌트로 나눠서 사용합니다.
//1. 씬 컴포넌트
//-->트랜스폼(위치, 회전, 크기) 정보를 가지고 있는 컴포넌트 
//MeshComponent --> 위치, 크기, 회전 등 트랜스폼 정보가 필요하니까
//2. 액터 컴포넌트
//-->씬 컴포넌트를 제외한 나머지 기능들을 제공하는 컴포넌트
//AIComponent --> 얘는 기능만 있으니까

class Component : public Object
{
    friend class Actor;

public:
    Component();
    virtual ~Component();

protected:
    //weak_ptr로 가지고 있는 이유는
    //컴포넌트 <--> 액터 가 서로를 알고 있어야 하는데
    //액터가 컴포넌트를 shared_ptr로 들고 있을 꺼라서
    //서로 순환 참조를 막기 위해서 Component는 Actor를 weak_ptr로 들고 있는다.

    Weak<class Level> _level;
    Weak<class Actor> _owner;   //이 컴포넌트를 소유하고 있는 액터
    std::string _name;          //컴포넌트 이름
    int32 _id = -1;             //컴포넌트 아이디

public:
    const std::string& GetName() const { return _name; }
    void SetName(const std::string& name) { _name = name; }
    const int32 GetComponentID() const { return _id; }
    void SetComponentID(int32 id) { _id = id; }
    const Ptr<class Actor> GetOwner() const;
    void SetOwner(Ptr<class Actor> owner);

    virtual bool Init(int32 id, const std::string& name, Ptr<class Actor> owner);
    virtual void Tick(float deltaTime);
    virtual void Collision(float deltaTiem);
    virtual void Render(float deltaTime);

    virtual void Destroy() override;
};


