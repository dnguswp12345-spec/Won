#pragma once
#include "Shader.h"
#include <vector>

class GraphicShader : public Shader
{
public:
    GraphicShader();
    ~GraphicShader();

private:
    //ID3D11InputLayout
    //버텍스 쉐이더에서 gpu(HLSL)이 버텍스들을 어떻게 읽을지 알려주는 설명서
    ComPtr<ID3D11InputLayout> _inputLayout = nullptr;
    std::vector<D3D11_INPUT_ELEMENT_DESC> _descs;
    uint32 _inputLayoutSize = 0;

    //버텍스 쉐이더(정점 쉐이더) 객체
    ComPtr<ID3D11VertexShader> _vs = nullptr;

    //버텍스 쉐이더 코드를 컴파일하고 나온 바이트 코드를 저장하기 위한 버퍼
    ComPtr<ID3DBlob> _vsBlob = nullptr;

    //픽셀쉐이더 객체
    ComPtr<ID3D11PixelShader> _ps = nullptr;

    //픽셀 쉐이더 코드를 컴파일하고 나온 바이트 코드를 저장하기 위한 버퍼
    ComPtr<ID3DBlob> _psBlob = nullptr;


public:
    virtual bool Init() override;
    virtual void Destroy() override;
    
    //가상함수 재정의 뒤에 final 붙이면 
    //아래 더 상속받은 클래스에서
    //해당 함수를 재정의 못한다.
    virtual void SetShader() final; 

    void AddInputLayoutDesc(const char* semetic, uint32 sementicIndex, DXGI_FORMAT fmt, uint32 inputSlot,
        uint32 size, D3D11_INPUT_CLASSIFICATION inputSlotClass, uint32 instanceDataStepRate);

    bool CreateInputLayout();

    bool LoadVertexShader(const char* entryName, const char* fileName);
    bool LoadPixelShader(const char* entryName, const char* fileName);
};

