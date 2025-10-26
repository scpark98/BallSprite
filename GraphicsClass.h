#pragma once

/////////////
// GLOBALS //
/////////////
const bool FULL_SCREEN = false;
const bool VSYNC_ENABLED = true;
const float SCREEN_DEPTH = 1000.0f;
const float SCREEN_NEAR = 0.1f;

class D2DClass;

class GraphicsClass
{
public:
	GraphicsClass();
	GraphicsClass(const GraphicsClass&);
	~GraphicsClass();

	bool Initialize(int, int, HWND);
	void Shutdown(HWND);
	bool Frame();
	void OnTimer(HWND,unsigned int);
	void OnPaint(HWND, unsigned int);
	void OnKeyDown(HWND, unsigned int); 
	void OnKeyUp(HWND, unsigned int);
	bool IsKeyDown(unsigned int);

private:
	bool Render();
	D2DClass* m_Direct2D = nullptr;
	bool m_keys[256];
};