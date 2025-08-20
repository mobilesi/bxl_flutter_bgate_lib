//#include "stdafx.h"
#include "MPosControllerRFID.h"

//////////////////////////////////////////////////////////////////////////

CMPosControllerRFID::CMPosControllerRFID()
: CMPosControllerDevices(_T("MPosControllerRFID.dll"))
{
	LoadDll();
}

CMPosControllerRFID::~CMPosControllerRFID()
{
    if (isOpen())closeService(1000);
}

bool CMPosControllerRFID::LoadDll()
{ 	
	if(m_hDll == 0)
		return FALSE;

	return TRUE;
}
std::unique_ptr<flutter::EventSink<flutter::EncodableValue>> CMPosControllerRFID::rfid_data_event_sink = NULL;

void __stdcall CMPosControllerRFID::DataEvent(LPCTSTR data) {
    if (gh_wnd != nullptr) {
        EventSinkData* p_temp = new EventSinkData;
        p_temp->data = data;
        p_temp->event_sink = rfid_data_event_sink.get();
        // Post the message to the window procedure to handle it in the UI thread
        SendMessage(gh_wnd, DATA_EVENT_MSG, NULL, (LPARAM)p_temp);
    }
}
void CMPosControllerRFID::HandleMethodCallRFID(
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