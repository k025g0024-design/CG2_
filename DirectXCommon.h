#pragma once
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>
#include <dxcapi.h>
#include "WinApp.h"


class DirectXCommon
{
public:
	void Initialize();
	void DeviceCreate();
	void CommandInitialize();
	void CreateSwapChain();
	void DepthBufferCreation();
	void CreateDescriptorHeaps();
	void RTVInitializ();
	void DepthStencilViewInitializ();
	void FenceInitializ();
	void Viewport();
	void ScissorRect();
	void DxcCompilerCreate();
	void ImGuiInitialize();

	//std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2>SwapChainResources;

private:
	// HRESULT
	HRESULT hr{};

	// DXGI関連
	Microsoft::WRL::ComPtr<IDXGIFactory7> dxgiFactory;
	Microsoft::WRL::ComPtr<ID3D12Device>device;
	Microsoft::WRL::ComPtr<IDXGIFactory7>dxgiFactory;
	WinApp* winApp = nullptr;

    // コマンド関連
    Microsoft::WRL::ComPtr<ID3D12CommandQueue> commandQueue;
    Microsoft::WRL::ComPtr<ID3D12CommandAllocator> commandAllocator;
    Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> commandList;

    // スワップチェーン
    Microsoft::WRL::ComPtr<IDXGISwapChain4> swapChain;
    DXGI_SWAP_CHAIN_DESC1 swapChainDesc{};

    // スワップチェーンのリソース
    Microsoft::WRL::ComPtr<ID3D12Resource> swapChaiResources[2];

    // 深度バッファ
    Microsoft::WRL::ComPtr<ID3D12Resource> depthStencilResource;

    // ディスクリプタヒープ
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvDescriptorHeap;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> srvDescriptorHeap;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvDescriptorHeap;

    // RTV
    D3D12_RENDER_TARGET_VIEW_DESC rtvDesc{};

    // フェンス
    Microsoft::WRL::ComPtr<ID3D12Fence> fence;
    uint64_t fenceValue = 0;

    // ビューポート・シザー矩形
    D3D12_VIEWPORT viewport{};
    D3D12_RECT scissorRect{};

    // DXC
    Microsoft::WRL::ComPtr<IDxcUtils> dxcUtils;
    Microsoft::WRL::ComPtr<IDxcCompiler3> dxcCompiler;
    Microsoft::WRL::ComPtr<IDxcIncludeHandler> includeHandler;
};

