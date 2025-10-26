#pragma once

#include <d2d1.h>
#include <Wincodec.h>	

class D2DClass 
{
public:
	D2DClass();
	D2DClass(const D2DClass&);
	~D2DClass();

	bool Initialize(int, int, bool, HWND, bool, float, float);
	void Shutdown(HWND hwnd);

	void BeginScene(float, float, float, float);
	void EndScene();

	void OnTimer(HWND, unsigned int);
	void OnPaint(HWND, unsigned int);
	void OnKeyDown(HWND, unsigned int);
	void OnKeyUp(HWND, unsigned int);

	int LoadImage(ID2D1RenderTarget* ap_target, ID2D1Bitmap** ap_bitmap, const wchar_t* ap_path);

private:
	//bool m_enabled = false;
	ID2D1Factory* dx2p_factory = nullptr;
	ID2D1HwndRenderTarget* dx2p_render_target = nullptr;
	D2D1_RECT_F  dx2_image_rect;
	D2D1_POINT_2F xyb, ballCenter;
	float g_degree = 0.0f;

	ID2D1Bitmap* ball_bitmap, * gnd_bitmap, * manRun_bitmap;

};