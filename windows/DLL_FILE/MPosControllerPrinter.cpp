//#include "stdafx.h"
#include "MPosControllerPrinter.h"

//////////////////////////////////////////////////////////////////////////

CMPosControllerPrinter::CMPosControllerPrinter()
: CMPosControllerDevices(_T("MPosControllerPrinter.dll"))
{
	LoadDll();
}

CMPosControllerPrinter::~CMPosControllerPrinter()
{
    if (isOpen())closeService(1000);
}

bool CMPosControllerPrinter::LoadDll()
{ 	
	if(m_hDll == 0)
		return FALSE;

	fprintText						= (pPrintText)GetProcAddress(m_hDll, "printText");
	fprintBitmapFile				= (pPrintBitmapFile)GetProcAddress(m_hDll, "printBitmapFile");
	fprintImageFile					= (pPrintImageFile)GetProcAddress(m_hDll, "printImageFile");
	fprintImage						= (pPrintImage)GetProcAddress(m_hDll, "printImage");
	fprintBase64Image				= (pPrintBase64Image)GetProcAddress(m_hDll, "printBase64Image");

	fprint1DBarcode					= (pPrint1DBarcode)GetProcAddress(m_hDll, ("print1DBarcode"));
	fprintQRCode					= (pPrintQRCode)GetProcAddress(m_hDll, ("printQRCode"));
	fprintPDF417					= (pPrintPDF417)GetProcAddress(m_hDll, ("printPDF417"));
	fprintDataMatrix				= (pPrintDataMatrix)GetProcAddress(m_hDll, ("printDataMatrix"));
	fprintGS1Databar				= (pPrintGS1Databar)GetProcAddress(m_hDll, ("printGS1Databar"));
	fprintGS1DatabarMobile			= (pPrintGS1DatabarMobile)GetProcAddress(m_hDll, ("printGS1DatabarMobile"));
	fprintCompositeSymbology		= (pPrintCompositeSymbology)GetProcAddress(m_hDll, ("printCompositeSymbology"));
	fprintMaxicode					= (pPrintMaxicode)GetProcAddress(m_hDll, ("printMaxicode"));
	fprintAztec						= (pPrintAztec)GetProcAddress(m_hDll, ("printAztec"));

	fsetCharacterset				= (pSetCharacterSet)GetProcAddress(m_hDll, "setCharacterset");
	fsetInternationalCharacterset	= (pSetInternationalCharacterset)GetProcAddress(m_hDll, "setInternationalCharacterset");
	fcutPaper						= (pCutPaper)GetProcAddress(m_hDll, "cutPaper");

	fsetPagemode					= (pSetPagemode)GetProcAddress(m_hDll, "setPagemode");
	fsetPagemodePrintArea			= (pSetPagemodePrintArea)GetProcAddress(m_hDll, "setPagemodePrintArea");
	fsetPagemodeDirection			= (pSetPagemodeDirection)GetProcAddress(m_hDll, "setPagemodeDirection");
	fsetPagemodePosition			= (pSetPagemodePosition)GetProcAddress(m_hDll, "setPagemodePosition");
	fprintLine						= (pPrintLine)GetProcAddress(m_hDll, "printLine");
	fprintBox						= (pPrintBox)GetProcAddress(m_hDll, "printBox");

	fasbEnable						= (pasbEnable)GetProcAddress(m_hDll, "asbEnable");

	fgetModelName					= (pgetModelName)GetProcAddress(m_hDll, "getModelName");
	fgetFirmwareVersion				= (pgetFirmwareVersion)GetProcAddress(m_hDll, "getFirmwareVersion");

	fdisplayString					= (pDisplayString)GetProcAddress(m_hDll, ("displayString"));
	fclearScreen					= (pClearScreen)GetProcAddress(m_hDll, ("clearScreen"));
	fstoreImageFile 				= (pStoreImageFile)GetProcAddress(m_hDll, ("storeImageFile"));
	fdisplayImage					= (pDisplayImage)GetProcAddress(m_hDll, ("displayImage"));
	fclearImage						= (pClearImage)GetProcAddress(m_hDll, ("clearImage"));
	fshowCursor						= (pShowCursor)GetProcAddress(m_hDll, ("showCursor"));

    fopenDrawer                     = (pOpenDrawer)GetProcAddress(m_hDll, ("openDrawer"));
    fcheckPrinterStatus             = (pCheckPrinterStatus)GetProcAddress(m_hDll, ("checkPrinterStatus"));
	return TRUE;
}

