//D2DClass.cpp

//#include "pch.h"
//#include "framework.h"
#include "d2dclass.h"

#pragma comment(lib, "D2D1.lib")
#pragma comment(lib, "windowscodecs.lib")   //WIC

using namespace D2D1;

#define SAFE_RELEASE(P) if(P){P->Release() ; P = NULL ;}
#ifndef HINST_THISCOMPONENT
EXTERN_C IMAGE_DOS_HEADER __ImageBase;
#define HINST_THISCOMPONENT ((HINSTANCE)&__ImageBase)
#endif

#define PAPA_SPCNT_MAX	26
#define PAPA_DX2	6
#define PAPA_DY2	6

int  papa_sx[PAPA_SPCNT_MAX] = { 0,120,240,360,480,600,720,840, 960, 1080, 1200, 1320, 1440,1440, 1320, 1200, 1080,960, 840,720,600,480,360,240,120,0 };
int  papa_sy[PAPA_SPCNT_MAX] = { 0,0,0,0,0,0,0,0,0,0,0,0,0,150,150,150,150,150,150,150,150,150,150,150,150,150 };
int  man_x, man_y, man_array_p;


D2DClass::D2DClass()
{
}


D2DClass::D2DClass(const D2DClass& other)
{
}


D2DClass::~D2DClass()
{
}


bool D2DClass::Initialize(int screenWidth, int screenHeight, bool vsync, HWND hwnd, bool fullscreen,
	float screenDepth, float screenNear)
{
	CoInitializeEx(NULL, COINIT_MULTITHREADED);
	if (S_OK != D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &dx2p_factory)) return 0;

	RECT r;
	GetClientRect(hwnd, &r);
	dx2p_factory->CreateHwndRenderTarget(RenderTargetProperties(),
		HwndRenderTargetProperties(hwnd, SizeU(r.right, r.bottom)),
		&dx2p_render_target);

	dx2_image_rect.right = (float)r.right;
	dx2_image_rect.bottom = (float)r.bottom;
	LoadImage(dx2p_render_target, &ball_bitmap, L"ball.png");
	LoadImage(dx2p_render_target, &gnd_bitmap, L"ground.png");
	LoadImage(dx2p_render_target, &manRun_bitmap, L"man_run.png");

	xyb.x = xyb.y = 100;
	man_x = man_y = 200;
	man_array_p = 0;

	// 0.05초마다 화면을 갱신하도록 타이머를 설정한다.
	SetTimer(hwnd, 1, 50, NULL);

	return true;
}


void D2DClass::Shutdown(HWND hwnd)
{
	// 종료 전 윈도우 모드로 설정하지 않으면 스왑 체인을 해제 할 때 예외가 발생합니다.


	KillTimer(hwnd, 1);

	if (ball_bitmap != NULL) ball_bitmap->Release();
	if (gnd_bitmap != NULL) gnd_bitmap->Release();
	if (manRun_bitmap != NULL) manRun_bitmap->Release();


	if (dx2p_render_target != NULL) {
		dx2p_render_target->Release();
		dx2p_render_target = NULL;
	}

	dx2p_factory->Release();
	CoUninitialize();

}


void D2DClass::BeginScene(float red, float green, float blue, float alpha)
{

}
void D2DClass::EndScene()
{

}

void D2DClass::OnTimer(HWND hwnd, UINT timer_id)
{
	static int  ball_dirX, ball_dirY;
	if (timer_id == 1)
	{
		//Ball X-axis 제어
		if (ball_dirX == -1)
		{
			if (xyb.x > 0)  xyb.x = xyb.x - 10; else ball_dirX = 1;
		}
		else {
			if (xyb.x < (dx2_image_rect.right - ball_bitmap->GetSize().width)) xyb.x = xyb.x + 10;
			else ball_dirX = -1;
		}
		//Ball Y-axis 제어
		if (ball_dirY == -1)
		{
			if (xyb.y > 0)  xyb.y = xyb.y - 10; else ball_dirY = 1;
		}
		else {
			if (xyb.y < (dx2_image_rect.bottom - ball_bitmap->GetSize().height)) xyb.y = xyb.y + 10;
			else ball_dirY = -1;
		}

		ballCenter.x = xyb.x + ball_bitmap->GetSize().width / 2;
		ballCenter.y = xyb.y + ball_bitmap->GetSize().height / 2;

		g_degree = g_degree + 2.5f;
		if (g_degree >= 360) g_degree = 0.0f;

		// 화면을 무효화 시켜서 WM_PAINT 메시지를 발생케 함.
		InvalidateRect(hwnd, NULL, FALSE);
	}
}

