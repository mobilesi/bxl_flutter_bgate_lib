import 'dart:async';
import 'dart:convert';
import 'dart:io';

import 'package:bxlflutterbgatelib/mpos_controller_label_printer.dart';
import 'package:bxlflutterbgatelib_example/models/vo/extension/label_media_type_extension.dart';
import 'package:bxlflutterbgatelib_example/models/vo/extension/print_orientation_extension.dart';
import 'package:bxlflutterbgatelib_example/models/vo/label_media_type.dart';
import 'package:bxlflutterbgatelib_example/models/vo/label_printer_information.dart';
import 'package:bxlflutterbgatelib_example/models/vo/mpos_device.dart';
import 'package:bxlflutterbgatelib_example/models/vo/print_orientation.dart';
import 'package:flutter/material.dart';
import 'package:flutter/services.dart';
import 'package:path_provider/path_provider.dart';

class MPosLabelPrinterController {
  final MPosControllerLabelPrinter _labelPrinter = MPosControllerLabelPrinter();
  final LabelPrinterInformation labelInfo;

  StreamSubscription? _outputCompletedEventSubscription;
  StreamSubscription? _dataEventSubscription;

  MPosLabelPrinterController({required this.labelInfo});

  Future<int> connect(
    MPosDevice device, {
    required int deviceId,
    int timeout = 3,
    void Function(void)? outputCompletedEvent,
    void Function(List<int>)? dataEvent,
  }) async {
    await _labelPrinter.selectInterface(device.interfaceType, device.address);
    await _labelPrinter.selectCommandMode(deviceId < 0 ? 1 : 0);
    await _labelPrinter.setKeepNetworkConnection(1);

    final result = await _labelPrinter.openService(
          deviceId: deviceId,
          timeout: timeout,
        ) ??
        1000;

    if (result == 0 || result == 1) {
      _outputCompletedEventSubscription =
          _labelPrinter.outputCompletedEventStream.listen(outputCompletedEvent);
      _dataEventSubscription = _labelPrinter.dataEventStream.listen(dataEvent);
    }

    return result;
  }

  Future<void> disconnect({int timeout = 3}) async {
    if (await _labelPrinter.isOpen() != 0) {
      _outputCompletedEventSubscription?.cancel();
      _dataEventSubscription?.cancel();

      await _labelPrinter.closeService(timeout: timeout);
    }
  }

  Future<int> checkPrinterStatus() async {
    int? status = -1;
    try {
      status = await _labelPrinter.checkPrinterStatus();
    } catch (e) {
      debugPrint(e.toString());
    }
    return status!;
  }

  Future<void> printLabel() async {
    try {
      await _labelPrinter.setTransaction(1 /*Transaction In*/);
      //double dotsPerUnit = (await _printer.getPrinterDPI())!.toDouble() / 25.4;
      double dotsPerUnit = (labelInfo.dpi / 25.4);
      await _labelPrinter.setDensity(10);
      await _labelPrinter.setMargin(0, 0);
      final orientation =
          PrintOrientation.values[labelInfo.orientation].convertedText;
      await _labelPrinter.setOrientation(orientation);
      await _labelPrinter.setAutoCutter(labelInfo.cutEnable, 0);
      await _labelPrinter.setRewinder(0);
      await _labelPrinter
          .setWidth((dotsPerUnit * labelInfo.labelWidth).round());
      final mediaType =
          LabelMediaType.values[labelInfo.mediaType].convertedText;
      await _labelPrinter.setLength(
          (dotsPerUnit * labelInfo.labelHeight).round(),
          (dotsPerUnit * 3).round(),
          mediaType,
          0);
      await _labelPrinter.drawBlock(4, 10, (dotsPerUnit * 52).round(),
          (dotsPerUnit * 73).round(), 'B', (dotsPerUnit * 2).round());
      await _labelPrinter.setCharacterSet(0 /*PC437*/, 0 /*USA*/);
      await _labelPrinter.drawTextDeviceFont('Bitmap Font',
          (dotsPerUnit * 6).round(), (dotsPerUnit * 7).round(), '4', 1, 1, 0);
      await _labelPrinter.drawTextVectorFont('Vector Font',
          (dotsPerUnit * 6).round(), (dotsPerUnit * 13).round(), 'U', 30, 30);
      await _labelPrinter.drawBarcode1D('0987654321', (dotsPerUnit * 6).round(),
          (dotsPerUnit * 19).round(), 1, 2, 2, 128, 5);
      final imageBytes = await rootBundle.load('testfiles/logo.png');
      var base64Data = base64Encode(imageBytes.buffer.asUint8List());
      await _labelPrinter.drawBase64Image(base64Data, (dotsPerUnit * 6).round(),
          (dotsPerUnit * 46).round(), 300);
      await _labelPrinter.printBuffer(1);
    } catch (e) {
      debugPrint(e.toString());
    } finally {
      // start Printing.
      await _labelPrinter.setTransaction(0 /*Transaction Out,*/);
    }
  }