int CMPosControllerPrinter::printText(LPCWSTR data, int fontType, int fontWidth, int fontHeight, int bold, int underline, int reverse, int alignment)
{
	return fprintText(m_nBgtId, data, fontType, fontWidth, fontHeight, bold, underline, reverse, alignment);
}

int CMPosControllerPrinter::printBitmapFile(LPCWSTR filename, int width, int alignment, int brightness, BOOL isDithering, BOOL isCompress)
{
	return fprintBitmapFile(m_nBgtId, filename, width, alignment, brightness, isDithering, isCompress);
}

int CMPosControllerPrinter::printImageFile(LPCWSTR filename, int width, int alignment, int threshold, int ditheringType, int compressType)
{
	return fprintImageFile(m_nBgtId, filename, width, alignment, threshold, ditheringType, compressType);
}

int CMPosControllerPrinter::printImage(char* image, int imageLength, int width, int alignment, int threshold, int ditheringType, int compressType)
{
	return fprintImage(m_nBgtId, image, imageLength, width, alignment, threshold, ditheringType, compressType);
}

int CMPosControllerPrinter::printBase64Image(LPCWSTR base64String, int width, int alignment, int threshold, int ditheringType, int compressType)
{
	return fprintBase64Image(m_nBgtId, base64String, width, alignment, threshold, ditheringType, compressType);
}

int CMPosControllerPrinter::print1DBarcode(LPCWSTR data, int symbology, int barWidth, int height, int alignment, int textPosition)
{
	return fprint1DBarcode(m_nBgtId, data, symbology, barWidth, height, alignment, textPosition);
}

int CMPosControllerPrinter::printQRCode(LPCWSTR data, int model, int alignment, int moduleSize, int eccLevel)
{
	return fprintQRCode(m_nBgtId, data, model, alignment, moduleSize, eccLevel);
}

int CMPosControllerPrinter::printPDF417(LPCWSTR data, int symbol, int alignment, int columnNumber, int rowNumber, int moduleWidth, int moduleHeight, int eccLevel)
{
	return fprintPDF417(m_nBgtId, data, symbol, alignment, columnNumber, rowNumber, moduleWidth, moduleHeight, eccLevel);
}

int CMPosControllerPrinter::printDataMatrix(LPCWSTR data, int alignment, int moduleSize)
{
	return fprintDataMatrix(m_nBgtId, data, alignment, moduleSize);
}

int CMPosControllerPrinter::printGS1Databar(LPCWSTR data, int symbol, int alignment, int size)
{
	return fprintGS1Databar(m_nBgtId, data, symbol, alignment, size);
}

int CMPosControllerPrinter::printGS1DatabarMobile(LPCWSTR data, int symbol, int alignment, int moduleWidth, int moduleHeight, int segmentHeight, int separatorHeight)
{
	return fprintGS1DatabarMobile(m_nBgtId, data, symbol, alignment, moduleWidth, moduleHeight, segmentHeight, separatorHeight);
}

int CMPosControllerPrinter::printCompositeSymbology(LPCWSTR data, LPCWSTR cData, int symbol, int cSymbol, int alignment, int size)
{
	return fprintCompositeSymbology(m_nBgtId, data, cData, symbol, cSymbol, alignment, size);
}

int CMPosControllerPrinter::printMaxicode(LPCWSTR data, int mode, int alignment)
{
	return fprintMaxicode(m_nBgtId, data, mode, alignment);
}

int CMPosControllerPrinter::printAztec(LPCWSTR data, int alignment, int moduleSize, int eccLevel, int mode)
{
	return fprintAztec(m_nBgtId, data, alignment, moduleSize, eccLevel, mode);
}

int CMPosControllerPrinter::setCharacterset(int characterset)
{
	return fsetCharacterset(m_nBgtId, characterset);
}

int CMPosControllerPrinter::setInternationalCharacterset(int internationalCharset)
{
	return fsetInternationalCharacterset(m_nBgtId, internationalCharset);
}

int CMPosControllerPrinter::cutPaper(int cutType)
{
	return fcutPaper(m_nBgtId, cutType);
}

int CMPosControllerPrinter::setPagemode(int mode)
{
	return fsetPagemode(m_nBgtId, mode);
}

