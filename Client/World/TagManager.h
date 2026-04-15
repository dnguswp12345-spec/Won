#pragma once
#include "Core/SubManager.h"

#include <unordered_map>
#include <set>

class TagManager : public SubManager
{
public:
    TagManager() = default;
    virtual ~TagManager() = default;
    TagManager(const TagManager&) = delete;
    TagManager(TagManager&&) = delete;
    TagManager& operator=(const TagManager&) = delete;
    TagManager& operator=(TagManager&&) = delete;

protected:
    //같은 태그 이름을 가진 객체들의 ID를 set으로 들고  있는다.
    //고블린       (ID : 1)       : 고블린, 몬스터, 일반
    //고블린 아처  (ID : 2)   : 고블린, 몬스터, 엘리트
    //고블린 메이지 (ID : 3)  : 고블린, 몬스터, 보스

    //고블린 --> 1, 2, 3
    //몬스터 --> 1, 2, 3
    //일반 ---> 1,
    //엘리트 ---> 2
    //보스 ---> 3
    std::unordered_map<std::string, std::set<int32>> _actorFinder;

public:
    bool Init();
    void Add(const std::string& tag, int32 id);
    void Erase(const std::string& tag, int32 id);
    void Clear();
    void GetActorIDs(const std::string& tag, OUT std::vector<int32>& outArr);

    virtual void Destroy() override;
};

