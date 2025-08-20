#include "MPosLookup.h"

CMPosLookup::CMPosLookup()
{
	LoadDll();
}

CMPosLookup::~CMPosLookup()
{
	UnloadDll();
}

void CMPosLookup::UnloadDll()
{
	FreeLibrary(m_hDll);
	m_hDll = NULL;
}

bool CMPosLookup::LoadDll()
{ 	
	m_hDll = LoadLibrary(_T("MPosLookup.dll"));
	if(m_hDll == 0)
		return FALSE;
	fgetNetworkDevices		= (pGetNetworkDevices)GetProcAddress(m_hDll, "getNetworkDevices");
	fgetBluetoothDevices	= (pGetBluetoothDevices)GetProcAddress(m_hDll, "getBluetoothDevices");
	fgetUSBDevices			= (pGetUSBDevices)GetProcAddress(m_hDll, "getUSBDevices");
	fgetSerialDevices		= (pGetSerialDevices)GetProcAddress(m_hDll, "getSerialDevices");
	fgetParallelDevices		= (pGetParallelDevices)GetProcAddress(m_hDll, "getParallelDevices");

	return TRUE;
}

LPCWSTR CMPosLookup::getNetworkDevices()
{
	return fgetNetworkDevices();
}

LPCWSTR CMPosLookup::getBluetoothDevices()
{
	return fgetBluetoothDevices();
}

LPCWSTR CMPosLookup::getUSBDevices()
{
	return fgetUSBDevices();
}

LPCWSTR CMPosLookup::getSerialDevices()
{
	return fgetSerialDevices();
}

LPCWSTR CMPosLookup::getParallelDevices()
{
	return fgetParallelDevices();
}

void CMPosLookup::HandleMethodCallLookup(
    const flutter::MethodCall<flutter::EncodableValue>& method_call,
    std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
    if (method_call.method_name().compare("getBluetoothDevices") == 0) {
        char bt_data[1024];
        UnicodeToAscii((wchar_t*)getBluetoothDevices(), bt_data);
        result->Success(flutter::EncodableValue(GetBluetoothRetrunJson(bt_data)));
    }
    else if (method_call.method_name().compare("getNetworkDevices") == 0) {
        char network_data[1024];
        UnicodeToAscii((wchar_t*)getNetworkDevices(), network_data);
        result->Success(flutter::EncodableValue(GetNetworkReturnJson(network_data)));
    }
    else if (method_call.method_name().compare("getBLEDevices") == 0) {
        result->Success(flutter::EncodableValue("[]"));
    }
    else if (method_call.method_name().compare("getUSBDevices") == 0) {
        char usb_data[1024];
        UnicodeToAscii((wchar_t*)getUSBDevices(), usb_data);
        result->Success(flutter::EncodableValue(GetUSBReturnJson(usb_data)));
    }
    else if (method_call.method_name().compare("getSerialDevices") == 0) {
        char serial_data[1024];
        UnicodeToAscii((wchar_t*)getSerialDevices(), serial_data);
        result->Success(flutter::EncodableValue(GetSerialReturnJson(serial_data)));
    }
    else {
        result->NotImplemented();
    }
}


std::string CMPosLookup::GetBluetoothRetrunJson(char* ap_data) {
	char sel_data[256];
	char* p_sel = sel_data;
	CStringA json_string = "", res_string = "[";
	while (*ap_data)
	{
		if (*ap_data == '|') {
			*p_sel = NULL;
			ap_data++;
			json_string.Format("{\"device_name\":\"%s\",\"interface_type\":%d,\"address\":\"%s\",\"product_name\":\"%s\"}",
				sel_data, MPOS_INTERFACE_BLUETOOTH, sel_data, sel_data, sel_data);
			res_string += json_string;
			memset(sel_data, 0, 256);
			p_sel = sel_data;
			if (*ap_data) res_string += ",";
			else break;
		}
		*p_sel++ = *ap_data++;
	}
	res_string += "]";
	std::string res_bluetooth = res_string;
	return res_bluetooth;
}
std::string CMPosLookup::GetNetworkReturnJson(char* ap_data) {
	char sel_data[256];
	char* p_sel = sel_data;
	CStringA json_string = "", res_string = "[";
	while (*ap_data)
	{
		if (*ap_data == '|') {
			*p_sel = NULL;
			ap_data++;
			json_string.Format("{\"device_name\":\"%s\",\"interface_type\":%d,\"address\":\"%s\",\"product_name\":\"%s\"}",
				"", MPOS_INTERFACE_ETHERNET, sel_data, "");
			res_string += json_string;
			memset(sel_data, 0, 256);
			p_sel = sel_data;
			if (*ap_data) res_string += ",";
			else break;
		}
		*p_sel++ = *ap_data++;
	}
	res_string += "]";
	std::string res_network = res_string;
	return res_network;
}
std::string CMPosLookup::GetUSBReturnJson(char* ap_data) {
    char sel_usb[256];
    char* p_sel = sel_usb;
    CStringA json_string = "", res_string = "[";
    while (*ap_data) {
        if (*ap_data == '|') {
            *p_sel = NULL;
            ap_data++;
            p_sel = sel_usb;
            json_string.Format("{\"device_name\":\"%s\",\"interface_type\":%d,\"address\":\"%s\",\"product_name\":\"%s\"}",
                sel_usb, MPOS_INTERFACE_USB, sel_usb, sel_usb);
            json_string.Replace("\\", "\\\\");
            res_string += json_string;
			memset(sel_usb, 0, 256);
			p_sel = sel_usb;
            if (*ap_data) res_string += ",";
            else break;
        }
        *p_sel++ = *ap_data++;
    }
    res_string += "]";
    std::string res_usb = res_string;
    return res_usb;
}
std::string CMPosLookup::GetSerialReturnJson(char* ap_data) {
	char sel_data[256];
	char* p_sel = sel_data;
	CStringA json_string = "", res_string = "[";
	while (*ap_data)
	{
		if (*ap_data == '|') {
			*p_sel = NULL;
			ap_data++;
			json_string.Format("{\"device_name\":\"%s\",\"interface_type\":%d,\"address\":\"%s:\",\"product_name\":\"%s\"}",
				"", MPOS_INTERFACE_COM, sel_data, "");
			res_string += json_string;
			memset(sel_data, 0, 256);
			p_sel = sel_data;
			if (*ap_data) res_string += ",";
			else break;
		}
		*p_sel++ = *ap_data++;
	}
	res_string += "]";
	std::string res_network = res_string;
	return res_network;
}