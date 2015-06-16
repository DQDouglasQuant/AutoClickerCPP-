#include <windows.h>
#include <stdio.h>
#include <stdlib.h>

#define ID_EDIT_INTERVAL 101
#define ID_RADIO_LEFT 102
#define ID_RADIO_RIGHT 103
#define ID_RADIO_SPACE 104
#define ID_BTN_APPLY 105

// Variaveis globais de configuracao
HWND hEditInterval;
HWND hStatus;
int intervalMs = 100;
int clickMode = 0; // 0=Esquerdo, 1=Direito, 2=Espaco
bool isRunning = false;

// Rotina que fica apenas checando a variavel isRunning e executando os cliques
DWORD WINAPI MacroThread(LPVOID lpParam) {
    while (true) {
        if (isRunning) {
            if (clickMode == 0) {
                mouse_event(MOUSEEVENTF_LEFTDOWN, 0, 0, 0, 0);
                mouse_event(MOUSEEVENTF_LEFTUP, 0, 0, 0, 0);
            } else if (clickMode == 1) {
                mouse_event(MOUSEEVENTF_RIGHTDOWN, 0, 0, 0, 0);
                mouse_event(MOUSEEVENTF_RIGHTUP, 0, 0, 0, 0);
            } else if (clickMode == 2) {
                keybd_event(VK_SPACE, 0, 0, 0);
                keybd_event(VK_SPACE, 0, KEYEVENTF_KEYUP, 0);
            }
            Sleep(intervalMs); // Espera o intervalo configurado pelo usuario
        } else {
            Sleep(10); // Dorme um pouco pra nao travar o PC
        }
    }
    return 0;
}

// Funcao auxiliar para setar a fonte dos controles
BOOL CALLBACK SetFontProc(HWND child, LPARAM lParam) {
    SendMessage(child, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), MAKELPARAM(TRUE, 0));
    return TRUE;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    switch (uMsg) {
        case WM_CREATE: {
            // Textos sem acentuacao para evitar bugs de caracteres ANSI vs UTF-8
            CreateWindow("STATIC", "Intervalo de repeticao (ms):", WS_VISIBLE | WS_CHILD, 20, 20, 200, 20, hwnd, NULL, NULL, NULL);
            CreateWindow("STATIC", "Acao do Macro:", WS_VISIBLE | WS_CHILD, 20, 80, 200, 20, hwnd, NULL, NULL, NULL);

            hEditInterval = CreateWindowEx(WS_EX_CLIENTEDGE, "EDIT", "100", WS_VISIBLE | WS_CHILD | ES_NUMBER, 20, 45, 80, 20, hwnd, (HMENU)ID_EDIT_INTERVAL, NULL, NULL);
            CreateWindow("BUTTON", "Salvar Tempo", WS_VISIBLE | WS_CHILD | BS_PUSHBUTTON, 110, 45, 120, 20, hwnd, (HMENU)ID_BTN_APPLY, NULL, NULL);

            CreateWindow("BUTTON", "Clique Botao Esquerdo do Mouse", WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON | WS_GROUP, 20, 105, 250, 20, hwnd, (HMENU)ID_RADIO_LEFT, NULL, NULL);
            CreateWindow("BUTTON", "Clique Botao Direito do Mouse", WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON, 20, 125, 250, 20, hwnd, (HMENU)ID_RADIO_RIGHT, NULL, NULL);
            CreateWindow("BUTTON", "Spammar Barra de Espaco", WS_VISIBLE | WS_CHILD | BS_AUTORADIOBUTTON, 20, 145, 250, 20, hwnd, (HMENU)ID_RADIO_SPACE, NULL, NULL);

            CheckRadioButton(hwnd, ID_RADIO_LEFT, ID_RADIO_SPACE, ID_RADIO_LEFT);

            hStatus = CreateWindow("STATIC", "Status: Parado (Aperte F8 para iniciar)", WS_VISIBLE | WS_CHILD, 20, 190, 300, 20, hwnd, NULL, NULL, NULL);

            // Registra um Hotkey Global 100% infalivel no Windows para o F8 (ID 1)
            RegisterHotKey(hwnd, 1, 0, VK_F8);

            CreateThread(NULL, 0, MacroThread, hwnd, 0, NULL);
            
            EnumChildWindows(hwnd, SetFontProc, 0);
            
            return 0;
        }

        // Quando o F8 eh pressionado globalmente, cai aqui
        case WM_HOTKEY: {
            if (wParam == 1) { // 1 eh o ID que escolhemos para o F8
                isRunning = !isRunning;
                if (isRunning) {
                    SetWindowText(hStatus, "Status: RODANDO! (Aperte F8 para parar)");
                } else {
                    SetWindowText(hStatus, "Status: Parado (Aperte F8 para iniciar)");
                }
            }
            return 0;
        }

        case WM_COMMAND: {
            int wmId = LOWORD(wParam);
            if (wmId == ID_BTN_APPLY) {
                char buf[10];
                GetWindowText(hEditInterval, buf, 10);
                int val = atoi(buf);
                if (val > 0) {
                    intervalMs = val;
                    MessageBox(hwnd, "Tempo salvo com sucesso!", "Auto Clicker", MB_OK | MB_ICONINFORMATION);
                } else {
                    MessageBox(hwnd, "O tempo deve ser pelo menos 1 milissegundo.", "Erro", MB_OK | MB_ICONERROR);
                }
            } else if (wmId == ID_RADIO_LEFT) {
                clickMode = 0;
            } else if (wmId == ID_RADIO_RIGHT) {
                clickMode = 1;
            } else if (wmId == ID_RADIO_SPACE) {
                clickMode = 2;
            }
            return 0;
        }

        case WM_DESTROY:
            UnregisterHotKey(hwnd, 1);
            ExitProcess(0);
            return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const char CLASS_NAME[] = "AutoClickerClass";

    WNDCLASS wc = {0};
    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);
    wc.hbrBackground = (HBRUSH)(COLOR_BTNFACE + 1);

    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
        0, CLASS_NAME, "Gamer Auto Clicker 2015",
        WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX,
        CW_USEDEFAULT, CW_USEDEFAULT, 320, 260,
        NULL, NULL, hInstance, NULL
    );

    if (hwnd == NULL) return 0;

    ShowWindow(hwnd, nCmdShow);
    UpdateWindow(hwnd);

    MSG msg = {0};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}
