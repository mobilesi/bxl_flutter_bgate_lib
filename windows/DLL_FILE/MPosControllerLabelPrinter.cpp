//#include"stdafx.h"
#include "MPosControllerLabelPrinter.h"

//////////////////////////////////////////////////////////////////////////

CMPosControllerLabelPrinter::CMPosControllerLabelPrinter()
: CMPosControllerDevices(_T("MPosControllerLabelPrinter.dll"))
{
	LoadDll();
}

CMPosControllerLabelPrinter::~CMPosControllerLabelPrinter()
{
	if (isOpen())closeService(1000);
}

bool CMPosControllerLabelPrinter::LoadDll()
{ 	
	if(m_hDll == 0)
		return FALSE;
	fCheckPrinterStatus		= (pCheckPrinterStatus)GetProcAddress(m_hDll, ("checkPrinterStatus"));
	fPrintBuffer			= (pPrintBuffer)GetProcAddress(m_hDll, ("printBuffer"));
	fPrintRawData			= (pPrintRawData)GetProcAddress(m_hDll, ("printRawData"));
	fDrawTextDeviceFont		= (pDrawTextDeviceFont)GetProcAddress(m_hDll, ("drawTextDeviceFont"));
	fDrawTextVectorFont		= (pDrawTextVectorFont)GetProcAddress(m_hDll, ("drawTextVectorFont"));
	
	fDrawBarcode1D			= (pDrawBarcode1D)GetProcAddress(m_hDll, ("drawBarcode1D"));
	fDrawBarcodeMaxiCode	= (pDrawBarcodeMaxiCode)GetProcAddress(m_hDll, ("drawBarcodeMaxiCode"));
	fDrawBarcodePDF417		= (pDrawBarcodePDF417)GetProcAddress(m_hDll, ("drawBarcodePDF417"));
	fDrawBarcodeQRCode		= (pDrawBarcodeQRCode)GetProcAddress(m_hDll, ("drawBarcodeQRCode"));
	fDrawBarcodeDataMatrix	= (pDrawBarcodeDataMatrix)GetProcAddress(m_hDll, ("drawBarcodeDataMatrix"));
	fDrawBarcodeAztec		= (pDrawBarcodeAztec)GetProcAddress(m_hDll, ("drawBarcodeAztec"));
	fDrawBarcodeCode49		= (pDrawBarcodeCode49)GetProcAddress(m_hDll, ("drawBarcodeCode49"));
	fDrawBarcodeCodaBlock	= (pDrawBarcodeCodaBlock)GetProcAddress(m_hDll, ("drawBarcodeCodaBlock"));
	fDrawBarcodeMicroPDF	= (pDrawBarcodeMicroPDF)GetProcAddress(m_hDll, ("drawBarcodeMicroPDF"));
	fDrawBarcodeIMB			= (pDrawBarcodeIMB)GetProcAddress(m_hDll, ("drawBarcodeIMB"));
	fDrawBarcodeMSI			= (pDrawBarcodeMSI)GetProcAddress(m_hDll, ("drawBarcodeMSI"));
	fDrawBarcodePlessey		= (pDrawBarcodePlessey)GetProcAddress(m_hDll, ("drawBarcodePlessey"));
	fDrawBarcodeTLC39		= (pDrawBarcodeTLC39)GetProcAddress(m_hDll, ("drawBarcodeTLC39"));
	fDrawBarcodeRSS			= (pDrawBarcodeRSS)GetProcAddress(m_hDll, ("drawBarcodeRSS"));

	fDrawBlock				= (pDrawBlock)GetProcAddress(m_hDll, ("drawBlock"));
	fDrawCircle				= (pDrawCircle)GetProcAddress(m_hDll, ("drawCircle"));
	fDrawImageFile			= (pDrawImageFile)GetProcAddress(m_hDll, ("drawImageFile"));
	fDrawBase64Image		= (pDrawBase64Image)GetProcAddress(m_hDll, ("drawBase64Image"));

	fSetCharacterset		= (pSetCharacterset)GetProcAddress(m_hDll, ("setCharacterset"));
	fSetPrintingType		= (pSetPrintingType)GetProcAddress(m_hDll, ("setPrintingType"));
	fSetMargin				= (pSetMargin)GetProcAddress(m_hDll, ("setMargin"));
	fSetLength				= (pSetLength)GetProcAddress(m_hDll, ("setLength"));
	fSetWidth				= (pSetWidth)GetProcAddress(m_hDll, ("setWidth"));
	fSetSpeed				= (pSetSpeed)GetProcAddress(m_hDll, ("setSpeed"));
	fSetDensity				= (pSetDensity)GetProcAddress(m_hDll, ("setDensity"));
	fSetOrientation			= (pSetOrientation)GetProcAddress(m_hDll, ("setOrientation"));
	fSetOffset				= (pSetOffset)GetProcAddress(m_hDll, ("setOffset"));
	fSetCuttingPosition		= (pSetCuttingPosition)GetProcAddress(m_hDll, ("setCuttingPosition"));
	fSetAutoCutter			= (pSetAutoCutter)GetProcAddress(m_hDll, ("setAutoCutter"));
	
	fSetRewinder			= (pSetRewinder)GetProcAddress(m_hDll, ("setRewinder"));
	fSetupRFID				= (pSetupRFID)GetProcAddress(m_hDll, ("setupRFID"));
	fSetEPCDataStructure	= (pSetEPCDataStructure)GetProcAddress(m_hDll, ("setEPCDataStructure"));
	fSetRFIDPosition		= (pSetRFIDPosition)GetProcAddress(m_hDll, ("setRFIDPosition"));
	fCalibrateRFID			= (pCalibrateRFID)GetProcAddress(m_hDll, ("calibrateRFID"));
	fWriteRFID				= (pWriteRFID)GetProcAddress(m_hDll, ("writeRFID"));
	fSetRFIDPassword		= (pSetRFIDPassword)GetProcAddress(m_hDll, ("setRFIDPassword"));
	fLockRFID				= (pLockRFID)GetProcAddress(m_hDll, ("lockRFID"));

	fGetModelName			= (pGetModelName)GetProcAddress(m_hDll, ("getModelName"));
	fGetFirmwareVersion		= (pGetFirmwareVersion)GetProcAddress(m_hDll, ("getFirmwareVersion"));
	fGetPrinterDPI			= (pGetPrinterDPI)GetProcAddress(m_hDll, ("getPrinterDPI"));
	fGetMaxWidth			= (pGetMaxWidth)GetProcAddress(m_hDll, ("getMaxWidth"));
	fGetSupportedSpeeds		= (pGetSupportedSpeeds)GetProcAddress(m_hDll, ("getSupportedSpeeds"));
	fGetStatisticsData		= (pGetStatisticsData)GetProcAddress(m_hDll, ("getStatisticsData"));
	return TRUE;
}
int CMPosControllerLabelPrinter::checkPrinterStatus()
{
	return fCheckPrinterStatus(m_nBgtId);
}