int CMPosControllerPrinter::setPagemodePrintArea(int x, int y, int width, int height)
{
	return fsetPagemodePrintArea(m_nBgtId, x, y, width, height);
}

int CMPosControllerPrinter::setPagemodeDirection(int direction)
{
	return fsetPagemodeDirection(m_nBgtId, direction);
}

int CMPosControllerPrinter::setPagemodePosition(int x, int y)
{
	return fsetPagemodePosition(m_nBgtId, x, y);
}

int CMPosControllerPrinter::printLine(int x1, int y1, int x2, int y2, int thickness)
{
	return fprintLine(m_nBgtId, x1, y1, x2, y2, thickness);
}

int CMPosControllerPrinter::printBox(int left, int top, int right, int bottom, int thickness)
{
	return fprintBox(m_nBgtId, left, top, right, bottom, thickness);
}

int CMPosControllerPrinter::asbEnable(bool enable)
{
	return fasbEnable(m_nBgtId, enable);
}

LPCTSTR CMPosControllerPrinter::getModelName()
{
	return fgetModelName(m_nBgtId);
}

LPCTSTR CMPosControllerPrinter::getFirmwareVersion()
{
	return fgetFirmwareVersion(m_nBgtId);
}

int CMPosControllerPrinter::displayString(LPCTSTR data, int codePage, int internationalCharacterSet, int line)
{
	return fdisplayString(m_nBgtId, data, codePage, internationalCharacterSet, line);
}

int CMPosControllerPrinter::clearScreen()
{	
	return fclearScreen(m_nBgtId);
}

int CMPosControllerPrinter::storeImageFile(LPCTSTR filename, int width, int imageNumber)
{
	return fstoreImageFile(m_nBgtId, filename, width, imageNumber);
}

int CMPosControllerPrinter::displayImage(int imageNumber, int xPos, int yPos)
{
	return fdisplayImage(m_nBgtId, imageNumber, xPos, yPos);
}

int CMPosControllerPrinter::clearImage(int imageNumber)
{
	return fclearImage(m_nBgtId, imageNumber);
}

int CMPosControllerPrinter::showCursor(int cursor)
{
	return fshowCursor(m_nBgtId, cursor);
}

int CMPosControllerPrinter::openDrawer(int pinNumber, int onTimePulse, int offTimePulse) {
    return fopenDrawer(m_nBgtId, pinNumber, onTimePulse, offTimePulse);
}

int CMPosControllerPrinter::checkPrinterStatus() {
    return fcheckPrinterStatus(m_nBgtId);
}
std::unique_ptr<flutter::EventSink<flutter::EncodableValue>> CMPosControllerPrinter::printer_status_event_sink = NULL;
std::unique_ptr<flutter::EventSink<flutter::EncodableValue>> CMPosControllerPrinter::printer_outputcomplete_event_sink = NULL;

void __stdcall CMPosControllerPrinter::StatusUpdateEvent(int a_status) {
    if (gh_wnd != nullptr) {
        if (a_status == 1) a_status = 2;
        else if (a_status == 2) a_status = 1;
        else if (a_status == 16) a_status = 8;
        EventSinkData* p_temp = new EventSinkData;
        p_temp->status = a_status;
        p_temp->event_sink = printer_status_event_sink.get();
        // Post the message to the window procedure to handle it in the UI thread
        SendMessage(gh_wnd, STATUS_EVENT_MSG, 0, (LPARAM)p_temp);
    }
}

void __stdcall CMPosControllerPrinter::OutputCompleteEvent() {
    if (gh_wnd != nullptr) {
        EventSinkData* p_temp = new EventSinkData;
        p_temp->event_sink = printer_outputcomplete_event_sink.get();
        // Post the message to the window procedure to handle it in the UI thread
        SendMessage(gh_wnd, OUTPUTCOMPLETE_EVENT_MSG, NULL, (LPARAM)p_temp);
    }
}

