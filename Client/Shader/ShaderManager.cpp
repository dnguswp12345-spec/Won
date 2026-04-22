#include "pch.h"
#include "ShaderManager.h"
#include "ColorMeshShader.h"
#include "Common/LogManager.h"

#include "ColorCBuffer.h"
#include "MaterialCBuffer.h"

#include "FrameMeshShader.h"
#include "MaterialPixelShader.h"
#include "StaticMeshShader.h"

#include "Core/Device.h"

void ShaderManager::CreateSampler()
{
    D3D11_SAMPLER_DESC desc = {};
    desc.AddressU = D3D11_TEXTURE_ADDRESS_WRAP;
    desc.AddressV = D3D11_TEXTURE_ADDRESS_WRAP;
    desc.AddressW = D3D11_TEXTURE_ADDRESS_WRAP;
    desc.ComparisonFunc = D3D11_COMPARISON_NEVER;
    
    desc.MinLOD = 0;
    desc.MaxLOD = D3D11_FLOAT32_MAX;

    //포인트 샘플러
    desc.Filter = D3D11_FILTER_MIN_MAG_MIP_POINT;
    Device::Instance().GetDevice()->CreateSamplerState(&desc, _samplers[TEXTURE_SAMPLE_POINT].GetAddressOf());

    //
    desc.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
    Device::Instance().GetDevice()->CreateSamplerState(&desc, _samplers[TEXTURE_SAMPLE_LINEAR].GetAddressOf());

    desc.Filter = D3D11_FILTER_ANISOTROPIC;
    desc.MaxAnisotropy = 16; // 1~16, 높을수록 품질좋고 무겁다. (근데 2d 게임에서는 거의 쓸일이 없다)
    Device::Instance().GetDevice()->CreateSamplerState(&desc, _samplers[TEXTURE_SAMPLE_ANISOTROPIC].GetAddressOf());
}

bool ShaderManager::Init()
{
    if (false == CreateShader<ColorMeshShader>("ColorMeshShader"))
    {
        LogManager::Instance().Debug("CreateShader<ColorMeshShader> Error");
        return false;
    }

    if (false == CreateShader<FrameMeshShader>("FrameMeshShader"))
    {
        LogManager::Instance().Debug("CreateShader<ColorMeshShader> Error");
        return false;
    }

    if (false == CreateShader<StaticMeshShader>("StaticMeshShader"))
    {
        LogManager::Instance().Debug("CreateShader<StaticMeshShader> Error");
        return false;
    }

    if (false == CreateShader<MaterialPixelShader>("MaterialPixelShader"))
    {
        LogManager::Instance().Debug("CreateShader<MaterialPixelShader> Error");
        return false;
    }


    if (false == CreateCBuffer<TransformCBuffer>("Transform", sizeof(FTransformCBufferData), 0, SHADER_TYPE::VERTEX))
    {
        LogManager::Instance().Debug("CreateCBuffer<TransformCBuffer> Error");
        return false;
    }

    if (false == CreateCBuffer<ColorCBuffer>("Color", sizeof(FColorCBufferData), 0, SHADER_TYPE::PIXEL))
    {
        LogManager::Instance().Debug("CreateCBuffer<ColorCBuffer> Error");
        return false;
    }

    if (false == CreateCBuffer<MaterialCBuffer>("Material", sizeof(FMaterialCBufferData), 1, SHADER_TYPE::PIXEL))
    {
        LogManager::Instance().Debug("CreateCBuffer<MaterialCBuffer> Error");
        return false;
    }


    CreateSampler();

    return true;
}

void ShaderManager::Destroy()
{
    for (auto& it : _shaders)
    {
        DESTROY(it.second);
    }

    for (auto& it : _cBuffers)
    {
        DESTROY(it.second);
    }

    _shaders.clear();
    _cBuffers.clear();
}

Ptr<Shader> ShaderManager::FindShader(const std::string & name)
{
    auto it = _shaders.find(name);
    if (_shaders.end() == it)
        return nullptr;

    return it->second;
}

void ShaderManager::SetSample(eTextureSampleType type)
{
    Device::Instance().GetContext()->PSSetSamplers(0, 1, _samplers[type].GetAddressOf());
}
