#include "../HPP/Direct3DRenderer.hpp"
#include "../../../Game/Gameplay/HPP/TronGame.hpp"
#include "../../../Engine/UI/HPP/Text.hpp"

#undef DrawText

#include <d2d1.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <dwrite.h>
#include <wrl/client.h>

#include <algorithm>
#include <cmath>
#include <cstring>
#include <string>

#pragma comment(lib, "d2d1.lib")
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dwrite.lib")

using namespace DirectX;
using Microsoft::WRL::ComPtr;
using Tron::ScreenHeight;
using Tron::ScreenWidth;
using Tron::UIHeight;
using Tron::UIWidth;

namespace
{
    struct Constants
    {
        XMMATRIX worldViewProjection;
        XMFLOAT4 color;
    };

    struct PostProcessConstants
    {
        float brightness {0.02F};
        float contrast {1.08F};
        float saturation {1.15F};
        float padding {0.0F};
    };

    ComPtr<ID3D11Device> device;
    ComPtr<ID3D11DeviceContext> context;
    ComPtr<IDXGISwapChain> swapChain;
    ComPtr<ID3D11RenderTargetView> renderTarget;
    ComPtr<ID3D11RenderTargetView> sceneRenderTarget;
    ComPtr<ID3D11ShaderResourceView> sceneShaderResource;
    ComPtr<ID3D11DepthStencilView> depthView;
    ComPtr<ID3D11VertexShader> vertexShader;
    ComPtr<ID3D11PixelShader> pixelShader;
    ComPtr<ID3D11VertexShader> postProcessVertexShader;
    ComPtr<ID3D11PixelShader> postProcessPixelShader;
    ComPtr<ID3D11InputLayout> inputLayout;
    ComPtr<ID3D11Buffer> vertexBuffer;
    ComPtr<ID3D11Buffer> indexBuffer;
    ComPtr<ID3D11Buffer> constantBuffer;
    ComPtr<ID3D11Buffer> postProcessConstantBuffer;
    ComPtr<ID3D11SamplerState> sceneSampler;
    ComPtr<ID2D1Factory> direct2DFactory;
    ComPtr<IDWriteFactory> writeFactory;
    ComPtr<ID2D1RenderTarget> uiRenderTarget;
    ComPtr<ID2D1SolidColorBrush> uiBrush;

    class Direct2DUIRenderer final : public Tron::IUIRenderer
    {
    public:
        Direct2DUIRenderer(
            ID2D1RenderTarget* renderTarget,
            IDWriteFactory* textFactory,
            ID2D1SolidColorBrush* brush
        )
            : m_renderTarget(renderTarget),
              m_textFactory(textFactory),
              m_brush(brush)
        {
        }

        void Begin()
        {
            m_renderTarget->BeginDraw();
        }

        void End()
        {
            m_renderTarget->EndDraw();
        }

        void DrawRectangle(
            const Tron::UIVector2 position,
            const Tron::UIVector2 size,
            const Tron::UIColor color
        ) override
        {
            const D2D1_RECT_F rectangle {
                ScaleX(position.x),
                ScaleY(position.y),
                ScaleX(position.x + size.x),
                ScaleY(position.y + size.y)
            };
            m_brush->SetColor(ToColor(color));
            m_renderTarget->FillRectangle(rectangle, m_brush);
        }

        void DrawText(
            const std::string& text,
            const Tron::UIVector2 position,
            const float scale,
            const Tron::UIColor color
        ) override
        {
            ComPtr<IDWriteTextFormat> format;
            if (FAILED(m_textFactory->CreateTextFormat(
                L"Segoe UI",
                nullptr,
                DWRITE_FONT_WEIGHT_BOLD,
                DWRITE_FONT_STYLE_NORMAL,
                DWRITE_FONT_STRETCH_NORMAL,
                std::max(10.0F, 24.0F * scale * ScreenHeight / UIHeight),
                L"fr-FR",
                format.GetAddressOf()
            )))
                return;

            const std::wstring wideText(text.begin(), text.end());
            const D2D1_RECT_F layout {
                ScaleX(position.x),
                ScaleY(position.y),
                static_cast<float>(ScreenWidth),
                static_cast<float>(ScreenHeight)
            };
            m_brush->SetColor(ToColor(color));
            m_renderTarget->DrawText(
                wideText.c_str(),
                static_cast<UINT32>(wideText.size()),
                format.Get(),
                layout,
                m_brush
            );
        }

