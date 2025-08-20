//////////////////////////////////////////////////////////////////////////
//Export Function
#if _MSC_VER >= 1000
#pragma once
#endif // _MSC_VER >= 1000
#include "mPOSConst.h"

typedef int	 (__stdcall *pSelectInterface)(int interfaceType, LPCWSTR address);
typedef int  (__stdcall *pSelectCommandMode)(int bgtId, int commandMode);
typedef int  (__stdcall *pOpenService)(int bgtId);
typedef int  (__stdcall *pOpenServiceById)(int bgtId, int openDeviceId, int timeout);
typedef int  (__stdcall *pCloseService)(int bgtId, int timeout);
typedef bool (__stdcall *pIsOpen)(int bgtId);
typedef int  (__stdcall *pGetDeviceId)(int bgtId);
typedef int  (__stdcall *pDirectIO)(int bgtId, char* data, int dataLength);
typedef int  (__stdcall *pSendFile)(int bgtId, LPCWSTR fileName);
typedef int	(__stdcall* pSetTransaction)(int bgtId, int transactionMode);
typedef int	(__stdcall* pSetReadMode)(int bgtId, int mode);							
typedef void(__stdcall* pSetKeepNetworkConnection)(int bgtId, int enable);			
typedef LPCWSTR (__stdcall *pGetSDKVersion)();											
typedef int (__stdcall *pSetDataEvent)(int bgtId, pfnDataEvent fnDataEventCallback);
typedef int (__stdcall *pSetStatusUpdateEvent)(int bgtId, pfnStatusUpdateEvent fnStatusUpdateEvent);
typedef int (__stdcall *pSetOutputCompletedEvent)(int bgtId, pfnOutputCompletedEvent fnOutputCompletedEvent);

class CMPosControllerDevices
{
public:
	CMPosControllerDevices();
	CMPosControllerDevices(const CString& strFileName);
	virtual ~CMPosControllerDevices();
	
	int		selectInterface(int interfaceType, LPCWSTR address);
	int		selectCommandMode(int commandMode);
	int		openService();
	int		openServiceById(int openDeviceId, int timeout);
	int		closeService(int closeTimeout);
	bool	isOpen();
	int		getDeviceId();
	int		directIO(char* data, int dataLength);
	int		sendFile(LPCWSTR);
	int		setTransaction(int transactionMode);
	int		setReadMode(int mode);
	void	setKeepNetworkConnection(int enable);
	LPCWSTR getSDKVersion();
	int		setDataEvent(pfnDataEvent fnDataEventCallback);
	int		setStatusUpdateEvent(pfnStatusUpdateEvent fnStatusUpdateEventCallback);
	int		setOutputCompletedEvent(pfnOutputCompletedEvent fnOutputCompletedEvent);

public:
	int		openServiceById(const flutter::EncodableValue* a_args);
	int		closeService(const flutter::EncodableValue* a_args);
	int		selectInterface(const flutter::EncodableValue* a_args);
	int		selectCommandMode(const flutter::EncodableValue* a_args);
	int		setTransaction(const flutter::EncodableValue* a_args);
	int		setReadMode(const flutter::EncodableValue* a_args);
	int		setKeepNetworkConnection(const flutter::EncodableValue* a_args);
	int		directIO(const flutter::EncodableValue* a_args);
	std::string getSdkVersion();
public:
	void HandleMethodCallDevices(
		const flutter::MethodCall<flutter::EncodableValue>& method_call,
		std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result);
	// Event Sink
	static std::unique_ptr<flutter::EventSink<flutter::EncodableValue>> devices_status_event_sink;
	static std::unique_ptr<flutter::EventSink<flutter::EncodableValue>> devices_data_event_sink;

	static void __stdcall StatusUpdateEvent(int a_status);
	static void __stdcall DataEvent(LPCTSTR data);
protected:
	HMODULE	m_hDll;
	int 	m_nBgtId;
	int 	m_nDeviceId;

private:
	void UnloadDll();
	bool LoadDll(const CString& strFileName);

	pSelectInterface				fselectInterface;
	pSelectCommandMode				fselectCommandMode;
	pOpenService					fopenService;
	pOpenServiceById				fopenServiceById;
	pCloseService					fcloseService;
	pIsOpen							fisOpen;
	pGetDeviceId					fgetDeviceId;
	pDirectIO						fdirectIO;
	pSendFile						fsendFile;
	pSetTransaction					fsetTransaction;
	pSetDataEvent					fsetDataEvent;
	pSetStatusUpdateEvent			fsetStatusUpdateEvent;
	pSetOutputCompletedEvent		fsetOutputCompletedEvent;
	pSetReadMode					fsetReadMode;
	pSetKeepNetworkConnection		fsetKeepNetworkConnection;
	pGetSDKVersion					fgetSDKVersion;

	

};

