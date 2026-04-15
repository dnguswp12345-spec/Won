#pragma once
#include "Singleton.h"
#include "Info.h"
#include "Core/Logger.h"
#include <fstream> //C++에서 사용하는 파일 스트림

#include <thread> //C++에서 thread 를 사용하기 위해 추가해야 하는 헤더
#include <mutex> //C++에서 뮤텍스를 사용하기 위해 추가해야 하는 헤더

class LogManager : public Singleton<LogManager>
{
    DECLARE_SINGLETON(LogManager)

private:
    Logger _logger;
    std::ofstream _file;
    uint32 _lineCount = 0;
    uint32 _fileIndex = 0;
    bool _IsRun = false;

    //thread : 프로세스 내에서의 실행흐름
    //2개 이상의 쓰레드를 사용하는 걸 멀티쓰레드라고 해요.
    //쓰레드가 너무 많이 있어도 성능이 계속 계속 좋아지는건 아님.
    //이유는 쓰레드 간의 context switch(문맥교환) 비용이 들기 때문에
    //각각의 쓰레드들은 힙영역을 공유합니다.
    std::thread _logThread;

    //예를들어서.
    //count = 0;
    //thread1 --> count++ * 100
    //thread2 --> count++ * 100
    //--> count? 

    //race condition -- 경합 상태, 경쟁 상태
    //여러개 의 쓰레드가 있을때
    //쓰레드들이 동시에 접근하려는 것
    //그래서 락 이라는걸 걸어요.

    //한번에 한 쓰레드가 접근할 수 있게 하는것
    std::mutex _m;

public:
    void Init();
    virtual void Destroy() override;
    void FlushLog();
    void ProcessLog();


private:
    void OpenNewFile();

public:
    template<typename T, typename ...Args>
    void Debug(const T& data, const Args& ...args)
    {
        std::lock_guard lock(_m);

    //임계영역
        _logger.Logging(eLogLevel::Debug, data, args...);
    
    //
    }

    template<typename T, typename ...Args>
    void Info(const T& data, const Args& ...args)
    {
        std::lock_guard lock(_m);

        _logger.Logging(eLogLevel::Info, data, args...);
    }

    template<typename T, typename ...Args>
    void Warning(const T& data, const Args& ...args)
    {
        std::lock_guard lock(_m);

        _logger.Logging(eLogLevel::Warning, data, args...);
    }

    template<typename T, typename ...Args>
    void Error(const T& data, const Args& ...args)
    {
        std::lock_guard lock(_m);

        _logger.Logging(eLogLevel::Error, data, args...);
    }

    template<typename T, typename ...Args>
    void Fatal(const T& data, const Args& ...args)
    {
        std::lock_guard lock(_m);

        _logger.Logging(eLogLevel::Fatal, data, args...);
    }
};
