#define _CRT_SECURE_NO_WARNINGS
#include <Windows.h>
#include <stdio.h>
#include <locale.h>
#define WIDTH 30
#define HEIGHT 20


#define N 10 
#define M 15

void log(){
    puts("Click");
}
int map[N][M] = {
    {0, 0, 0, 0, 0,   0, 0, 0, 0, 0,   0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0,   0, 0, 0, 0, 0,   0, 0, 0, 0, 0},
    {0, 0, 3, 0, 0,   0, 0, 0, 3, 0,   0, 1, 0, 0, 0},
    {0, 0, 3, 0, 0,   0, 0, 0, 3, 0,   0, 0, 0, 0, 0},
    {0, 0, 3, 3, 0,   0, 0, 0, 2, 0,   0, 2, 0, 0, 0},

    {0, 0, 0, 3, 0,   0, 0, 0, 2, 0,   0, 2, 0, 0, 0},
    {0, 0, 0, 0, 0,   0, 0, 0, 0, 0,   0, 0, 0, 0, 0},
    {0, 0, 0, 0, 0,   0, 0, 0, 0, 0,   0, 0, 0, 0, 0},
    {0, 0, 0, 2, 0,   2, 0, 2, 2, 2,   2, 2, 2, 2, 0},
    {0, 0, 0, 0, 0,   0, 0, 0, 0, 0,   0, 0, 0, 0, 0},
};

int steps = 0;
int gold = 0;


LRESULT CALLBACK SoftwareMainProcedure(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp);
WNDCLASSW NewWindowClass(HBRUSH BGcolor, HCURSOR Cursor, HINSTANCE hInst, HICON Icon, LPCWSTR Name, WNDPROC Procedure);

void drawMap(HDC hdc){
	HBRUSH hBrushEmptyCell = CreateSolidBrush(RGB(200, 200, 200)); //кисть для пустого поля, серый
	HBRUSH hBrushGold = CreateSolidBrush(RGB(255, 255, 0)); // желтый
	HBRUSH hBrushWall = CreateSolidBrush(RGB(0, 0, 0)); // черный
	HBRUSH hBrushMan = CreateSolidBrush(RGB(0, 0, 255)); // синий
	
	
	HBRUSH brush[4] = { hBrushEmptyCell, // 0 - свободна
                        hBrushMan, // 1 - игрок
                        hBrushWall, // 2 - препятствие
                        hBrushGold // 3 - золото
    };

    int i, j;

	for (i = 0; i < N; i++) {
		for (j = 0; j < M; j++) {

			int x1 = j * WIDTH;
			int x2 = (j + 1) * WIDTH;
			int y1 = i * HEIGHT;
			int y2 = (i + 1) * HEIGHT;

			RECT r = { x1, y1, x2, y2 };
			FillRect(hdc, &r, brush[map[i][j]]);
		}
	}


	// Все кисти удаляем!!!
	for (i = 0; i < 4; i++)
		DeleteObject(brush[i]);
}
;

void LeftM(){
    int i, j;

	for (i = 0; i < N; i++) {
		for (j = 1; j < M; j++) {
			if (map[i][j] == 1) { // если в map[i][j]  игрок
				if (map[i][j - 1] == 0) { // если слева от игрока - пустая клетка
					map[i][j - 1] = 1;
					map[i][j] = 0;
					steps++;
				}
				else if (map[i][j - 1] == 3) {// если слева от игрока - золото
					map[i][j - 1] = 1;
					map[i][j] = 0;
					steps++;
					gold++;
				}
			}
		}
	}

};
void RightM(){
    int i, j;

	for (i = 0; i < N; i++) {

		for (j = M - 2; j >= 0; j--) {

			if (map[i][j] == 1) { // если в map[i][j]  игрок
				if (map[i][j + 1] == 0) { 
					map[i][j + 1] = 1;
					map[i][j] = 0;
					steps++;
				}
				else if (map[i][j + 1] == 3) {
					map[i][j + 1] = 1;
					map[i][j] = 0;
					steps++;
					gold++;
				}
			}
		}
	}

};
void UpM(){
    int i, j;

	for (i = 1; i < N; i++) {

		for (j = 0; j < M; j++) {

			if (map[i][j] == 1) { // если в map[i][j]  игрок
				if (map[i - 1][j] == 0) { 
					map[i - 1][j] = 1;
					map[i][j] = 0;
					steps++;
				}
				else if (map[i - 1][j] == 3) {
					map[i - 1][j] = 1;
					map[i][j] = 0;
					steps++;
					gold++;
				}
			}
		}
	}
};
void DownM(){
    int i, j;

    for (i = N - 2; i >= 0; i--) {
        for (j = 0; j < M; j++) {
            if (map[i][j] == 1) {
                if (map[i + 1][j] == 0) {
                    map[i + 1][j] = 1;
                    map[i][j] = 0;
                    steps++;
                } else if (map[i + 1][j] == 3) {
                    map[i + 1][j] = 1;
                    map[i][j] = 0;
                    steps++;
                    gold++;
                }
            }
        }
    }
};

