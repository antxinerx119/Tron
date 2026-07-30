#include <windows.h>
#include <d3d11.h>
#include <d3dcompiler.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <cmath>
#include <cstring>

#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "user32.lib")

using namespace DirectX;
using Microsoft::WRL::ComPtr;

struct Constants
{
    XMMATRIX worldViewProjection;
};

ComPtr<ID3D11Device> device;
ComPtr<ID3D11DeviceContext> context;
ComPtr<IDXGISwapChain> swapChain;
ComPtr<ID3D11RenderTargetView> renderTarget;
ComPtr<ID3D11DepthStencilView> depthView;
ComPtr<ID3D11VertexShader> vertexShader;
ComPtr<ID3D11PixelShader> pixelShader;
ComPtr<ID3D11InputLayout> inputLayout;
ComPtr<ID3D11Buffer> vertexBuffer;
ComPtr<ID3D11Buffer> indexBuffer;
ComPtr<ID3D11Buffer> constantBuffer;

XMFLOAT3 cameraPosition = { 0.0f, 1.0f, -5.0f };
float cameraYaw = 0.0f;
float cameraPitch = 0.0f;
POINT previousMousePosition = {};
bool mouseInitialized = false;

LRESULT CALLBACK WindowProcedure(HWND window, UINT message, WPARAM wParam, LPARAM lParam)
{
    if (message == WM_DESTROY)
        PostQuitMessage(0);
    else if (message == WM_KEYDOWN && wParam == VK_ESCAPE)
        DestroyWindow(window);
    else
        return DefWindowProc(window, message, wParam, lParam);

    return 0;
}

bool InitializeDirect3D(HWND window)
{
    DXGI_SWAP_CHAIN_DESC swapDescription = {};
    swapDescription.BufferDesc = { 1280, 720, { 0, 0 }, DXGI_FORMAT_R8G8B8A8_UNORM };
    swapDescription.SampleDesc.Count = 1;
    swapDescription.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
    swapDescription.BufferCount = 1;
    swapDescription.OutputWindow = window;
    swapDescription.Windowed = TRUE;

    if (FAILED(D3D11CreateDeviceAndSwapChain(
        nullptr,
        D3D_DRIVER_TYPE_HARDWARE,
        nullptr,
        0,
        nullptr,
        0,
        D3D11_SDK_VERSION,
        &swapDescription,
        swapChain.GetAddressOf(),
        device.GetAddressOf(),
        nullptr,
        context.GetAddressOf())))
        return false;

    ComPtr<ID3D11Texture2D> backBuffer;
    if (FAILED(swapChain->GetBuffer(
        0,
        __uuidof(ID3D11Texture2D),
        reinterpret_cast<void**>(backBuffer.GetAddressOf()))) ||
        FAILED(device->CreateRenderTargetView(backBuffer.Get(), nullptr, renderTarget.GetAddressOf())))
        return false;

    D3D11_TEXTURE2D_DESC depthDescription = {};
    depthDescription.Width = 1280;
    depthDescription.Height = 720;
    depthDescription.MipLevels = 1;
    depthDescription.ArraySize = 1;
    depthDescription.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;
    depthDescription.SampleDesc.Count = 1;
    depthDescription.BindFlags = D3D11_BIND_DEPTH_STENCIL;

    ComPtr<ID3D11Texture2D> depthBuffer;
    if (FAILED(device->CreateTexture2D(&depthDescription, nullptr, depthBuffer.GetAddressOf())) ||
        FAILED(device->CreateDepthStencilView(depthBuffer.Get(), nullptr, depthView.GetAddressOf())))
        return false;

    const char* vertexCode = R"(
        cbuffer Constants : register(b0) { matrix worldViewProjection; };
        float4 main(float3 position : POSITION) : SV_POSITION
        {
            return mul(float4(position, 1.0), worldViewProjection);
        }
    )";

    const char* pixelCode = R"(
        float4 main() : SV_TARGET
        {
            return float4(0.0, 1.0, 0.8, 1.0);
        }
    )";

    ComPtr<ID3DBlob> vertexBlob;
    ComPtr<ID3DBlob> pixelBlob;

    if (FAILED(D3DCompile(
        vertexCode,
        std::strlen(vertexCode),
        nullptr,
        nullptr,
        nullptr,
        "main",
        "vs_5_0",
        0,
        0,
        vertexBlob.GetAddressOf(),
        nullptr)) ||
        FAILED(D3DCompile(
            pixelCode,
            std::strlen(pixelCode),
            nullptr,
            nullptr,
            nullptr,
            "main",
            "ps_5_0",
            0,
            0,
            pixelBlob.GetAddressOf(),
            nullptr)))
        return false;

    if (FAILED(device->CreateVertexShader(
        vertexBlob->GetBufferPointer(),
        vertexBlob->GetBufferSize(),
        nullptr,
        vertexShader.GetAddressOf())) ||
        FAILED(device->CreatePixelShader(
            pixelBlob->GetBufferPointer(),
            pixelBlob->GetBufferSize(),
            nullptr,
            pixelShader.GetAddressOf())))
        return false;

    D3D11_INPUT_ELEMENT_DESC input = {
        "POSITION", 0, DXGI_FORMAT_R32G32B32_FLOAT, 0, 0, D3D11_INPUT_PER_VERTEX_DATA, 0
    };

    if (FAILED(device->CreateInputLayout(
        &input,
        1,
        vertexBlob->GetBufferPointer(),
        vertexBlob->GetBufferSize(),
        inputLayout.GetAddressOf())))
        return false;

    const XMFLOAT3 vertices[] = {
        { -1, -1, -1 }, { -1,  1, -1 }, {  1,  1, -1 }, {  1, -1, -1 },
        { -1, -1,  1 }, { -1,  1,  1 }, {  1,  1,  1 }, {  1, -1,  1 }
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
    if (FAILED(device->CreateBuffer(&bufferDescription, &data, vertexBuffer.GetAddressOf())))
        return false;

    bufferDescription.ByteWidth = sizeof(indices);
    bufferDescription.BindFlags = D3D11_BIND_INDEX_BUFFER;
    data.pSysMem = indices;
    if (FAILED(device->CreateBuffer(&bufferDescription, &data, indexBuffer.GetAddressOf())))
        return false;

    bufferDescription.ByteWidth = sizeof(Constants);
    bufferDescription.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
    if (FAILED(device->CreateBuffer(&bufferDescription, nullptr, constantBuffer.GetAddressOf())))
        return false;

    context->OMSetRenderTargets(1, renderTarget.GetAddressOf(), depthView.Get());

    D3D11_VIEWPORT viewport = { 0, 0, 1280, 720, 0, 1 };
    context->RSSetViewports(1, &viewport);
    return true;
}

