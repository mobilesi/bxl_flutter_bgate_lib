//#include "StdAfx.h"
#include "MPosControllerConfig.h"

//////////////////////////////////////////////////////////////////////////

CMPosControllerConfig::CMPosControllerConfig()
: CMPosControllerDevices(_T("MPosControllerConfig.dll"))
{
	LoadDll();
}

CMPosControllerConfig::~CMPosControllerConfig()
{
    if (isOpen())closeService(1000);
}

bool CMPosControllerConfig::LoadDll()
{ 	
	if(m_hDll == 0)
		return FALSE;

	fsearchDevices			= (pSearchDevices)GetProcAddress(m_hDll, "searchDevices");
	fgetBgateSerialNumber	= (pGetBgateSerialNumber)GetProcAddress(m_hDll, "getBgateSerialNumber");
	fgetUSBDevice			= (pGetUSBDevice)GetProcAddress(m_hDll, "getUSBDevice");
	fgetSerialConfiguration = (pGetSerialConfiguration)GetProcAddress(m_hDll, "getSerialConfiguration");
	fsetSerialConfiguration = (pSetSerialConfiguration)GetProcAddress(m_hDll, "setSerialConfiguration");
	fgetCustomDevices		= (pGetCustomDevices)GetProcAddress(m_hDll, "getCustomDevices");
	faddCustomDevice		= (pAddCustomDevice)GetProcAddress(m_hDll, "addCustomDevice");	
	fdeleteCustomDevice		= (pDeleteCustomDevice)GetProcAddress(m_hDll, "deleteCustomDevice");
	freInitCustomDeviceType = (pReInitCustomDeviceType)GetProcAddress(m_hDll, "reInitCustomDeviceType");

	return TRUE;
}

LPCTSTR CMPosControllerConfig::searchDevices()
{
	return fsearchDevices(m_nBgtId);
}

LPCTSTR CMPosControllerConfig::getBgateSerialNumber()
{
	return fgetBgateSerialNumber(m_nBgtId);
}

LPCTSTR CMPosControllerConfig::getUSBDevice(int deviceId)
{
	return fgetUSBDevice(m_nBgtId, deviceId);
}

LPCTSTR CMPosControllerConfig::getSerialConfiguration(int deviceId)
{
	return fgetSerialConfiguration(m_nBgtId, deviceId);
}

int CMPosControllerConfig::setSerialConfiguration(int deviceId, int baudrate, int dataBit, int stopBit, int parityBit, int flowControl)
{
	return fsetSerialConfiguration(m_nBgtId, deviceId, baudrate, dataBit, stopBit, parityBit, flowControl);
}

LPCTSTR CMPosControllerConfig::getCustomDevices(int deviceType)
{
	return fgetCustomDevices(m_nBgtId, deviceType);
}

int CMPosControllerConfig::addCustomDevice(int deviceType, LPCTSTR vid, LPCTSTR pid)
{
	return faddCustomDevice(m_nBgtId, deviceType, vid, pid);
}

int CMPosControllerConfig::deleteCustomDevice(int deviceType, LPCTSTR vid, LPCTSTR pid)
{
	return fdeleteCustomDevice(m_nBgtId, deviceType, vid, pid);
}

int CMPosControllerConfig::reInitCustomDeviceType(int deviceType)
{
	return freInitCustomDeviceType(m_nBgtId, deviceType);
}

