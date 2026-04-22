// Client.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//
//헤더파일 에서 이전 경로로
// ../
#include "pch.h"
#include "framework.h"
#include "Client.h"
#include "Common/Vector2D_Test.h"
#include "Object/TestObject.h"
#include "Core/ObjectPool.h"
#include "Core/MemoryPool.h"
#include "Core/Defines.h"
#include "Core/GameEngine.h"

//#ifdef _DEBUG
//#include <crtdbg.h>
//#define new new(_NORMAL_BLOCK, __FILE__, __LINE)
//#endif

#define MAX_LOADSTRING 100

//// 전역 변수:
//HINSTANCE hInst;                                // 현재 인스턴스입니다.
//WCHAR szTitle[MAX_LOADSTRING];                  // 제목 표시줄 텍스트입니다.
//WCHAR szWindowClass[MAX_LOADSTRING];            // 기본 창 클래스 이름입니다.
//
//// 이 코드 모듈에 포함된 함수의 선언을 전달합니다:
//ATOM                MyRegisterClass(HINSTANCE hInstance);
//BOOL                InitInstance(HINSTANCE, int);
//LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
//INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

//EntryPoint : 진입점
int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    
    // 전역 문자열을 초기화합니다.
    //LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    //LoadStringW(hInstance, IDC_CLIENT, szWindowClass, MAX_LOADSTRING);
    //MyRegisterClass(hInstance);

    //// 애플리케이션 초기화를 수행합니다:
    //if (!InitInstance (hInstance, nCmdShow))
    //{
    //    return FALSE;
    //}

    GameEngine::Instance().Init(hInstance, L"ProjectK6");

#ifdef _DEBUG
    RunVector2DTests();
#endif

    GameEngine::Instance().Destroy();

    //TEST
    //{
        //objectPool
      /*  TestObject* obj = ObjectPool::Instance().Rent<TestObject>(eObjectType::OBJECT_TYPE_TEST_OBJ);
        obj->Param = 1;

        ObjectPool::Instance().Return(obj);*/
        //MemoryPool::Instance().Init();
        //ObjectPool::Instance().Init();
        
        //Ptr<TestObject> test = New<TestObject>();
        //test->Param = 10;
        ////TestObject* test = new TestObject();
        //
        ////delete test;
        //Delete(test);
    //}

    //HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_CLIENT));

    //윈도우(창)에서 발생한 사건(이벤트, 메시지)를 받을 구조체
    //MSG msg;

    //윈도우에 발생한 이벤트, 사건, 메시지를 가져온다
    //메시지 큐(메시지가 온걸 담아놓는 곳) 에서 메시지를 가져온다.
    //가져온 메시지가 WM_QUIT 이면, false를 반환

    //GetMessage vs PeekMessage
    //GetMessage 함수는 메시지 큐에 메세지가 없으면, 리턴하지 않는다.
    //메시지가 있으면 반환한다. 메시지가 WM_QUIT 아니면 true,
    //

    //PeekMessage 함수는 메시지 큐에 메시지가 있어도, 없어도 함수를 리턴한다.
    //메시지가 있었으면 true, 없었으면 false를 반환한다.

    // 기본 메시지 루프입니다:
    //while (GetMessage(&msg, nullptr, 0, 0))
    //{
    //    if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
    //    {
    //        TranslateMessage(&msg);
    //        DispatchMessage(&msg);
    //    }
    //}


    //while (true)
    //{
    //    if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
    //    {
    //        //메시지가 있다.
    //        if (msg.message == WM_QUIT)
    //            break;

    //        //단축키 관련 내용이면 TranslateAccelerator 처리한다.
    //        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
    //        {
    //            //단축키 관련 이벤트가 아니면 TranslateMessage,  DispatchMessage 에서 처리
    //            TranslateMessage(&msg);
    //            DispatchMessage(&msg);
    //        }
    //    }
    //    else
    //    {
    //        //윈도우 데드타임
    //        //Game Logic
    //        //캐릭터가 움직이고, 몬스터랑 싸우고, 아이템을 먹고....
    //        //Logic();
    //    }
    //}

    return TRUE;
}