void UpdateCamera(float deltaTime)
{
    const float movement = 5.0f * deltaTime;
    const float rotation = 1.5f * deltaTime;

    if (GetAsyncKeyState(VK_LEFT) & 0x8000)
        cameraYaw -= rotation;
    if (GetAsyncKeyState(VK_RIGHT) & 0x8000)
        cameraYaw += rotation;

    if (GetAsyncKeyState(VK_RBUTTON) & 0x8000)
    {
        POINT mousePosition;
        GetCursorPos(&mousePosition);

        if (mouseInitialized)
        {
            cameraYaw += (mousePosition.x - previousMousePosition.x) * 0.003f;
            cameraPitch -= (mousePosition.y - previousMousePosition.y) * 0.003f;

            if (cameraPitch > 1.4f)
                cameraPitch = 1.4f;
            if (cameraPitch < -1.4f)
                cameraPitch = -1.4f;
        }

        previousMousePosition = mousePosition;
        mouseInitialized = true;
    }
    else
    {
        mouseInitialized = false;
    }

    XMVECTOR position = XMLoadFloat3(&cameraPosition);
    const XMVECTOR forward = XMVectorSet(std::sinf(cameraYaw), 0, std::cosf(cameraYaw), 0);
    const XMVECTOR right = XMVectorSet(std::cosf(cameraYaw), 0, -std::sinf(cameraYaw), 0);

    if (GetAsyncKeyState('Z') & 0x8000)
        position = XMVectorAdd(position, XMVectorScale(forward, movement));
    if (GetAsyncKeyState('S') & 0x8000)
        position = XMVectorSubtract(position, XMVectorScale(forward, movement));
    if (GetAsyncKeyState('D') & 0x8000)
        position = XMVectorAdd(position, XMVectorScale(right, movement));
    if (GetAsyncKeyState('Q') & 0x8000)
        position = XMVectorSubtract(position, XMVectorScale(right, movement));

    XMStoreFloat3(&cameraPosition, position);
}

