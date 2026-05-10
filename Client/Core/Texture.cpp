#include "pch.h"
#include "Texture.h"

#include "DirectoryManager.h"

#include "Device.h"

#ifdef _DEBUG
#pragma comment(lib, "DirectXTex_Debug.lib")
#else
#pragma comment(lib, "DirectXTex.lib")
#endif // _DEBUG

//텍스쳐 정보 가져오기
const FTextureInfo* Texture::GetTexture(int32 idx) const
{
    if (idx < 0 || static_cast<size_t>(idx) >= _textureInfos.size())
        return nullptr;

    return &_textureInfos[idx];
}

//텍스쳐 불러오기
bool Texture::LoadTexture(const std::wstring& fileName)
{
    std::filesystem::path filePath;
    std::optional<std::filesystem::path> resPath = DirectoryManager::Instance().GetPath("Resources");

    //리소스 폴더 아래 텍스쳐 폴더가 있는지
    //있다면 그 경로를 filePath에 넣어준다.
    if (!DirectoryManager::Instance().GetDiretory(resPath.value(), "Texture", filePath))
        return false;

    //filePath + fileName 두개를 더한 경로에
    //파일이 존재한다면 filePath 에 그 경로를 넣어준다.
    if (!DirectoryManager::Instance().GetFile(filePath, fileName, filePath))
        return false;

    //파일의 확장자에 따라서
    //로드하는 함수가 달라지므로,, 확장자를 확인하여
    //텍스쳐를 로드한다.
    FTextureInfo texture;
    if (DirectoryManager::Instance().IsExtension(filePath, ".DDS"))
    {
        if (FAILED(DirectX::LoadFromDDSFile(filePath.wstring().c_str(), DirectX::DDS_FLAGS_NONE, nullptr, texture._image)))
            return false;
    }
    else if (DirectoryManager::Instance().IsExtension(filePath, ".TGA"))
    {
        if (FAILED(DirectX::LoadFromTGAFile(filePath.wstring().c_str(), nullptr, texture._image)))
            return false;
    }
    else
    {
        if (FAILED(DirectX::LoadFromWICFile(filePath.wstring().c_str(), DirectX::WIC_FLAGS_NONE, nullptr, texture._image)))
            return false;
    }

    size_t srcIndex = _textureInfos.size();

    //텍스쳐의 가로, 세로 크기를 저장한다.
    texture._fileName = fileName;
    texture._width = texture._image.GetImages()->width;
    texture._height = texture._image.GetImages()->height;
    
    _textureInfos.emplace_back(std::move(texture));

    return CreateResourceView(srcIndex);
}

void Texture::SetShader(int32 registerNum, int32 shaderBufferType, int32 textureIndex)
{
    //쉐이더리소스 뷰를 각 쉐이더 단계에 바인딩
    if (textureIndex < 0 || static_cast<size_t>(textureIndex) >= _textureInfos.size())
        return;
    
    if (shaderBufferType & SHADER_TYPE::VERTEX)
        Device::Instance().GetContext()->VSSetShaderResources(registerNum, 1, _textureInfos[textureIndex]._srv.GetAddressOf());

    if (shaderBufferType & SHADER_TYPE::PIXEL)
        Device::Instance().GetContext()->PSSetShaderResources(registerNum, 1, _textureInfos[textureIndex]._srv.GetAddressOf());
}

void Texture::ResetShader(int32 registerNum, int32 shaderBufferType)
{
    //랜더링이 끝나면 쉐이더 리소스를 해제해야 함.
    //안 그러면 의도하지 않은 텍스쳐가 출력이 될 수 도 있어요.

    ID3D11ShaderResourceView* srv = nullptr;

    if (shaderBufferType & SHADER_TYPE::VERTEX)
        Device::Instance().GetContext()->VSSetShaderResources(registerNum, 1, &srv);

    if (shaderBufferType & SHADER_TYPE::PIXEL)
        Device::Instance().GetContext()->PSSetShaderResources(registerNum, 1, &srv);
}

void Texture::Destroy()
{
    //nothing
}

bool Texture::CreateResourceView(int32 idx)
{
    if (idx < 0 || static_cast<size_t>(idx) >= _textureInfos.size())
        return false;

    if(FAILED(DirectX::CreateShaderResourceView(Device::Instance().GetDevice().Get(), _textureInfos[idx]._image.GetImages(), _textureInfos[idx]._image.GetImageCount(), _textureInfos[idx]._image.GetMetadata(), _textureInfos[idx]._srv.GetAddressOf())))
        return false;

    return true;
}
