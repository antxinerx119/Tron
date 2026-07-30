#include "Renderer/Renderer.hpp"
#include <d3dcompiler.h>
#include <array>
#include <unordered_map>
#include <algorithm>
#include <cctype>
#include <cstring>

using Microsoft::WRL::ComPtr;

namespace Tron
{
    bool Renderer::Initialize(HWND hwnd, int width, int height, const std::wstring& shaderDirectory)
    {
        m_width = width;
        m_height = height;
        m_shaderDirectory = shaderDirectory;
        return CreateDevice(hwnd) && CreateTargets() && CreateScenePipeline()
            && CreateUIPipeline() && CreatePostPipeline();
    }

    bool Renderer::CreateDevice(HWND hwnd)
    {
        DXGI_SWAP_CHAIN_DESC sd {};
        sd.BufferCount = 1;
        sd.BufferDesc.Width = m_width;
        sd.BufferDesc.Height = m_height;
        sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        sd.OutputWindow = hwnd;
        sd.SampleDesc.Count = 1;
        sd.Windowed = TRUE;
        sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

        UINT flags = 0;
#ifdef _DEBUG
        flags |= D3D11_CREATE_DEVICE_DEBUG;
#endif
        D3D_FEATURE_LEVEL level {};
        return SUCCEEDED(D3D11CreateDeviceAndSwapChain(
            nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags,
            nullptr, 0, D3D11_SDK_VERSION, &sd,
            m_swapChain.GetAddressOf(), m_device.GetAddressOf(),
            &level, m_context.GetAddressOf()
        ));
    }

    bool Renderer::CreateTargets()
    {
        ComPtr<ID3D11Texture2D> backBuffer;
        if (FAILED(m_swapChain->GetBuffer(0, IID_PPV_ARGS(backBuffer.GetAddressOf())))) return false;
        if (FAILED(m_device->CreateRenderTargetView(backBuffer.Get(), nullptr, m_backBufferRTV.GetAddressOf()))) return false;

        D3D11_TEXTURE2D_DESC depth {};
        depth.Width = m_width; depth.Height = m_height; depth.MipLevels = 1; depth.ArraySize = 1;
        depth.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
        depth.SampleDesc.Count = 1;
        depth.BindFlags = D3D11_BIND_DEPTH_STENCIL;
        if (FAILED(m_device->CreateTexture2D(&depth, nullptr, m_depthTexture.GetAddressOf()))) return false;
        if (FAILED(m_device->CreateDepthStencilView(m_depthTexture.Get(), nullptr, m_depthView.GetAddressOf()))) return false;

        D3D11_TEXTURE2D_DESC scene {};
        scene.Width = m_width; scene.Height = m_height; scene.MipLevels = 1; scene.ArraySize = 1;
        scene.Format = DXGI_FORMAT_R8G8B8A8_UNORM; scene.SampleDesc.Count = 1;
        scene.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        if (FAILED(m_device->CreateTexture2D(&scene, nullptr, m_sceneTexture.GetAddressOf()))) return false;
        if (FAILED(m_device->CreateRenderTargetView(m_sceneTexture.Get(), nullptr, m_sceneRTV.GetAddressOf()))) return false;
        if (FAILED(m_device->CreateShaderResourceView(m_sceneTexture.Get(), nullptr, m_sceneSRV.GetAddressOf()))) return false;
        return true;
    }

    bool Renderer::CompileShader(const std::wstring& path, const char* entry, const char* profile, ID3DBlob** blob)
    {
        ComPtr<ID3DBlob> errors;
        UINT flags = D3DCOMPILE_ENABLE_STRICTNESS;
#ifdef _DEBUG
        flags |= D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif
        const HRESULT hr = D3DCompileFromFile(path.c_str(), nullptr, D3D_COMPILE_STANDARD_FILE_INCLUDE,
            entry, profile, flags, 0, blob, errors.GetAddressOf());
        if (FAILED(hr) && errors)
            OutputDebugStringA(static_cast<const char*>(errors->GetBufferPointer()));
        return SUCCEEDED(hr);
    }

