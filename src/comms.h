#include <windows.h>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <cstdlib>
#include <ctime>
#include <string>
#include <iterator>
#include <chrono>
#include <thread>
#include <vector>
#include <sstream>
#include <json.h>
#include <winhttp.h>
#include <screencap.h>

#pragma comment(lib, "winhttp.lib")

std::string txt2json(std::string txtPath);
std::vector<BYTE> getRawBytes(const std::string& filePath);
bool SendJsonPost(const std::wstring& host, INTERNET_PORT port, const std::wstring& endpoint, const std::string& j, bool useHttps = true);

void beaconLoop(std::string logPath);