#pragma once
#include "Common/Singleton.h"
#include "Shader.h"
#include "TransformCBuffer.h"
#include <unordered_map>

class ShaderManager : public Singleton<ShaderManager>
{

    DECLARE_SINGLETON(ShaderManager)

protected:
    std::unordered_map<std::string, Ptr<Shader>> _shaders;
    std::unordered_map<std::string, Ptr<CBuffer>> _cBuffers;
    ComPtr<ID3D11SamplerState> _samplers[TEXURE_SAMPLE_END];

private:
    void CreateSampler();

public:
    bool Init();
    virtual void Destroy() override;
    Ptr<Shader> FindShader(const std::string& name);

    void SetSample(eTextureSampleType type);

    template<typename T>
    Ptr<T> FindCBuffer(const std::string& name)
    {
        auto it = _cBuffers.find(name);
        if (_cBuffers.end() == it)
            return nullptr;

        return Cast<CBuffer, T>(it->second);
    }

private:
    template<typename T>
    bool CreateShader(const std::string& name)
    {
        Ptr<Shader> shader = FindShader(name);
        if (shader)
            return false;

        shader = New<T>();
        if (false == shader->Init())
        {
            Delete(shader);
            return false;
        }

        _shaders[name] = shader;

        return true;
    }

    template<typename T>
    bool CreateCBuffer(const std::string& name, int size, int regi, int type)
    {
        Ptr<T> cbuffer = FindCBuffer<T>(name);
        if (cbuffer)
            return false;

        cbuffer = New<T>();
        if (false == cbuffer->Create(size, regi, type))
        {
            Delete(cbuffer);
            return false;
        }

        _cBuffers[name] = cbuffer;

        return true;
    }
};

