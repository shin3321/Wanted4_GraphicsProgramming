#include <windows.h>
#include <iostream>
#include <string>
#include <stdint.h>

#include "Core/Win32Window.h"
#include "GraphicsContext.h"

//콜백 함수
//창 메시지 처리할 때 사용

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);

//콘솔: main => cout으로 오류 출력하기 편함
//win api : win main

int main() 
{
	//그래픽스 프로그래밍
	// 창(window)을 생성하고, API를 활용해서 창에 그림을 그리는 프로그래밍
	//Win32 API 활용

	//운영체제에 창을 등록할 때 사용할 클래스 이름 - 유일해야 함
	std::wstring className = L"Craft Engine Window";
	std::wstring title = L"Craft Engine";

	//창 생성에 필요한 정보(구조체) 채우기
	//원하는 프로그램 넣으면 운영체제가 포인터를 구해서 줌
	HINSTANCE hInstance = GetModuleHandle(nullptr);
	
	// 창 크기
	uint32_t width = 1280;
	uint32_t height = 800;

	//창 생성
	Craft::Win32Window window(
		width, height,
		hInstance,
		WindowProc
	);

	//초기화
	if (!window.Initilalize())
	{
		return 0;
	}
	
	Craft::GraphicsContext context;
	context.Initialize(width, height, window);

	// 창에서 발생하는 메시지 처리 루프
	//GetMessage - 동기 방식(blocking)
	//PeekMessage - 비동기 방식(Non-blocking)
	//동기: 처리되기 전까지 다른 동작 ㄴ
	//비동기: 처리되지 않아도 넘어감

	MSG msg = { };
	while (msg.message != WM_QUIT)
	{
		// 창 메시지 처리
		// 비동기 방식으로 메시지가 들어왔는지 확인
		if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
		{
			// 전달 받음 메시지를 적절하게 변환
			TranslateMessage(&msg);

			// 변환한 메시지를 처리 함수에 전달
			DispatchMessage(&msg);
		}

		//창 메시지가 없으면 엔진 로직 처리
		else
		{

		}
	}

	return 0;
}

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;

	case WM_PAINT:
	{
		PAINTSTRUCT ps;
		HDC hdc = BeginPaint(hwnd, &ps);

		// All painting occurs here, between BeginPaint and EndPaint.

		FillRect(hdc, &ps.rcPaint, (HBRUSH)(COLOR_WINDOW + 1));

		EndPaint(hwnd, &ps);
	}
	return 0;

	}
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}