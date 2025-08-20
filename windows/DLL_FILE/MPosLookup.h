//////////////////////////////////////////////////////////////////////////
//Export Function
#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
#include <windows.h>
#include <atlstr.h>
#include <iostream>
#include <string.h>
#include "MPosConst.h"

typedef LPCWSTR	 (__stdcall *pGetNetworkDevices)();
typedef LPCWSTR	 (__stdcall *pGetBluetoothDevices)();
typedef LPCWSTR	 (__stdcall *pGetUSBDevices)();
typedef LPCWSTR	 (__stdcall *pGetSerialDevices)();
typedef LPCWSTR	 (__stdcall *pGetParallelDevices)();
using namespace std;
class CMPosLookup
{
public:
	CMPosLookup();
	~CMPosLookup();

	LPCWSTR			getNetworkDevices();
	LPCWSTR			getBluetoothDevices();
	LPCWSTR			getUSBDevices();
	LPCWSTR			getSerialDevices();
	LPCWSTR			getParallelDevices();
	
	std::string GetBluetoothRetrunJson(char* ap_data);
	std::string GetNetworkReturnJson(char* ap_data);
	std::string GetUSBReturnJson(char* ap_data);
	std::string GetSerialReturnJson(char* ap_data);
	void HandleMethodCallLookup(
		const flutter::MethodCall<flutter::EncodableValue>& method_call,
		std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);

private:
	HMODULE m_hDll;
	bool LoadDll();
	void UnloadDll();

	pGetNetworkDevices		fgetNetworkDevices;
	pGetBluetoothDevices	fgetBluetoothDevices;
	pGetUSBDevices			fgetUSBDevices;
	pGetSerialDevices		fgetSerialDevices;
	pGetParallelDevices		fgetParallelDevices;
};

