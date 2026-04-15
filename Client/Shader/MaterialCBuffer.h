#pragma once
#include "CBuffer.h"
#include "CBufferData.h"

class MaterialCBuffer : public CBuffer
{
public:
    MaterialCBuffer();
    virtual ~MaterialCBuffer();

private:
    FMaterialCBufferData _data;

public:
    virtual void Update();

    void SetBaseColor(float r, float g, float b, float a);
    void SetBaseColor(const FVector4D& color);
    void SetOpacity(float op);
    void SetTextureWidth(int32 w);
    void SetTextureHeight(int32 h);
};