int CMPosControllerLabelPrinter::printRawData(char* rawData, int rawDataLength)
{
	return fPrintRawData(m_nBgtId, rawData,	rawDataLength);
}

int CMPosControllerLabelPrinter::printBuffer(int numberOfcopies)
{
	return fPrintBuffer(m_nBgtId, numberOfcopies);
}

int CMPosControllerLabelPrinter::drawTextDeviceFont(LPCTSTR data, int xPos, int yPos, char fontSelection, int fontWidth,
													int fontHeight, int rightSpace, int rotation, BOOL reverse, BOOL bold, BOOL rightToLeft, int alignment)
{
	return fDrawTextDeviceFont(m_nBgtId, data, xPos, yPos, fontSelection, fontWidth, fontHeight, rightSpace, rotation, reverse, bold, rightToLeft, alignment);
}

int CMPosControllerLabelPrinter::drawTextVectorFont(LPCTSTR data, int xPos, int yPos, char fontSelection, int fontWidth,
													int fontHeight, int rightSpace, int rotation, BOOL reverse, BOOL bold, BOOL italic, BOOL rightToLeft, int alignment)
{
	return fDrawTextVectorFont(m_nBgtId, data, xPos, yPos, fontSelection, fontWidth, fontHeight, rightSpace, rotation, reverse, bold, italic, rightToLeft, alignment);
}

int CMPosControllerLabelPrinter::drawBarcode1D(LPCTSTR data, int xPos, int yPos, int barcodeType,
											   int widthNarrow, int widthWide, int height, int hri, int quietZoneWidth, int rotation)
{
	return fDrawBarcode1D(m_nBgtId, data, xPos, yPos, barcodeType, widthNarrow, widthWide, height, hri, quietZoneWidth, rotation);
}

int CMPosControllerLabelPrinter::drawBarcodeMaxiCode(LPCTSTR data, int xPos, int yPos, int mode)
{
	return fDrawBarcodeMaxiCode(m_nBgtId, data, xPos, yPos, mode);
}

int CMPosControllerLabelPrinter::drawBarcodePDF417(LPCTSTR data, int xPos, int yPos, int rowCount, int columnCount, int eccLevel, int dataCompressionMethod, BOOL hri, int startPosition, int moduleWidth, int barHeight, int rotation)
{
	return fDrawBarcodePDF417(m_nBgtId, data, xPos, yPos, rowCount, columnCount, eccLevel, dataCompressionMethod, hri, startPosition, moduleWidth, barHeight, rotation);
}

int CMPosControllerLabelPrinter::drawBarcodeQRCode(LPCTSTR data, int xPos, int yPos, int size, int model, int eccLevel, int rotation)
{
	return fDrawBarcodeQRCode(m_nBgtId, data, xPos, yPos, size, model, eccLevel, rotation);
}

int CMPosControllerLabelPrinter::drawBarcodeDataMatrix(LPCTSTR data, int xPos, int yPos, int size, BOOL reverse, int rotation)
{
	return fDrawBarcodeDataMatrix(m_nBgtId, data, xPos, yPos, size, reverse, rotation);
}

int CMPosControllerLabelPrinter::drawBarcodeAztec(LPCTSTR data, int xPos, int yPos, int size, BOOL extendedChannel, int eccLevel, BOOL menuSymbol, int numberOfSymbols, LPCTSTR optionalID, int rotation)
{
	return fDrawBarcodeAztec(m_nBgtId, data, xPos, yPos, size, extendedChannel, eccLevel, menuSymbol, numberOfSymbols, optionalID, rotation);
}

int CMPosControllerLabelPrinter::drawBarcodeCode49(LPCTSTR data, int xPos, int yPos, int widthNarrow, int widthWide, int height, int hri, int startingMode, int rotation)
{
	return fDrawBarcodeCode49(m_nBgtId, data, xPos, yPos, widthNarrow, widthWide, height, hri, startingMode, rotation);
}

int CMPosControllerLabelPrinter::drawBarcodeCodaBlock(LPCTSTR data, int xPos, int yPos, int widthNarrow, int widthWide, int height, BOOL securityLevel, int dataColumns, char mode, int encode)
{
	return fDrawBarcodeCodaBlock(m_nBgtId, data, xPos, yPos, widthNarrow, widthWide, height, securityLevel, dataColumns, mode, encode);
}

int CMPosControllerLabelPrinter::drawBarcodeMicroPDF(LPCTSTR data, int xPos, int yPos, int moduleWidth, int height, int mode, int rotation)
{
	return fDrawBarcodeMicroPDF(m_nBgtId, data, xPos, yPos, moduleWidth, height, mode, rotation);
}

