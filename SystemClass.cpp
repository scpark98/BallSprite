//#include "pch.h"
//#include "framework.h"

#include <windows.h>
#include "soundclass.h"
#include "graphicsclass.h"
#include "systemclass.h"


SystemClass::SystemClass()
{
}


SystemClass::SystemClass(const SystemClass& other)
{
}


SystemClass::~SystemClass()
{
}


bool SystemClass::Initialize()
{
	// 윈도우 창 가로, 세로 넓이 변수 초기화
	int screenWidth = 800;
	int screenHeight = 600;

	// 윈도우 생성 초기화
	InitializeWindows(screenWidth, screenHeight);

	// m_Sound 객체 생성. 이 클래스는 사용자의 사운드 처리에 사용.
	m_Sound = new SoundClass;
	if(!m_Sound)
	{
		return false;
	}

	// m_Sound 객체 초기화
	m_Sound->Initialize();

	// m_Graphics 객체 생성.  그래픽 랜더링을 처리하기 위한 객체.
	m_Graphics = new GraphicsClass;
	if(!m_Graphics)
	{
		return false;
	}

	// m_Graphics 객체 초기화.
	return m_Graphics->Initialize(screenWidth, screenHeight, m_hwnd);
}


void SystemClass::Shutdown()
{
	// m_Graphics 객체 반환
	if(m_Graphics)
	{
		m_Graphics->Shutdown(m_hwnd);
		delete m_Graphics;
		m_Graphics = 0;
	}

	// m_Sound 객체 반환
	if(m_Sound)
	{
		delete m_Sound;
		m_Sound = 0;
	}

	// Window 종료 처리
	ShutdownWindows();
}


void SystemClass::Run()
{
	// 메시지 구조체 생성 및 초기화
	MSG msg;
	ZeroMemory(&msg, sizeof(MSG));
	
	// 사용자로부터 종료 메시지를 받을때까지의 메시지루프
	while(true)
	{
		// 윈도우 메시지를 처리
		if(PeekMessage(&msg, NULL, 0, 0, PM_REMOVE))
		{
			// 종료 메시지시 메시지 루프를 탈출
			if (msg.message == WM_QUIT)
				break;

			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}
		else
		{
			// 그 외에는 Frame 함수를 처리.
			if (!Frame())
				break;
		}
	}
}


bool SystemClass::Frame()
{
	// ESC 키 감지 및 종료 여부를 처리
	if(m_Graphics->IsKeyDown(VK_ESCAPE))
	{
		return false;
	}

	// 그래픽 객체의 Frame을 처리
	return m_Graphics->Frame();
}


LRESULT CALLBACK SystemClass::MessageHandler(HWND hwnd, UINT umsg, WPARAM wparam, LPARAM lparam)
{
	switch(umsg)
	{
		// 키보드가 눌러졌는가 처리
		case WM_KEYDOWN:
		{
			// 키 눌림 flag를 m_Input 객체에 처리
			m_Graphics->OnKeyDown(hwnd, (unsigned int)wparam);
			return 0;
		}

		// 키보드가 떨어졌는가 처리
		case WM_KEYUP:
		{
			// 키 해제 flag를 m_Input 객체에 처리.
			m_Graphics->OnKeyUp(hwnd, (unsigned int)wparam);
			return 0;
		}

		// 타이머 이벤트 처리
		case WM_TIMER:
		{
			// 타이머 처리.
			m_Graphics->OnTimer(hwnd,(unsigned int)wparam);
			return 0;
		}

		// paint 이벤트 처리
		case WM_PAINT:
		{
			m_Graphics->OnPaint(hwnd, (unsigned int)wparam);
			return 0;
		}

		// 그 외의 모든 메시지들은 기본 메시지 처리로 넘김.
		default:
		{
			return DefWindowProc(hwnd, umsg, wparam, lparam);
		}
	}
}


