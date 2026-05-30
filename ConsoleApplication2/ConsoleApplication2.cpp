#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <windowsx.h>
#include <cstring>

/// <summary>
/// Назва класу вікна, яка використовується під час реєстрації та створення вікна.
/// </summary>
const char CLASS_NAME[] = "Lab2WindowClass";

/// <summary>
/// Глобальний рядок, який відображається у вікні.
/// Його текст змінюється після натискання лівої кнопки миші.
/// </summary>
char g_Message[256] = "Left-click inside the window to show mouse coordinates.";

/// <summary>
/// Обробник повідомлення WM_PAINT.
/// Викликається щоразу, коли необхідно перемалювати вікно.
/// </summary>
/// <param name="hwnd">
/// Дескриптор вікна.
/// </param>
void OnPaint(HWND hwnd)
{
    // Структура з інформацією про перемальовування.
    PAINTSTRUCT ps;

    // Отримання контексту пристрою для малювання.
    HDC hdc = BeginPaint(hwnd, &ps);

    // Встановлення прозорого фону для тексту.
    SetBkMode(hdc, TRANSPARENT);

    TextOutA(hdc, 30, 30, "Laboratory work #2. Window program in Win32 API", 51);
    TextOutA(hdc, 30, 70, g_Message, (int)strlen(g_Message));
    TextOutA(hdc, 30, 110, "Right mouse button opens a MessageBox.", 39);

    // Завершення процесу перемальовування.
    EndPaint(hwnd, &ps);
}

/// <summary>
/// Обробник повідомлення WM_DESTROY.
/// Викликається під час знищення вікна.
/// </summary>
/// <param name="hwnd">
/// Дескриптор вікна.
/// </param>
void OnDestroy(HWND hwnd)
{
    // Надсилання повідомлення про завершення програми.
    PostQuitMessage(0);
}

/// <summary>
/// Обробник натискання лівої кнопки миші.
/// </summary>
/// <param name="hwnd">
/// Дескриптор вікна.
/// </param>
/// <param name="fDoubleClick">
/// Ознака подвійного кліку.
/// </param>
/// <param name="x">
/// Координата X курсора.
/// </param>
/// <param name="y">
/// Координата Y курсора.
/// </param>
/// <param name="keyFlags">
/// Стан клавіш-модифікаторів.
/// </param>
void OnLButtonDown(HWND hwnd, BOOL fDoubleClick, int x, int y, UINT keyFlags)
{
    wsprintfA(g_Message, "Left mouse button was pressed. Coordinates: X = %d, Y = %d", x, y);

    // Позначення клієнтської області для перемальовування.
    InvalidateRect(hwnd, NULL, TRUE);
}

/// <summary>
/// Обробник натискання правої кнопки миші.
/// </summary>
/// <param name="hwnd">
/// Дескриптор вікна.
/// </param>
/// <param name="fDoubleClick">
/// Ознака подвійного кліку.
/// </param>
/// <param name="x">
/// Координата X курсора.
/// </param>
/// <param name="y">
/// Координата Y курсора.
/// </param>
/// <param name="keyFlags">
/// Стан клавіш-модифікаторів.
/// </param>
void OnRButtonDown(HWND hwnd, BOOL fDoubleClick, int x, int y, UINT keyFlags)
{
    char buffer[128];
    wsprintfA(buffer, "Right mouse button was pressed. Coordinates: X = %d, Y = %d", x, y);

    // Відображення діалогового вікна MessageBox.
    MessageBoxA(hwnd, buffer, "Mouse event", MB_OK | MB_ICONINFORMATION);
}