    bool Renderer::CreateScenePipeline()
    {
        const std::array<Vertex, 8> vertices = {{
            {{-1,-1,-1},{0,1,1,1}}, {{-1, 1,-1},{0,1,1,1}},
            {{ 1, 1,-1},{0,1,1,1}}, {{ 1,-1,-1},{0,1,1,1}},
            {{-1,-1, 1},{0,1,1,1}}, {{-1, 1, 1},{0,1,1,1}},
            {{ 1, 1, 1},{0,1,1,1}}, {{ 1,-1, 1},{0,1,1,1}}
        }};
        const std::array<std::uint16_t, 36> indices = {{
            0,1,2,0,2,3, 4,6,5,4,7,6, 4,5,1,4,1,0,
            3,2,6,3,6,7, 1,5,6,1,6,2, 4,0,3,4,3,7
        }};

        D3D11_BUFFER_DESC bd {};
        bd.Usage = D3D11_USAGE_IMMUTABLE; bd.ByteWidth = UINT(sizeof(vertices));
        bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        D3D11_SUBRESOURCE_DATA init {vertices.data()};
        if (FAILED(m_device->CreateBuffer(&bd, &init, m_cubeVB.GetAddressOf()))) return false;

        bd.ByteWidth = UINT(sizeof(indices)); bd.BindFlags = D3D11_BIND_INDEX_BUFFER;
        init.pSysMem = indices.data();
        if (FAILED(m_device->CreateBuffer(&bd, &init, m_cubeIB.GetAddressOf()))) return false;

        bd = {}; bd.Usage = D3D11_USAGE_DEFAULT; bd.ByteWidth = sizeof(SceneCB); bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        if (FAILED(m_device->CreateBuffer(&bd, nullptr, m_sceneCB.GetAddressOf()))) return false;

        ComPtr<ID3DBlob> vsBlob, psBlob;
        if (!CompileShader(m_shaderDirectory + L"/Basic.hlsl", "VSMain", "vs_5_0", vsBlob.GetAddressOf())) return false;
        if (!CompileShader(m_shaderDirectory + L"/Basic.hlsl", "PSMain", "ps_5_0", psBlob.GetAddressOf())) return false;
        if (FAILED(m_device->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, m_sceneVS.GetAddressOf()))) return false;
        if (FAILED(m_device->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, m_scenePS.GetAddressOf()))) return false;

        const D3D11_INPUT_ELEMENT_DESC layout[] = {
            {"POSITION",0,DXGI_FORMAT_R32G32B32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"COLOR",0,DXGI_FORMAT_R32G32B32A32_FLOAT,0,12,D3D11_INPUT_PER_VERTEX_DATA,0}
        };
        return SUCCEEDED(m_device->CreateInputLayout(layout, 2, vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), m_sceneLayout.GetAddressOf()));
    }

    bool Renderer::CreateUIPipeline()
    {
        D3D11_BUFFER_DESC bd {};
        bd.Usage = D3D11_USAGE_DYNAMIC;
        bd.ByteWidth = sizeof(UIVertex) * 65536;
        bd.BindFlags = D3D11_BIND_VERTEX_BUFFER;
        bd.CPUAccessFlags = D3D11_CPU_ACCESS_WRITE;
        if (FAILED(m_device->CreateBuffer(&bd, nullptr, m_uiVB.GetAddressOf()))) return false;

        ComPtr<ID3DBlob> vsBlob, psBlob;
        if (!CompileShader(m_shaderDirectory + L"/UI.hlsl", "VSMain", "vs_5_0", vsBlob.GetAddressOf())) return false;
        if (!CompileShader(m_shaderDirectory + L"/UI.hlsl", "PSMain", "ps_5_0", psBlob.GetAddressOf())) return false;
        if (FAILED(m_device->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, m_uiVS.GetAddressOf()))) return false;
        if (FAILED(m_device->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, m_uiPS.GetAddressOf()))) return false;

        const D3D11_INPUT_ELEMENT_DESC layout[] = {
            {"POSITION",0,DXGI_FORMAT_R32G32_FLOAT,0,0,D3D11_INPUT_PER_VERTEX_DATA,0},
            {"COLOR",0,DXGI_FORMAT_R32G32B32A32_FLOAT,0,8,D3D11_INPUT_PER_VERTEX_DATA,0}
        };
        if (FAILED(m_device->CreateInputLayout(layout, 2, vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), m_uiLayout.GetAddressOf()))) return false;

        D3D11_BLEND_DESC blend {};
        blend.RenderTarget[0].BlendEnable = TRUE;
        blend.RenderTarget[0].SrcBlend = D3D11_BLEND_SRC_ALPHA;
        blend.RenderTarget[0].DestBlend = D3D11_BLEND_INV_SRC_ALPHA;
        blend.RenderTarget[0].BlendOp = D3D11_BLEND_OP_ADD;
        blend.RenderTarget[0].SrcBlendAlpha = D3D11_BLEND_ONE;
        blend.RenderTarget[0].DestBlendAlpha = D3D11_BLEND_ZERO;
        blend.RenderTarget[0].BlendOpAlpha = D3D11_BLEND_OP_ADD;
        blend.RenderTarget[0].RenderTargetWriteMask = D3D11_COLOR_WRITE_ENABLE_ALL;
        if (FAILED(
    m_device->CreateBlendState(
        &blend,
        m_alphaBlend.GetAddressOf()
    )
))
{
    return false;
}

