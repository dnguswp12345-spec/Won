#include "pch.h"
#include "Mesh.h"
#include "Device.h"
#include "Material.h"
#include "AssetManager.h"

Mesh::Mesh()
{}

Mesh::~Mesh()
{}

//메시 만들기 --> 정점정보랑 인덱스 정보를 받아서
bool Mesh::CreateMesh(void* vertexData, int32 size, int32 count, D3D11_USAGE vertexUsage, D3D11_PRIMITIVE_TOPOLOGY primitive, void* indexData, int32 indexSize, int32 indexCount, DXGI_FORMAT fmt, D3D11_USAGE indexUsage)
{
    //ex) size --> 4, count --> 8 
    _vertexBuffer._size = size;
    _vertexBuffer._count = count;
    _vertexBuffer._data.resize(size * count); //ex) 32byte 공간 확보
    memcpy(_vertexBuffer._data.data(), vertexData, size * count);

    if (!CreateBuffer(_vertexBuffer._buffer, D3D11_BIND_VERTEX_BUFFER, vertexData, size, count, vertexUsage))
        return false;

    _primitive = primitive;

    if (indexData)
    {
        FMeshSlot slot;

        slot._indexBuffer._size = indexSize;
        slot._indexBuffer._count = indexCount;
        slot._indexBuffer._data.resize(indexSize * indexCount);
        slot._indexBuffer._fmt = fmt;
        memcpy(slot._indexBuffer._data.data(), indexData, indexSize * indexCount);

        if (!CreateBuffer(slot._indexBuffer._buffer, D3D11_BIND_INDEX_BUFFER, indexData, indexSize, indexCount, indexUsage))
            return false;

        slot._material = MATERIAL_MANAGER->CreateMaterialInstance("DefaultMaterial");

        _meshSlots.push_back(slot);

    }

    return true;
}

bool Mesh::CreateBuffer(ComPtr<ID3D11Buffer>& buffer, D3D11_BIND_FLAG flag, void* data, int32 size, int32 count, D3D11_USAGE usage)
{
    //버퍼를 만들기

    //D3D11_BUFFER_DESC : 생성하려는 버퍼의 정보를 담은 구조체
    D3D11_BUFFER_DESC bufferDesc = {};

    //버퍼의 총 크기
    bufferDesc.ByteWidth = size * count;

    //버퍼의 사용 방식
    bufferDesc.Usage = usage;

    //버퍼의 용도
    bufferDesc.BindFlags = flag;

    bufferDesc.StructureByteStride = size;

    //CPUAccessFlags : 버퍼의 CPU 접근 권한
    if (usage == D3D11_USAGE_DYNAMIC)
        bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
    else if (usage == D3D11_USAGE_STAGING)
        bufferDesc.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE | D3D11_CPU_ACCESS_READ;

    //버퍼 생성
    D3D11_SUBRESOURCE_DATA bufferData = {};
    bufferData.pSysMem = data;

    if(FAILED(Device::Instance().GetDevice()->CreateBuffer(&bufferDesc, &bufferData, buffer.GetAddressOf())))
        return false;

    return true;
}

void Mesh::Render()
{
    uint32 stride = _vertexBuffer._size;
    uint32 offset = 0;

    Device::Instance().GetContext()->IASetPrimitiveTopology(_primitive);
    Device::Instance().GetContext()->IASetVertexBuffers(0, 1, _vertexBuffer._buffer.GetAddressOf(), &stride, &offset);


    size_t size = _meshSlots.size();
    if (size > 0)
    {
        for (size_t i = 0; i < size; ++i)
        {
            Device::Instance().GetContext()->IASetIndexBuffer(_meshSlots[i]._indexBuffer._buffer.Get(), _meshSlots[i]._indexBuffer._fmt, 0);

            Device::Instance().GetContext()->DrawIndexed(_meshSlots[i]._indexBuffer._count, 0, 0);

        }
    }
    else
    {
        Device::Instance().GetContext()->IASetIndexBuffer(nullptr, DXGI_FORMAT_UNKNOWN, 0);
        Device::Instance().GetContext()->Draw(_vertexBuffer._count, 0);
    }
}

void Mesh::Destroy()
{}
