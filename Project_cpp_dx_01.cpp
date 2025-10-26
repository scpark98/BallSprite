// Project_cpp_dx_01.cpp : 애플리케이션에 대한 진입점을 정의합니다.
//

#include <windows.h>

//#include "pch.h"
//#include "framework.h"
#include "Project_cpp_dx_01.h"

#include "SystemClass.h"

int WinMain(HINSTANCE hInstance,
	HINSTANCE hPrevInstance,
	PSTR lpCmdLine,
	int nCmdShow)
{
	// System 
	SystemClass* System = new SystemClass;
	if (!System)
	{
		return -1;
	}

	// System 
	if (System->Initialize())
	{
		System->Run();
	}

	// System 
	System->Shutdown();
	delete System;
	System = nullptr;

	return 0;
}
