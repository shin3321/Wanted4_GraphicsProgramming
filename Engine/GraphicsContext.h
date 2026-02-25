#pragma once

#include <d3d11.h>		//다이렉트 3d 11 일반적인 내용
#include <dxgi.h>		//dxgi 장치 관련(스압 체인)
#include <string>

//장치(그래픽 카드)
//direct3d에서 "장치"로 다루는 객체는 3개
//디바이스: 리소스 생성
//디바이스컨텍스트: 장치문맥, 생성된 리소스를 그래픽 카드에 할당(바인딩)/드로우콜
//스압체인 swapchain: 백버퍼-프론트버퍼 교환 (사슬 교환) => 라이브러리가 업데이트 되어도 바뀔 일 없고 업데이트 되더라도 제한적임


namespace Craft
{
	//전방 선언
	class Win32Window;

	//그래픽스 관련 기능을 제공 및 리소스 관리
	class GraphicsContext
	{
	public:
		GraphicsContext();
		~GraphicsContext();

		void Initialize(uint32_t width, uint32_t height, const Win32Window& window);
	private:
		//장치류
		//direct3d 리소스는 포인터로만 다룰 수 있음
		// 생성/해제를 API에 요청
		ID3D11Device* device = nullptr;
		ID3D11DeviceContext* context = nullptr;
		IDXGISwapChain* swapChain = nullptr;

		//뷰포트
		D3D11_VIEWPORT viewport = {};

		//화면 크기
		uint32_t width = 0;
		uint32_t height = 0;


	};

}
