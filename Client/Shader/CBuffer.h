#pragma once
#include "Core/Object.h"

//상수버퍼
//CPU(Ram) 데이터를 GPU(vRam)으로 전달 시켜주기 위해
//사용하는 중간 매개체
//상수버퍼는 각 쉐이더 단계마다 설정이 가능하고
//여러개 만들수도 있다.
//같은 쉐이더 단계에 여러가지의 상수버퍼도 만들수 있는데
//구분은 register로 한다.
class CBuffer : public Object
{
public:
    CBuffer();
    virtual ~CBuffer();

protected:
    ComPtr<ID3D11Buffer> _buffer = nullptr;
    int _size = 0;
    int _register = 0;
    int _type = 0;

public:
    bool Create(int size, int regi, int type);
    void SetData(void* data);

    virtual void Update() = 0;
    virtual void Destroy() override;
};

