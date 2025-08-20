//#include "stdafx.h"
#include "MPosControllerDevices.h"


CMPosControllerDevices::CMPosControllerDevices()
{
	LoadDll(_T("MPosControllerDevices.dll"));
}

CMPosControllerDevices::CMPosControllerDevices(const CString& strFileName)
{
	LoadDll(strFileName);
}

CMPosControllerDevices::~CMPosControllerDevices()
{
	UnloadDll();
}

void CMPosControllerDevices::UnloadDll()
{
	if (isOpen())closeService(1000);
	FreeLibrary(m_hDll);
	m_hDll = NULL;
}

bool CMPosControllerDevices::LoadDll(const CString& strFileName)
{ 	
	// This file supports all Platforms, but this sample code only supports PC Platforms
	// so if you want to use this sample code in PDA platform, you should create a new project for 
	// PC Platform and add file in your project.	
	m_hDll = LoadLibrary(strFileName);
	if(m_hDll == 0){
		return FALSE;
	}

	
	fselectInterface				= (pSelectInterface)GetProcAddress(m_hDll, "selectInterface");
	fselectCommandMode				= (pSelectCommandMode)GetProcAddress(m_hDll, "selectCommandMode");
	fopenService					= (pOpenService)GetProcAddress(m_hDll, "openService");
	fopenServiceById				= (pOpenServiceById)GetProcAddress(m_hDll, "openServiceById");
	fcloseService					= (pCloseService)GetProcAddress(m_hDll, "closeService");
	fisOpen							= (pIsOpen)GetProcAddress(m_hDll, "isOpen");
	fgetDeviceId					= (pGetDeviceId)GetProcAddress(m_hDll, "getDeviceId");
	fdirectIO						= (pDirectIO)GetProcAddress(m_hDll, "directIO");
	fsendFile						= (pSendFile)GetProcAddress(m_hDll, "sendFile");
	fsetTransaction					= (pSetTransaction)GetProcAddress(m_hDll, "setTransaction");
	fsetDataEvent					= (pSetDataEvent)GetProcAddress(m_hDll, "setDataEvent");
	fsetStatusUpdateEvent			= (pSetStatusUpdateEvent)GetProcAddress(m_hDll, "setStatusUpdateEvent");
	fsetOutputCompletedEvent		= (pSetOutputCompletedEvent)GetProcAddress(m_hDll, "setOutputCompletedEvent");
	fsetReadMode					= (pSetReadMode)GetProcAddress(m_hDll, "setReadMode");
	fsetKeepNetworkConnection		= (pSetKeepNetworkConnection)GetProcAddress(m_hDll, "setKeepNetworkConnection");
	fgetSDKVersion					= (pGetSDKVersion)GetProcAddress(m_hDll, "getSDKVersion");

	return TRUE;
}

int	CMPosControllerDevices::setReadMode( int mode) {
	return fsetReadMode(m_nBgtId,mode);
}
void CMPosControllerDevices::setKeepNetworkConnection(int enable) {
	fsetKeepNetworkConnection(m_nBgtId, enable);
}
LPCWSTR CMPosControllerDevices::getSDKVersion() {
	return fgetSDKVersion();
}

int CMPosControllerDevices::selectInterface(int interfaceType, LPCWSTR address)
{
	return (m_nBgtId = fselectInterface(interfaceType, address));
}

int CMPosControllerDevices::selectCommandMode(int commandMode)
{
	return fselectCommandMode(m_nBgtId, commandMode);
}

int CMPosControllerDevices::openService()
{
	int ret = fopenService(m_nBgtId);
	if(ret == RES_SUCCESS || ret == RES_ALREADY_OPEN)
		m_nDeviceId = fgetDeviceId(m_nBgtId);

	return ret;
}

int CMPosControllerDevices::openServiceById(int openDeviceId, int timeout)
{
	int ret = fopenServiceById(m_nBgtId, openDeviceId, timeout);
	if(ret == RES_SUCCESS || ret == RES_ALREADY_OPEN)
		m_nDeviceId = fgetDeviceId(m_nBgtId);

	return ret;
}

int CMPosControllerDevices::closeService(int closeTimeout)
{
	return fcloseService(m_nBgtId, closeTimeout);
}