int D2DClass::LoadImage(ID2D1RenderTarget* ap_target, ID2D1Bitmap** ap_bitmap, const wchar_t* ap_path)
{
	ID2D1Bitmap* pBitmap = NULL;

	IWICImagingFactory* p_wic_factory;
	CoCreateInstance(CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&p_wic_factory));

	IWICBitmapDecoder* p_decoder;     // 압축된 이미지를 해제할 객체
	IWICBitmapFrameDecode* p_frame;   // 특정 그림을 선택한 객체
	IWICFormatConverter* p_converter; // 이미지 변환 객체
	int result = 0;

	if (S_OK == p_wic_factory->CreateDecoderFromFilename(ap_path, NULL, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &p_decoder)) {
		if (S_OK == p_decoder->GetFrame(0, &p_frame)) {  // 파일을 구성하는 이미지 중에서 첫번째 이미지를 선택
			if (S_OK == p_wic_factory->CreateFormatConverter(&p_converter)) {
				if (S_OK == p_converter->Initialize(p_frame, GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, NULL, 0.0f, WICBitmapPaletteTypeCustom))
				{
					if (S_OK == ap_target->CreateBitmapFromWicBitmap(p_converter, NULL, &pBitmap))
					{
						*ap_bitmap = pBitmap;
						result = 1;
					}
				}
				p_converter->Release();
			}
			p_frame->Release();
		}
		p_decoder->Release();
	}
	p_wic_factory->Release();
	return result;
}


void D2DClass::OnPaint(HWND hwnd, UINT timer_id)
{
	dx2p_render_target->BeginDraw();

	dx2p_render_target->Clear(ColorF(0.03f, 0.70f, 0.2f));
	dx2p_render_target->SetTransform(::D2D1::Matrix3x2F::Identity());

	if (gnd_bitmap != NULL)
		dx2p_render_target->DrawBitmap(gnd_bitmap, ::D2D1::RectF(0, 0, 800, 480));

	if (manRun_bitmap != NULL)
	{
		dx2p_render_target->DrawBitmap(
			manRun_bitmap,	// Bitmap
			D2D1::RectF(man_x, man_y, man_x + 120, man_y + 150),				// Destination rectangle
			1.0f,	// Opacity
			D2D1_BITMAP_INTERPOLATION_MODE::D2D1_BITMAP_INTERPOLATION_MODE_NEAREST_NEIGHBOR,	// Interpolation
			D2D1::RectF(papa_sx[man_array_p], papa_sy[man_array_p], papa_sx[man_array_p] + 120, papa_sy[man_array_p] + 150)				// Source rectangle
		);
	}

	::D2D1_RECT_F ballArea = ::D2D1::RectF(xyb.x + 0.0f, xyb.y + 0.0f, xyb.x + ball_bitmap->GetSize().width, xyb.y + ball_bitmap->GetSize().height);
	dx2p_render_target->SetTransform(Matrix3x2F::Rotation(g_degree, ballCenter));
	if (ball_bitmap != NULL)
		dx2p_render_target->DrawBitmap(ball_bitmap, ballArea);
	
	dx2p_render_target->EndDraw();
}

void D2DClass::OnKeyUp(HWND hwnd, UINT keyVal)
{

}
void D2DClass::OnKeyDown(HWND hwnd, UINT keyVal)
{
	switch (keyVal)
	{
	case VK_LEFT:
		//MessageBox(h_wnd, L"left key.", L"key input.", MB_OKCANCEL);
		if (man_x > 10) man_x -= PAPA_DX2;
		if (man_array_p >= (PAPA_SPCNT_MAX - 1) || man_array_p <= 13) man_array_p = 14;
		else man_array_p++;
		break;
	case VK_RIGHT:
		//MessageBox(h_wnd, L"right key.", L"key input.", MB_OKCANCEL);
		if (man_x < (1500 - 119)) man_x += PAPA_DX2;
		if (man_array_p >= (PAPA_SPCNT_MAX / 2 - 1)) man_array_p = 0;
		else man_array_p++;
		break;
	case VK_UP:
		if (man_y > 10) man_y -= PAPA_DX2;
		break;
	case VK_DOWN:
		if (man_y < (480 - 119)) man_y += PAPA_DX2;
		break;
	case VK_F1:
		//MessageBox(h_wnd, L"F1 key.", L"key input.", MB_OKCANCEL);
		break;
	}
}
