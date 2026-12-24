// Reads a picture with the decoders that Windows has.
#define COBJMACROS
#include <windows.h>
#include <wincodec.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>

enum { MOST = 8192 }; // pixels in a row, or rows. Four bytes each make 256 MB of the largest picture

static uint8_t *pixels; // of the last picture, until Blood takes them
static size_t size;

// Returns the width times 65536 plus the height, or 0 when the file is not there or is not a picture.
int64_t oxy_native_open_picture(const uint8_t *file, size_t len) {
    wchar_t path[2048];
    int n = len && len < ARRAYSIZE(path) ? MultiByteToWideChar(CP_UTF8, 0, (const char *)file, (int)len, path, ARRAYSIZE(path) - 1) : 0;
    if (!n) return 0;
    path[n] = 0;
    free(pixels), pixels = NULL, size = 0;
    IWICImagingFactory *wic = NULL;
    IWICBitmapDecoder *decoder = NULL;
    IWICBitmapFrameDecode *frame = NULL;
    IWICBitmapSource *rgba = NULL;
    UINT w = 0, h = 0;
    HRESULT com = CoInitializeEx(NULL, COINIT_APARTMENTTHREADED); // `pkg/ui` can have done this already
    HRESULT hr = CoCreateInstance(&CLSID_WICImagingFactory, NULL, CLSCTX_INPROC_SERVER, &IID_IWICImagingFactory, (void **)&wic);
    if (SUCCEEDED(hr)) hr = IWICImagingFactory_CreateDecoderFromFilename(wic, path, NULL, GENERIC_READ, WICDecodeMetadataCacheOnDemand, &decoder);
    if (SUCCEEDED(hr)) hr = IWICBitmapDecoder_GetFrame(decoder, 0, &frame);
    if (SUCCEEDED(hr)) hr = WICConvertBitmapSource(&GUID_WICPixelFormat32bppRGBA, (IWICBitmapSource *)frame, &rgba);
    if (SUCCEEDED(hr)) hr = IWICBitmapSource_GetSize(rgba, &w, &h);
    if (SUCCEEDED(hr) && w && h && w <= MOST && h <= MOST) {
        size = (size_t)w * h * 4, pixels = malloc(size);
        if (pixels && FAILED(IWICBitmapSource_CopyPixels(rgba, NULL, w * 4, (UINT)size, pixels))) free(pixels), pixels = NULL;
    }
    if (rgba) IWICBitmapSource_Release(rgba);
    if (frame) IWICBitmapFrameDecode_Release(frame);
    if (decoder) IWICBitmapDecoder_Release(decoder);
    if (wic) IWICImagingFactory_Release(wic);
    if (SUCCEEDED(com)) CoUninitialize();
    return pixels ? (int64_t)w * 65536 + h : 0;
}

void oxy_native_take_picture(uint8_t *out, size_t room) {
    if (pixels && room == size) memcpy(out, pixels, size);
    free(pixels), pixels = NULL;
}
