// Простой оконный интерфейс (Win32 API) для FileOrganizer.
// Позволяет выбрать папку, включить тестовый режим и переместить файлы,
// наблюдая подробный лог прямо в окне — без командной строки.
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <shobjidl.h>
#include <string>
#include <filesystem>

#include "Organizer.h"

namespace fs = std::filesystem;

// --- Идентификаторы элементов управления ---
enum : int {
    ID_EDIT_PATH = 1001,
    ID_BTN_BROWSE = 1002,
    ID_CHK_DRY = 1003,
    ID_BTN_ORGANIZE = 1004,
    ID_LIST_LOG = 1005,
    ID_BTN_CLEAR = 1006,
};

static HWND g_edit = nullptr;
static HWND g_dry = nullptr;
static HWND g_log = nullptr;
static HWND g_orgBtn = nullptr;

// Конвертация UTF-8 (std::string) в UTF-16 (std::wstring) для Win32 API.
static std::wstring Utf8ToWide(const std::string& s) {
    if (s.empty()) return std::wstring();
    int n = MultiByteToWideChar(CP_UTF8, 0, s.c_str(), static_cast<int>(s.size()), nullptr, 0);
    std::wstring w(n, L'\0');
    MultiByteToWideChar(CP_UTF8, 0, s.c_str(), static_cast<int>(s.size()), w.data(), n);
    return w;
}

// Добавление строки в список лога.
static void AppendLog(const std::wstring& line) {
    SendMessageW(g_log, LB_ADDSTRING, 0, reinterpret_cast<LPARAM>(line.c_str()));
}

// Колбэк Organizer: приходит UTF-8 строка, показываем её в списке.
static void LogToWindow(const std::string& message) {
    AppendLog(Utf8ToWide(message));
}

// Диалог выбора папки.
static void BrowseForFolder(HWND owner) {
    IFileOpenDialog* dialog = nullptr;
    if (FAILED(CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER,
                                IID_PPV_ARGS(&dialog)))) {
        return;
    }
    DWORD options = 0;
    dialog->GetOptions(&options);
    dialog->SetOptions(options | FOS_PICKFOLDERS | FOS_FORCEFILESYSTEM);

    if (SUCCEEDED(dialog->Show(owner))) {
        IShellItem* item = nullptr;
        if (SUCCEEDED(dialog->GetResult(&item))) {
            PWSTR path = nullptr;
            if (SUCCEEDED(item->GetDisplayName(SIGDN_FILESYSPATH, &path))) {
                SetWindowTextW(g_edit, path);
                CoTaskMemFree(path);
            }
            item->Release();
        }
    }
    dialog->Release();
}

// Запуск организации по текущему пути.
static void StartOrganize(HWND owner) {
    int len = GetWindowTextLengthW(g_edit);
    std::wstring wpath(len, L'\0');
    GetWindowTextW(g_edit, wpath.data(), len + 1);
    wpath.resize(len);

    if (wpath.empty()) {
        AppendLog(L"Сначала укажите папку (кнопка «Обзор...»).");
        return;
    }

    bool dry = IsDlgButtonChecked(owner, ID_CHK_DRY) == BST_CHECKED;

    // Блокируем кнопку на время работы, чтобы не запускать дважды.
    EnableWindow(g_orgBtn, FALSE);
    AppendLog(dry ? L"=== Тестовый режим: файлы НЕ перемещаются ==="
                  : L"=== Начинаю организацию ===");

    Organizer organizer(dry);
    organizer.setLogCallback(LogToWindow);
    organizer.organize(fs::path(wpath));

    AppendLog(L"=== Готово ===");
    EnableWindow(g_orgBtn, TRUE);
}