void Render()
{
    const float background[] = { 0.0f, 0.01f, 0.03f, 1.0f };
    context->ClearRenderTargetView(renderTarget.Get(), background);
    context->ClearDepthStencilView(depthView.Get(), D3D11_CLEAR_DEPTH, 1.0f, 0);

    const UINT stride = sizeof(XMFLOAT3);
    const UINT offset = 0;
    context->IASetInputLayout(inputLayout.Get());
    context->IASetVertexBuffers(0, 1, vertexBuffer.GetAddressOf(), &stride, &offset);
    context->IASetIndexBuffer(indexBuffer.Get(), DXGI_FORMAT_R32_UINT, 0);
    context->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
    context->VSSetShader(vertexShader.Get(), nullptr, 0);
    context->PSSetShader(pixelShader.Get(), nullptr, 0);
    context->VSSetConstantBuffers(0, 1, constantBuffer.GetAddressOf());

    const XMVECTOR position = XMLoadFloat3(&cameraPosition);
    const XMVECTOR direction = XMVectorSet(
        std::sinf(cameraYaw) * std::cosf(cameraPitch),
        std::sinf(cameraPitch),
        std::cosf(cameraYaw) * std::cosf(cameraPitch),
        0
    );
    const XMMATRIX view = XMMatrixLookToLH(position, direction, XMVectorSet(0, 1, 0, 0));
    const XMMATRIX projection = XMMatrixPerspectiveFovLH(XM_PIDIV4, 1280.0f / 720.0f, 0.1f, 100.0f);
    const XMFLOAT3 cubePositions[] = { { -2.5f, 0, 4 }, { 0, 0, 6 }, { 2.5f, 0, 8 } };

    for (const XMFLOAT3& cube : cubePositions)
    {
        const XMMATRIX world = XMMatrixTranslation(cube.x, cube.y, cube.z);
        const Constants constants = { XMMatrixTranspose(world * view * projection) };
        context->UpdateSubresource(constantBuffer.Get(), 0, nullptr, &constants, 0, 0);
        context->DrawIndexed(36, 0, 0);
    }

    swapChain->Present(1, 0);
}

int WINAPI wWinMain(HINSTANCE instance, HINSTANCE, PWSTR, int)
{
    WNDCLASS windowClass = {};
    windowClass.lpfnWndProc = WindowProcedure;
    windowClass.hInstance = instance;
    windowClass.lpszClassName = L"TronWindow";
    windowClass.hCursor = LoadCursor(nullptr, IDC_ARROW);
    RegisterClass(&windowClass);

    const DWORD style = WS_OVERLAPPED | WS_CAPTION | WS_SYSMENU | WS_MINIMIZEBOX;
    RECT rectangle = { 0, 0, 1280, 720 };
    AdjustWindowRect(&rectangle, style, FALSE);

    HWND window = CreateWindow(
        windowClass.lpszClassName,
        L"TRON - Direct3D 11",
        style,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        rectangle.right - rectangle.left,
        rectangle.bottom - rectangle.top,
        nullptr,
        nullptr,
        instance,
        nullptr
    );

    if (!window || !InitializeDirect3D(window))
        return 1;

    ShowWindow(window, SW_SHOW);

    LARGE_INTEGER frequency;
    LARGE_INTEGER previousTime;
    QueryPerformanceFrequency(&frequency);
    QueryPerformanceCounter(&previousTime);

    MSG message = {};
    while (message.message != WM_QUIT)
    {
        if (PeekMessage(&message, nullptr, 0, 0, PM_REMOVE))
        {
            TranslateMessage(&message);
            DispatchMessage(&message);
            continue;
        }

        LARGE_INTEGER currentTime;
        QueryPerformanceCounter(&currentTime);
        const float deltaTime = static_cast<float>(currentTime.QuadPart - previousTime.QuadPart) /
                                static_cast<float>(frequency.QuadPart);
        previousTime = currentTime;

        UpdateCamera(deltaTime);
        Render();
    }

    return 0;
}