bool CMPosControllerDevices::isOpen()
{
	return fisOpen(m_nBgtId);
}

int CMPosControllerDevices::getDeviceId()
{
	return fgetDeviceId(m_nBgtId);
}

int CMPosControllerDevices::directIO(char* data, int dataLength)
{
	return fdirectIO(m_nBgtId, data, dataLength);
}

int CMPosControllerDevices::sendFile(LPCWSTR fileName)
{
	return fsendFile(m_nBgtId, fileName);
}

int CMPosControllerDevices::setTransaction(int transactionMode)
{
	return fsetTransaction(m_nBgtId, transactionMode);
}

int CMPosControllerDevices::setDataEvent(pfnDataEvent fnDataEventCallback)
{
	return fsetDataEvent(m_nBgtId, fnDataEventCallback);
}

int CMPosControllerDevices::setStatusUpdateEvent(pfnStatusUpdateEvent fnStatusUpdateEventCallback)
{
	return fsetStatusUpdateEvent(m_nBgtId, fnStatusUpdateEventCallback);
}

int CMPosControllerDevices::setOutputCompletedEvent(pfnOutputCompletedEvent fnOutputCompletedEvent)
{
	return fsetOutputCompletedEvent(m_nBgtId, fnOutputCompletedEvent);
}

std::unique_ptr<flutter::EventSink<flutter::EncodableValue>> CMPosControllerDevices::devices_status_event_sink = NULL;
std::unique_ptr<flutter::EventSink<flutter::EncodableValue>> CMPosControllerDevices::devices_data_event_sink = NULL;

void __stdcall CMPosControllerDevices::StatusUpdateEvent(int a_status) {
	if (gh_wnd != nullptr) {
		if (a_status == 1) a_status = 2;
		else if (a_status == 2) a_status = 1;
		else if (a_status == 16) a_status = 8;
		EventSinkData* p_temp = new EventSinkData;
		p_temp->status = a_status;
		p_temp->event_sink = devices_status_event_sink.get();
		// Post the message to the window procedure to handle it in the UI thread
		SendMessage(gh_wnd, STATUS_EVENT_MSG, 0, (LPARAM)p_temp);
	}
}

void __stdcall CMPosControllerDevices::DataEvent(LPCTSTR data) {
	if (gh_wnd != nullptr) {
		EventSinkData* p_temp = new EventSinkData;
		p_temp->data = data;
		p_temp->event_sink = devices_data_event_sink.get();
		// Post the message to the window procedure to handle it in the UI thread
		SendMessage(gh_wnd, DATA_EVENT_MSG, NULL, (LPARAM)p_temp);
	}
}

int	CMPosControllerDevices::openServiceById(const flutter::EncodableValue* a_args) {
	int device_id = 0, time_out = 0, res = 0;
	ParseEnableValueToInt(a_args, &device_id, "device_id");
	ParseEnableValueToInt(a_args, &time_out, "time_out");
	res = openServiceById(device_id, time_out * 1000);
	return res;
}

int	CMPosControllerDevices::closeService(const flutter::EncodableValue* a_args) {
	int time_out = 0, res = 0;
	ParseEnableValueToInt(a_args, &time_out, "time_out");
	res = closeService(time_out * 1000);
	return res;
}

int	CMPosControllerDevices::selectInterface(const flutter::EncodableValue* a_args) {
	int interface_type = 0, res = 0;
	CString address;
	ParseEnableValueToInt(a_args, &interface_type, "interface_type");
	address = ParseEnableValueToString(a_args, "address");
	res = selectInterface(interface_type, address.GetString());
	return res;
}

int	CMPosControllerDevices::selectCommandMode(const flutter::EncodableValue* a_args) {
	int command_mode = 0, res = 0;
	ParseEnableValueToInt(a_args, &command_mode, "command_mode");
	res = selectCommandMode(command_mode);
	return res;
}

int	CMPosControllerDevices::setTransaction(const flutter::EncodableValue* a_args) {
	int transaction = 0;
	ParseEnableValueToInt(a_args, &transaction, "transaction");
	return setTransaction(transaction);
}

