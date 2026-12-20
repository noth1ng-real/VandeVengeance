#include <windows.h>
#include <objidl.h>
#include <gdiplus.h>
#include <iostream>

#pragma comment(lib, "gdiplus.lib")
#pragma comment(lib, "gdi32.lib")
#pragma comment(lib, "user32.lib")

bool SaveScreenToPNG(const WCHAR* filename);

