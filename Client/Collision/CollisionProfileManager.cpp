#include "pch.h"
#include "CollisionProfileManager.h"

bool CollisionProfileManager::Init()
{
    CreateChannel(COLLISION_CHANNEL_PLAYER, COLLISION_RESPONSE_IGNORE);
    CreateChannel(COLLISION_CHANNEL_MONSTER, COLLISION_RESPONSE_IGNORE);
    CreateChannel(COLLISION_CHANNEL_JUDGE, COLLISION_RESPONSE_IGNORE);//판정원채널 생성
    //IGNORE=기본적으로 모든 충돌 무시
    //(나중에 총알만 반응하게 따로 설정)
    CreateChannel(COLLISION_CHANNEL_BULLET, COLLISION_RESPONSE_IGNORE);//총알 채널 생성?
    //프로파일 생성 : 이름은 Player, 사용 채널은 PLAYER 채널
    CreateProfile("Player", COLLISION_CHANNEL_PLAYER);
    CreateProfile("Monster", COLLISION_CHANNEL_MONSTER);
    CreateProfile("Judge", COLLISION_CHANNEL_JUDGE);//Judge라는이름의 충돌 프로파일 생성
    CreateProfile("Bullet", COLLISION_CHANNEL_BULLET);//Bullet라는이름의 충돌 프로파일 생성

    //JudgementActor.cpp에서
    // _col->SetCollisionProfile("Judge")로 연결해서 쓸거야.
    SetProfileResponse("Player",
        std::make_pair(COLLISION_CHANNEL_MONSTER, COLLISION_RESPONSE_OVERLAP),
        std::make_pair(COLLISION_CHANNEL_BULLET, COLLISION_RESPONSE_IGNORE),
        std::make_pair(COLLISION_CHANNEL_ITEM, COLLISION_RESPONSE_BLOCK),
        std::make_pair(COLLISION_CHANNEL_BOSS, COLLISION_RESPONSE_OVERLAP)
    );
    SetProfileResponse("Monster",
        std::make_pair(COLLISION_CHANNEL_PLAYER, COLLISION_RESPONSE_OVERLAP)
    );
    SetProfileResponse("Judge",
        std::make_pair(COLLISION_CHANNEL_BULLET, COLLISION_RESPONSE_OVERLAP)
    );//판정원이 총알이랑 겹칠때만 사용
    SetProfileResponse("Bullet",
        std::make_pair(COLLISION_CHANNEL_JUDGE, COLLISION_RESPONSE_OVERLAP)
    );//총알은판정원이랑 겹칠때만사용

    return true;
}

Ptr<class CollisionProfile> CollisionProfileManager::FindProfile(const std::string& name)
{
    auto it = _profiles.find(name);
    if (_profiles.end() == it)
        return nullptr;

    return it->second;
}

void CollisionProfileManager::CreateChannel(eCollisionChannel channel, eCollisionResponse response)
{
    if (_channels.end() != _channels.find(channel))
        return;

    _channels[channel] = response;
}

void CollisionProfileManager::CreateProfile(const std::string & name, eCollisionChannel channel)
{
    if (_channels.end() == _channels.find(channel))
        return;

    if (_profiles.end() != _profiles.find(name))
        return;

    Ptr<CollisionProfile> profile = New<CollisionProfile>();
    profile->_name = name;
    profile->_channel = channel;

    //프로파일을 새로 만들게 되면
    //채널 목록을 확인하여 다른 채널들과의 기본 반응을 넣어준다.
    for (auto it : _channels)
        profile->_response[it.first] = it.second;

    _profiles[profile->_name] = profile;
}

void CollisionProfileManager::SetProfileResponse(const std::string & proflieName, eCollisionChannel channel, eCollisionResponse response)
{
    Ptr<CollisionProfile> profile = FindProfile(proflieName);
    if (nullptr == profile)
        return;

    profile->_response[channel] = response;
}

void CollisionProfileManager::Destroy()
{
    for (auto& it : _profiles)
        DESTROY(it.second);

    _profiles.clear();
    _channels.clear();
}