void SaveM(){
    FILE* fout = fopen("C:\\Users\\user\\Desktop\\pp\\cahe\\game.txt", "wt");
	if (fout == NULL) {
		printf("Выходной файл не создался");
		return;
	}

	fprintf(fout, "%d ", N);
	fprintf(fout, "%d\n", M);
	for (int i = 0; i < N; i++) {
		for (int j = 0; j < M; j++) {
			fprintf(fout, "%d ", map[i][j]);
		}
		fprintf(fout, "\n");
	}
    fprintf(fout, "%d ", steps);
	fprintf(fout, "%d\n", gold);

	fclose(fout);
};

void LoadM(){
    FILE* fin = fopen("C:\\Users\\user\\Desktop\\pp\\cahe\\game.txt", "rt");
	if (fin == NULL) {
		printf("Входной файл не найден");
		return;
	}
	
    int n, m;
	fscanf(fin, "%d", &n);
	fscanf(fin, "%d", &m);

	for (int i = 0; i < n; i++) {
		for (int j = 0; j < m; j++) {
			fscanf(fin, "%d", &map[i][j]);
		}
	}

    fscanf(fin, "%d", &steps);
	fscanf(fin, "%d", &gold);
	fclose(fin);
};


int WINAPI WinMain(HINSTANCE hInst, HINSTANCE hPrevInst, LPSTR args, int ncmdshow) {
    AllocConsole();
    freopen("CONOUT$", "w", stdout);

    WNDCLASSW wc = NewWindowClass(
        (HBRUSH)COLOR_WINDOW, 
        LoadCursor(NULL, IDC_ARROW), 
        hInst, 
        LoadIcon(NULL, IDI_APPLICATION), 
        L"MainClass", 
        SoftwareMainProcedure
    );
    
    if (!RegisterClassW(&wc)) {
        MessageBoxW(NULL, L"Failed to register window class!", L"Error", MB_ICONERROR);
        return -1;
    }
    

    HWND hwnd = CreateWindowW(
        L"MainClass", 
        L"Window",
        WS_OVERLAPPEDWINDOW | WS_VISIBLE, 
        0, 0, 1920, 1080, 
        NULL, NULL, hInst, NULL
    );
    
    if (!hwnd) {
        MessageBoxW(NULL, L"Failed to create window!", L"Error", MB_ICONERROR);
        return -1;
    }
    
    ShowWindow(hwnd, ncmdshow);
    UpdateWindow(hwnd);
    
    MSG MainMessage = {0};
    while (GetMessage(&MainMessage, NULL, 0, 0)) {
        TranslateMessage(&MainMessage);
        DispatchMessage(&MainMessage);
    }
    
    return 0;
}

WNDCLASSW NewWindowClass(HBRUSH BGcolor, HCURSOR Cursor, HINSTANCE hInst, HICON Icon, LPCWSTR Name, WNDPROC Procedure) {
    WNDCLASSW NWC = {0};
    NWC.hbrBackground = BGcolor;
    NWC.hCursor = Cursor;
    NWC.hInstance = hInst;
    NWC.hIcon = Icon;
    NWC.lpszClassName = Name;
    NWC.lpfnWndProc = Procedure;
    NWC.style = CS_HREDRAW | CS_VREDRAW;
    return NWC;
}

LRESULT CALLBACK SoftwareMainProcedure(HWND hwnd, UINT msg, WPARAM wp, LPARAM lp) {
    switch (msg) {
        case WM_DESTROY:
            PostQuitMessage(0);
            break;
        case WM_PAINT: {
            PAINTSTRUCT ps;
            HDC hdc = BeginPaint(hwnd, &ps);
            drawMap(hdc);
            EndPaint(hwnd, &ps);
            break;
        }
        case WM_KEYDOWN:

            switch (wp)
            {
            case VK_DOWN:
                DownM();
                log();
                InvalidateRect(hwnd, NULL, TRUE);
                break;
            case VK_LEFT:
                LeftM();
                log();
                InvalidateRect(hwnd, NULL, TRUE);
                break;
            case VK_UP:
                UpM();
                log();
                InvalidateRect(hwnd, NULL, TRUE);
                break;
            case VK_RIGHT:
                RightM();
                log();
                InvalidateRect(hwnd, NULL, TRUE);
                break;
            case 0x53:
                SaveM();
                log();
                break;
            case 0x4C:
                LoadM();
                log();
                InvalidateRect(hwnd, NULL, TRUE);
                break;      
            default:
                break;
            }
        default:
            
            return DefWindowProcW(hwnd, msg, wp, lp);
    }
    return 0;
}