int CMPosControllerLabelPrinter::drawBarcodeIMB(LPCTSTR data, int xPos, int yPos, BOOL hri, int rotation)
{
	return fDrawBarcodeIMB(m_nBgtId, data, xPos, yPos, hri, rotation);
}

int CMPosControllerLabelPrinter::drawBarcodeMSI(LPCTSTR data, int xPos, int yPos, int widthNarrow, int widthWide, int height, int checkDigit, BOOL printCheckDigit, int hri, int rotation)
{
	return fDrawBarcodeMSI(m_nBgtId, data, xPos, yPos, widthNarrow, widthWide, height, checkDigit, printCheckDigit, hri, rotation);
}

int CMPosControllerLabelPrinter::drawBarcodePlessey(LPCTSTR data, int xPos, int yPos, int widthNarrow, int widthWide, int height, BOOL printCheckDigit, int hri, int rotation)
{
	return fDrawBarcodePlessey(m_nBgtId, data, xPos, yPos, widthNarrow, widthWide, height, printCheckDigit, hri, rotation);
}

int CMPosControllerLabelPrinter::drawBarcodeTLC39(LPCTSTR data, int xPos, int yPos, int widthNarrow, int widthWide, int height, int rowHeightOfMicroPDF417, int narrowWidthOfMicroPDF417, int rotation)
{
	return fDrawBarcodeTLC39(m_nBgtId, data, xPos, yPos, widthNarrow, widthWide, height, rowHeightOfMicroPDF417, narrowWidthOfMicroPDF417, rotation);
}

int CMPosControllerLabelPrinter::drawBarcodeRSS(LPCTSTR data, int xPos, int yPos, int barcodeType, int magnification, int separatorHeight, int height, int segmentWidth, int rotation)
{
	return fDrawBarcodeRSS(m_nBgtId, data, xPos, yPos, barcodeType, magnification, separatorHeight, height, segmentWidth, rotation);
}

int CMPosControllerLabelPrinter::drawBlock(int startPosX, int startPosY, int endPosX, int endPosY, LPCTSTR option, int thickness)
{
	return fDrawBlock(m_nBgtId, startPosX, startPosY, endPosX, endPosY, option, thickness);
}

int CMPosControllerLabelPrinter::drawCircle(int startPosX, int startPosY, int size, int multiplier)
{
	return fDrawCircle(m_nBgtId, startPosX, startPosY, size, multiplier);
}

int CMPosControllerLabelPrinter::drawImageFile(LPCTSTR fileName, int startPosX, int startPosY, int width, int threshold, int ditheringType, int compressType)
{
	return fDrawImageFile(m_nBgtId, fileName, startPosX, startPosY, width, threshold, ditheringType, compressType);
}

int CMPosControllerLabelPrinter::drawBase64Image(LPCTSTR base64String, int startPosX, int startPosY, int width, int threshold, int dithering, int compressType)
{
	return fDrawBase64Image(m_nBgtId, base64String, startPosX, startPosY, width, threshold, dithering, compressType);
}

int CMPosControllerLabelPrinter::setCharacterset(int characterset, int internationalCharset)
{
	return fSetCharacterset(m_nBgtId, characterset, internationalCharset);
}

int CMPosControllerLabelPrinter::setPrintingType(char printingType)
{
	return fSetPrintingType(m_nBgtId, printingType);
}

int CMPosControllerLabelPrinter::setMargin(int horizontalMargin, int verticalMargin)
{
	return fSetMargin(m_nBgtId, horizontalMargin, verticalMargin);
}

int CMPosControllerLabelPrinter::setLength(int labelLength, int gapLength, LPCTSTR mediaType, int offsetLength)
{
	return fSetLength(m_nBgtId, labelLength, gapLength, mediaType, offsetLength);
}

int CMPosControllerLabelPrinter::setWidth(int labelWidth)
{
	return fSetWidth(m_nBgtId, labelWidth);
}

int CMPosControllerLabelPrinter::setSpeed(int speed)
{
	return fSetSpeed(m_nBgtId, speed);
}

int CMPosControllerLabelPrinter::setDensity(int density)
{
	return fSetDensity(m_nBgtId, density);
}

int CMPosControllerLabelPrinter::setOrientation(char orientaion)
{
	return fSetOrientation(m_nBgtId, orientaion);
}

int CMPosControllerLabelPrinter::setOffset(int offset) {
	return fSetOffset(m_nBgtId, offset);
}

int CMPosControllerLabelPrinter::setCuttingPosition(int position) {
	return fSetCuttingPosition(m_nBgtId, position);
}

int CMPosControllerLabelPrinter::setAutoCutter(BOOL enableAutoCutter, int cuttingPeriod)
{
	return fSetAutoCutter(m_nBgtId, enableAutoCutter, cuttingPeriod);
}

int CMPosControllerLabelPrinter::setRewinder(BOOL enable)
{
	return fSetRewinder(m_nBgtId, enable);
}

int CMPosControllerLabelPrinter::setupRFID(int rfidType, int numberOfRetries, int numberOfLabel, int radioPower)
{
	return fSetupRFID(m_nBgtId, rfidType, numberOfRetries, numberOfLabel, radioPower);
}

int CMPosControllerLabelPrinter::setEPCDataStructure(int totalSize, LPCTSTR fieldSizes)
{
	return fSetEPCDataStructure(m_nBgtId, totalSize, fieldSizes);
}

int CMPosControllerLabelPrinter::setRFIDPosition(int transPosition)
{
	return fSetRFIDPosition(m_nBgtId, transPosition);
}