  Future<void> print2DBarcode() async {
    try {
      await _labelPrinter.setTransaction(1 /*Transaction In*/);
      //double dotsPerUnit = (await _printer.getPrinterDPI())!.toDouble() / 25.4;
      double dotsPerUnit = (labelInfo.dpi / 25.4);
      await _labelPrinter.setDensity(10);
      await _labelPrinter.setMargin(0, 0);
      final orientation =
          PrintOrientation.values[labelInfo.orientation].convertedText;
      await _labelPrinter.setOrientation(orientation);
      await _labelPrinter.setAutoCutter(labelInfo.cutEnable, 0);
      await _labelPrinter.setRewinder(0);
      await _labelPrinter
          .setWidth((dotsPerUnit * labelInfo.labelWidth).round());
      final mediaType =
          LabelMediaType.values[labelInfo.mediaType].convertedText;
      await _labelPrinter.setLength(
          (dotsPerUnit * labelInfo.labelHeight).round(),
          (dotsPerUnit * 3).round(),
          mediaType,
          0);
      await _labelPrinter.setCharacterSet(0 /*PC437*/, 0 /*USA*/);

      await _labelPrinter.drawBlock(1, 5, (dotsPerUnit * 52).round(), (dotsPerUnit * 73).round(), 'B', (dotsPerUnit * 1).round());

      await _labelPrinter.drawTextDeviceFont('QRCode', (dotsPerUnit * 5).round(), (dotsPerUnit * 9).round(), '2', 1, 1, 0);
      await _labelPrinter.drawBarcodeQRCode('This is a QRCode', (dotsPerUnit * 5).round(), (dotsPerUnit * 14).round(), 4, 1, 48);

      await _labelPrinter.drawTextDeviceFont('DataMatrix', (dotsPerUnit * 20).round(), (dotsPerUnit * 14).round(), '2', 1, 1, 0);
      await _labelPrinter.drawBarcodeDataMatrix('This is a DataMatrix', (dotsPerUnit * 20).round(), (dotsPerUnit * 19).round(), 4);

      await _labelPrinter.drawTextDeviceFont('Aztec Code', (dotsPerUnit * 5).round(), (dotsPerUnit * 30).round(), '2', 1, 1, 0);
      await _labelPrinter.drawBarcodeAztec('This is a Aztec Code', (dotsPerUnit * 5).round(), (dotsPerUnit * 35).round(), 5, 0, 0, 0, 1, '1');

      await _labelPrinter.drawTextDeviceFont('MaxiCode', (dotsPerUnit * 20).round(), (dotsPerUnit * 35).round(), '2', 1, 1, 0);
      await _labelPrinter.drawBarcodeMaxiCode('This is a MaxiCode', (dotsPerUnit * 20).round(), (dotsPerUnit * 39).round(), 4);

      await _labelPrinter.printBuffer(1);
    } catch (e) {
      debugPrint(e.toString());
    } finally {
      // start Printing.
      await _labelPrinter.setTransaction(0 /*Transaction Out,*/);
    }
  }

