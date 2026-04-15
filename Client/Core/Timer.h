#pragma once
#include "Object.h"

#include <functional>

class Timer : public Object
{
public:
    Timer() = default;
    virtual ~Timer() = default;
    Timer(const Timer&) = delete;
    Timer(Timer&&) = delete;
    Timer& operator=(const Timer&) = delete;
    Timer& operator=(Timer&&) = delete;

private:
    float _expireTime = 0.f;//만료시간
    float _accTime = 0.f;//누적시간
    bool _run = false;
    bool _repeat = false; //반복여부
    std::function<void()> _callback; //타이머가 지정된 시간에 따라 해야할 일을 바인딩

public:
    const bool IsRun() const;
    void Tick(float deltaTime);
    void Stop();

    virtual void Destroy() override;

    template<typename T>
    void SetTimer(float expireTime, bool repeat, T&& func)
    {
        if (_run)
            return;

        _expireTime = expireTime;
        _repeat = repeat;
        _callback = std::forward<T>(func);
        _accTime = 0.f;
        _run = true;
    }

    template<typename T>
    void SetTimer(float expireTime, bool repeat, T* obj, void(T::* func)())
    {
        if (_run)
            return;

        _expireTime = expireTime;
        _repeat = repeat;
        _callback = std::bind(func, obj);
        _accTime = 0.f;
        _run = true;
    }
};

