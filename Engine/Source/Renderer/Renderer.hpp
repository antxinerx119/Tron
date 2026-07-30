#pragma once
#include "Core/Export.hpp"
#include "Math/Math.hpp"
#include <Windows.h>
#include <d3d11.h>
#include <wrl/client.h>
#include <string>
#include <vector>

namespace Tron
{
    struct Camera
    {
        Vec3 position {0.0f, 0.0f, -8.0f};
        float yaw {0.0f};
        float pitch {0.0f};
        float fov {DirectX::XM_PIDIV4};
        float nearPlane {0.1f};
        float farPlane {500.0f};
    };

    struct RenderItem
    {
        Vec3 position {};
        Vec3 scale {1.0f, 1.0f, 1.0f};
        Vec4 color {0.0f, 0.8f, 1.0f, 1.0f};
    };

    class TRON_API Renderer
    {
    public:
        bool Initialize(HWND hwnd, int width, int height, const std::wstring& shaderDirectory);
        void BeginFrame(const Vec4& clearColor);
        void DrawCube(const RenderItem& item, const Camera& camera);
        void DrawRect(float x, float y, float w, float h, const Vec4& color);
        void DrawText5x7(const std::string& text, float x, float y, float scale, const Vec4& color);
        void SetPostProcess(float brightness, float contrast, float saturation);
        void EndFrame();

        [[nodiscard]] ID3D11Device* Device() const noexcept { return m_device.Get(); }
        [[nodiscard]] ID3D11DeviceContext* Context() const noexcept { return m_context.Get(); }
        [[nodiscard]] int Width() const noexcept { return m_width; }
        [[nodiscard]] int Height() const noexcept { return m_height; }

    private:
        bool CreateDevice(HWND hwnd);
        bool CreateTargets();
        bool CreateScenePipeline();
        bool CreateUIPipeline();
        bool CreatePostPipeline();
        bool CompileShader(const std::wstring& path, const char* entry, const char* profile, ID3DBlob** blob);
        void DrawFullscreenPost();
        void FlushUI();

        struct Vertex { Vec3 position; Vec4 color; };
        struct UIVertex { Vec2 position; Vec4 color; };
        struct SceneCB { DirectX::XMMATRIX worldViewProjection; };
        struct PostCB { float brightness; float contrast; float saturation; float padding; };

        int m_width {1280};
        int m_height {720};
        std::wstring m_shaderDirectory;

        Microsoft::WRL::ComPtr<ID3D11Device> m_device;
        Microsoft::WRL::ComPtr<ID3D11DeviceContext> m_context;
        Microsoft::WRL::ComPtr<IDXGISwapChain> m_swapChain;
        Microsoft::WRL::ComPtr<ID3D11RenderTargetView> m_backBufferRTV;
        Microsoft::WRL::ComPtr<ID3D11Texture2D> m_depthTexture;
        Microsoft::WRL::ComPtr<ID3D11DepthStencilView> m_depthView;

        Microsoft::WRL::ComPtr<ID3D11Texture2D> m_sceneTexture;
        Microsoft::WRL::ComPtr<ID3D11RenderTargetView> m_sceneRTV;
        Microsoft::WRL::ComPtr<ID3D11ShaderResourceView> m_sceneSRV;

        Microsoft::WRL::ComPtr<ID3D11Buffer> m_cubeVB;
        Microsoft::WRL::ComPtr<ID3D11Buffer> m_cubeIB;
        Microsoft::WRL::ComPtr<ID3D11Buffer> m_sceneCB;
        Microsoft::WRL::ComPtr<ID3D11VertexShader> m_sceneVS;
        Microsoft::WRL::ComPtr<ID3D11PixelShader> m_scenePS;
        Microsoft::WRL::ComPtr<ID3D11InputLayout> m_sceneLayout;

        Microsoft::WRL::ComPtr<ID3D11Buffer> m_uiVB;
        Microsoft::WRL::ComPtr<ID3D11VertexShader> m_uiVS;
        Microsoft::WRL::ComPtr<ID3D11PixelShader> m_uiPS;
        Microsoft::WRL::ComPtr<ID3D11InputLayout> m_uiLayout;
        Microsoft::WRL::ComPtr<ID3D11BlendState> m_alphaBlend;
        Microsoft::WRL::ComPtr<ID3D11DepthStencilState> m_uiDepthState;
        std::vector<UIVertex> m_uiVertices;

        Microsoft::WRL::ComPtr<ID3D11VertexShader> m_postVS;
        Microsoft::WRL::ComPtr<ID3D11PixelShader> m_postPS;
        Microsoft::WRL::ComPtr<ID3D11Buffer> m_postCB;
        Microsoft::WRL::ComPtr<ID3D11SamplerState> m_sampler;
        PostCB m_postData {0.0f, 1.0f, 1.0f, 0.0f};
    };
}
