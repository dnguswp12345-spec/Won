#include "pch.h"
#include "CBuffer.h"
#include "Core/Device.h"
#include "Common/Info.h"

CBuffer::CBuffer()
{}

CBuffer::~CBuffer()
{}

bool CBuffer::Create(int size, int regi, int type)
{
    _size = size;
    _register = regi;
    _type = type;

    D3D11_BUFFER_DESC desc = {};

    //D3D11_USAGE_DYNAMIC
    //상수버퍼는 정보 갱신이 자주 일어날수가 있어서
    //D3D11_USAGE_DYNAMIC 로 만들어 준다.
    desc.Usage = D3D11_USAGE_DYNAMIC;

    //버퍼 크기
    desc.ByteWidth = _size;
    
    //버퍼 용도
    desc.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    
    //버퍼에 cpu가 무슨일을 할 수 있는지
    desc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;

    if (FAILED(Device::Instance().GetDevice()->CreateBuffer(&desc, nullptr, _buffer.GetAddressOf())))
        return false;

    return true;
}

void CBuffer::SetData(void* data)
{
    D3D11_MAPPED_SUBRESOURCE map = {};
    
    //GetContext()->Map()
    //GPU리소스에 CPU가 접근 할 수 있도록 포인터를 얻어오는 함수
    CONTEXT->Map(_buffer.Get(), 0, D3D11_MAP_WRITE_DISCARD, 0, &map);

    memcpy(map.pData, data, _size);

    //해제 시켜줘야 함.
    CONTEXT->Unmap(_buffer.Get(), 0);

    //상수버퍼를 매핑할 쉐이더 단계에 해줘야 합니다.

    if (_type & SHADER_TYPE::VERTEX)
        CONTEXT->VSSetConstantBuffers(_register/*상수버퍼를 바인딩할 레지스터 번호*/, 1, _buffer.GetAddressOf());
    if (_type & SHADER_TYPE::PIXEL)
        CONTEXT->PSSetConstantBuffers(_register/*상수버퍼를 바인딩할 레지스터 번호*/, 1, _buffer.GetAddressOf());
}

void CBuffer::Update()
{}

void CBuffer::Destroy()
{}