int CMPosControllerLabelPrinter::calibrateRFID()
{
	return fCalibrateRFID(m_nBgtId);
}

int CMPosControllerLabelPrinter::writeRFID(int dataType, int startingBlockNumber, int dataLength, LPCTSTR data)
{
	return fWriteRFID(m_nBgtId, dataType, startingBlockNumber, dataLength, data);
}

int CMPosControllerLabelPrinter::setRFIDPassword(LPCTSTR oldAccessPwd, LPCTSTR oldKillPwd, LPCTSTR newAccessPwd, LPCTSTR newKillPwd)
{
	return fSetRFIDPassword(m_nBgtId, oldAccessPwd, oldKillPwd, newAccessPwd, newKillPwd);
}

int CMPosControllerLabelPrinter::lockRFID()
{
	return fLockRFID(m_nBgtId);
}

LPCTSTR CMPosControllerLabelPrinter::getStatisticsData(int Info)
{
	return fGetStatisticsData(m_nBgtId, Info);
}

LPCTSTR CMPosControllerLabelPrinter::getSupportedSpeeds()
{
	return fGetSupportedSpeeds(m_nBgtId);
}

int CMPosControllerLabelPrinter::getPrinterDPI()
{
	return fGetPrinterDPI(m_nBgtId);
}

int CMPosControllerLabelPrinter::getMaxWidth()
{
	return fGetMaxWidth(m_nBgtId);
}

LPCTSTR CMPosControllerLabelPrinter::getModelName()
{
	return fGetModelName(m_nBgtId);
}

LPCTSTR CMPosControllerLabelPrinter::getFirmwareVersion()
{
	return fGetFirmwareVersion(m_nBgtId);
}

