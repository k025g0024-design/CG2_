#pragma once
#include <cstdint>
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>
#include <dxcapi.h>
#include "WinApp.h"
#include <array>
#include <string>
#include "externals/DirectXTex/DirectXTex.h"

class DirectXCommon
{
public:
    // WinAppを受け取る
    void Initialize(WinApp* winApp);

    D3D12_CPU_DESCRIPTOR_HANDLE GetSRVCPUDescriptorHandle(uint32_t index);
    D3D12_GPU_DESCRIPTOR_HANDLE GetSRVGPUDescriptorHandle(uint32_t index);

    //getter
    ID3D12Device* GetDevice() const { return device.Get(); }
    ID3D12GraphicsCommandList* GetCommandList() const { return commandList.Get(); }

    void DeviceCreate();
    void CommandInitialize();
    void CreateSwapChain();
    void DepthBufferCreation();
    void CreateDescriptorHeaps();
    void RTVInitialize();
    void DepthStencilViewInitializ();
    void FenceInitializ();
    void Viewport();
    void ScissorRect();
    void DxcCompilerCreate();
    void ImGuiInitialize();

    void PreDraw();
    void PostDraw();

    Microsoft::WRL::ComPtr<IDxcBlob>CompileShader(const std::wstring& filePath, const wchar_t* profile);
    //バッファリソースの生成
    Microsoft::WRL::ComPtr<ID3D12Resource> CreateBufferResource(size_t sizeInBytes);

    //テクスチャリソースの生成
    Microsoft::WRL::ComPtr<ID3D12Resource> CreateTextureResource(const DirectX::TexMetadata& metadata);
    //テクスチャリソースのデータ転送
    void UploadTextureData(const Microsoft::WRL::ComPtr<ID3D12Resource>& texture, const DirectX::ScratchImage& mipImages);
    DirectX::ScratchImage LoadTexture(const std::string& filePath);


private:

    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> CreateDescriptorHeap(
        D3D12_DESCRIPTOR_HEAP_TYPE heapType, UINT numDescriptors, bool shaderVisible);
    Microsoft::WRL::ComPtr<ID3D12Resource> CreateDepthStencilTextureResource(
        int32_t width, int32_t height);

    // HRESULT
    HRESULT hr{};

    WinApp* winApp = nullptr;

    // DXGI関連
    Microsoft::WRL::ComPtr<IDXGIFactory7> dxgiFactory;
    Microsoft::WRL::ComPtr<IDXGIAdapter4> useAdapter;
    Microsoft::WRL::ComPtr<ID3D12Device> device;


    // コマンド関連
    Microsoft::WRL::ComPtr<ID3D12CommandQueue> commandQueue;
    Microsoft::WRL::ComPtr<ID3D12CommandAllocator> commandAllocator;
    Microsoft::WRL::ComPtr<ID3D12GraphicsCommandList> commandList;

    // スワップチェーン
    Microsoft::WRL::ComPtr<IDXGISwapChain4> swapChain;
    DXGI_SWAP_CHAIN_DESC1 swapChainDesc{};

    // スワップチェーンのリソース
    std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2>swapChaiResources;

    // 深度バッファ
    Microsoft::WRL::ComPtr<ID3D12Resource> depthStencilResource;

    // ディスクリプタヒープ
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvDescriptorHeap;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> srvDescriptorHeap;
    Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvDescriptorHeap;

    // RTV
    D3D12_RENDER_TARGET_VIEW_DESC rtvDesc{};
    D3D12_CPU_DESCRIPTOR_HANDLE rtvHandles[2]{};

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

    //フェンス値
    UINT64 fenceVal = 0;

    HANDLE fenceEvent = nullptr;


};