/// <summary>
/// Головна процедура вікна.
/// Обробляє повідомлення Windows.
/// </summary>
/// <param name="hwnd">
/// Дескриптор вікна.
/// </param>
/// <param name="msg">
/// Код повідомлення.
/// </param>
/// <param name="wParam">
/// Додаткова інформація про повідомлення.
/// </param>
/// <param name="lParam">
/// Додаткова інформація про повідомлення.
/// </param>
/// <returns>
/// Результат обробки повідомлення.
/// </returns>
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
        // Обробка перемальовування вікна.
        HANDLE_MSG(hwnd, WM_PAINT, OnPaint);

        // Обробка натискання лівої кнопки миші.
        HANDLE_MSG(hwnd, WM_LBUTTONDOWN, OnLButtonDown);

        // Обробка натискання правої кнопки миші.
        HANDLE_MSG(hwnd, WM_RBUTTONDOWN, OnRButtonDown);

        // Обробка знищення вікна.
        HANDLE_MSG(hwnd, WM_DESTROY, OnDestroy);

    case WM_CLOSE:

        // Знищення вікна при натисканні кнопки закриття.
        DestroyWindow(hwnd);

        return 0;

    default:

        // Стандартна обробка всіх інших повідомлень.
        return DefWindowProcA(hwnd, msg, wParam, lParam);
    }
}

/// <summary>
/// Точка входу графічного Win32-додатка.
/// </summary>
/// <param name="hInstance">
/// Дескриптор поточного екземпляра програми.
/// </param>
/// <param name="hPrevInstance">
/// Застарілий параметр, завжди NULL.
/// </param>
/// <param name="lpCmdLine">
/// Командний рядок програми.
/// </param>
/// <param name="nCmdShow">
/// Режим відображення вікна.
/// </param>
/// <returns>
/// Код завершення програми.
/// </returns>
int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow)
{
    // Структура з описом класу вікна.
    WNDCLASSEXA wc;

    // Заповнення структури нулями.
    ZeroMemory(&wc, sizeof(wc));

    // Розмір структури.
    wc.cbSize = sizeof(WNDCLASSEXA);

    // Перемальовування при зміні розмірів по горизонталі та вертикалі.
    wc.style = CS_HREDRAW | CS_VREDRAW;

    // Адреса процедури обробки повідомлень.
    wc.lpfnWndProc = WindowProc;

    // Додаткова пам'ять для класу.
    wc.cbClsExtra = 0;

    // Додаткова пам'ять для вікна.
    wc.cbWndExtra = 0;

    // Дескриптор поточного екземпляра програми.
    wc.hInstance = hInstance;

    // Іконка програми.
    wc.hIcon = LoadIcon(NULL, IDI_WARNING);

    // Курсор миші.
    wc.hCursor = LoadCursor(NULL, IDC_CROSS);

    // Колір фону клієнтської області.
    wc.hbrBackground = (HBRUSH)(COLOR_APPWORKSPACE + 1);

    // Меню відсутнє.
    wc.lpszMenuName = NULL;

    // Назва класу вікна.
    wc.lpszClassName = CLASS_NAME;

    // Маленька іконка.
    wc.hIconSm = LoadIcon(NULL, IDI_WARNING);

    // Реєстрація класу вікна в системі.
    if (!RegisterClassExA(&wc))
    {
        MessageBoxA(NULL, "Window registration failed!", "Error", MB_OK | MB_ICONERROR);
        return 0;
    }

    // Створення вікна.
    HWND hwnd = CreateWindowExA(0, CLASS_NAME, "Laboratory Work 2 - Win32 Window Program", WS_OVERLAPPEDWINDOW, CW_USEDEFAULT, CW_USEDEFAULT,
        800, 500, NULL, NULL, hInstance, NULL);

    // Перевірка успішності створення вікна.
    if (hwnd == NULL)
    {
        MessageBoxA(NULL, "Window creation failed!", "Error", MB_OK | MB_ICONERROR);
        return 0;
    }

    // Відображення вікна у звичайному режимі.
    ShowWindow(hwnd, SW_SHOWNORMAL);

    // Примусове перемальовування вікна.
    UpdateWindow(hwnd);

    // Структура повідомлення Windows.
    MSG msg;

    // Головний цикл повідомлень.
    while (GetMessageA(&msg, NULL, 0, 0) > 0)
    {
        // Додаткова обробка повідомлення клавіатури.
        TranslateMessage(&msg);

        // Передача повідомлення процедурі вікна.
        DispatchMessageA(&msg);
    }

    // Повернення коду завершення програми.
    return (int)msg.wParam;
}