    private:
        static float ScaleX(const float value)
        {
            return value * ScreenWidth / UIWidth;
        }

        static float ScaleY(const float value)
        {
            return value * ScreenHeight / UIHeight;
        }

        static D2D1_COLOR_F ToColor(const Tron::UIColor color)
        {
            return {
                std::clamp(color.r, 0.0F, 1.0F),
                std::clamp(color.g, 0.0F, 1.0F),
                std::clamp(color.b, 0.0F, 1.0F),
                std::clamp(color.a, 0.0F, 1.0F)
            };
        }

        ID2D1RenderTarget* m_renderTarget;
        IDWriteFactory* m_textFactory;
        ID2D1SolidColorBrush* m_brush;
    };

    bool InitializeDirect3D(HWND window)
    {
        DXGI_SWAP_CHAIN_DESC swapDescription = {};
        swapDescription.BufferDesc = {
            ScreenWidth,
            ScreenHeight,
            {0, 0},
            DXGI_FORMAT_B8G8R8A8_UNORM
        };
        swapDescription.SampleDesc.Count = 1;
        swapDescription.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        swapDescription.BufferCount = 1;
        swapDescription.OutputWindow = window;
        swapDescription.Windowed = TRUE;

        if (FAILED(D3D11CreateDeviceAndSwapChain(
            nullptr,
            D3D_DRIVER_TYPE_HARDWARE,
            nullptr,
            D3D11_CREATE_DEVICE_BGRA_SUPPORT,
            nullptr,
            0,
            D3D11_SDK_VERSION,
            &swapDescription,
            swapChain.GetAddressOf(),
            device.GetAddressOf(),
            nullptr,
            context.GetAddressOf()
        )))
            return false;

        ComPtr<ID3D11Texture2D> backBuffer;
        if (FAILED(swapChain->GetBuffer(
            0,
            __uuidof(ID3D11Texture2D),
            reinterpret_cast<void**>(backBuffer.GetAddressOf())
        )) ||
            FAILED(device->CreateRenderTargetView(
                backBuffer.Get(),
                nullptr,
                renderTarget.GetAddressOf()
            )))
            return false;

        ComPtr<IDXGISurface> backBufferSurface;
        D2D1_RENDER_TARGET_PROPERTIES uiProperties = {};
        uiProperties.pixelFormat.format = DXGI_FORMAT_B8G8R8A8_UNORM;
        uiProperties.pixelFormat.alphaMode = D2D1_ALPHA_MODE_IGNORE;

        if (FAILED(backBuffer.As(&backBufferSurface)) ||
            FAILED(D2D1CreateFactory(
                D2D1_FACTORY_TYPE_SINGLE_THREADED,
                direct2DFactory.GetAddressOf()
            )) ||
            FAILED(DWriteCreateFactory(
                DWRITE_FACTORY_TYPE_SHARED,
                __uuidof(IDWriteFactory),
                reinterpret_cast<IUnknown**>(writeFactory.GetAddressOf())
            )) ||
            FAILED(direct2DFactory->CreateDxgiSurfaceRenderTarget(
                backBufferSurface.Get(),
                &uiProperties,
                uiRenderTarget.GetAddressOf()
            )))
            return false;

        const D2D1_COLOR_F white = {1.0F, 1.0F, 1.0F, 1.0F};
        if (FAILED(uiRenderTarget->CreateSolidColorBrush(
            white,
            uiBrush.GetAddressOf()
        )))
            return false;

        D3D11_TEXTURE2D_DESC sceneDescription = {};
        sceneDescription.Width = ScreenWidth;
        sceneDescription.Height = ScreenHeight;
        sceneDescription.MipLevels = 1;
        sceneDescription.ArraySize = 1;
        sceneDescription.Format = DXGI_FORMAT_B8G8R8A8_UNORM;
        sceneDescription.SampleDesc.Count = 1;
        sceneDescription.BindFlags =
            D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;

        ComPtr<ID3D11Texture2D> sceneTexture;
        if (FAILED(device->CreateTexture2D(
            &sceneDescription,
            nullptr,
            sceneTexture.GetAddressOf()
        )) ||
            FAILED(device->CreateRenderTargetView(
                sceneTexture.Get(),
                nullptr,
                sceneRenderTarget.GetAddressOf()
            )) ||
            FAILED(device->CreateShaderResourceView(
                sceneTexture.Get(),
                nullptr,
                sceneShaderResource.GetAddressOf()
            )))
            return false;

        D3D11_TEXTURE2D_DESC depthDescription = {};
        depthDescription.Width = ScreenWidth;
        depthDescription.Height = ScreenHeight;
        depthDescription.MipLevels = 1;
        depthDescription.ArraySize = 1;
        depthDescription.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
        depthDescription.SampleDesc.Count = 1;
        depthDescription.BindFlags = D3D11_BIND_DEPTH_STENCIL;

        ComPtr<ID3D11Texture2D> depthBuffer;
        if (FAILED(device->CreateTexture2D(
            &depthDescription,
            nullptr,
            depthBuffer.GetAddressOf()
        )) ||
            FAILED(device->CreateDepthStencilView(
                depthBuffer.Get(),
                nullptr,
                depthView.GetAddressOf()
            )))
            return false;

        const char* vertexCode = R"(
        cbuffer Constants : register(b0)
        {
            matrix worldViewProjection;
            float4 objectColor;
        };

        float4 main(float3 position : POSITION) : SV_POSITION
        {
            return mul(float4(position, 1.0), worldViewProjection);
        }
    )";