void CMPosControllerConfig::HandleMethodCallConfig(
    const flutter::MethodCall<flutter::EncodableValue>& method_call,
    std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
    CString data,vid,pid;
    
    if (!method_call.method_name().compare("openService") ||
        !method_call.method_name().compare("closeService") ||
        !method_call.method_name().compare("selectInterface") ||
        !method_call.method_name().compare("selectCommandMode") ||
        !method_call.method_name().compare("setTransaction") ||
        !method_call.method_name().compare("setReadMode") ||
        !method_call.method_name().compare("setKeepNetworkConnection") ||
        !method_call.method_name().compare("directIO") ||
        !method_call.method_name().compare("isOpen") ||
        !method_call.method_name().compare("getDeviceId") ||
        !method_call.method_name().compare("isUsbPeripheralPrinter") ||
        !method_call.method_name().compare("getSdkVersion"))
    {
        HandleMethodCallDevices(method_call, std::move(result));
    }
    else if (method_call.method_name().compare("searchDevices") == 0) {
        CStringA device_id = searchDevices();
        std::string res = GetDeviceIDReturnJson(device_id.GetBuffer());
        result->Success(flutter::EncodableValue(res));
    }
    else if (method_call.method_name().compare("addBixolonCustomDevices") == 0) {
        result->Success(flutter::EncodableValue(BixolonAddCustomDevices()));
    }
    else if (method_call.method_name().compare("getCustomDevices") == 0) {
        int device_type = 0;
        ParseEnableValueToInt(method_call.arguments(), &device_type, "device_type");
        result->Success(flutter::EncodableValue(getCustomDevices(device_type)));
    }
    else if (method_call.method_name().compare("addCustomDevice") == 0) {
        int device_type = 0;
        ParseEnableValueToInt(method_call.arguments(), &device_type, "device_type");
        vid = ParseEnableValueToString(method_call.arguments(), "vid");
        pid = ParseEnableValueToString(method_call.arguments(), "pid");
        result->Success(flutter::EncodableValue(addCustomDevice(device_type, vid, pid)));
    }
    else if (method_call.method_name().compare("deleteCustomDevice") == 0) {
        int device_type = 0;
        ParseEnableValueToInt(method_call.arguments(), &device_type, "device_type");
        vid = ParseEnableValueToString(method_call.arguments(), "vid");
        pid = ParseEnableValueToString(method_call.arguments(), "pid");
        result->Success(flutter::EncodableValue(deleteCustomDevice(device_type, vid, pid)));
    }
    else if (method_call.method_name().compare("reInitCustomDeviceType") == 0) {
        int device_type = 0;
        ParseEnableValueToInt(method_call.arguments(), &device_type, "device_type");
        result->Success(flutter::EncodableValue(reInitCustomDeviceType(device_type)));
    }
    else if (method_call.method_name().compare("getUSBDevice") == 0) {
        int device_id = 0;
        ParseEnableValueToInt(method_call.arguments(), &device_id, "device_id");
        LPCTSTR temp = getUSBDevice(device_id);
        std::string res = ConvertToString(temp);
        size_t pos = res.find('\0');
        if (pos != std::string::npos) {
            res.erase(pos, 1);
        }
        result->Success(flutter::EncodableValue(res));
    }
    
    else if (method_call.method_name().compare("getBgateSerialNumber") == 0) {
        LPCTSTR temp = getBgateSerialNumber();
        std::string res = ConvertToString(temp);
        size_t pos = res.find('\0');
        if (pos != std::string::npos) {
            res.erase(pos, 1);
        }
        result->Success(flutter::EncodableValue(res));
    }
    else if (method_call.method_name().compare("getSerialConfiguration") == 0) {
        int device_id = 0;
        ParseEnableValueToInt(method_call.arguments(), &device_id, "device_id");
        CString device_string = getSerialConfiguration(device_id);
        std::vector<int>  encodable_list;
        std::wistringstream stream(device_string.GetBuffer());
        std::wstring token;
        while (std::getline(stream, token, L'|')) {
            int value = std::stoi(token);
            encodable_list.push_back(value);
        }
        result->Success(flutter::EncodableValue(encodable_list));
    }
    else if (method_call.method_name().compare("setSerialConfiguration") == 0) {
        int device_id = 0, baud_rate = 0, data_bit = 0, stop_bit = 0, parity_bit = 0, flow_control = 0;
        ParseEnableValueToInt(method_call.arguments(), &device_id, "device_id");
        ParseEnableValueToInt(method_call.arguments(), &baud_rate, "baud_rate");
        ParseEnableValueToInt(method_call.arguments(), &data_bit, "data_bit");
        ParseEnableValueToInt(method_call.arguments(), &stop_bit, "stop_bit");
        ParseEnableValueToInt(method_call.arguments(), &parity_bit, "parity_bit");
        ParseEnableValueToInt(method_call.arguments(), &flow_control, "flow_control");
        result->Success(flutter::EncodableValue(setSerialConfiguration(device_id, baud_rate, data_bit, stop_bit, parity_bit, flow_control)));
    }
    else if (method_call.method_name().compare("getSerialConfig") == 0) {
        int device_id = 0;
        ParseEnableValueToInt(method_call.arguments(), &device_id, "device_id");
        CString device_string = getSerialConfiguration(device_id);
        std::vector<int> encodable_list;
        std::wistringstream stream(device_string.GetBuffer());
        std::wstring token;
        while (std::getline(stream, token, L'|')) {
            int value = std::stoi(token);
            encodable_list.push_back(value);
        }
        result->Success(flutter::EncodableValue(encodable_list));
    }
    else if (method_call.method_name().compare("setSerialConfig") == 0) {
        int device_id = 0, baud_rate = 0, data_bit = 0, stop_bit = 0, parity_bit = 0, flow_control = 0;
        ParseEnableValueToInt(method_call.arguments(), &device_id, "device_id");
        ParseEnableValueToInt(method_call.arguments(), &baud_rate, "baud_rate");
        ParseEnableValueToInt(method_call.arguments(), &data_bit, "data_bit");
        ParseEnableValueToInt(method_call.arguments(), &stop_bit, "stop_bit");
        ParseEnableValueToInt(method_call.arguments(), &parity_bit, "parity_bit");
        ParseEnableValueToInt(method_call.arguments(), &flow_control, "flow_control");
        result->Success(flutter::EncodableValue(setSerialConfiguration(device_id, baud_rate, data_bit, stop_bit, parity_bit, flow_control)));
    }
    else if (method_call.method_name().compare("getSerialNumber") == 0) {
        result->NotImplemented();
     }
    else {
        result->NotImplemented();
    }
}

