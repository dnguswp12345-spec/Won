#pragma once
#include "Common/Singleton.h"
#include <fstream>
#include <filesystem> //C++에서 제공하는 파일 경로, 파일에 대한 헤더
#include <unordered_map>

class DirectoryManager : public Singleton<DirectoryManager>
{
    DECLARE_SINGLETON(DirectoryManager)

private:
    //std::filesystem::path  경로
    
    //기본 경로
    std::filesystem::path _rootPath;
    
    //루트 패스의 부모 경로
    std::filesystem::path _rootParentPath;

    //자주 사용하는 경로들은 미리 캐싱해놓는다.
    std::unordered_map<std::string, std::filesystem::path> _paths;

private:
    void RegisterPath(const std::string& path);

public:
    void Init();
    virtual void Destroy() override;

    const std::filesystem::path& GetRootPath() const { return _rootPath; }

    //std::optional<T> : 있을수도 있고, 없을수도 있다.(값이)
    std::optional<std::filesystem::path> GetPath(const std::string& pathName) const;

    //루트패스를 통해 파일의 경로를 얻어온다.
    bool GetDirectoryFromRoot(const std::string& dirName, OUT std::filesystem::path& outVal);

    //루트패스를 통해 파일의 경로를 얻어온다.
    bool GetDirectoryFromRoot(const std::filesystem::path& dir, OUT std::filesystem::path& outVal);
    
    //basePath + dirName(디렉토리이름)(폴더이름) --> 이걸 통해 폴더(디렉토리) 경로를 얻어온다.(풀패스)
    bool GetDiretory(const std::filesystem::path& basePath, const std::filesystem::path& dirName, OUT std::filesystem::path& outVal);

    //basePath + fileName(파일이름) --> 이걸 통해 파일 경로를 얻어온다.(파일의 풀패스)
    bool GetFile(const std::filesystem::path& basePath, const std::filesystem::path& fileName, OUT std::filesystem::path& outVal);

    //매개변수로 들어온 경로가 파일이 맞는지
    bool IsFile(const std::filesystem::path& path);

    //매개변수로 들어온 경로가 폴더(디렉토리)가 맞는지
    bool IsDirectory(const std::filesystem::path& path);
    
    //확장자 비교
    //ex) path --> 여기 파일 D//Project//Game//Texture//a.jpg
    //   extension --> 확장자 랑 비교 //jpg
    bool IsExtension(const std::filesystem::path& path, const std::string& extension);
};