void SystemClass::InitializeWindows(int& screenWidth, int& screenHeight)
{
	// 외부 포인터를 이 객체로 지정
	ApplicationHandle = this;

	// 이 프로그램의 인스턴스를 가져옴
	m_hinstance = GetModuleHandle(NULL);

	// 프로그램 이름을 지정
	m_applicationName = L"Pro_dx_00";

	// windows 클래스를 아래와 같이 설정.
	WNDCLASSEX wc;
	wc.style         = CS_HREDRAW | CS_VREDRAW | CS_OWNDC;
	wc.lpfnWndProc   = WndProc;
	wc.cbClsExtra    = 0;
	wc.cbWndExtra    = 0;
	wc.hInstance     = m_hinstance;
	wc.hIcon		 = LoadIcon(NULL, IDI_WINLOGO);
	wc.hIconSm       = wc.hIcon;
	wc.hCursor       = LoadCursor(NULL, IDC_ARROW);
	wc.hbrBackground = (HBRUSH)GetStockObject(BLACK_BRUSH);
	wc.lpszMenuName  = NULL;
	wc.lpszClassName = m_applicationName;
	wc.cbSize        = sizeof(WNDCLASSEX);
	
	// windows class를 등록
	RegisterClassEx(&wc);

	// 모니터 화면의 해상도를 읽어옴
	screenWidth  = GetSystemMetrics(SM_CXSCREEN);
	screenHeight = GetSystemMetrics(SM_CYSCREEN);

	int posX = 0;
	int posY = 0;

	// FULL_SCREEN 변수 값에 따라 화면을 설정.
	if(FULL_SCREEN)
	{
		// 풀스크린 모드로 지정했다면 모니터 화면 해상도를 데스크톱 해상도로 지정하고 색상을 32bit로 지정.
		DEVMODE dmScreenSettings;
		memset(&dmScreenSettings, 0, sizeof(dmScreenSettings));
		dmScreenSettings.dmSize       = sizeof(dmScreenSettings);
		dmScreenSettings.dmPelsWidth  = (unsigned long)screenWidth;
		dmScreenSettings.dmPelsHeight = (unsigned long)screenHeight;
		dmScreenSettings.dmBitsPerPel = 32;			
		dmScreenSettings.dmFields     = DM_BITSPERPEL | DM_PELSWIDTH | DM_PELSHEIGHT;

		// 풀스크린으로 디스플레이 설정을 변경.
		ChangeDisplaySettings(&dmScreenSettings, CDS_FULLSCREEN);
	}
	else
	{
		// 윈도우 모드의 경우 800 * 600 크기를 지정.
		screenWidth  = 800;
		screenHeight = 480;

		// 윈도우 창을 가로, 세로의 정 가운데 오도록 함.
		posX = (GetSystemMetrics(SM_CXSCREEN) - screenWidth)  / 2;
		posY = (GetSystemMetrics(SM_CYSCREEN) - screenHeight) / 2;
	}

	// 윈도우를 생성하고 핸들을 구함.
	m_hwnd = CreateWindowEx(WS_EX_APPWINDOW, m_applicationName, m_applicationName, 
						    WS_CLIPSIBLINGS | WS_CLIPCHILDREN | WS_POPUP,
						    posX, posY, screenWidth, screenHeight, NULL, NULL, m_hinstance, NULL);

	// 윈도우를 화면에 표시하고 포커스를 지정
	ShowWindow(m_hwnd, SW_SHOW);
	SetForegroundWindow(m_hwnd);
	SetFocus(m_hwnd);
}


void SystemClass::ShutdownWindows()
{
	// 풀스크린 모드였다면 디스플레이 설정을 초기화.
	if(FULL_SCREEN)
	{
		ChangeDisplaySettings(NULL, 0);
	}

	// 창을 제거
	DestroyWindow(m_hwnd);
	m_hwnd = NULL;

	// 프로그램 인스턴스를 제거
	UnregisterClass(m_applicationName, m_hinstance);
	m_hinstance = NULL;

	// 외부포인터 참조를 초기화
	ApplicationHandle = NULL;
}


LRESULT CALLBACK WndProc(HWND hwnd, UINT umessage, WPARAM wparam, LPARAM lparam)
{
	switch(umessage)
	{
		// 윈도우 종료를 확인
		case WM_DESTROY:
		{
			PostQuitMessage(0);
			return 0;
		}

		// 윈도우가 닫히는지 확인
		case WM_CLOSE:
		{
			PostQuitMessage(0);		
			return 0;
		}

		// 그 외의 모든 메시지들은 시스템 클래스의 메시지 처리로 넘김.
		default:
		{
			return ApplicationHandle->MessageHandler(hwnd, umessage, wparam, lparam);
		}
	}
}
