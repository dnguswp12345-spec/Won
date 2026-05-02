#include "pch.h"
#include "GameEngine.h"
#include "DirectoryManager.h"
#include "TimeManager.h"
#include "MemoryPool.h"
#include "ObjectPool.h"
#include "Device.h"
#include "AssetManager.h"
#include "Defines.h"

#include "Input/Input.h"
#include "Input/InputSystem.h"
#include "Shader/ShaderManager.h"
#include "Common/LogManager.h"
#include "World/World.h"
#include "Collision/CollisionProfileManager.h"

#include "Render/RenderManager.h"

bool GameEngine::_bIsRun = false;

void GameEngine::Destroy()
{
    DESTROY(_world)

    AssetManager::Instance().Destroy();
    ShaderManager::Instance().Destroy();

#ifdef _USE_MEMORY_POOL
    MemoryPool::Instance().Destroy();
#elif defined(_USE_OBJECT_POOL)
    ObjectPool::Instance().Destroy();
#endif

    DESTROY(_input)
    InputSystem::Instance().Destroy();


    LogManager::Instance().Destroy();
    DirectoryManager::Instance().Destroy();
}

bool GameEngine::Init(HINSTANCE inst, const wchar_t* name)
{
    FVector4D v1;
    bool b1;
    FVector4D v2;

    _hInst = inst;

    const wchar_t* safeName = (nullptr != name) ? name : L"";
    lstrcpyn(_className, safeName, _countof(_className));
    lstrcpyn(_titleName, safeName, _countof(_titleName));

    RegisterWindowClass();

    //윈도우 창 생성
    if (!Create())
        return false;

    _hdc = GetDC(_hWnd);

    _bIsRun = InitManager();
    if (!_bIsRun)
        return false;

    _world = New<World>();
    _world->Init("");

    return Run();
}

int GameEngine::Run()
{
    MSG msg = {};

    while (_bIsRun)
    {
        if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
        else
        {
            Logic();
        }
    }


    return (int)msg.wParam;
}

Ptr<class World> GameEngine::GetWorld() const
{
    return _world;
}

bool GameEngine::Create()
{
    _hWnd = CreateWindowW(_className, _titleName, WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, _hInst, nullptr);

    if (!_hWnd)
    {
        return false;
    }

    RECT windowRect = { 0 ,0, 1280, 720 };

    //윈도우 클라이언트 영역을 1280, 720에 맞춘다.
    AdjustWindowRect(&windowRect, WS_OVERLAPPEDWINDOW, false);
    SetWindowPos(_hWnd, HWND_TOPMOST, 0, 0, windowRect.right - windowRect.left,
        windowRect.bottom - windowRect.top, SWP_NOMOVE | SWP_NOZORDER);

    //생성한 윈도우(창)을 화면에 보이도록 설정
    ShowWindow(_hWnd, SW_SHOW);
    UpdateWindow(_hWnd);

    return true;
}

void GameEngine::RegisterWindowClass()
{
    //생성시킬 윈도우(창)의 옵션 설정
    WNDCLASSEXW wcex;

    //윈도우 클래스 구조체 크기, 반드시 지정이 되어야 합니다.
    wcex.cbSize = sizeof(WNDCLASSEX);

    //화면에 출력 가능한 영역을 클라이언트 영역
    //클라이언트 영역이 변경 될 경우 다시 그려주도록 한다.
    wcex.style = CS_HREDRAW | CS_VREDRAW;

    //
    wcex.lpfnWndProc = WndProc; //함수포인터로 윈도우 메시지 처리 함수

    wcex.cbClsExtra = 0;
    wcex.cbWndExtra = 0;

    //운영체제가 부여해준 ID
    wcex.hInstance = _hInst;

    //Icon
    wcex.hIcon = LoadIcon(_hInst, MAKEINTRESOURCE(IDI_CLIENT)); //ICON

    //cursor (마우스 포인터)
    wcex.hCursor = LoadCursor(nullptr, IDC_ARROW);

    //클라이언트 영역 색
    wcex.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);

    //윈도우 메뉴
    wcex.lpszMenuName = 0;

    wcex.lpszClassName = _className;

    wcex.hIconSm = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    RegisterClassExW(&wcex);
}

void GameEngine::Logic()
{
    //logic
    //time
    //dir
    //input
    //log
    float deltaTime = TimeManager::Instance().Tick();
    Tick(deltaTime);
    Collision(deltaTime);
    Render(deltaTime);
}

void GameEngine::Tick(float deltaTime)
{
    _input->Tick(deltaTime); //실제 물리적인 키가 어떤 상태인지 갱신

    InputSystem::Instance().Tick(deltaTime); //활성화된 입력컨텍스트의 키 상태를 갱신(down? hold? up?)

    _world->Tick(deltaTime); 
    RenderManager::Instance().Tick(deltaTime);
}

void GameEngine::Collision(float deltaTime)
{
    _world->Collision(deltaTime);
}

void GameEngine::Render(float deltaTime)
{
    Device::Instance().ClearBackBuffer(_clearColor);
    Device::Instance().ClearDepthStencil(1.f, 0);
    Device::Instance().SetTarget();

    _world->Render(deltaTime);
    RenderManager::Instance().Render(deltaTime);

    Device::Instance().Render();
}

bool GameEngine::InitManager()
{
    DirectoryManager::Instance().Init();
    LogManager::Instance().Init();

#ifdef _USE_MEMORY_POOL
    if (false == MemoryPool::Instance().Init())
    {
        LogManager::Instance().Fatal("MemoryPool Init Error!");
        return false;
    }
#elif defined(_USE_OBJECT_POOL)
    if (false == ObjectPool::Instance().Init())
    {
        LogManager::Instance().Fatal("ObjectPool Init Error!");
        return false;
    }
#endif

    if (false == TimeManager::Instance().Init())
    {
        LogManager::Instance().Fatal("TimeManager Init Error!");
        return false;
    }

    if (false == Device::Instance().Init(_hWnd, 1280, 720, true))
    {
        LogManager::Instance().Fatal("Device Init Error!");
        return false;
    }

    if (false == ShaderManager::Instance().Init())
        return false;

    if (false == AssetManager::Instance().Init())
        return false;

    _input = New<Input>();
    _input->Init();

    if (false == InputSystem::Instance().Init(_input))
        return false;

    if (false == CollisionProfileManager::Instance().Init())
        return false;

    if (false == RenderManager::Instance().Init())
        return false;

    return true;
}

LRESULT GameEngine::WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_PAINT:
    {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hWnd, &ps);
        EndPaint(hWnd, &ps);
    }
    break;
    case WM_DESTROY:
    {
        _bIsRun = false;
        PostQuitMessage(0);
    }
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}