  Future<void> printBarcodes() async {
    try {
      await _labelPrinter.setTransaction(1 /*Transaction In*/);

      //double dotsPerUnit = (await _printer.getPrinterDPI())!.toDouble() / 25.4;
      double dotsPerUnit = (labelInfo.dpi / 25.4);
      await _labelPrinter.setDensity(10);
      await _labelPrinter.setMargin(0, 0);
      final orientation =
          PrintOrientation.values[labelInfo.orientation].convertedText;
      await _labelPrinter.setOrientation(orientation);
      await _labelPrinter.setAutoCutter(labelInfo.cutEnable, 0);
      await _labelPrinter.setRewinder(0);
      await _labelPrinter.setOffset(0);
      await _labelPrinter.setCuttingPosition(0);
      await _labelPrinter.setWidth((dotsPerUnit * 52).round());
      final mediaType =
          LabelMediaType.values[labelInfo.mediaType].convertedText;
      await _labelPrinter.setLength(
          (dotsPerUnit * 360).round(), (dotsPerUnit * 3).round(), mediaType, 0);
      await _labelPrinter.drawBlock(
          (dotsPerUnit * 8).round(),
          (dotsPerUnit * 7).round(),
          (dotsPerUnit * 32).round(),
          (dotsPerUnit * 23).round(),
          'B',
          3);
      await _labelPrinter.drawCircle(
          (dotsPerUnit * 35).round(), (dotsPerUnit * 7).round(), 3, 2);
      //await _printer.drawBarcode1D('12345%+-.', (dotsPerUnit * 10).round(), (dotsPerUnit * 10).round(), 0, 1, 2, 80);
      //await _printer.drawBarcode1D('>A1234567890', (dotsPerUnit * 10).round(), (dotsPerUnit * 30).round(), 1, 1, 2, 80);
      await _labelPrinter.drawBarcodeMaxiCode('This is a MaxiCode',
          (dotsPerUnit * 10).round(), (dotsPerUnit * 50).round(), 4);
      await _labelPrinter.drawBarcodePDF417(
          'This is a PDF417',
          (dotsPerUnit * 10).round(),
          (dotsPerUnit * 85).round(),
          30,
          5,
          0,
          0,
          0,
          1,
          2,
          4);
      await _labelPrinter.drawBarcodeQRCode('This is a QRCode',
          (dotsPerUnit * 10).round(), (dotsPerUnit * 95).round(), 4, 1, 51);
      await _labelPrinter.drawBarcodeDataMatrix('This is a DataMatrix',
          (dotsPerUnit * 10).round(), (dotsPerUnit * 115).round(), 4);

      /*
      await _printer.drawBarcodeRSS('12345678901|this is composite info',
          (dotsPerUnit * 10).round(),
          (dotsPerUnit * 10).round(),
          0/*RSS14*/, 2, 1, 20, 10
      );

      await _printer.drawBarcodeTLC39('123456,ABCD12345678901234,5551212,88899',
          (dotsPerUnit * 10).round(),
          (dotsPerUnit * 10).round(),
          2, 4, 50, 3, 2
      );

      await _printer.drawBarcodePlessey('12345',
          (dotsPerUnit * 10).round(),
          (dotsPerUnit * 10).round(),
          2, 4, 60, 1, 0
      );

      await _printer.drawBarcodeMSI('123456',
          (dotsPerUnit * 10).round(),
          (dotsPerUnit * 10).round(),
          2, 4, 75, 1, 1, 0
      );

      await _printer.drawBarcodeIMB('0123456709498765432101234567891',
          (dotsPerUnit * 10).round(),
          (dotsPerUnit * 10).round(), 1
      );

      await _printer.drawBarcodeMicroPDF('This is a Micro-PDF',
          (dotsPerUnit * 10).round(),
          (dotsPerUnit * 10).round(), 3, 3, 12
      );

      await _printer.drawBarcodeCodaBlock('BIXOLON BARCODE TEST 123BIXOLON BARCODE TEST 123BIXOLON BARCODE TEST 123BIXOLON BARCODE TEST 123',
          (dotsPerUnit * 10).round(),
          (dotsPerUnit * 10).round(),
          2, 4, 30, 0, 30, 'F', 4
      );

      await _printer.drawBarcodeCode49('This is a Code49',
          (dotsPerUnit * 10).round(),
          (dotsPerUnit * 10).round(),
          1, 2, 80, 0, 7
      );

      await _printer.drawBarcodeAztec('This is an Aztec Code',
          (dotsPerUnit * 10).round(),
          (dotsPerUnit * 10).round(),
          5, 0, 0, 0, 1, '1'
      );
       */
      await _labelPrinter.printBuffer(1);
    } catch (e) {
      debugPrint(e.toString());
    } finally {
      // start Printing.
      await _labelPrinter.setTransaction(0 /*Transaction Out,*/);
    }
  }

  Future<int> printPDFFile() async {
    int apiResult = 1000;
    try {
      await _labelPrinter.setTransaction(1 /*Transaction In*/);
      //double dotsPerUnit = (await _printer.getPrinterDPI())!.toDouble() / 25.4;
      double dotsPerUnit = (labelInfo.dpi / 25.4);
      await _labelPrinter.setDensity(10);
      await _labelPrinter.setMargin(0, 0);
      final orientation =
          PrintOrientation.values[labelInfo.orientation].convertedText;
      await _labelPrinter.setOrientation(orientation);
      await _labelPrinter.setAutoCutter(labelInfo.cutEnable, 0);
      await _labelPrinter
          .setWidth((dotsPerUnit * labelInfo.labelWidth).round());
      final mediaType =
          LabelMediaType.values[labelInfo.mediaType].convertedText;
      await _labelPrinter.setLength(
          (dotsPerUnit * labelInfo.labelHeight).round(),
          (dotsPerUnit * 3).round(),
          mediaType,
          0);

      String pdfFilePath =
          (await getTemporaryDirectory()).path + '/testPdfFile.pdf';
      final pdfBytes = await rootBundle.load('testfiles/testPdfFile.pdf');
      final buffer = pdfBytes.buffer;
      await File(pdfFilePath).writeAsBytes(
          buffer.asUint8List(pdfBytes.offsetInBytes, pdfBytes.lengthInBytes));
      apiResult = await _labelPrinter.drawPDFFile(
              pdfFilePath,
              (dotsPerUnit * 10).round(),
              (dotsPerUnit * 10).round(),
              (dotsPerUnit * 48).round(),
              0) ??
          1000;

      await _labelPrinter.printBuffer(1);
    } catch (e) {
      debugPrint(e.toString());
    } finally {
      // start Printing.
      await _labelPrinter.setTransaction(0 /*Transaction Out,*/);
    }
    return apiResult;
  }

  Future<int> drawImageFile() async {
    int apiResult = 1000;
    try {
      await _labelPrinter.setTransaction(1 /*Transaction In*/);
      //double dotsPerUnit = (await _printer.getPrinterDPI())!.toDouble() / 25.4;
      double dotsPerUnit = (labelInfo.dpi / 25.4);
      await _labelPrinter.setDensity(10);
      await _labelPrinter.setMargin(0, 0);
      final orientation =
          PrintOrientation.values[labelInfo.orientation].convertedText;
      await _labelPrinter.setOrientation(orientation);
      await _labelPrinter.setAutoCutter(labelInfo.cutEnable, 0);
      await _labelPrinter
          .setWidth((dotsPerUnit * labelInfo.labelWidth).round());
      final mediaType =
          LabelMediaType.values[labelInfo.mediaType].convertedText;
      await _labelPrinter.setLength(
          (dotsPerUnit * labelInfo.labelHeight).round(),
          (dotsPerUnit * 3).round(),
          mediaType,
          0);

      String imgFilePath = (await getTemporaryDirectory()).path + '/logo.png';
      debugPrint(imgFilePath);
      final imgBytes = await rootBundle.load('testfiles/logo.png');
      final buffer = imgBytes.buffer;
      await File(imgFilePath).writeAsBytes(
          buffer.asUint8List(imgBytes.offsetInBytes, imgBytes.lengthInBytes));
      apiResult = (await _labelPrinter.drawImageFile(imgFilePath, 1, 50, 300))!;

      await _labelPrinter.printBuffer(1);
    } catch (e) {
      debugPrint(e.toString());
    } finally {
      // start Printing.
      await _labelPrinter.setTransaction(0 /*Transaction Out,*/);
    }
    return apiResult;
  }

  Future<void> rfidCalibration() async {
    try {
      await _labelPrinter.setTransaction(1 /*Transaction In*/);
      await _labelPrinter.calibrateRFID();
    } catch (e) {
      debugPrint(e.toString());
    } finally {
      // start Printing.
      await _labelPrinter.setTransaction(0 /*Transaction Out,*/);
    }
  }

  Future<void> rfidTagWriting() async {
    try {
      await _labelPrinter.setTransaction(1 /*Transaction In*/);
      const dotsPerUnit = 203 / 25.4;
      await _labelPrinter.drawTextVectorFont("RFID TEST",
          (dotsPerUnit * 10).round(), (dotsPerUnit * 10).round(), 'U', 30, 30);
      //await _printer.setRFIDPosition(20);
      //await _printer.setEPCDataStructure(64, '2,3,14,20,25');
      await _labelPrinter.setupRFID(5 /*EPC GEN2*/, 3, 2, 15);
      await _labelPrinter.writeRFID(
          65 /*ASCII*/, 4, '987654321012'.length, '987654321012');
      await _labelPrinter.printBuffer(1);
    } catch (e) {
      debugPrint(e.toString());
    } finally {
      // start Printing.
      await _labelPrinter.setTransaction(0 /*Transaction Out,*/);
    }
  }

  Future<String?> getFirmwareVersion() async {
    String? resultString = '';
    try {
      resultString = await _labelPrinter.getFirmwareVersion();
    } catch (e) {
      debugPrint(e.toString());
    }
    return resultString;
  }

  Future<String?> getModelName() async {
    String? resultString = '';
    try {
      resultString = await _labelPrinter.getModelName();
    } catch (e) {
      debugPrint(e.toString());
    }
    return resultString;
  }

  Future<String?> getStatisticsData(int info) async {
    String? resultString = '';
    try {
      resultString = await _labelPrinter.getStatisticsData(info);
    } catch (e) {
      debugPrint(e.toString());
    }
    return resultString;
  }
}
