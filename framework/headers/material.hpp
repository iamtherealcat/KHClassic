#pragma once
#include "render.hpp"
#include "../settings/layout.hpp"
#include <d3dcompiler.h>
#include <wincodec.h>
namespace studio::dx11 {
using Microsoft::WRL::ComPtr;
struct Material {
    ComPtr<ID3D11PixelShader> ps;
    ComPtr<ID3D11VertexShader> vs;
    ComPtr<ID3D11Buffer> constants;
    ComPtr<ID3D11RenderTargetView> target;
    ComPtr<ID3D11ShaderResourceView> image, art[5];
    static constexpr UINT width = eclipse ? 510 : 1024, height = eclipse ? 798 : 338;
    bool picture(ID3D11Device *d, HINSTANCE instance, int id) {
        auto info = FindResourceW(instance, MAKEINTRESOURCEW(201 + id), RT_RCDATA);
        auto ptr = info ? (BYTE *)LockResource(LoadResource(instance, info)) : nullptr;
        ComPtr<IWICImagingFactory> factory;
        ComPtr<IWICStream> stream;
        ComPtr<IWICBitmapDecoder> decoder;
        ComPtr<IWICBitmapFrameDecode> frame;
        ComPtr<IWICFormatConverter> convert;
        UINT w = 0, h = 0;
        if (!ptr ||
            FAILED(CoCreateInstance(CLSID_WICImagingFactory, nullptr, CLSCTX_INPROC_SERVER,
                                    IID_PPV_ARGS(&factory))) ||
            FAILED(factory->CreateStream(&stream)) ||
            FAILED(stream->InitializeFromMemory(ptr, SizeofResource(instance, info))) ||
            FAILED(factory->CreateDecoderFromStream(stream.Get(), nullptr, WICDecodeMetadataCacheOnDemand,
                                                    &decoder)) ||
            FAILED(decoder->GetFrame(0, &frame)) || FAILED(factory->CreateFormatConverter(&convert)) ||
            FAILED(convert->Initialize(frame.Get(), GUID_WICPixelFormat32bppRGBA, WICBitmapDitherTypeNone,
                                       nullptr, 0, WICBitmapPaletteTypeCustom)) ||
            FAILED(convert->GetSize(&w, &h)) || !w || !h || w > 8192 || h > 8192)
            return false;
        std::vector<unsigned char> data(w * h * 4);
        if (FAILED(convert->CopyPixels(nullptr, w * 4, (UINT)data.size(), data.data())))
            return false;
        // Keep the original art files intact. Upload a tinted monochrome layer to ImGui.
        for (size_t i = 0; i < data.size(); i += 4) {
            auto c = data.data() + i;
            float l = (.27f * c[0] + .63f * c[1] + .10f * c[2]) / 255.f;
            c[0] = c[1] = c[2] = (unsigned char)(l > .55f ? 255 : 12);
            c[3] = (unsigned char)(std::min(1.f, std::abs(l - .55f) * 1.65f) * c[3]);
        }
        D3D11_TEXTURE2D_DESC desc{};
        desc.Width = w;
        desc.Height = h;
        desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        desc.ArraySize = desc.SampleDesc.Count = desc.MipLevels = 1;
        desc.BindFlags = D3D11_BIND_SHADER_RESOURCE;
        D3D11_SUBRESOURCE_DATA sub{data.data(), w * 4, 0};
        ComPtr<ID3D11Texture2D> tex;
        return SUCCEEDED(d->CreateTexture2D(&desc, &sub, &tex)) &&
               SUCCEEDED(d->CreateShaderResourceView(tex.Get(), nullptr, &art[id]));
    }
    bool setup(Render &r, Effect &effect, HINSTANCE inst) {
        auto d = r.device.Get();
        if (eclipse)
            for (int j = 0; j < 5; ++j) {
                if (!picture(d, inst, j))
                    return false;
                effect.art[j] = (ImTextureID)art[j].Get();
            }
        const char *source = R"MAT(
cbuffer Clock:register(b0){float now;float3 pad;}
struct V{float4 p:SV_Position;float2 uv:TEXCOORD0;};
V vertex(uint id:SV_VertexID){V v;v.uv=float2((id<<1)&2,id&2);v.p=float4(v.uv*float2(2,-2)+float2(-1,1),0,1);return v;}

float h21(float2 p) {
    p = frac(p * float2(123.34, 456.21));
    p += dot(p, p + 45.32);
    return frac(p.x * p.y);
}
float vnoise(float2 p) {
    float2 i = floor(p), f = frac(p);
    float2 u = f * f * (3.0 - 2.0 * f);
    return lerp(lerp(h21(i),                 h21(i + float2(1,0)), u.x),
                lerp(h21(i + float2(0,1)),   h21(i + float2(1,1)), u.x), u.y);
}
float fbm(float2 p, float t) {
    float v = 0.0, a = 0.5;
    float2 s = float2(t * 0.11, -t * 0.08);
    [unroll] for (int i = 0; i < 5; i++) { v += a * vnoise(p + s); p = p * 2.03 + s; a *= 0.5; }
    return v;
}
float3 surface(float2 uv,float t) {
 float2 p=uv*float2(8.7,2.89);
 float2 q=float2(fbm(p,t),fbm(p+5,t));
 float n=fbm(p+q*1.92,t);
 float vein=abs(n-.49);
 float rim=.78*exp(-vein*17.)+.61*exp(-vein*71.);
 float gray=.025+rim*pow(saturate(fbm(p*4.,t)*1.68),1.8);
 gray+=.12*fbm(p*10,t)*smoothstep(.29,.50,n);
 gray*=.60+.40*smoothstep(.0,.46,length((uv-.5)*float2(1.55,1.)));
 return gray*float3(.98,.99,1.03);
}

float4 pixel(V v):SV_Target {return float4(surface(v.uv,now),1);}
)MAT";
        ComPtr<ID3DBlob> a, b;
        if (FAILED(D3DCompile(source, strlen(source), nullptr, nullptr, nullptr, "vertex", "vs_5_0", 0, 0, &a,
                              nullptr)) ||
            FAILED(D3DCompile(source, strlen(source), nullptr, nullptr, nullptr, "pixel", "ps_5_0", 0, 0, &b,
                              nullptr)) ||
            FAILED(d->CreateVertexShader(a->GetBufferPointer(), a->GetBufferSize(), nullptr, &vs)) ||
            FAILED(d->CreatePixelShader(b->GetBufferPointer(), b->GetBufferSize(), nullptr, &ps)))
            return false;
        D3D11_BUFFER_DESC cb{};
        cb.BindFlags = D3D11_BIND_CONSTANT_BUFFER;
        cb.ByteWidth = 16;
        D3D11_TEXTURE2D_DESC t{};
        t.Width = width;
        t.Height = height;
        t.ArraySize = t.MipLevels = t.SampleDesc.Count = 1;
        t.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        t.BindFlags = D3D11_BIND_RENDER_TARGET | D3D11_BIND_SHADER_RESOURCE;
        ComPtr<ID3D11Texture2D> tex;
        if (FAILED(d->CreateBuffer(&cb, nullptr, &constants)) ||
            FAILED(d->CreateTexture2D(&t, nullptr, &tex)) ||
            FAILED(d->CreateRenderTargetView(tex.Get(), nullptr, &target)) ||
            FAILED(d->CreateShaderResourceView(tex.Get(), nullptr, &image)))
            return false;
        effect.material = (ImTextureID)image.Get();
        return true;
    }
    void draw(Render &r, float time) {
        auto c = r.context.Get();
        D3D11_VIEWPORT vp{0, 0, float(width), float(height), 0, 1};
        float t[4] = {time};
        c->UpdateSubresource(constants.Get(), 0, nullptr, t, 0, 0);
        c->RSSetViewports(1, &vp);
        c->OMSetRenderTargets(1, target.GetAddressOf(), nullptr);
        c->OMSetBlendState(nullptr, nullptr, 0xffffffff);
        c->RSSetState(nullptr);
        c->IASetInputLayout(nullptr);
        c->IASetPrimitiveTopology(D3D11_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
        c->VSSetShader(vs.Get(), nullptr, 0);
        c->PSSetShader(ps.Get(), nullptr, 0);
        c->PSSetConstantBuffers(0, 1, constants.GetAddressOf());
        c->Draw(3, 0);
    }
};
} // namespace studio::dx11