//
//  함수: MyRegisterClass()
//
//  용도: 창 클래스를 등록합니다.
////
//ATOM MyRegisterClass(HINSTANCE hInstance)
//{
//    //생성시킬 윈도우(창)의 옵션 설정
//    WNDCLASSEXW wcex;
//
//    wcex.cbSize = sizeof(WNDCLASSEX);
//
//    wcex.style          = CS_HREDRAW | CS_VREDRAW;
//    wcex.lpfnWndProc    = WndProc; //함수포인터로 윈도우 메시지 처리 함수
//    wcex.cbClsExtra     = 0;
//    wcex.cbWndExtra     = 0;
//    wcex.hInstance      = hInstance;
//    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_CLIENT)); //ICON
//    wcex.hCursor        = LoadCursor(nullptr, IDC_ARROW);
//    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
//    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_CLIENT);
//    wcex.lpszClassName  = szWindowClass;
//    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));
//
//    return RegisterClassExW(&wcex);
//}
//
////
////   함수: InitInstance(HINSTANCE, int)
////
////   용도: 인스턴스 핸들을 저장하고 주 창을 만듭니다.
////
////   주석:
////
////        이 함수를 통해 인스턴스 핸들을 전역 변수에 저장하고
////        주 프로그램 창을 만든 다음 표시합니다.
////
//BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
//{
//   hInst = hInstance; // 인스턴스 핸들을 전역 변수에 저장합니다.
//
//   //등록한 윈도우 설정 데이터를 기반으로 윈도우(창) 하나 생성
//   //커널 오브젝트 : OS(운영체제)가 관리하는 객체
//   //핸들         : 커널 오브젝트의 ID 개념
//   //핸들을 통해 커널 오브젝트를 조작해야 합니다.
//
//   //커널 오브젝트는 ID로 구분하기 때문에, 
//   //ID 숫자만 봐서는 얘가 어떤 종류의 커널 오브젝트인지 알수가 없어요.
//   //그래서 서로 호환되지 않도록 커널 오브젝트 별로 포인터 타입 자료형을 만들어서 이름을 재정의 했어요.
//   //ex)HWND, HPEN, HBRUSH
//   //어떤 핸들이든 다 받을 수 있는 HANDLE 자료형은 사실 void* 이다.
//
//   HWND hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
//      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, nullptr, nullptr, hInstance, nullptr);
//
//   if (!hWnd)
//   {
//      return FALSE;
//   }
//
//   //생성한 윈도우(창)을 화면에 보이도록 설정
//   ShowWindow(hWnd, nCmdShow);
//   UpdateWindow(hWnd);
//
//   //
//
//   return TRUE;
//}
//
////
////  함수: WndProc(HWND, UINT, WPARAM, LPARAM)
////
////  용도: 주 창의 메시지를 처리합니다.
////
////  WM_COMMAND  - 애플리케이션 메뉴를 처리합니다.
////  WM_PAINT    - 주 창을 그립니다.
////  WM_DESTROY  - 종료 메시지를 게시하고 반환합니다.
////
////
//
////프로시저 함수
////윈도우에 발생한 사건(이벤트, 메시지)를 처리해주는 함수
//
//LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
//{
//    switch (message)
//    {
//    //case WM_LBUTTONDOWN:
//    //{
//    //    int temp = 0;
//    //}
//    //break;
//    //case WM_RBUTTONDOWN:
//    //{
//    //    int temp = 0;
//    //}
//    //break;
//    case WM_COMMAND:
//        {
//            int wmId = LOWORD(wParam);
//            // 메뉴 선택을 구문 분석합니다:
//            switch (wmId)
//            {
//            case IDM_ABOUT:
//                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
//                break;
//            case IDM_EXIT:
//                DestroyWindow(hWnd);
//                break;
//            default:
//                return DefWindowProc(hWnd, message, wParam, lParam);
//            }
//        }
//        break;
//    case WM_PAINT:
//        {
//            PAINTSTRUCT ps;
//            HDC hdc = BeginPaint(hWnd, &ps);
//            EndPaint(hWnd, &ps);
//        }
//        break;
//    case WM_DESTROY:
//        PostQuitMessage(0);
//        break;
//    default:
//        return DefWindowProc(hWnd, message, wParam, lParam);
//    }
//    return 0;
//}
//
//// 정보 대화 상자의 메시지 처리기입니다.
//INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
//{
//    UNREFERENCED_PARAMETER(lParam);
//    switch (message)
//    {
//    case WM_INITDIALOG:
//        return (INT_PTR)TRUE;
//
//    case WM_COMMAND:
//        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
//        {
//            EndDialog(hDlg, LOWORD(wParam));
//            return (INT_PTR)TRUE;
//        }
//        break;
//    }
//    return (INT_PTR)FALSE;
//}