        const char* pixelCode = R"(
        cbuffer Constants : register(b0)
        {
            matrix worldViewProjection;
            float4 objectColor;
        };

        float4 main() : SV_TARGET
        {
            return objectColor;
        }
    )";

        const char* postProcessVertexCode = R"(
        struct VertexOutput
        {
            float4 Position : SV_POSITION;
            float2 TexCoord : TEXCOORD0;
        };

        VertexOutput main(uint vertexId : SV_VertexID)
        {
            float2 textureCoordinate = float2(
                (vertexId << 1) & 2,
                vertexId & 2
            );

            VertexOutput output;
            output.Position = float4(
                textureCoordinate * float2(2.0, -2.0) + float2(-1.0, 1.0),
                0.0,
                1.0
            );
            output.TexCoord = textureCoordinate;
            return output;
        }
    )";

        ComPtr<ID3DBlob> vertexBlob;
        ComPtr<ID3DBlob> pixelBlob;
        ComPtr<ID3DBlob> postProcessVertexBlob;
        ComPtr<ID3DBlob> postProcessPixelBlob;
        if (FAILED(D3DCompile(
            vertexCode,
            std::strlen(vertexCode),
            nullptr, nullptr, nullptr,
            "main", "vs_5_0", 0, 0,
            vertexBlob.GetAddressOf(),
            nullptr
        )) ||
            FAILED(D3DCompile(
                pixelCode,
                std::strlen(pixelCode),
                nullptr, nullptr, nullptr,
                "main", "ps_5_0", 0, 0,
                pixelBlob.GetAddressOf(),
                nullptr
            )) ||
            FAILED(D3DCompile(
                postProcessVertexCode,
                std::strlen(postProcessVertexCode),
                nullptr, nullptr, nullptr,
                "main", "vs_5_0", 0, 0,
                postProcessVertexBlob.GetAddressOf(),
                nullptr
            )) ||
            FAILED(D3DCompileFromFile(
                L"Shaders/PostProcess.hlsl",
                nullptr,
                D3D_COMPILE_STANDARD_FILE_INCLUDE,
                "PSMain", "ps_5_0", 0, 0,
                postProcessPixelBlob.GetAddressOf(),
                nullptr
            )))
            return false;

        if (FAILED(device->CreateVertexShader(
            vertexBlob->GetBufferPointer(),
            vertexBlob->GetBufferSize(),
            nullptr,
            vertexShader.GetAddressOf()
        )) ||
            FAILED(device->CreatePixelShader(
                pixelBlob->GetBufferPointer(),
                pixelBlob->GetBufferSize(),
                nullptr,
                pixelShader.GetAddressOf()
            )) ||
            FAILED(device->CreateVertexShader(
                postProcessVertexBlob->GetBufferPointer(),
                postProcessVertexBlob->GetBufferSize(),
                nullptr,
                postProcessVertexShader.GetAddressOf()
            )) ||
            FAILED(device->CreatePixelShader(
                postProcessPixelBlob->GetBufferPointer(),
                postProcessPixelBlob->GetBufferSize(),
                nullptr,
                postProcessPixelShader.GetAddressOf()
            )))
            return false;

        D3D11_INPUT_ELEMENT_DESC input = {
            "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT,
            0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0
        };
        if (FAILED(device->CreateInputLayout(
            &input,
            1,
            vertexBlob->GetBufferPointer(),
            vertexBlob->GetBufferSize(),
            inputLayout.GetAddressOf()
        )))
            return false;

        const XMFLOAT3 vertices[] = {
            {-1, -1, -1}, {-1,  1, -1}, { 1,  1, -1}, { 1, -1, -1},
            {-1, -1,  1}, {-1,  1,  1}, { 1,  1,  1}, { 1, -1,  1}
        };
        const unsigned int indices[] = {
            0, 1, 2, 0, 2, 3, 4, 6, 5, 4, 7, 6,
            4, 5, 1, 4, 1, 0, 3, 2, 6, 3, 6, 7,
            1, 5, 6, 1, 6, 2, 4, 0, 3, 4, 3, 7
        };

        D3D11_BUFFER_DESC bufferDescription = {};
        D3D11_SUBRESOURCE_DATA data = {};

        bufferDescription.ByteWidth = sizeof(vertices);
        bufferDescription.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        data.pSysMem = vertices;
        if (FAILED(device->CreateBuffer(
            &bufferDescription,
            &data,
            vertexBuffer.GetAddressOf()
        )))
            return false;

        bufferDescription.ByteWidth = sizeof(indices);
        bufferDescription.BindFlags = D3D11_BIND_INDEX_BUFFER;
        data.pSysMem = indices;
        if (FAILED(device->CreateBuffer(
            &bufferDescription,
            &data,
            indexBuffer.GetAddressOf()
        )))
            return false;

        bufferDescription.ByteWidth = sizeof(Constants);
        bufferDescription.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        if (FAILED(device->CreateBuffer(
            &bufferDescription,
            nullptr,
            constantBuffer.GetAddressOf()
        )))
            return false;

        bufferDescription.ByteWidth = sizeof(PostProcessConstants);
        if (FAILED(device->CreateBuffer(
            &bufferDescription,
            nullptr,
            postProcessConstantBuffer.GetAddressOf()
        )))
            return false;

        D3D11_SAMPLER_DESC samplerDescription = {};
        samplerDescription.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        samplerDescription.AddressU = D3D11_TEXTURE_ADDRESS_CLAMP;
        samplerDescription.AddressV = D3D11_TEXTURE_ADDRESS_CLAMP;
        samplerDescription.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
        samplerDescription.MaxLOD = D3D11_FLOAT32_MAX;
        if (FAILED(device->CreateSamplerState(
            &samplerDescription,
            sceneSampler.GetAddressOf()
        )))
            return false;

        D3D11_VIEWPORT viewport = {
            0.0F, 0.0F,
            static_cast<float>(ScreenWidth),
            static_cast<float>(ScreenHeight),
            0.0F, 1.0F
        };
        context->RSSetViewports(1, &viewport);
        return true;
    }

    void DrawCube(
        const XMMATRIX world,
        const XMMATRIX view,
        const XMMATRIX projection,
        const XMFLOAT4 color
    )
    {
        const Constants constants = {
            XMMatrixTranspose(world * view * projection),
            color
        };
        context->UpdateSubresource(
            constantBuffer.Get(), 0, nullptr, &constants, 0, 0
        );
        context->DrawIndexed(36, 0, 0);
    }
}

