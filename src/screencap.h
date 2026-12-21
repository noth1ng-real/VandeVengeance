#include <windows.h>
#include <stdlib.h>
#include <objidl.h>
#include <gdiplus.h>
#include <iostream>

#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

int GetEncoderClsid(const WCHAR* format, CLSID* pClsid);
bool SaveScreenToPNG(const WCHAR* filename);