void CMPosControllerPrinter::HandleMethodCallPrinter(
    const flutter::MethodCall<flutter::EncodableValue>& method_call,
    std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
    CString data, c_data,file_name;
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
    else if (method_call.method_name().compare("printText") == 0) {
        int font_type = 0, font_width = 0, font_height = 0, bold = 0, underline = 0, reverse = 0, alignment = 0;
        data = ParseEnableValueToString(method_call.arguments(), "data");
        ParseEnableValueToInt(method_call.arguments(), &font_type, "font_type");
        ParseEnableValueToInt(method_call.arguments(), &font_width, "font_width");
        ParseEnableValueToInt(method_call.arguments(), &font_height, "font_height");
        ParseEnableValueToInt(method_call.arguments(), &bold, "bold");
        ParseEnableValueToInt(method_call.arguments(), &underline, "underline");
        ParseEnableValueToInt(method_call.arguments(), &reverse, "reverse");
        ParseEnableValueToInt(method_call.arguments(), &alignment, "alignment");
        result->Success(flutter::EncodableValue(printText(data,font_type,font_width,font_height,bold,underline,reverse,alignment)));
    }
    else if (method_call.method_name().compare("setCharacterset") == 0) {
        int character_set = 0;
        ParseEnableValueToInt(method_call.arguments(), &character_set, "character_set");
        result->Success(flutter::EncodableValue(setCharacterset(character_set)));
    }
    else if (method_call.method_name().compare("setInternationalCharacterset") == 0) {
        int character_set = 0;
        ParseEnableValueToInt(method_call.arguments(), &character_set, "character_set");
        result->Success(flutter::EncodableValue(setInternationalCharacterset(character_set)));
    }
    else if (method_call.method_name().compare("setPagemode") == 0) {
        int mode = 0;
        ParseEnableValueToInt(method_call.arguments(), &mode, "mode");
        result->Success(flutter::EncodableValue(setPagemode(mode)));
    }
    else if (method_call.method_name().compare("setPagemodePrintArea") == 0) {
        int x = 0, y = 0, width = 0, height = 0;
        ParseEnableValueToInt(method_call.arguments(), &x, "x");
        ParseEnableValueToInt(method_call.arguments(), &y, "y");
        ParseEnableValueToInt(method_call.arguments(), &width, "width");
        ParseEnableValueToInt(method_call.arguments(), &height, "height");
        result->Success(flutter::EncodableValue(setPagemodePrintArea(x,y,width,height)));
    }
    else if (method_call.method_name().compare("setPagemodeDirection") == 0) {
        int direction = 0;
        ParseEnableValueToInt(method_call.arguments(), &direction, "direction");
        result->Success(flutter::EncodableValue(setPagemodeDirection(direction)));
    }
    else if (method_call.method_name().compare("setPagemodePosition") == 0) {
        int x = 0, y = 0;
        ParseEnableValueToInt(method_call.arguments(), &x, "x");
        ParseEnableValueToInt(method_call.arguments(), &y, "y");
        result->Success(flutter::EncodableValue(setPagemodePosition(x, y)));
    }
    else if (method_call.method_name().compare("printBase64Image") == 0) {
        int width = 0, alignment = 0, threshold = 0, dithering_type = 0, compress_type = 0;
        data = ParseEnableValueToString(method_call.arguments(), "data");
        ParseEnableValueToInt(method_call.arguments(), &width, "width");
        ParseEnableValueToInt(method_call.arguments(), &alignment, "alignment");
        ParseEnableValueToInt(method_call.arguments(), &threshold, "threshold");
        ParseEnableValueToInt(method_call.arguments(), &dithering_type, "dithering_type");
        ParseEnableValueToInt(method_call.arguments(), &compress_type, "compress_type");
        result->Success(flutter::EncodableValue(printBase64Image(data, width, alignment, threshold, dithering_type, compress_type)));
    }
    else if (method_call.method_name().compare("printImageFile") == 0) {
        int width = 0, alignment = 0, threshold = 0, dithering_type = 0, compress_type = 0;
        file_name = ParseEnableValueToString(method_call.arguments(), "file_name");
        ParseEnableValueToInt(method_call.arguments(), &width, "width");
        ParseEnableValueToInt(method_call.arguments(), &alignment, "alignment");
        ParseEnableValueToInt(method_call.arguments(), &threshold, "threshold");
        ParseEnableValueToInt(method_call.arguments(), &dithering_type, "dithering_type");
        ParseEnableValueToInt(method_call.arguments(), &compress_type, "compress_type");
        result->Success(flutter::EncodableValue(printImageFile(file_name, width, alignment, threshold, dithering_type, compress_type)));
    }
    else if (method_call.method_name().compare("print1DBarcode") == 0) {
        int symbol = 0, width = 0, height = 0, alignment = 0, text_position = 0;
        data = ParseEnableValueToString(method_call.arguments(), "data");
        ParseEnableValueToInt(method_call.arguments(), &symbol, "symbol");
        ParseEnableValueToInt(method_call.arguments(), &width, "width");
        ParseEnableValueToInt(method_call.arguments(), &height, "height");
        ParseEnableValueToInt(method_call.arguments(), &alignment, "alignment");
        ParseEnableValueToInt(method_call.arguments(), &text_position, "text_position");
        result->Success(flutter::EncodableValue(print1DBarcode(data, symbol, width, height, alignment, text_position)));
    }
    else if (method_call.method_name().compare("printQRCode") == 0) {
        int model = 0, alignment = 0, module_size = 0, ecc_level = 0;
        data = ParseEnableValueToString(method_call.arguments(), "data");
        ParseEnableValueToInt(method_call.arguments(), &model, "model");
        ParseEnableValueToInt(method_call.arguments(), &alignment, "alignment");
        ParseEnableValueToInt(method_call.arguments(), &module_size, "module_size");
        ParseEnableValueToInt(method_call.arguments(), &ecc_level, "ecc_level");
        result->Success(flutter::EncodableValue(printQRCode(data, model, alignment, module_size, ecc_level)));
    }
    else if (method_call.method_name().compare("printPDF417") == 0) {
        int symbol = 0, alignment = 0, column_number = 0, row_number = 0, module_width = 0, module_height = 0, ecc_level = 0;
        data = ParseEnableValueToString(method_call.arguments(), "data");
        ParseEnableValueToInt(method_call.arguments(), &symbol, "symbol");
        ParseEnableValueToInt(method_call.arguments(), &alignment, "alignment");
        ParseEnableValueToInt(method_call.arguments(), &column_number, "column_number");
        ParseEnableValueToInt(method_call.arguments(), &row_number, "row_number");
        ParseEnableValueToInt(method_call.arguments(), &module_width, "module_width");
        ParseEnableValueToInt(method_call.arguments(), &module_height, "module_height");
        ParseEnableValueToInt(method_call.arguments(), &ecc_level, "ecc_level");
        result->Success(flutter::EncodableValue(printPDF417(data, symbol, alignment, column_number, row_number, module_width, module_height, ecc_level)));
    }
    else if (method_call.method_name().compare("printDataMatrix") == 0) {
        int module_size = 0, alignment = 0;
        data = ParseEnableValueToString(method_call.arguments(), "data");
        ParseEnableValueToInt(method_call.arguments(), &module_size, "module_size");
        ParseEnableValueToInt(method_call.arguments(), &alignment, "alignment");
        result->Success(flutter::EncodableValue(printDataMatrix(data, module_size, alignment)));
    }
    else if (method_call.method_name().compare("printGS1Databar") == 0) {
        int symbol = 0, size = 0, alignment = 0;
        data = ParseEnableValueToString(method_call.arguments(), "data");
        ParseEnableValueToInt(method_call.arguments(), &symbol, "symbol");
        ParseEnableValueToInt(method_call.arguments(), &size, "size");
        ParseEnableValueToInt(method_call.arguments(), &alignment, "alignment");
        result->Success(flutter::EncodableValue(printGS1Databar(data, symbol, size, alignment)));
    }
    else if (method_call.method_name().compare("printGS1DatabarMobile") == 0) {
        int symbol = 0, module_width = 0, module_height = 0, segment_height = 0, separator_height = 0, alignment = 0;
        int len = ParseEnableValueToStringLength(method_call.arguments(), "data");
        int c_len = ParseEnableValueToStringLength(method_call.arguments(), "c_data");
        if (len > 0)
        {
            data = ParseEnableValueToString(method_call.arguments(), "data");
        }
        else if (c_len > 0) {
            data = ParseEnableValueToString(method_call.arguments(), "c_data");
        }
        
        ParseEnableValueToInt(method_call.arguments(), &symbol, "symbol");
        ParseEnableValueToInt(method_call.arguments(), &module_width, "module_width");
        ParseEnableValueToInt(method_call.arguments(), &module_height, "module_height");
        ParseEnableValueToInt(method_call.arguments(), &segment_height, "segment_height");
        ParseEnableValueToInt(method_call.arguments(), &separator_height, "separator_height");
        ParseEnableValueToInt(method_call.arguments(), &alignment, "alignment");
        result->Success(flutter::EncodableValue(printGS1DatabarMobile(data, symbol, module_width, module_height, segment_height, separator_height, alignment)));
    }
    else if (method_call.method_name().compare("printCompositeSymbology") == 0) {
        int symbol = 0, c_symbol = 0, size = 0, alignment = 0;
        data = ParseEnableValueToString(method_call.arguments(), "data");
        c_data = ParseEnableValueToString(method_call.arguments(), "c_data");
        
        ParseEnableValueToInt(method_call.arguments(), &symbol, "symbol");
        ParseEnableValueToInt(method_call.arguments(), &c_symbol, "c_symbol");
        ParseEnableValueToInt(method_call.arguments(), &size, "size");
        ParseEnableValueToInt(method_call.arguments(), &alignment, "alignment");
        result->Success(flutter::EncodableValue(printCompositeSymbology(data, c_data, symbol, c_symbol, alignment, size)));
    }
    else if (method_call.method_name().compare("printMaxicode") == 0) {
        int mode = 0, alignment = 0;
        data = ParseEnableValueToString(method_call.arguments(), "data");
        ParseEnableValueToInt(method_call.arguments(), &mode, "mode");
        ParseEnableValueToInt(method_call.arguments(), &alignment, "alignment");
        result->Success(flutter::EncodableValue(printMaxicode(data, mode, alignment)));
    }
    else if (method_call.method_name().compare("printAztec") == 0) {
        int module_size = 0, ecc_level = 0, mode = 0, alignment = 0;
        data = ParseEnableValueToString(method_call.arguments(), "data");
        ParseEnableValueToInt(method_call.arguments(), &module_size, "module_size");
        ParseEnableValueToInt(method_call.arguments(), &ecc_level, "ecc_level");
        ParseEnableValueToInt(method_call.arguments(), &mode, "mode");
        ParseEnableValueToInt(method_call.arguments(), &alignment, "alignment");
        result->Success(flutter::EncodableValue(printAztec(data, alignment,module_size,ecc_level,mode)));
    }
    else if (method_call.method_name().compare("printLine") == 0) {
        int x1 = 0, y1 = 0, x2 = 0, y2 = 0, thickness = 0;
        ParseEnableValueToInt(method_call.arguments(), &x1, "x1");
        ParseEnableValueToInt(method_call.arguments(), &y1, "y1");
        ParseEnableValueToInt(method_call.arguments(), &x2, "x2");
        ParseEnableValueToInt(method_call.arguments(), &y2, "y2");
        ParseEnableValueToInt(method_call.arguments(), &thickness, "thickness");
        result->Success(flutter::EncodableValue(printLine(x1, y1, x2, y2, thickness)));
    }
    else if (method_call.method_name().compare("printBox") == 0) {
        int left = 0, top = 0, right = 0, bottom = 0, thickness = 0;
        ParseEnableValueToInt(method_call.arguments(), &left, "left");
        ParseEnableValueToInt(method_call.arguments(), &top, "top");
        ParseEnableValueToInt(method_call.arguments(), &right, "right");
        ParseEnableValueToInt(method_call.arguments(), &bottom, "bottom");
        ParseEnableValueToInt(method_call.arguments(), &thickness, "thickness");
        result->Success(flutter::EncodableValue(printLine(left, top, right, bottom, thickness)));
    }
    else if (method_call.method_name().compare("cutPaper") == 0) {
        int cut_type = 0 ;
        ParseEnableValueToInt(method_call.arguments(), &cut_type, "cut_type");
        result->Success(flutter::EncodableValue(cutPaper(cut_type)));
    }
    else if (method_call.method_name().compare("openDrawer") == 0) {
        int pin_number = 0, on_time = 0, off_time = 0;
        ParseEnableValueToInt(method_call.arguments(), &pin_number, "pin_number");
        ParseEnableValueToInt(method_call.arguments(), &on_time, "on_time");
        ParseEnableValueToInt(method_call.arguments(), &off_time, "off_time");
        result->Success(flutter::EncodableValue(openDrawer(pin_number, on_time, off_time)));
    }
    else if (method_call.method_name().compare("getModelName") == 0) {
        std::string res = ConvertToString(getModelName());
        size_t pos = res.find('\0');
        if (pos != std::string::npos) {
            res.erase(pos, 1);
        }
        result->Success(flutter::EncodableValue(res));
    }
    else if (method_call.method_name().compare("getFirmwareVersion") == 0) {
        std::string res = ConvertToString(getFirmwareVersion());
        size_t pos = res.find('\0');
        if (pos != std::string::npos) {
            res.erase(pos, 1);
        }
        result->Success(flutter::EncodableValue(res));
    }
    else if (method_call.method_name().compare("asbEnable") == 0) {
        int enable = 0;
        ParseEnableValueToInt(method_call.arguments(), &enable, "enable");
        enable = asbEnable(enable);
        if (enable == 1) enable = 2;
        else if (enable == 2) enable = 1;
        else if (enable == 16) enable = 8;
        result->Success(flutter::EncodableValue(enable));
    }
    else if (method_call.method_name().compare("checkPrinterStatus") == 0) {
        result->Success(flutter::EncodableValue(checkPrinterStatus()));
    }
    else if (method_call.method_name().compare("displayString") == 0) {
        int character_set = 0, international_character_set = 0, line = 0;
        data = ParseEnableValueToString(method_call.arguments(), "data");
        ParseEnableValueToInt(method_call.arguments(), &character_set, "character_set");
        ParseEnableValueToInt(method_call.arguments(), &international_character_set, "international_character_set");
        ParseEnableValueToInt(method_call.arguments(), &line, "line");
        result->Success(flutter::EncodableValue(displayString(data, character_set, international_character_set, line)));
    }
    else if (method_call.method_name().compare("clearScreen") == 0) {
        result->Success(flutter::EncodableValue(clearScreen()));
    }
    else if (method_call.method_name().compare("storeImageFile") == 0) {
        int width = 0, image_number = 0;
        file_name = ParseEnableValueToString(method_call.arguments(), "file_name");
        ParseEnableValueToInt(method_call.arguments(), &width, "width");
        ParseEnableValueToInt(method_call.arguments(), &image_number, "image_number");
        result->Success(flutter::EncodableValue(storeImageFile(file_name,width,image_number)));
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
    else if (method_call.method_name().compare("printPDFFile") == 0) {
        int width = 0, alignment = 0, start_page = 0, end_page = 0, threshold = 0, dithering_type = 0, compress_type = 0;
        file_name = ParseEnableValueToString(method_call.arguments(), "file_name");
        ParseEnableValueToInt(method_call.arguments(), &width, "width");
        ParseEnableValueToInt(method_call.arguments(), &alignment, "alignment");
        ParseEnableValueToInt(method_call.arguments(), &start_page, "start_page");
        ParseEnableValueToInt(method_call.arguments(), &end_page, "end_page");
        ParseEnableValueToInt(method_call.arguments(), &threshold, "threshold");
        ParseEnableValueToInt(method_call.arguments(), &dithering_type, "dithering_type");
        ParseEnableValueToInt(method_call.arguments(), &compress_type, "compress_type");
        result->NotImplemented();
        }
    else if (method_call.method_name().compare("storeBase64Image") == 0) {
        int width = 0, image_number = 0;
        data = ParseEnableValueToString(method_call.arguments(), "data");
        ParseEnableValueToInt(method_call.arguments(), &width, "width");
        ParseEnableValueToInt(method_call.arguments(), &image_number, "image_number");
        result->NotImplemented();
        }
    else if (method_call.method_name().compare("getStatisticsData") == 0) {
        result->NotImplemented();
    }
    else if (method_call.method_name().compare("checkBattStatus") == 0) {
        result->NotImplemented();
    }
    else if (method_call.method_name().compare("msrReady") == 0) {
        result->NotImplemented();
    }
    else if (method_call.method_name().compare("getTrack1Data") == 0) {
        result->NotImplemented();
    }
    else if (method_call.method_name().compare("getTrack2Data") == 0) {
        result->NotImplemented();
    }
    else if (method_call.method_name().compare("getTrack3Data") == 0) {
        result->NotImplemented();
    }
    else if (method_call.method_name().compare("powerUpSCR") == 0) {
        result->NotImplemented();
    }
    else if (method_call.method_name().compare("powerDownSCR") == 0) {
        result->NotImplemented();
    }
    else if (method_call.method_name().compare("setSCROperationMode") == 0) {
        result->NotImplemented();
    }
    else if (method_call.method_name().compare("setSCRCardType") == 0) {
        result->NotImplemented();
    }
    else if (method_call.method_name().compare("exchangeSCRData") == 0) {
        result->NotImplemented();
    }
    else if (method_call.method_name().compare("getSCRCardStatus") == 0) {
        result->NotImplemented();
    }
    else {
        result->NotImplemented();
    }
}