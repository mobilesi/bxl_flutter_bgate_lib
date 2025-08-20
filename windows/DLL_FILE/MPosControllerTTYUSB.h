//////////////////////////////////////////////////////////////////////////
//Export Function
#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000

#include "mPOSConst.h"
#include "MPosControllerDevices.h"

class CMPosControllerTTYUSB : public CMPosControllerDevices
{
public:
	CMPosControllerTTYUSB();
	~CMPosControllerTTYUSB();
public:
	void HandleMethodCallTTYUSB(
		const flutter::MethodCall<flutter::EncodableValue>& method_call,
		std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);
	//Event Channel
	static std::unique_ptr<flutter::EventSink<flutter::EncodableValue>> ttyusb_data_event_sink;
	static void __stdcall DataEvent(LPCTSTR data);
private:
	bool LoadDll();
};