int	CMPosControllerDevices::setReadMode(const flutter::EncodableValue* a_args) {
	int read_mode = 0;
	ParseEnableValueToInt(a_args, &read_mode, "read_mode");
	return setReadMode(read_mode);
}

int	CMPosControllerDevices::setKeepNetworkConnection(const flutter::EncodableValue* a_args) {
	int keep_connection = 0;
	ParseEnableValueToInt(a_args, &keep_connection, "keep_connection");
	setKeepNetworkConnection(keep_connection);
	return 1;
}

int CMPosControllerDevices::directIO(const flutter::EncodableValue* a_args) {
	auto args = std::get_if<flutter::EncodableMap>(a_args);
	int data_size = 0;
	std::string send_data;  // CStringA 대신 std::string 사용

	if (args) {
		for (auto it = args->begin(); it != args->end(); it++) {
			if (std::get<std::string>(it->first) == "data_array") {
				if (auto data_array_ptr = std::get_if<flutter::EncodableList>(&it->second)) {
					std::vector<int> data;
					for (const auto& item : *data_array_ptr) {
						if (auto int_ptr = std::get_if<int32_t>(&item)) {
							data.push_back(*int_ptr);
						}
					}

					// 데이터 크기 설정 및 문자열 공간 확보
					data_size = static_cast<int>(data.size());
					send_data.resize(data_size);  // std::string 크기 조정

					// 데이터를 std::string에 복사
					for (int i = 0; i < data_size; i++) {
						send_data[i] = static_cast<char>(data[i]);
					}
				}
			}
		}
	}

	// std::string의 내부 버퍼를 사용
	return directIO(send_data.data(), data_size);
}

std::string CMPosControllerDevices::getSdkVersion() {
	int bufferSize = WideCharToMultiByte(CP_UTF8, 0, getSDKVersion(), -1, nullptr, 0, nullptr, nullptr);
	if (bufferSize == 0) return "";
	std::string result(bufferSize, 0);
	WideCharToMultiByte(CP_UTF8, 0, getSDKVersion(), -1, &result[0], bufferSize, nullptr, nullptr);
	return result;
}


void CMPosControllerDevices::HandleMethodCallDevices(
	const flutter::MethodCall<flutter::EncodableValue>& method_call,
	std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
	if (method_call.method_name().compare("openService") == 0) {
		result->Success(flutter::EncodableValue(openServiceById(method_call.arguments())));
	}
	else if (method_call.method_name().compare("closeService") == 0) {
		result->Success(flutter::EncodableValue(closeService(method_call.arguments())));
	}
	else if (method_call.method_name().compare("selectInterface") == 0) {
		result->Success(flutter::EncodableValue(selectInterface(method_call.arguments())));
	}
	else if (method_call.method_name().compare("selectCommandMode") == 0) {
		result->Success(flutter::EncodableValue(selectCommandMode(method_call.arguments())));
	}
	else if (method_call.method_name().compare("setTransaction") == 0) {
		result->Success(flutter::EncodableValue(setTransaction(method_call.arguments())));
	}
	else if (method_call.method_name().compare("setReadMode") == 0) {
		result->Success(flutter::EncodableValue(setReadMode(method_call.arguments())));
	}
	else if (method_call.method_name().compare("setKeepNetworkConnection") == 0) {
		result->Success(flutter::EncodableValue(setKeepNetworkConnection(method_call.arguments())));
	}
	else if (method_call.method_name().compare("directIO") == 0) {
		result->Success(flutter::EncodableValue(directIO(method_call.arguments())));
	}
	else if (method_call.method_name().compare("isOpen") == 0) {
		result->Success(flutter::EncodableValue((int)isOpen()));
	}
	else if (method_call.method_name().compare("getDeviceId") == 0) {
		result->Success(flutter::EncodableValue((int)getDeviceId()));
	}
	else if (method_call.method_name().compare("isUsbPeripheralPrinter") == 0) {
		result->NotImplemented();
	}
	else if (method_call.method_name().compare("getSdkVersion") == 0) {
		result->Success(flutter::EncodableValue(getSdkVersion()));
	}
	else {
		result->NotImplemented();
	}
}