std::string CMPosControllerConfig::GetDeviceIDReturnJson(char* ap_data) {
    char sel_dev_id[256];
    char* p_sel = sel_dev_id;
    CStringA json_string = "", res_string = "[";
    while (*ap_data) {
        if (*ap_data == '|') {
            *p_sel = NULL;
            ap_data++;
            p_sel = sel_dev_id;
            json_string.Format("{\"device_id\":%s,\"device_type\":\"\",\"vid_pid\":\"\"}",
                sel_dev_id);
            json_string.Replace("\\", "\\\\");
            res_string += json_string;
            if (*ap_data) res_string += ",";
            else break;
            memset(sel_dev_id, 0, 256);
            p_sel = sel_dev_id;
        }
        *p_sel++ = *ap_data++;
    }
    res_string += "]";
    std::string res_usb = res_string;
    return res_usb;
}
bool CMPosControllerConfig::BixolonAddCustomDevices() {
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0028");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"005b");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0051");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0021");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"005c");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0029");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0075");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0121");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0126");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0031");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"003d");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"003f");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0060");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0102");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"010c");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0086");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0089");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0143");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0057");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0058");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"005a");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0052");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"011d");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0135");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0136");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"013f");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"013e");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"002b");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"003c");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"006e");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"006f");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"011e");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0099");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"009a");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0098");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"009c");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0133");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0134");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0137");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0138");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"011f");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0066");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0090");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0091");
    addCustomDevice(MPOS_DEVICE_PRINTER, L"1504", L"0092");

    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0037");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0038");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0064");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0065");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"002c");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"002d");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"004e");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"004f");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0026");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0027");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"002e");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0067");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0068");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"008e");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"008f");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0096");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0106");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0107");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0108");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0109");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"010a");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"010b");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0124");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0125");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"009d");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0097");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"009e");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"009f");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0115");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0100");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0120");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"0149");
    addCustomDevice(MPOS_DEVICE_LABEL_PRINTER, L"1504", L"014a");
    return TRUE;
}