namespace Tron
{
    void Direct3DRenderer::Render(const TronGame& game)
    {
        const auto& level = game.GetLevel();
        const auto& enemies = game.GetEnemies();
        const LevelPoint camera = game.GetCameraPosition();
        const XMFLOAT3 cameraPosition {camera.x, camera.y, camera.z};

        ID3D11RenderTargetView* target = sceneRenderTarget.Get();
        context->OMSetRenderTargets(1, &target, depthView.Get());

        const float background[] = {0.0F, 0.01F, 0.03F, 1.0F};
        context->ClearRenderTargetView(sceneRenderTarget.Get(), background);
        context->ClearDepthStencilView(
            depthView.Get(), D3D11_CLEAR_DEPTH, 1.0F, 0
        );

        const UINT stride = sizeof(XMFLOAT3);
        const UINT offset = 0;
        context->IASetInputLayout(inputLayout.Get());
        context->IASetVertexBuffers(
            0, 1, vertexBuffer.GetAddressOf(), &stride, &offset
        );
        context->IASetIndexBuffer(indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);
        context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        context->VSSetShader(vertexShader.Get(), nullptr, 0);
        context->PSSetShader(pixelShader.Get(), nullptr, 0);
        context->VSSetConstantBuffers(0, 1, constantBuffer.GetAddressOf());
        context->PSSetConstantBuffers(0, 1, constantBuffer.GetAddressOf());

        const XMVECTOR position = XMLoadFloat3(&cameraPosition);
        const XMVECTOR direction = XMVectorSet(
            std::sinf(game.GetCameraYaw()) * std::cosf(game.GetCameraPitch()),
            std::sinf(game.GetCameraPitch()),
            std::cosf(game.GetCameraYaw()) * std::cosf(game.GetCameraPitch()),
            0
        );
        const XMMATRIX view = XMMatrixLookToLH(
            position, direction, XMVectorSet(0, 1, 0, 0)
        );
        const XMMATRIX projection = XMMatrixPerspectiveFovLH(
            XM_PIDIV4,
            static_cast<float>(ScreenWidth) / ScreenHeight,
            0.1F,
            100.0F
        );

        for (const LevelObstacle& obstacle : level.GetObstacles())
        {
            const XMMATRIX world = XMMatrixScaling(
                obstacle.size.x * 0.2F,
                obstacle.size.y * 0.2F,
                obstacle.size.z * 0.2F
            ) * XMMatrixTranslation(
                obstacle.position.x,
                obstacle.position.y,
                obstacle.position.z
            );
            DrawCube(world, view, projection, {0.0F, 0.8F, 1.0F, 1.0F});
        }

        for (const Enemy& enemy : enemies)
        {
            const XMMATRIX world = XMMatrixScaling(0.5F, 0.5F, 0.5F) *
                XMMatrixTranslation(
                    enemy.position.x,
                    enemy.position.y,
                    enemy.position.z
                );
            DrawCube(world, view, projection, {1.0F, 0.15F, 0.3F, 1.0F});
        }

        ID3D11RenderTargetView* backTarget = renderTarget.Get();
        context->OMSetRenderTargets(1, &backTarget, nullptr);
        context->ClearRenderTargetView(renderTarget.Get(), background);
        context->IASetInputLayout(nullptr);
        context->IASetIndexBuffer(nullptr, DXGI_FORMAT_UNKNOWN, 0);
        context->VSSetShader(postProcessVertexShader.Get(), nullptr, 0);
        context->PSSetShader(postProcessPixelShader.Get(), nullptr, 0);

        const PostProcessConstants postProcess;
        context->UpdateSubresource(
            postProcessConstantBuffer.Get(),
            0,
            nullptr,
            &postProcess,
            0,
            0
        );
        context->PSSetConstantBuffers(
            0,
            1,
            postProcessConstantBuffer.GetAddressOf()
        );
        context->PSSetShaderResources(
            0,
            1,
            sceneShaderResource.GetAddressOf()
        );
        context->PSSetSamplers(0, 1, sceneSampler.GetAddressOf());
        context->Draw(3, 0);

        ID3D11ShaderResourceView* nullResource = nullptr;
        context->PSSetShaderResources(0, 1, &nullResource);

        context->OMSetRenderTargets(0, nullptr, nullptr);

        Direct2DUIRenderer uiRenderer(
            uiRenderTarget.Get(),
            writeFactory.Get(),
            uiBrush.Get()
        );
        uiRenderer.Begin();
        game.RenderUI(uiRenderer);
        uiRenderer.End();

        swapChain->Present(1, 0);
    }

    bool Direct3DRenderer::Initialize(const HWND window)
    {
        return InitializeDirect3D(window);
    }
}
