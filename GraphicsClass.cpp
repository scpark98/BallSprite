
//#include "pch.h"
//#include "framework.h"
#include "d2dclass.h"
#include "graphicsclass.h"


GraphicsClass::GraphicsClass()
{
}


GraphicsClass::GraphicsClass(const GraphicsClass& other)
{
}


GraphicsClass::~GraphicsClass()
{
}


bool GraphicsClass::Initialize(int screenWidth, int screenHeight, HWND hwnd)
{
	// Direct2D 객체 생성
	m_Direct2D = new D2DClass;
	if (!m_Direct2D)
	{
		return false;
	}

	// Direct3D 객체 초기화
	if (!m_Direct2D->Initialize(screenWidth, screenHeight, VSYNC_ENABLED, hwnd, FULL_SCREEN, SCREEN_DEPTH, SCREEN_NEAR))
	{
		MessageBox(hwnd, L"Could not initialize Direct2D.", L"Error", MB_OK);
		return false;
	}

	// 키 배열을 초기화
	for(int i=0; i<256; ++i)
	{
		m_keys[i] = false;
	}

	return true;
}


void GraphicsClass::Shutdown(HWND hwnd)
{
	// Direct2D 객체 반환
	if (m_Direct2D)
	{
		m_Direct2D->Shutdown(hwnd);
		delete m_Direct2D;
		m_Direct2D = 0;
	}
}


bool GraphicsClass::Frame()
{
	return true;
}


bool GraphicsClass::Render()
{
	// 씬을 그리기 위해 버퍼를 지웁니다
	m_Direct2D->BeginScene(0.1f, 0.5f, 0.1f, 1.0f);


	// 버퍼의 내용을 화면에 출력합니다
	m_Direct2D->EndScene();
	return true;
}

void GraphicsClass::OnKeyUp(HWND hwnd, UINT input)
{ 
	// 키가 해제되었다면 해당 키값을 false로 저장
	m_keys[input] = false;
}
void GraphicsClass::OnKeyDown(HWND hwnd, UINT input)
{
	// 키가 눌렸다면 해당 키값을 true로 저장
	m_keys[input] = true;
	m_Direct2D->OnKeyDown(hwnd, input);
}
bool GraphicsClass::IsKeyDown(unsigned int key)
{
	// 현재 키값이 눌려졌는지 아닌지 상태를 반환
	return m_keys[key];
}


void GraphicsClass::OnTimer(HWND hwnd, UINT timer_id)
{
	m_Direct2D->OnTimer(hwnd, timer_id);
}

void GraphicsClass::OnPaint(HWND hwnd, UINT timer_id)
{
	ValidateRect(hwnd, NULL);  // WM_PAINT 메시지가 다시 발생하지 않게 만든다.
	m_Direct2D->OnPaint(hwnd, timer_id);
}