D3D11_DEPTH_STENCIL_DESC depthDesc {};
depthDesc.DepthEnable = FALSE;
depthDesc.DepthWriteMask = D3D11_DEPTH_WRITE_MASK_ZERO;
depthDesc.DepthFunc = D3D11_COMPARISON_ALWAYS;
depthDesc.StencilEnable = FALSE;

if (FAILED(
    m_device->CreateDepthStencilState(
        &depthDesc,
        m_uiDepthState.GetAddressOf()
    )
))
{
    return false;
}

return true;
    }

    bool Renderer::CreatePostPipeline()
    {
        ComPtr<ID3DBlob> vsBlob, psBlob;
        if (!CompileShader(m_shaderDirectory + L"/PostProcess.hlsl", "VSMain", "vs_5_0", vsBlob.GetAddressOf())) return false;
        if (!CompileShader(m_shaderDirectory + L"/PostProcess.hlsl", "PSMain", "ps_5_0", psBlob.GetAddressOf())) return false;
        if (FAILED(m_device->CreateVertexShader(vsBlob->GetBufferPointer(), vsBlob->GetBufferSize(), nullptr, m_postVS.GetAddressOf()))) return false;
        if (FAILED(m_device->CreatePixelShader(psBlob->GetBufferPointer(), psBlob->GetBufferSize(), nullptr, m_postPS.GetAddressOf()))) return false;

        D3D11_BUFFER_DESC bd {};
        bd.Usage = D3D11_USAGE_DEFAULT; bd.ByteWidth = sizeof(PostCB); bd.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        if (FAILED(m_device->CreateBuffer(&bd, nullptr, m_postCB.GetAddressOf()))) return false;

        D3D11_SAMPLER_DESC sd {};
        sd.Filter = D3D11_FILTER_MIN_MAG_MIP_LINEAR;
        sd.AddressU = sd.AddressV = sd.AddressW = D3D11_TEXTURE_ADDRESS_CLAMP;
        return SUCCEEDED(m_device->CreateSamplerState(&sd, m_sampler.GetAddressOf()));
    }

    void Renderer::BeginFrame(const Vec4& clearColor)
    {
        const float color[4] = {clearColor.x, clearColor.y, clearColor.z, clearColor.w};
        ID3D11RenderTargetView* rt = m_sceneRTV.Get();
        m_context->OMSetRenderTargets(1, &rt, m_depthView.Get());
        m_context->ClearRenderTargetView(m_sceneRTV.Get(), color);
        m_context->ClearDepthStencilView(m_depthView.Get(), D3D11_CLEAR_DEPTH | D3D11_CLEAR_STENCIL, 1.0f, 0);
        D3D11_VIEWPORT vp {0,0,float(m_width),float(m_height),0,1};
        m_context->RSSetViewports(1, &vp);
        m_uiVertices.clear();
    }

    void Renderer::DrawCube(const RenderItem& item, const Camera& camera)
    {
        using namespace DirectX;
        const XMMATRIX world = XMMatrixScaling(item.scale.x,item.scale.y,item.scale.z) *
                               XMMatrixTranslation(item.position.x,item.position.y,item.position.z);
        const XMVECTOR eye = XMLoadFloat3(&camera.position);
        const XMVECTOR forward = XMVector3TransformNormal(XMVectorSet(0,0,1,0),
            XMMatrixRotationRollPitchYaw(camera.pitch,camera.yaw,0));
        const XMMATRIX view = XMMatrixLookToLH(eye, forward, XMVectorSet(0,1,0,0));
        const XMMATRIX proj = XMMatrixPerspectiveFovLH(camera.fov, float(m_width)/float(m_height), camera.nearPlane, camera.farPlane);
        SceneCB cb { XMMatrixTranspose(world * view * proj) };
        m_context->UpdateSubresource(m_sceneCB.Get(), 0, nullptr, &cb, 0, 0);

        UINT stride = sizeof(Vertex), offset = 0;
        m_context->IASetInputLayout(m_sceneLayout.Get());
        m_context->IASetVertexBuffers(0,1,m_cubeVB.GetAddressOf(),&stride,&offset);
        m_context->IASetIndexBuffer(m_cubeIB.Get(),DXGI_FORMAT_R16_UINT,0);
        m_context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        m_context->VSSetShader(m_sceneVS.Get(),nullptr,0);
        m_context->VSSetConstantBuffers(0,1,m_sceneCB.GetAddressOf());
        m_context->PSSetShader(m_scenePS.Get(),nullptr,0);
        m_context->DrawIndexed(36,0,0);
    }

    void Renderer::DrawRect(float x, float y, float w, float h, const Vec4& color)
    {
        const float l = x / float(m_width) * 2.0f - 1.0f;
        const float r = (x+w) / float(m_width) * 2.0f - 1.0f;
        const float t = 1.0f - y / float(m_height) * 2.0f;
        const float b = 1.0f - (y+h) / float(m_height) * 2.0f;
        const UIVertex v[6] = {
            {{l,t},color},{{r,t},color},{{r,b},color},
            {{l,t},color},{{r,b},color},{{l,b},color}
        };
        m_uiVertices.insert(m_uiVertices.end(), std::begin(v), std::end(v));
    }

    void Renderer::DrawText5x7(const std::string& text, float x, float y, float scale, const Vec4& color)
    {
        static const std::unordered_map<char, std::array<const char*,7>> font = {
            {'A',{"01110","10001","10001","11111","10001","10001","10001"}},
            {'C',{"01111","10000","10000","10000","10000","10000","01111"}},
            {'D',{"11110","10001","10001","10001","10001","10001","11110"}},
            {'E',{"11111","10000","10000","11110","10000","10000","11111"}},
            {'F',{"11111","10000","10000","11110","10000","10000","10000"}},
            {'G',{"01111","10000","10000","10111","10001","10001","01111"}},
            {'I',{"11111","00100","00100","00100","00100","00100","11111"}},
            {'J',{"00111","00010","00010","00010","10010","10010","01100"}},
            {'L',{"10000","10000","10000","10000","10000","10000","11111"}},
            {'M',{"10001","11011","10101","10101","10001","10001","10001"}},
            {'N',{"10001","11001","10101","10011","10001","10001","10001"}},
            {'O',{"01110","10001","10001","10001","10001","10001","01110"}},
            {'P',{"11110","10001","10001","11110","10000","10000","10000"}},
            {'Q',{"01110","10001","10001","10001","10101","10010","01101"}},
            {'R',{"11110","10001","10001","11110","10100","10010","10001"}},
            {'S',{"01111","10000","10000","01110","00001","00001","11110"}},
            {'T',{"11111","00100","00100","00100","00100","00100","00100"}},
            {'U',{"10001","10001","10001","10001","10001","10001","01110"}},
            {'V',{"10001","10001","10001","10001","10001","01010","00100"}},
            {'Y',{"10001","10001","01010","00100","00100","00100","00100"}},
            {'0',{"01110","10011","10101","10101","11001","10001","01110"}},
            {'1',{"00100","01100","00100","00100","00100","00100","01110"}},
            {'2',{"01110","10001","00001","00010","00100","01000","11111"}},
            {'3',{"11110","00001","00001","01110","00001","00001","11110"}},
            {'4',{"00010","00110","01010","10010","11111","00010","00010"}},
            {'5',{"11111","10000","10000","11110","00001","00001","11110"}},
            {'6',{"01110","10000","10000","11110","10001","10001","01110"}},
            {'7',{"11111","00001","00010","00100","01000","01000","01000"}},
            {'8',{"01110","10001","10001","01110","10001","10001","01110"}},
            {'9',{"01110","10001","10001","01111","00001","00001","01110"}},
            {'-',{"00000","00000","00000","11111","00000","00000","00000"}},
            {':',{"00000","00100","00100","00000","00100","00100","00000"}}
        };

        float cursor = x;
        for (char ch : text)
        {
            ch = static_cast<char>(toupper(static_cast<unsigned char>(ch)));
            if (ch == ' ') { cursor += 6.0f*scale; continue; }
            auto it = font.find(ch);
            if (it == font.end()) { cursor += 6.0f*scale; continue; }
            for (int row=0; row<7; ++row)
                for (int col=0; col<5; ++col)
                    if (it->second[row][col] == '1')
                        DrawRect(cursor + col*scale, y + row*scale, scale, scale, color);
            cursor += 6.0f * scale;
        }
    }

    void Renderer::SetPostProcess(float brightness, float contrast, float saturation)
    {
        m_postData = {brightness,contrast,saturation,0.0f};
    }

    void Renderer::FlushUI()
    {
        if (m_uiVertices.empty()) return;
        D3D11_MAPPED_SUBRESOURCE mapped {};
        if (SUCCEEDED(m_context->Map(m_uiVB.Get(),0,D3D11_MAP_WRITE_DISCARD,0,&mapped)))
        {
            memcpy(mapped.pData, m_uiVertices.data(), m_uiVertices.size()*sizeof(UIVertex));
            m_context->Unmap(m_uiVB.Get(),0);
            UINT stride=sizeof(UIVertex), offset=0;
            m_context->IASetInputLayout(m_uiLayout.Get());
            m_context->IASetVertexBuffers(0,1,m_uiVB.GetAddressOf(),&stride,&offset);
            m_context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
            m_context->VSSetShader(m_uiVS.Get(),nullptr,0);
            m_context->PSSetShader(m_uiPS.Get(),nullptr,0);
            const float blendFactor[4] = {0, 0, 0, 0};

m_context->OMSetBlendState(
    m_alphaBlend.Get(),
    blendFactor,
    0xFFFFFFFF
);

// L’interface doit toujours apparaître au-dessus de la scène.
m_context->OMSetDepthStencilState(
    m_uiDepthState.Get(),
    0
);

m_context->Draw(
    static_cast<UINT>(m_uiVertices.size()),
    0
);

// Restauration des états Direct3D.
m_context->OMSetDepthStencilState(
    nullptr,
    0
);

m_context->OMSetBlendState(
    nullptr,
    nullptr,
    0xFFFFFFFF
);
        }
    }

    void Renderer::DrawFullscreenPost()
    {
        ID3D11RenderTargetView* rt = m_backBufferRTV.Get();
        m_context->OMSetRenderTargets(1,&rt,nullptr);
        m_context->VSSetShader(m_postVS.Get(),nullptr,0);
        m_context->PSSetShader(m_postPS.Get(),nullptr,0);
        m_context->PSSetShaderResources(0,1,m_sceneSRV.GetAddressOf());
        m_context->PSSetSamplers(0,1,m_sampler.GetAddressOf());
        m_context->UpdateSubresource(m_postCB.Get(),0,nullptr,&m_postData,0,0);
        m_context->PSSetConstantBuffers(0,1,m_postCB.GetAddressOf());
        m_context->IASetInputLayout(nullptr);
        m_context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        m_context->Draw(3,0);
        ID3D11ShaderResourceView* nullSRV = nullptr;
        m_context->PSSetShaderResources(0,1,&nullSRV);
    }

    void Renderer::EndFrame()
    {
        FlushUI();
        DrawFullscreenPost();
        m_swapChain->Present(1,0);
    }
}
