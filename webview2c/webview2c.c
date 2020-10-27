// webview2c.cpp : Defines the entry point for the application.
//

#include "framework.h"
#include "webview2c.h"

#define interface struct

#include <WebView2.h>
//#include <WebView2EnvironmentOptions.h>

#define MAX_LOADSTRING 100

// Global Variables:
HINSTANCE hInst;                                // current instance
HWND hWnd;                                      // current window
WCHAR szTitle[MAX_LOADSTRING];                  // The title bar text
WCHAR szWindowClass[MAX_LOADSTRING];            // the main window class name

// Forward declarations of functions included in this code module:
ATOM                MyRegisterClass(HINSTANCE hInstance);
BOOL                InitInstance(HINSTANCE, int);
LRESULT CALLBACK    WndProc(HWND, UINT, WPARAM, LPARAM);
INT_PTR CALLBACK    About(HWND, UINT, WPARAM, LPARAM);

int APIENTRY wWinMain(_In_ HINSTANCE hInstance,
                     _In_opt_ HINSTANCE hPrevInstance,
                     _In_ LPWSTR    lpCmdLine,
                     _In_ int       nCmdShow)
{
    UNREFERENCED_PARAMETER(hPrevInstance);
    UNREFERENCED_PARAMETER(lpCmdLine);

    HRESULT err = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    if (err != S_OK)
        return 0;

    // TODO: Place code here.

    // Initialize global strings
    LoadStringW(hInstance, IDS_APP_TITLE, szTitle, MAX_LOADSTRING);
    LoadStringW(hInstance, IDC_WEBVIEW2C, szWindowClass, MAX_LOADSTRING);
    MyRegisterClass(hInstance);

    // Perform application initialization:
    if (!InitInstance (hInstance, nCmdShow))
    {
        return FALSE;
    }

    HACCEL hAccelTable = LoadAccelerators(hInstance, MAKEINTRESOURCE(IDC_WEBVIEW2C));

    MSG msg;

    // Main message loop:
    while (GetMessage(&msg, NULL, 0, 0))
    {
        if (!TranslateAccelerator(msg.hwnd, hAccelTable, &msg))
        {
            TranslateMessage(&msg);
            DispatchMessage(&msg);
        }
    }

    CoUninitialize();

    return (int)msg.wParam;
}

//
//  FUNCTION: MyRegisterClass()
//
//  PURPOSE: Registers the window class.
//
ATOM MyRegisterClass(HINSTANCE hInstance)
{
    WNDCLASSEXW wcex;

    wcex.cbSize = sizeof(WNDCLASSEX);

    wcex.style          = CS_HREDRAW | CS_VREDRAW;
    wcex.lpfnWndProc = DefWindowProc; //WndProc;
    wcex.cbClsExtra     = 0;
    wcex.cbWndExtra     = 0;
    wcex.hInstance      = hInstance;
    wcex.hIcon          = LoadIcon(hInstance, MAKEINTRESOURCE(IDI_WEBVIEW2C));
    wcex.hCursor        = LoadCursor(NULL, IDC_ARROW);
    wcex.hbrBackground  = (HBRUSH)(COLOR_WINDOW+1);
    wcex.lpszMenuName   = MAKEINTRESOURCEW(IDC_WEBVIEW2C);
    wcex.lpszClassName  = szWindowClass;
    wcex.hIconSm        = LoadIcon(wcex.hInstance, MAKEINTRESOURCE(IDI_SMALL));

    return RegisterClassExW(&wcex);
}

#include <assert.h>
#include <stdio.h>
#define MAX_LOG_MSG 4000
void elog(const wchar_t *fmt, ...)
{
    wchar_t tmp[MAX_LOG_MSG];
    va_list v;
    va_start(v, fmt);
    vswprintf_s(tmp, MAX_LOG_MSG, fmt, v);
    va_end(v);
    OutputDebugString(tmp);
}

void ShowError(DWORD err)
{
    LPWSTR address;
    FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPWSTR)&address, 0, NULL);
    elog(address);
    LocalFree(address);
    err = GetLastError();
    FormatMessage(FORMAT_MESSAGE_ALLOCATE_BUFFER | FORMAT_MESSAGE_FROM_SYSTEM | FORMAT_MESSAGE_IGNORE_INSERTS, NULL, err, MAKELANGID(LANG_NEUTRAL, SUBLANG_DEFAULT), (LPWSTR)&address, 0, NULL);
    elog(address);
    LocalFree(address);
}

//#define BROWSER_PATH L"C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\86.0.622.51"
#define BROWSER_PATH NULL

#define USER_PATH L"C:\\Users\\Jim\\AppData\\Roaming\\Microsoft\\WebView2Browser\\UserData"
//#define BROWSER_PATH L"C:\\Users\\Jim\\AppData\\Roaming\\Microsoft\\WebView2Browser\\BrowserData"


ICoreWebView2Environment *m_uiEnv;
ICoreWebView2Controller *m_uiControl;
ICoreWebView2 *m_controlsWebView;

EventRegistrationToken m_controlsUIMessageBrokerToken = {0};