void CMPosControllerLabelPrinter::HandleMethodCallLabelPrinter(
	const flutter::MethodCall<flutter::EncodableValue>& method_call,
	std::unique_ptr<flutter::MethodResult<flutter::EncodableValue>> result) {
	CString data,optional_id,temp_data;
	CString temp_data_01, temp_data_02, temp_data_03;
	char c_data;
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
	else if (!method_call.method_name().compare("setCharacterset")) {
		int character_set = 0, international_character_set = 0;
		ParseEnableValueToInt(method_call.arguments(), &character_set, "character_set");
		ParseEnableValueToInt(method_call.arguments(), &international_character_set, "international_character_set");
		result->Success(flutter::EncodableValue(setCharacterset(character_set, international_character_set)));
	}
	else if (!method_call.method_name().compare("checkPrinterStatus")) {
		int res = checkPrinterStatus();
		result->Success(flutter::EncodableValue(res));
	}
	else if (!method_call.method_name().compare("printBuffer")) {
		int copies = 0;
		ParseEnableValueToInt(method_call.arguments(), &copies, "copies");
		result->Success(flutter::EncodableValue(printBuffer(copies)));
	}
	else if (!method_call.method_name().compare("drawTextDeviceFont")) {
		int x_pos = 0, y_pos = 0, font_width = 0, font_height = 0, right_space = 0, rotation = 0, reverse = 0, bold = 0, right_to_left = 0, alignment = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		temp_data = ParseEnableValueToString(method_call.arguments(), "font_type");
		ParseEnableValueToInt(method_call.arguments(), &font_width, "font_width");
		ParseEnableValueToInt(method_call.arguments(), &font_height, "font_height");
		ParseEnableValueToInt(method_call.arguments(), &right_space, "right_space");
		ParseEnableValueToInt(method_call.arguments(), &rotation, "rotation");
		ParseEnableValueToInt(method_call.arguments(), &reverse, "reverse");
		ParseEnableValueToInt(method_call.arguments(), &bold, "bold");
		ParseEnableValueToInt(method_call.arguments(), &right_to_left, "right_to_left");
		ParseEnableValueToInt(method_call.arguments(), &alignment, "alignment");
		result->Success(flutter::EncodableValue(drawTextDeviceFont(data,x_pos,y_pos,*(char*)(LPCTSTR)temp_data, font_width, font_height, right_space, rotation, reverse, bold, right_to_left, alignment)));
	}
	else if (!method_call.method_name().compare("drawTextVectorFont")) {
		int x_pos = 0, y_pos = 0, font_width = 0, font_height = 0, right_space = 0, rotation = 0, reverse = 0, bold = 0, italic = 0, right_to_left = 0, alignment = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		temp_data = ParseEnableValueToString(method_call.arguments(), "font_type");;
		ParseEnableValueToInt(method_call.arguments(), &font_width, "font_width");
		ParseEnableValueToInt(method_call.arguments(), &font_height, "font_height");
		ParseEnableValueToInt(method_call.arguments(), &right_space, "right_space");
		ParseEnableValueToInt(method_call.arguments(), &rotation, "rotation");
		ParseEnableValueToInt(method_call.arguments(), &reverse, "reverse");
		ParseEnableValueToInt(method_call.arguments(), &bold, "bold");
		ParseEnableValueToInt(method_call.arguments(), &italic, "italic");
		ParseEnableValueToInt(method_call.arguments(), &right_to_left, "right_to_left");
		ParseEnableValueToInt(method_call.arguments(), &alignment, "alignment");
		result->Success(flutter::EncodableValue(drawTextVectorFont(data, x_pos, y_pos, *(char*)(LPCTSTR)temp_data, font_width, font_height, right_space, rotation, reverse, bold, italic, right_to_left, alignment)));
	}
	else if (!method_call.method_name().compare("drawBarcode1D")) {
		int x_pos = 0, y_pos = 0, barcode_type = 0, width_narrow = 0, width_wide = 0, height = 0, hri = 0, rotation = 0, quiet_zone_width = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &barcode_type, "barcode_type");
		ParseEnableValueToInt(method_call.arguments(), &width_narrow, "width_narrow");
		ParseEnableValueToInt(method_call.arguments(), &width_wide, "width_wide");
		ParseEnableValueToInt(method_call.arguments(), &height, "height");
		ParseEnableValueToInt(method_call.arguments(), &hri, "hri");
		ParseEnableValueToInt(method_call.arguments(), &rotation, "rotation");
		ParseEnableValueToInt(method_call.arguments(), &quiet_zone_width, "quiet_zone_width");
		result->Success(flutter::EncodableValue(drawBarcode1D(data, x_pos, y_pos, barcode_type, width_narrow, width_wide, height, hri, rotation, quiet_zone_width)));
	}
	else if (!method_call.method_name().compare("drawBarcodeMaxiCode")) {
		int x_pos = 0, y_pos = 0, mode = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &mode, "mode");
		result->Success(flutter::EncodableValue(drawBarcodeMaxiCode(data, x_pos, y_pos, mode)));
	}
	else if (!method_call.method_name().compare("drawBarcodePDF417")) {
		int x_pos = 0, y_pos = 0, maximum_row_count = 0, maximum_column_count = 0, ecc_level = 0, data_compression_method = 0, hri = 0, origin_point = 0, module_width = 0, bar_height = 0, rotation = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &maximum_row_count, "maximum_row_count");
		ParseEnableValueToInt(method_call.arguments(), &maximum_column_count, "maximum_column_count");
		ParseEnableValueToInt(method_call.arguments(), &ecc_level, "ecc_level");
		ParseEnableValueToInt(method_call.arguments(), &data_compression_method, "data_compression_method");
		ParseEnableValueToInt(method_call.arguments(), &hri, "hri");
		ParseEnableValueToInt(method_call.arguments(), &origin_point, "origin_point");
		ParseEnableValueToInt(method_call.arguments(), &module_width, "module_width");
		ParseEnableValueToInt(method_call.arguments(), &bar_height, "bar_height");
		ParseEnableValueToInt(method_call.arguments(), &rotation, "rotation");
		result->Success(flutter::EncodableValue(drawBarcodePDF417(data, x_pos, y_pos, maximum_row_count, maximum_column_count, ecc_level, data_compression_method, hri, origin_point, module_width, bar_height, rotation)));
	}
	else if (!method_call.method_name().compare("drawBarcodeQRCode")) {
		int x_pos = 0, y_pos = 0, size = 0, model = 0, ecc_level = 0, rotation = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &size, "size");
		ParseEnableValueToInt(method_call.arguments(), &model, "model");
		ParseEnableValueToInt(method_call.arguments(), &ecc_level, "ecc_level");
		ParseEnableValueToInt(method_call.arguments(), &rotation, "rotation");
		result->Success(flutter::EncodableValue(drawBarcodeQRCode(data, x_pos, y_pos, size, model, ecc_level, rotation)));
	}
	else if (!method_call.method_name().compare("drawBarcodeDataMatrix")) {
		int x_pos = 0, y_pos = 0, size = 0, reverse = 0, rotation = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &size, "size");
		ParseEnableValueToInt(method_call.arguments(), &reverse, "reverse");
		ParseEnableValueToInt(method_call.arguments(), &rotation, "rotation");
		result->Success(flutter::EncodableValue(drawBarcodeDataMatrix(data, x_pos, y_pos, size, reverse, rotation)));
	}
	else if (!method_call.method_name().compare("drawBarcodeAztec")) {
			int x_pos = 0, y_pos = 0, size = 0, extended_channel = 0, ecc_level = 0, menu_symbol = 0, number_of_symbols = 0, rotation = 0;
			data = ParseEnableValueToString(method_call.arguments(), "data");
			ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
			ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
			ParseEnableValueToInt(method_call.arguments(), &size, "size");
			ParseEnableValueToInt(method_call.arguments(), &extended_channel, "extended_channel");
			ParseEnableValueToInt(method_call.arguments(), &ecc_level, "ecc_level");
			ParseEnableValueToInt(method_call.arguments(), &menu_symbol, "menu_symbol");
			ParseEnableValueToInt(method_call.arguments(), &number_of_symbols, "number_of_symbols");
			optional_id = ParseEnableValueToString(method_call.arguments(), "optional_id");
			ParseEnableValueToInt(method_call.arguments(), &rotation, "rotation");
			result->Success(flutter::EncodableValue(drawBarcodeAztec(data, x_pos, y_pos, size, extended_channel, ecc_level, menu_symbol, number_of_symbols, optional_id, rotation)));
	}
	else if (!method_call.method_name().compare("drawBarcodeCode49")) {
		int x_pos = 0, y_pos = 0, width_narrow = 0, width_wide = 0, height = 0, hri = 0, starting_mode = 0, rotation = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &width_narrow, "width_narrow");
		ParseEnableValueToInt(method_call.arguments(), &width_wide, "width_wide");
		ParseEnableValueToInt(method_call.arguments(), &height, "height");
		ParseEnableValueToInt(method_call.arguments(), &hri, "hri");
		ParseEnableValueToInt(method_call.arguments(), &starting_mode, "starting_mode");
		ParseEnableValueToInt(method_call.arguments(), &rotation, "rotation");
		result->Success(flutter::EncodableValue(drawBarcodeCode49(data, x_pos, y_pos, width_narrow, width_wide, height, hri, starting_mode, rotation)));
	}
	else if (!method_call.method_name().compare("drawBarcodeCodaBlock")) {
		int x_pos = 0, y_pos = 0, width_narrow = 0, width_wide = 0, height = 0, security_level = 0, data_columns = 0, mode = 0, rows_to_encode = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &width_narrow, "width_narrow");
		ParseEnableValueToInt(method_call.arguments(), &width_wide, "width_wide");
		ParseEnableValueToInt(method_call.arguments(), &height, "height");
		ParseEnableValueToInt(method_call.arguments(), &security_level, "security_level");
		ParseEnableValueToInt(method_call.arguments(), &data_columns, "data_columns");
		ParseEnableValueToInt(method_call.arguments(), &mode, "mode");
		ParseEnableValueToInt(method_call.arguments(), &rows_to_encode, "rows_to_encode");
		result->Success(flutter::EncodableValue(drawBarcodeCodaBlock(data, x_pos, y_pos, width_narrow, width_wide, height, security_level, data_columns, (char)mode, rows_to_encode)));
	}
	else if (!method_call.method_name().compare("drawBarcodeMicroPDF")) {
		int x_pos = 0, y_pos = 0, module_width = 0, height = 0, mode = 0, rotation = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &module_width, "module_width");
		ParseEnableValueToInt(method_call.arguments(), &height, "height");
		ParseEnableValueToInt(method_call.arguments(), &mode, "mode");
		ParseEnableValueToInt(method_call.arguments(), &rotation, "rotation");
		result->Success(flutter::EncodableValue(drawBarcodeMicroPDF(data, x_pos, y_pos, module_width, height, mode, rotation)));
	}
	else if (!method_call.method_name().compare("drawBarcodeIMB")) {
		int x_pos = 0, y_pos = 0, hri = 0, rotation = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &hri, "hri");
		ParseEnableValueToInt(method_call.arguments(), &rotation, "rotation");
		result->Success(flutter::EncodableValue(drawBarcodeIMB(data, x_pos, y_pos, hri, rotation)));
	}
	else if (!method_call.method_name().compare("drawBarcodeMSI")) {
		int x_pos = 0, y_pos = 0, width_narrow = 0, width_wide = 0, height = 0, check_digit = 0, print_check_digit = 0, hri = 0, rotation = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &width_narrow, "width_narrow");
		ParseEnableValueToInt(method_call.arguments(), &width_wide, "width_wide");
		ParseEnableValueToInt(method_call.arguments(), &height, "height");
		ParseEnableValueToInt(method_call.arguments(), &check_digit, "check_digit");
		ParseEnableValueToInt(method_call.arguments(), &print_check_digit, "print_check_digit");
		ParseEnableValueToInt(method_call.arguments(), &hri, "hri");
		ParseEnableValueToInt(method_call.arguments(), &rotation, "rotation");
		result->Success(flutter::EncodableValue(drawBarcodeMSI(data, x_pos, y_pos, width_narrow, width_wide, height, check_digit, print_check_digit, hri, rotation)));
	}
	else if (!method_call.method_name().compare("drawBarcodePlessey")) {
		int x_pos = 0, y_pos = 0, width_narrow = 0, width_wide = 0, height = 0, print_check_digit = 0, hri = 0, rotation = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &width_narrow, "width_narrow");
		ParseEnableValueToInt(method_call.arguments(), &width_wide, "width_wide");
		ParseEnableValueToInt(method_call.arguments(), &height, "height");
		ParseEnableValueToInt(method_call.arguments(), &print_check_digit, "print_check_digit");
		ParseEnableValueToInt(method_call.arguments(), &hri, "hri");
		ParseEnableValueToInt(method_call.arguments(), &rotation, "rotation");
		result->Success(flutter::EncodableValue(drawBarcodePlessey(data, x_pos, y_pos, width_narrow, width_wide, height, print_check_digit, hri, rotation)));
	}
	else if (!method_call.method_name().compare("drawBarcodeTLC39")) {
			int x_pos = 0, y_pos = 0, width_narrow = 0, width_wide = 0, height = 0, row_height_of_micro_pdf417 = 0, narrow_width_of_micro_pdf417 = 0, rotation = 0;
			data = ParseEnableValueToString(method_call.arguments(), "data");
			ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
			ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
			ParseEnableValueToInt(method_call.arguments(), &width_narrow, "width_narrow");
			ParseEnableValueToInt(method_call.arguments(), &width_wide, "width_wide");
			ParseEnableValueToInt(method_call.arguments(), &height, "height");
			ParseEnableValueToInt(method_call.arguments(), &row_height_of_micro_pdf417, "row_height_of_micro_pdf417");
			ParseEnableValueToInt(method_call.arguments(), &narrow_width_of_micro_pdf417, "narrow_width_of_micro_pdf417");
			ParseEnableValueToInt(method_call.arguments(), &rotation, "rotation");
			result->Success(flutter::EncodableValue(drawBarcodeTLC39(data, x_pos, y_pos, width_narrow, width_wide, height, row_height_of_micro_pdf417, narrow_width_of_micro_pdf417, rotation)));
	}
	else if (!method_call.method_name().compare("drawBarcodeRSS")) {
		int x_pos = 0, y_pos = 0, barcode_type = 0, magnification = 0, separator_height = 0, height = 0, segment_width = 0, rotation = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &barcode_type, "barcode_type");
		ParseEnableValueToInt(method_call.arguments(), &magnification, "magnification");
		ParseEnableValueToInt(method_call.arguments(), &separator_height, "separator_height");
		ParseEnableValueToInt(method_call.arguments(), &height, "height");
		ParseEnableValueToInt(method_call.arguments(), &segment_width, "segment_width");
		ParseEnableValueToInt(method_call.arguments(), &rotation, "rotation");
		result->Success(flutter::EncodableValue(drawBarcodeRSS(data, x_pos, y_pos, barcode_type, magnification, separator_height, height, segment_width, rotation)));
	}
	else if (!method_call.method_name().compare("drawBlock")) {
		int start_pos_x = 0, start_pos_y = 0, end_pos_x = 0, end_pos_y = 0, thisckness = 0;
		ParseEnableValueToInt(method_call.arguments(), &start_pos_x, "start_pos_x");
		ParseEnableValueToInt(method_call.arguments(), &start_pos_y, "start_pos_y");
		ParseEnableValueToInt(method_call.arguments(), &end_pos_x, "end_pos_x");
		ParseEnableValueToInt(method_call.arguments(), &end_pos_y, "end_pos_y");
		ParseEnableValueToInt(method_call.arguments(), &thisckness, "thickness");
		data = ParseEnableValueToString(method_call.arguments(), "option");
		result->Success(flutter::EncodableValue(drawBlock(start_pos_x, start_pos_y, end_pos_x, end_pos_y, data, thisckness)));
	}
	else if (!method_call.method_name().compare("drawCircle")) {
		int start_pos_x = 0, start_pos_y = 0, size = 0, multiplier = 0;
		ParseEnableValueToInt(method_call.arguments(), &start_pos_x, "start_pos_x");
		ParseEnableValueToInt(method_call.arguments(), &start_pos_y, "start_pos_y");
		ParseEnableValueToInt(method_call.arguments(), &size, "size");
		ParseEnableValueToInt(method_call.arguments(), &multiplier, "multiplier");
		result->Success(flutter::EncodableValue(drawCircle(start_pos_x, start_pos_y, size, multiplier)));
	}
	else if (!method_call.method_name().compare("drawBase64Image")) {
		int x_pos = 0, y_pos = 0, width = 0, threshold = 0, dithering_type = 0, compress_type = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &width, "width");
		ParseEnableValueToInt(method_call.arguments(), &threshold, "threshold");
		ParseEnableValueToInt(method_call.arguments(), &dithering_type, "dithering_type");
		ParseEnableValueToInt(method_call.arguments(), &compress_type, "compress_type");
		result->Success(flutter::EncodableValue(drawBase64Image(data, x_pos, y_pos, width, threshold, dithering_type, compress_type)));
	}
	else if (!method_call.method_name().compare("drawImageFile")) {
		int x_pos = 0, y_pos = 0, width = 0, threshold = 0, dithering_type = 0, compress_type = 0;
		data = ParseEnableValueToString(method_call.arguments(), "file_name");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &width, "width");
		ParseEnableValueToInt(method_call.arguments(), &threshold, "threshold");
		ParseEnableValueToInt(method_call.arguments(), &dithering_type, "dithering_type");
		ParseEnableValueToInt(method_call.arguments(), &compress_type, "compress_type");
		result->Success(flutter::EncodableValue(drawImageFile(data, x_pos, y_pos, width, threshold, dithering_type, compress_type)));
	}
	else if (!method_call.method_name().compare("setPrintingType")) {
		c_data = ParseEnableValueToChar(method_call.arguments(), "printing_type");
		result->Success(flutter::EncodableValue(setPrintingType(c_data)));
	}
	else if (!method_call.method_name().compare("setMargin")) {
		int horizontal_margin = 0, vertical_margin = 0;
		ParseEnableValueToInt(method_call.arguments(), &horizontal_margin, "horizontal_margin");
		ParseEnableValueToInt(method_call.arguments(), &vertical_margin, "vertical_margin");
		result->Success(flutter::EncodableValue(setMargin(horizontal_margin,vertical_margin)));
	}
	else if (!method_call.method_name().compare("setLength")) {
		int label_length = 0, gap_length = 0, offset_length = 0;
		data = ParseEnableValueToString(method_call.arguments(), "media_type");
		ParseEnableValueToInt(method_call.arguments(), &label_length, "label_length");
		ParseEnableValueToInt(method_call.arguments(), &gap_length, "gap_length");
		ParseEnableValueToInt(method_call.arguments(), &offset_length, "offset_length");
		result->Success(flutter::EncodableValue(setLength(label_length,gap_length,data,offset_length)));
	}
	else if (!method_call.method_name().compare("setWidth")) {
		int label_width = 0;
		ParseEnableValueToInt(method_call.arguments(), &label_width, "label_width");
		result->Success(flutter::EncodableValue(setWidth(label_width)));
	}
	else if (!method_call.method_name().compare("setSpeed")) {
		int speed = 0;
		ParseEnableValueToInt(method_call.arguments(), &speed, "speed");
		result->Success(flutter::EncodableValue(setSpeed(speed)));
	}
	else if (!method_call.method_name().compare("setDensity")) {
		int density = 0;
		ParseEnableValueToInt(method_call.arguments(), &density, "density");
		result->Success(flutter::EncodableValue(setDensity(density)));
	}
	else if (!method_call.method_name().compare("setOrientation")) {
		c_data = ParseEnableValueToChar(method_call.arguments(), "orientation");
		result->Success(flutter::EncodableValue(setOrientation(c_data)));
	}
	else if (!method_call.method_name().compare("setOffset")) {
		int length = 0;
		ParseEnableValueToInt(method_call.arguments(), &length, "length");
		result->Success(flutter::EncodableValue(setOffset(length)));
	}
	else if (!method_call.method_name().compare("setCuttingPosition")) {
		int length = 0;
		ParseEnableValueToInt(method_call.arguments(), &length, "length");
		result->Success(flutter::EncodableValue(setCuttingPosition(length)));
	}
	else if (!method_call.method_name().compare("setAutoCutter")) {
		int enable_autocutter = 0, cut_period = 0;
		ParseEnableValueToInt(method_call.arguments(), &enable_autocutter, "enable_autocutter");
		ParseEnableValueToInt(method_call.arguments(), &cut_period, "cut_period");
		result->Success(flutter::EncodableValue(setAutoCutter(enable_autocutter, cut_period)));
	}
	else if (!method_call.method_name().compare("setRewinder")) {
		int enable_rewinder = 0;
		ParseEnableValueToInt(method_call.arguments(), &enable_rewinder, "enable_rewinder");
		result->Success(flutter::EncodableValue(setRewinder(enable_rewinder)));
	}
	else if (!method_call.method_name().compare("getModelName")) {
		std::string res = ConvertToString(getModelName());
		size_t pos = res.find("\r\n\0");
		if (pos != std::string::npos) {
			res.erase(pos, 3);
		}
		result->Success(flutter::EncodableValue(res));
	}
	else if (!method_call.method_name().compare("getFirmwareVersion")) {
		std::string res = ConvertToString(getFirmwareVersion());
		size_t pos = res.find("\r\n\0");
		if (pos != std::string::npos) {
			res.erase(pos, 3);
		}
		result->Success(flutter::EncodableValue(res));
	}
	else if (!method_call.method_name().compare("getStatisticsData")) {
		int request_info = 0;
		ParseEnableValueToInt(method_call.arguments(), &request_info, "request_info");
		std::string res = ConvertToString(getStatisticsData(request_info));
		size_t pos = res.find('\0');
		if (pos != std::string::npos) {
			res.erase(pos, 1);
		}
		result->Success(flutter::EncodableValue(res));
	}
	else if (!method_call.method_name().compare("getPrinterDPI")) {
		result->Success(flutter::EncodableValue(getPrinterDPI()));
	}
	else if (!method_call.method_name().compare("getMaxWidth")) {
		result->Success(flutter::EncodableValue(getMaxWidth()));
	}
	else if (!method_call.method_name().compare("getSupportedSpeeds")) {
		data = getSupportedSpeeds();
		std::vector<int> numbers;
		TCHAR* context = nullptr;
		TCHAR* token = _tcstok_s(data.GetBuffer(), _T(" "), &context);
		while (token != nullptr)
		{
			numbers.push_back(_ttoi(token));
			token = _tcstok_s(nullptr, _T(" "), &context);
		}
		flutter::EncodableList encodableList;
		for (int value : numbers) {
			encodableList.push_back(flutter::EncodableValue(value));
		}
		result->Success(flutter::EncodableValue(encodableList));
	}
	else if (!method_call.method_name().compare("setupRFID")) {
		int rfid_type = 0, number_of_retries = 0, number_of_labels = 0, radio_power = 0;
		ParseEnableValueToInt(method_call.arguments(), &rfid_type, "rfid_type");
		ParseEnableValueToInt(method_call.arguments(), &number_of_retries, "number_of_retries");
		ParseEnableValueToInt(method_call.arguments(), &number_of_labels, "number_of_labels");
		ParseEnableValueToInt(method_call.arguments(), &radio_power, "radio_power");
		result->Success(flutter::EncodableValue(setupRFID(rfid_type, number_of_retries, number_of_labels, radio_power)));
	}
	else if (!method_call.method_name().compare("calibrateRFID")) {
		result->Success(flutter::EncodableValue(calibrateRFID()));
	}
	else if (!method_call.method_name().compare("setRFIDPosition")) {
		int trans_position = 0;
		ParseEnableValueToInt(method_call.arguments(), &trans_position, "trans_position");
		result->Success(flutter::EncodableValue(setRFIDPosition(trans_position)));
	}
	else if (!method_call.method_name().compare("setupRFID")) {
		data = ParseEnableValueToString(method_call.arguments(), "old_access_pwd");
		temp_data_01 = ParseEnableValueToString(method_call.arguments(), "old_kill_pwd");
		temp_data_02 = ParseEnableValueToString(method_call.arguments(), "new_access_pwd");
		temp_data_03 = ParseEnableValueToString(method_call.arguments(), "new_kill_pwd");
		result->Success(flutter::EncodableValue(setRFIDPassword(data, temp_data_01, temp_data_02, temp_data_03)));
	}
	else if (!method_call.method_name().compare("setEPCDataStructure")) {
		int total_size = 0;
		data = ParseEnableValueToString(method_call.arguments(), "field_sizes");
		ParseEnableValueToInt(method_call.arguments(), &total_size, "total_size");
		result->Success(flutter::EncodableValue(setEPCDataStructure(total_size, data)));
	}
	else if (!method_call.method_name().compare("writeRFID")) {
		int data_type = 0, start_block_number = 0, data_length = 0;
		data = ParseEnableValueToString(method_call.arguments(), "data");
		ParseEnableValueToInt(method_call.arguments(), &data_type, "data_type");
		ParseEnableValueToInt(method_call.arguments(), &start_block_number, "start_block_number");
		ParseEnableValueToInt(method_call.arguments(), &data_length, "data_length");
		result->Success(flutter::EncodableValue(writeRFID(data_type, start_block_number, data_length, data)));
	}
	else if (!method_call.method_name().compare("lockRFID")) {
		result->Success(flutter::EncodableValue(lockRFID()));
	}
	else if (!method_call.method_name().compare("drawPDFFile")) {
		int x_pos = 0, y_pos = 0, width = 0, threshold = 0, dithering_type = 0, compress_type = 0;
		data = ParseEnableValueToString(method_call.arguments(), "file_name");
		ParseEnableValueToInt(method_call.arguments(), &x_pos, "x_pos");
		ParseEnableValueToInt(method_call.arguments(), &y_pos, "y_pos");
		ParseEnableValueToInt(method_call.arguments(), &width, "width");
		ParseEnableValueToInt(method_call.arguments(), &threshold, "threshold");
		ParseEnableValueToInt(method_call.arguments(), &dithering_type, "dithering_type");
		ParseEnableValueToInt(method_call.arguments(), &compress_type, "compress_type");
		result->NotImplemented();
	}
	else {
		result->NotImplemented();
	}
}