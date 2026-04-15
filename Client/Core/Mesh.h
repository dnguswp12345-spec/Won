#pragma once
#include "Asset.h"


struct FMeshSlot
{
    FIndexBuffer _indexBuffer;
    Ptr<class Material> _material;
};

class Mesh : public Asset
{
public:
    Mesh();
    virtual ~Mesh();

protected:
    //정점 데이터 정보
    FVertexBuffer _vertexBuffer;
    
    ////인덱스 정보
    //FIndexBuffer _indexBuffer;
    std::vector<FMeshSlot> _meshSlots;

    //정점들이 어떻게 도형을 그릴것인지 규칙
    D3D11_PRIMITIVE_TOPOLOGY _primitive;

    //D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST 
    //정점 3개로 삼각형 1개 그리기

public:
    bool CreateMesh(void* vertexData, int32 size, int32 count, D3D11_USAGE vertexUsage,
        D3D11_PRIMITIVE_TOPOLOGY primitive, void* indexData, int32 indexSize, int32 indexCount,
        DXGI_FORMAT fmt, D3D11_USAGE indexUsage = D3D11_USAGE_DEFAULT);

    bool CreateBuffer(ComPtr<ID3D11Buffer>& buffer, D3D11_BIND_FLAG flag, void* data, int32 size, int32 coutn, D3D11_USAGE usage);
    void Render();

    size_t GetSlotCount()
    {
        return _meshSlots.size();
    }

    const FMeshSlot* GetSlot(int idx)
    {
        if (idx < 0 || idx >= _meshSlots.size())
            return nullptr;

        return &_meshSlots[idx];
    }

    virtual void Destroy() override;
};