#define UNKNOWN_WITH_INVOKE(type, name, invoke_signature, invoke_impl)\
static int name ## _reference_counter = 1;\
static HRESULT __stdcall name ## _QueryInterface(type *This, REFIID riid, void **ppvObject) { This; riid; ppvObject = NULL; return S_OK; }\
static ULONG __stdcall name ## _AddRef(type *This) { This; return ++ name ## _reference_counter; }\
static ULONG __stdcall name ## _Release(type *This) { This; return -- name ## _reference_counter; }\
static HRESULT name ## _Invoke ## invoke_signature ## invoke_impl ## ;\
type ## Vtbl name ## _vtbl = {name ## _QueryInterface, name ## _AddRef, name ## _Release, name ## _Invoke};\
type name = { & name ## _vtbl }

UNKNOWN_WITH_INVOKE(ICoreWebView2NavigationCompletedEventHandler, navigation_complete_handler, (ICoreWebView2NavigationCompletedEventHandler *This, ICoreWebView2 *sender, ICoreWebView2NavigationCompletedEventArgs *args),
    {
        OutputDebugString(L"we did it!\n");
        return S_OK;
    });


int i2_ref = 1;
HRESULT __stdcall i2_QueryInterface(ICoreWebView2WebMessageReceivedEventHandler *This, REFIID riid, void **ppvObject) { This; riid; ppvObject; *ppvObject = NULL; elog(L"i2_QueryInterface\n"); return S_OK; }
ULONG __stdcall i2_AddRef(ICoreWebView2WebMessageReceivedEventHandler *This) { This; elog(L"i2_AddRef %p\n", This); return ++i2_ref; }
ULONG __stdcall i2_Release(ICoreWebView2WebMessageReceivedEventHandler *This) { This; elog(L"i2_Release %p\n", This); return --i2_ref; }
HRESULT __stdcall i2_Invoke(ICoreWebView2WebMessageReceivedEventHandler *This, ICoreWebView2 *sender, ICoreWebView2WebMessageReceivedEventArgs *args)
{
    elog(L"i2_Invoke\n");

    elog(L"got a message!\n");
    return S_OK;
}

ICoreWebView2WebMessageReceivedEventHandlerVtbl event_handler_vtbl =
{
    i2_QueryInterface,
    i2_AddRef,
    i2_Release,
    i2_Invoke,
};

ICoreWebView2WebMessageReceivedEventHandler event_handler =
{
    &event_handler_vtbl
};


int i1_ref = 1;
HRESULT __stdcall i1_QueryInterface(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *This, REFIID riid, void **ppvObject) { This; riid; ppvObject; *ppvObject = NULL; elog(L"i1_QueryInterface\n"); return S_OK; }
ULONG __stdcall i1_AddRef(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *This) { This; elog(L"i1_AddRef %p\n", This); return ++i1_ref; }
ULONG __stdcall i1_Release(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *This) { This; elog(L"i1_Release %p\n", This); return --i1_ref; }
HRESULT __stdcall i1_Invoke(ICoreWebView2CreateCoreWebView2ControllerCompletedHandler *This, HRESULT result, ICoreWebView2Controller *created_controller)
{
    This; created_controller;

    elog(L"i1_Invoke\n");

    if (result != S_OK || created_controller == NULL)
    {
        ShowError(result);
        return result;
    }

    created_controller->lpVtbl->AddRef(created_controller);

    m_uiControl = created_controller;

    HRESULT err;
    err = m_uiControl->lpVtbl->get_CoreWebView2(m_uiControl , &m_controlsWebView);
    assert(err == S_OK);

    m_controlsWebView->lpVtbl->AddRef(m_controlsWebView);

    ICoreWebView2Settings *settings;
    err = m_controlsWebView->lpVtbl->get_Settings(m_controlsWebView, &settings);
    //err = settings->lpVtbl->put_AreDevToolsEnabled(settings, FALSE);

    event_handler.lpVtbl->AddRef(&event_handler);

    err = m_controlsWebView->lpVtbl->add_WebMessageReceived(m_controlsWebView , &event_handler, &m_controlsUIMessageBrokerToken);
    assert(err == S_OK);

    RECT rect;
    err = m_uiControl->lpVtbl->get_Bounds(m_uiControl, &rect);
    assert(err == S_OK);
    GetClientRect(hWnd, &rect);
    err = m_uiControl->lpVtbl->put_Bounds(m_uiControl, rect);
    assert(err == S_OK);
    rect.top = rect.bottom = rect.left = rect.right = 0;
    err = m_uiControl->lpVtbl->get_Bounds(m_uiControl, &rect);
    assert(err == S_OK);

    UpdateWindow(hWnd);

    // Workaround for black controls WebView issue in Windows 7
    HWND wvWindow = GetWindow(hWnd, GW_CHILD);
    while (wvWindow != NULL)
    {
        UpdateWindow(wvWindow);
        wvWindow = GetWindow(wvWindow, GW_HWNDNEXT);
    }

    err = m_controlsWebView->lpVtbl->Navigate(m_controlsWebView, L"https://news.ycombinator.com");
    //err = m_controlsWebView->lpVtbl->Navigate(m_controlsWebView, L"https://www.microsoft.com");
    assert(err == S_OK);

    return S_OK;
}

ICoreWebView2CreateCoreWebView2ControllerCompletedHandlerVtbl handler_vtbl=
{
    i1_QueryInterface,
    i1_AddRef,
    i1_Release,
    i1_Invoke,
};

ICoreWebView2CreateCoreWebView2ControllerCompletedHandler handler =
{
    &handler_vtbl
};

int i0_ref=1;
HRESULT __stdcall i0_QueryInterface(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *This, REFIID riid, void **ppvObject) { This; riid; ppvObject; *ppvObject = NULL; elog(L"i0_QueryInterface\n"); return S_OK; }
ULONG __stdcall i0_AddRef(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *This) { This; elog(L"i0_AddRef %p\n", This); return ++i0_ref; }
ULONG __stdcall i0_Release(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *This) { This; elog(L"i0_Release %p\n", This); return --i0_ref; }

HRESULT __stdcall i0_Invoke(ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler *This, HRESULT result, ICoreWebView2Environment *created_environment) 
{
    This;

    elog(L"i0_Invoke\n");

    if (result != S_OK || created_environment == NULL)
    {
        ShowError(result);
        return result;
    }

    created_environment->lpVtbl->AddRef(created_environment);

    m_uiEnv = created_environment;

    handler.lpVtbl->AddRef(&handler);

    HRESULT err;
    err = m_uiEnv->lpVtbl->CreateCoreWebView2Controller(m_uiEnv, hWnd, &handler);
    assert(err == S_OK);

    return S_OK;
}

ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandlerVtbl vtbl =
{
    i0_QueryInterface,
    i0_AddRef,
    i0_Release,
    i0_Invoke,
};
static ICoreWebView2CreateCoreWebView2EnvironmentCompletedHandler callbacks =
{
    &vtbl
};

//
//   FUNCTION: InitInstance(HINSTANCE, int)
//
//   PURPOSE: Saves instance handle and creates main window
//
//   COMMENTS:
//
//        In this function, we save the instance handle in a global variable and
//        create and display the main program window.
//



BOOL InitInstance(HINSTANCE hInstance, int nCmdShow)
{
   hInst = hInstance; // Store instance handle in our global variable

   hWnd = CreateWindowW(szWindowClass, szTitle, WS_OVERLAPPEDWINDOW,
      CW_USEDEFAULT, 0, CW_USEDEFAULT, 0, NULL, NULL, hInstance, NULL);

   if (!hWnd)
      return FALSE;

   ShowWindow(hWnd, nCmdShow);
   UpdateWindow(hWnd);

   callbacks.lpVtbl->AddRef(&callbacks);

   HRESULT err = CreateCoreWebView2EnvironmentWithOptions(BROWSER_PATH, USER_PATH, NULL, &callbacks);
   if (err != S_OK)
       ShowError(err);


   return TRUE;
}
/*
//
//  FUNCTION: WndProc(HWND, UINT, WPARAM, LPARAM)
//
//  PURPOSE: Processes messages for the main window.
//
//  WM_COMMAND  - process the application menu
//  WM_PAINT    - Paint the main window
//  WM_DESTROY  - post a quit message and return
//
//
LRESULT CALLBACK WndProc(HWND hWnd, UINT message, WPARAM wParam, LPARAM lParam)
{
    switch (message)
    {
    case WM_COMMAND:
        {
            int wmId = LOWORD(wParam);
            // Parse the menu selections:
            switch (wmId)
            {
            case IDM_ABOUT:
                DialogBox(hInst, MAKEINTRESOURCE(IDD_ABOUTBOX), hWnd, About);
                break;
            case IDM_EXIT:
                DestroyWindow(hWnd);
                break;
            default:
                return DefWindowProc(hWnd, message, wParam, lParam);
            }
        }
        break;
    case WM_PAINT:
        {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hWnd, &ps);
            // TODO: Add any drawing code that uses hdc here...
            EndPaint(hWnd, &ps);
        }
        break;
    case WM_DESTROY:
        PostQuitMessage(0);
        break;
    case WM_GETMINMAXINFO:
    {
        MINMAXINFO *minmax = (MINMAXINFO *)lParam;
        minmax->ptMinTrackSize.x = 900;
        minmax->ptMinTrackSize.y = 400;
    }
    break;
    case WM_SIZE:
    case WM_DPICHANGED:
        break;
    default:
        return DefWindowProc(hWnd, message, wParam, lParam);
    }
    return 0;
}

// Message handler for about box.
INT_PTR CALLBACK About(HWND hDlg, UINT message, WPARAM wParam, LPARAM lParam)
{
    UNREFERENCED_PARAMETER(lParam);
    switch (message)
    {
    case WM_INITDIALOG:
        return (INT_PTR)TRUE;

    case WM_COMMAND:
        if (LOWORD(wParam) == IDOK || LOWORD(wParam) == IDCANCEL)
        {
            EndDialog(hDlg, LOWORD(wParam));
            return (INT_PTR)TRUE;
        }
        break;
    }
    return (INT_PTR)FALSE;
}
*/
