// Makes a PNG picture smaller, with the pictures code that Windows has: https://learn.microsoft.com/windows/win32/wic
#define COBJMACROS
#include "cli.h"
#include <initguid.h>
#include <wincodec.h>
#include <shlwapi.h>

static HRESULT write_png(IWICImagingFactory *wic, IWICBitmapSource *picture, UINT size, IStream *stream) {
    IWICBitmapEncoder *encoder = NULL;
    IWICBitmapFrameEncode *frame = NULL;
    WICPixelFormatGUID format = GUID_WICPixelFormat32bppBGRA;
    HRESULT hr = IWICImagingFactory_CreateEncoder(wic, &GUID_ContainerFormatPng, NULL, &encoder);
    if (SUCCEEDED(hr)) hr = IWICBitmapEncoder_Initialize(encoder, stream, WICBitmapEncoderNoCache);
    if (SUCCEEDED(hr)) hr = IWICBitmapEncoder_CreateNewFrame(encoder, &frame, NULL);
    if (SUCCEEDED(hr)) hr = IWICBitmapFrameEncode_Initialize(frame, NULL);
    if (SUCCEEDED(hr)) hr = IWICBitmapFrameEncode_SetSize(frame, size, size);
    if (SUCCEEDED(hr)) hr = IWICBitmapFrameEncode_SetPixelFormat(frame, &format);
    if (SUCCEEDED(hr)) hr = IWICBitmapFrameEncode_WriteSource(frame, picture, NULL);
    if (SUCCEEDED(hr)) hr = IWICBitmapFrameEncode_Commit(frame);
    if (SUCCEEDED(hr)) hr = IWICBitmapEncoder_Commit(encoder);
    if (frame) IWICBitmapFrameEncode_Release(frame);
    if (encoder) IWICBitmapEncoder_Release(encoder);
    return hr;
}

static HRESULT read_all(IStream *stream, uint8_t **out, DWORD *out_len) {
    ULARGE_INTEGER size = {0};
    HRESULT hr = IStream_Size(stream, &size);
    if (SUCCEEDED(hr)) hr = IStream_Reset(stream);
    if (FAILED(hr)) return hr;
    *out_len = size.LowPart;
    *out = malloc(size.LowPart);
    return *out ? IStream_Read(stream, *out, size.LowPart) : E_OUTOFMEMORY;
}

HRESULT oxy_cli_scale(const uint8_t *png, size_t len, UINT size, uint8_t **out, DWORD *out_len) {
    IWICImagingFactory *wic = NULL;
    IWICBitmapDecoder *decoder = NULL;
    IWICBitmapFrameDecode *frame = NULL;
    IWICFormatConverter *smooth = NULL;
    IWICBitmapScaler *scaler = NULL;
    IWICFormatConverter *plain = NULL;
    IStream *in = SHCreateMemStream(png, (UINT)len), *made = SHCreateMemStream(NULL, 0);
    *out = NULL;
    HRESULT hr = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED);
    bool started = SUCCEEDED(hr);
    if (hr == RPC_E_CHANGED_MODE) hr = S_OK;
    if (!in || !made) hr = E_OUTOFMEMORY;
    if (SUCCEEDED(hr)) hr = CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, &IID_IWICImagingFactory, (void **)&wic);
    if (SUCCEEDED(hr)) hr = IWICImagingFactory_CreateDecoderFromStream(wic, in, NULL, WICDecodeMetadataCacheOnDemand, &decoder);
    if (SUCCEEDED(hr)) hr = IWICBitmapDecoder_GetFrame(decoder, 0, &frame);
    // With colors that already include the transparency, a scaled edge does not get a dark line.
    if (SUCCEEDED(hr)) hr = IWICImagingFactory_CreateFormatConverter(wic, &smooth);
    if (SUCCEEDED(hr)) hr = IWICFormatConverter_Initialize(smooth, (IWICBitmapSource *)frame, &GUID_WICPixelFormat32bppPBGRA, WICBitmapDitherTypeNone, NULL, 0, WICBitmapPaletteTypeCustom);
    if (SUCCEEDED(hr)) hr = IWICImagingFactory_CreateBitmapScaler(wic, &scaler);
    if (SUCCEEDED(hr)) hr = IWICBitmapScaler_Initialize(scaler, (IWICBitmapSource *)smooth, size, size, WICBitmapInterpolationModeFant);
    if (SUCCEEDED(hr)) hr = IWICImagingFactory_CreateFormatConverter(wic, &plain);
    if (SUCCEEDED(hr)) hr = IWICFormatConverter_Initialize(plain, (IWICBitmapSource *)scaler, &GUID_WICPixelFormat32bppBGRA, WICBitmapDitherTypeNone, NULL, 0, WICBitmapPaletteTypeCustom);
    if (SUCCEEDED(hr)) hr = write_png(wic, (IWICBitmapSource *)plain, size, made);
    if (SUCCEEDED(hr)) hr = read_all(made, out, out_len);
    if (plain) IWICFormatConverter_Release(plain);
    if (scaler) IWICBitmapScaler_Release(scaler);
    if (smooth) IWICFormatConverter_Release(smooth);
    if (frame) IWICBitmapFrameDecode_Release(frame);
    if (decoder) IWICBitmapDecoder_Release(decoder);
    if (wic) IWICImagingFactory_Release(wic);
    if (made) IStream_Release(made);
    if (in) IStream_Release(in);
    if (started) CoUninitialize();
    return hr;
}
