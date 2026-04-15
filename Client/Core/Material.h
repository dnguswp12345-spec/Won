#pragma once
#include "Asset.h"
#include "Texture.h"

#include <vector>

struct FMaterialTextureInfo
{
    std::string _name;
    Weak<class Texture> _texture;
    int32 _registerNum;
    int32 _shaderBufferType;
    int32 _textureIndex;
};

class Material :
    public Asset
{
    friend class MaterialManager;

public:
    Material();
    virtual ~Material();

protected:
    std::vector<FMaterialTextureInfo> _textures;
    Ptr<class Shader> _pixelShader;             //재질마다 다른 픽셀쉐이더를 쓸 수도 있어서
    Ptr<class MaterialCBuffer> _buffer;         //재질마다 상수버퍼 데이터가 다를 수 도 있어서.
    eTextureSampleType _sampleType = eTextureSampleType::TEXTURE_SAMPLE_LINEAR;
    FVector4D _baseColor = FVector4D(1.f, 1.f, 1.f, 1.f); //색깔
    float _opacity = 1.f; //투명도

public:
    void SetBaseColor(float r, float g, float b, float a);
    void SetBaseColor(const FVector4D& color);
    void SetOpacity(float op);
    void SetSamplerType(eTextureSampleType type);

    void AddTexture(Ptr<class Texture> texture, int32 registerNum, int32 shaderBufferType = SHADER_TYPE::PIXEL, int32 textureIndex = 0);
    void AddTexture(const std::string& name, int32 registerNum, int32 shaderBufferType = SHADER_TYPE::PIXEL, int32 textureIndex = 0);
    void SetPixelShader(const std::string& name);
    void SetMaterial();
    void ResetMaterial();
     
    Ptr<Material> Clone();

    virtual void Destroy() override;
};

