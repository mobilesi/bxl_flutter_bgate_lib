//#include "stdafx.h"
#include "MPosControllerScanner.h"

//////////////////////////////////////////////////////////////////////////

CMPosControllerScanner::CMPosControllerScanner()
: CMPosControllerDevices(_T("MPosControllerScanner.dll"))
{
	LoadDll();
}

CMPosControllerScanner::~CMPosControllerScanner()
{
    if (isOpen())closeService(1000);
}

bool CMPosControllerScanner::LoadDll()
{ 	
	if(m_hDll == 0)
		return FALSE;

	return TRUE;
}

std::unique_ptr<flutter::EventSink<flutter::EncodableValue>> CMPosControllerScanner::scanner_data_event_sink = NULL;

void __stdcall CMPosControllerScanner::DataEvent(LPCTSTR data) {
    if (gh_wnd != nullptr) {
        EventSinkData* p_temp = new EventSinkData;
        p_temp->data = data;
        p_temp->event_sink = scanner_data_event_sink.get();
        // Post the message to the window procedure to handle it in the UI thread
        SendMessage(gh_wnd, DATA_EVENT_MSG, NULL, (LPARAM)p_temp);
    }
}

void CMPosControllerScanner::HandleMethodCallScanner(
    const flutter::MethodCall<flutter::EncodableValue>& method_call,
    std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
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
    else {
        result->NotImplemented();
    }
}