static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
    case WM_CREATE: {
        HINSTANCE hInst = reinterpret_cast<HINSTANCE>(
            reinterpret_cast<CREATESTRUCTW*>(lp)->hInstance);

        CreateWindowW(L"STATIC", L"Папка:",
                      WS_CHILD | WS_VISIBLE, 10, 15, 60, 20, hwnd, nullptr, hInst, nullptr);
        g_edit = CreateWindowW(L"EDIT", L"",
                      WS_CHILD | WS_VISIBLE | ES_AUTOHSCROLL,
                      75, 10, 430, 26, hwnd, reinterpret_cast<HMENU>(ID_EDIT_PATH), hInst, nullptr);
        CreateWindowW(L"BUTTON", L"Обзор...",
                      WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                      515, 8, 100, 30, hwnd, reinterpret_cast<HMENU>(ID_BTN_BROWSE), hInst, nullptr);

        g_dry = CreateWindowW(L"BUTTON", L"Тестовый режим (ничего не перемещать)",
                      WS_CHILD | WS_VISIBLE | BS_AUTOCHECKBOX,
                      75, 45, 360, 22, hwnd, reinterpret_cast<HMENU>(ID_CHK_DRY), hInst, nullptr);

        g_orgBtn = CreateWindowW(L"BUTTON", L"Организовать",
                      WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                      75, 72, 160, 32, hwnd, reinterpret_cast<HMENU>(ID_BTN_ORGANIZE), hInst, nullptr);

        g_log = CreateWindowW(L"LISTBOX", L"",
                      WS_CHILD | WS_VISIBLE | WS_VSCROLL | LBS_NOINTEGRALHEIGHT,
                      10, 115, 605, 235, hwnd, reinterpret_cast<HMENU>(ID_LIST_LOG), hInst, nullptr);

        CreateWindowW(L"BUTTON", L"Очистить лог",
                      WS_CHILD | WS_VISIBLE | BS_PUSHBUTTON,
                      515, 358, 100, 30, hwnd, reinterpret_cast<HMENU>(ID_BTN_CLEAR), hInst, nullptr);

        // Единый шрифт для всех элементов.
        HFONT font = reinterpret_cast<HFONT>(GetStockObject(DEFAULT_GUI_FONT));
        for (HWND child = GetWindow(hwnd, GW_CHILD); child; child = GetWindow(child, GW_HWNDNEXT)) {
            SendMessageW(child, WM_SETFONT, reinterpret_cast<WPARAM>(font), TRUE);
        }
        return 0;
    }
    case WM_COMMAND: {
        int id = LOWORD(wp);
        switch (id) {
        case ID_BTN_BROWSE: BrowseForFolder(hwnd); return 0;
        case ID_BTN_ORGANIZE: StartOrganize(hwnd); return 0;
        case ID_BTN_CLEAR: SendMessageW(g_log, LB_RESETCONTENT, 0, 0); return 0;
        }
        return 0;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProcW(hwnd, msg, wp, lp);
}

int WINAPI WinMain(HINSTANCE hInst, HINSTANCE, LPSTR, int nCmdShow) {
    // Инициализация COM для диалога выбора папки.
    CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);

    const wchar_t* className = L"FileOrganizerGUI";
    WNDCLASSEXW wc = {};
    wc.cbSize = sizeof(wc);
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInst;
    wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
    wc.hbrBackground = reinterpret_cast<HBRUSH>(COLOR_BTNFACE + 1);
    wc.lpszClassName = className;
    RegisterClassExW(&wc);

    HWND hwnd = CreateWindowExW(0, className, L"FileOrganizer — ORGANIZER",
                      WS_OVERLAPPEDWINDOW & ~WS_THICKFRAME & ~WS_MAXIMIZEBOX,
                      CW_USEDEFAULT, CW_USEDEFAULT, 640, 460,
                      nullptr, nullptr, hInst, nullptr);

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg;
    while (GetMessageW(&msg, nullptr, 0, 0)) {
        // Навигация Tab между полями.
        if (!IsDialogMessageW(hwnd, &msg)) {
            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
    }

    CoUninitialize();
    return 0;
}