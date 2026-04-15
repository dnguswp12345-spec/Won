#pragma once
#include "Common/Info.h"
#include "Common/Singleton.h"
#include "Common/Vector2D.h"
#include "Defines.h"

//dx11 초기화 및 dx 객체 관리자
class Device : public Singleton<Device>
{
    DECLARE_SINGLETON(Device)

private:
    //버텍스 버퍼 : 정점들의 정보를 담는 버퍼

    //인덱스 버퍼 : 정점들이 어떻게 삼각형을 이루는지 담고있는 버퍼

    //폴리곤 : 삼각형
    //메시 : 삼각형들의 집합 

    //dx11 관련된 리소스를 만드는데 사용되는 가상 어댑터
    //얘를 통해서 대부분의 랜더링(그림 그리기)에 필요한 리소스를 생성합니다.
    Microsoft::WRL::ComPtr<ID3D11Device> _device = nullptr;

    //GPU에 랜더링(그림그리기)명령을 내리는 객체
    //랜더링 파이프라인 각 단계에 리소스를 바인딩 합니다.
    //랜더링 파이프라인 : DX11에서 그림그리기 위한 단계
    Microsoft::WRL::ComPtr<ID3D11DeviceContext> _context = nullptr;

    //페이지 플리핑 처리
    //랜더링 된 결과물을 화면에 출력하기 위함
    //스왑체인
    //화면에 이미지를 부드럽게 표시하기 위한 버퍼 교체 시스템
    Microsoft::WRL::ComPtr<IDXGISwapChain> _swapChain = nullptr;

    //특정 리소스(texture2D)를 랜더링의 목적지로
    //사용할 수 있게 지정하는 인터페이스
    Microsoft::WRL::ComPtr<ID3D11RenderTargetView> _targetView = nullptr;

    //3D 공간에서 픽셀마다 깊이값과 특정값을 저장하는 버퍼
    //특정영역에만 그림을 그리는 등의 특수효과 구현에 사용
    Microsoft::WRL::ComPtr<ID3D11DepthStencilView> _depthStencil = nullptr;

    HWND _hWnd = nullptr;
    FResolution _resolution = {};
    bool _windowMode = false;

public:
    Microsoft::WRL::ComPtr<ID3D11Device> GetDevice() const { return _device; }
    Microsoft::WRL::ComPtr<ID3D11DeviceContext> GetContext() const { return _context; }
    Microsoft::WRL::ComPtr<IDXGISwapChain> GetSwapChain() const { return _swapChain; }
    Microsoft::WRL::ComPtr<ID3D11RenderTargetView> GetTargetView() const { return _targetView; }
    Microsoft::WRL::ComPtr<ID3D11DepthStencilView> GetDepthStencil() const { return _depthStencil; }
    bool GetWindowMode() { return _windowMode; }
    const FResolution& GetRS() const { return _resolution; }
    FVector2D GetRSRate() const;

public:
    virtual void Destroy() override;
    bool Init(HWND hwnd, uint32 widht, uint32 height, bool windowMode);
    void ClearBackBuffer(float clearColor[4]);
    void ClearDepthStencil(float depth, uint8 stencil);
    void SetTarget();
    void Render();
};

#define DEVICE Device::Instance().GetDevice()
#define CONTEXT Device::Instance().GetContext()

