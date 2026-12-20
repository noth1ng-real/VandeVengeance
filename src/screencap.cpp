#include <screencap.h>

bool SaveScreenToPNG(const WCHAR* filename) {
    // Intialize Windows GDI+
    Gdiplus::GdiplusStartupInput gdiplusStartupInput;
    ULONG_PTR gdiplusToken;
    if (Gdiplus::GdiplusStartup(&gdiplusToken, &gdiplusStartupInput, nullptr) != Gdiplus::Ok) {
        return false;
    }

    // Get screen dimensions and device contexts
    int width = GetSystemMetrics(SM_CXSCREEN);
    int height = GetSystemMetrics(SM_CYSCREEN);
    HDC hScreenDC = GetDC(nullptr);
    HDC hMemoryDC = CreateCompatibleDC(hScreenDC);

    // Create compatible bitmap and select into memoryDC
    HBITMAP hBitmap = CreateCompatibleBitmap(hScreenDC, width, height);
    HBITMAP hOldBitmap = (HBITMAP)SelectObject(hMemoryDC, hBitmap);

    // Copy screen contents into memory DC
    BitBlt(hMemoryDC, 0, 0, width, height, hScreenDC, 0, 0, SRCCOPY);

    bool saved = false;
    {
        Gdiplus::Bitmap bitmap(hBitmap, nullptr);
        CLSID pngClsid;

        // IMPLEMENT GetEncoderClsid()
        // if (GetEncoderClsid(...))
        if (bitmap.Save(filename, &pngClsid, nullptr) == Gdiplus::Ok) {
            saved = true;
        }
    }

    SelectObject(hMemoryDC, hOldBitmap);
    DeleteObject(hBitmap);
    DeleteDC(hMemoryDC);
    ReleaseDC(nullptr, hScreenDC);
    Gdiplus::GdiplusShutdown(gdiplusToken);

    return saved;
}