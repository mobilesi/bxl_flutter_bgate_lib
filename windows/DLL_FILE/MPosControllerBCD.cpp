////#include "stdafx.h"
#include "MPosControllerBCD.h"

//////////////////////////////////////////////////////////////////////////

CMPosControllerBCD::CMPosControllerBCD()
: CMPosControllerDevices(_T("MPosControllerBCD.dll"))
{
	LoadDll();
}

CMPosControllerBCD::~CMPosControllerBCD()
{
	if (isOpen())closeService(1000);
}
bool CMPosControllerBCD::LoadDll()
{ 	
	if(m_hDll == 0)
		return FALSE;
	
	fdisplayString	= (pDisplayString)GetProcAddress(m_hDll, ("displayString"));
	fclearScreen	= (pClearScreen)GetProcAddress(m_hDll, ("clearScreen"));
	fstoreImageFile = (pStoreImageFile)GetProcAddress(m_hDll, ("storeImageFile"));
	fdisplayImage	= (pDisplayImage)GetProcAddress(m_hDll, ("displayImage"));
	fclearImage		= (pClearImage)GetProcAddress(m_hDll, ("clearImage"));
	fshowCursor		= (pShowCursor)GetProcAddress(m_hDll, ("showCursor"));

	return TRUE;
}

int CMPosControllerBCD::displayString(LPCTSTR data, int codePage, int internationalCharacterSet, int line)
{
	return fdisplayString(m_nBgtId, data, codePage, internationalCharacterSet, line);
}

int CMPosControllerBCD::clearScreen()
{	
	return fclearScreen(m_nBgtId);
}

int CMPosControllerBCD::storeImageFile(LPCTSTR filename, int width, int imageNumber)
{
	return fstoreImageFile(m_nBgtId, filename, width, imageNumber);
}

int CMPosControllerBCD::displayImage(int imageNumber, int xPos, int yPos)
{
	return fdisplayImage(m_nBgtId, imageNumber, xPos, yPos);
}

int CMPosControllerBCD::clearImage(int imageNumber)
{
	return fclearImage(m_nBgtId, imageNumber);
}

int CMPosControllerBCD::showCursor(int cursor)
{
	return fshowCursor(m_nBgtId, cursor);
}

void CMPosControllerBCD::HandleMethodCallBCD(
	const flutter::MethodCall<flutter::EncodableValue>& method_call,
	std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
	CString data;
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
	else if (method_call.method_name().compare("displayString") == 0) {
		int character_set = 0, international_character_set = 0, line = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &character_set, "character_set");
		ParseEnableValueToInt(method_call.arguments(), &international_character_set, "international_character_set");
		ParseEnableValueToInt(method_call.arguments(), &line, "line");
		int res = displayString(data, character_set, international_character_set, line);
		result->Success(flutter::EncodableValue(res));
	}
	else if (method_call.method_name().compare("clearScreen") == 0) {
		result->Success(flutter::EncodableValue(clearScreen()));
	}
	else if (method_call.method_name().compare("storeImageFile") == 0) {
		int width = 0, image_number = 0;
		data = ParseEnableValueToString(method_call.arguments(), "file_name");
		ParseEnableValueToInt(method_call.arguments(), &width, "width");
		ParseEnableValueToInt(method_call.arguments(), &image_number, "image_number");
		result->Success(flutter::EncodableValue(storeImageFile(data, width, image_number)));
	}
	else if (method_call.method_name().compare("displayImage") == 0) {
		int x_pos = 0, y_pos = 0, image_number = 0;
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &image_number, "image_number");
		result->Success(flutter::EncodableValue(displayImage(x_pos, y_pos, image_number)));
	}
	else if (method_call.method_name().compare("clearImage") == 0) {
		int image_number = 0;
		ParseEnableValueToInt(method_call.arguments(), &image_number, "image_number");
		result->Success(flutter::EncodableValue(clearImage(image_number)));
	}
	else if (method_call.method_name().compare("showCursor") == 0) {
		int show_cursor = 0;
		ParseEnableValueToInt(method_call.arguments(), &show_cursor, "show_cursor");
		result->Success(flutter::EncodableValue(showCursor(show_cursor)));
	}
	else if (method_call.method_name().compare("storeBase64Image") == 0) {
		int width = 0, image_number = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &width, "width");
		ParseEnableValueToInt(method_call.arguments(), &image_number, "image_number");
		result->NotImplemented();
	}
	else {
		result->NotImplemented();
	}
}