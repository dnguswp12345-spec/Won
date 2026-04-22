#include "pch.h"
#include "GraphicShader.h"
#include "Core/Device.h"
#include "Core/DirectoryManager.h"
#include "Common/LogManager.h"

GraphicShader::GraphicShader()
{}

GraphicShader::~GraphicShader()
{}

bool GraphicShader::Init()
{
    return false;
}

void GraphicShader::Destroy()
{}

void GraphicShader::SetShader()
{
    Device::Instance().GetContext()->VSSetShader(_vs.Get(), nullptr, 0);
    Device::Instance().GetContext()->PSSetShader(_ps.Get(), nullptr, 0);

    Device::Instance().GetContext()->IASetInputLayout(_inputLayout.Get());
}

void GraphicShader::AddInputLayoutDesc(const char* semetic, uint32 sementicIndex, DXGI_FORMAT fmt, uint32 inputSlot, uint32 size, D3D11_INPUT_CLASSIFICATION inputSlotClass, uint32 instanceDataStepRate)
{
    //inputlayout
    //버텍스를 gpu가 어떻게 해석할껀지 알려주는 설명서
    D3D11_INPUT_ELEMENT_DESC desc = {};

    //hlsl의 시멘틱 이름
    desc.SemanticName = semetic;

    //같은 이름의 시멘틱이 있을 경우 쓰는 인덱스
    desc.SemanticIndex = sementicIndex;

    //이 데이터의 포맷
    desc.Format = fmt;

    //이 데이터가 어떤 버텍스버퍼에서 오는지
    desc.InputSlot = inputSlot;

    //정점단위 데이터인지, 인스턴스 단위 인지
    desc.InputSlotClass = inputSlotClass;

    //인스턴스 일때만 사용
    desc.InstanceDataStepRate = instanceDataStepRate;

    //정점 시작부터 이 데이터까지의 거리
    desc.AlignedByteOffset = _inputLayoutSize;

    _inputLayoutSize += size;

    _descs.push_back(desc);

}

bool GraphicShader::CreateInputLayout()
{
    if (FAILED(Device::Instance().GetDevice()->CreateInputLayout(&_descs[0], (UINT)_descs.size(), _vsBlob->GetBufferPointer(), _vsBlob->GetBufferSize(), &_inputLayout)))
        return false;

    return true;
}

bool GraphicShader::LoadVertexShader(const char* entryName, const char* fileName)
{
    //쉐이더 코드를 불러오고
    //해당 쉐이더코드를 컴파일 한 다음
    //컴파일 결과물로 나온 바이트 코드를 들고 있을꺼에요.
    auto hlslPath = DirectoryManager::Instance().GetPath("HLSL");
    if (!hlslPath.has_value())
        return false;

    std::filesystem::path fullPath;
    if (!DirectoryManager::Instance().GetFile(hlslPath.value(), fileName, OUT fullPath))
        return false;

    uint32 flag = 0;
#ifdef _DEBUG
    flag = D3DCOMPILE_DEBUG;
#endif

    ComPtr<ID3DBlob> errorBlob = nullptr;

    if (FAILED(D3DCompileFromFile(fullPath.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, entryName, "vs_5_0", flag, 0, _vsBlob.GetAddressOf(), errorBlob.GetAddressOf())))
    {
#ifdef _DEBUG
        if (errorBlob)
        {
            std::string errorText((const char*)errorBlob->GetBufferPointer(), errorBlob->GetBufferSize());
            LogManager::Instance().Debug(errorText);
        }
#endif
        return false;
    }

    if (FAILED(Device::Instance().GetDevice()->CreateVertexShader(_vsBlob->GetBufferPointer(), _vsBlob->GetBufferSize(), nullptr, _vs.GetAddressOf())))
    {
        LogManager::Instance().Debug(__FILE__, __LINE__, "[CreateVertexShader Error]");
        return false;
    }

    return true;
}

bool GraphicShader::LoadPixelShader(const char* entryName, const char* fileName)
{
    //쉐이더 코드를 불러오고
        //해당 쉐이더코드를 컴파일 한 다음
        //컴파일 결과물로 나온 바이트 코드를 들고 있을꺼에요.
    auto hlslPath = DirectoryManager::Instance().GetPath("HLSL");
    if (!hlslPath.has_value())
        return false;

    std::filesystem::path fullPath;
    if (!DirectoryManager::Instance().GetFile(hlslPath.value(), fileName, OUT fullPath))
        return false;

    uint32 flag = 0;
#ifdef _DEBUG
    flag = D3DCOMPILE_DEBUG;
#endif

    ComPtr<ID3DBlob> errorBlob = nullptr;

    if (FAILED(D3DCompileFromFile(fullPath.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE, entryName, "ps_5_0", flag, 0, _psBlob.GetAddressOf(), errorBlob.GetAddressOf())))
    {
#ifdef _DEBUG
        if (errorBlob)
        {
            std::string errorText((const char*)errorBlob->GetBufferPointer(), errorBlob->GetBufferSize());
            LogManager::Instance().Debug(errorText);
        }
#endif
        return false;
    }

    if (FAILED(Device::Instance().GetDevice()->CreatePixelShader(_psBlob->GetBufferPointer(), _psBlob->GetBufferSize(), nullptr, _ps.GetAddressOf())))
    {
        LogManager::Instance().Debug(__FILE__, __LINE__, "[CreatePixelShader Error]");
        return false;
    }

    return true;
}
