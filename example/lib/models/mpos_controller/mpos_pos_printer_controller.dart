import 'dart:async';
import 'dart:convert';
import 'dart:io';
import 'dart:isolate';

import 'package:bxlflutterbgatelib/mpos_controller_bcd.dart';
import 'package:bxlflutterbgatelib/mpos_controller_dallas_key.dart';
import 'package:bxlflutterbgatelib/mpos_controller_hid.dart';
import 'package:bxlflutterbgatelib/mpos_controller_label_printer.dart';
import 'package:bxlflutterbgatelib/mpos_controller_nfc.dart';
import 'package:bxlflutterbgatelib/mpos_controller_printer.dart';
import 'package:bxlflutterbgatelib/mpos_controller_rfid.dart';
import 'package:bxlflutterbgatelib/mpos_controller_scale.dart';
import 'package:bxlflutterbgatelib/mpos_controller_scanner.dart';
import 'package:bxlflutterbgatelib/mpos_controller_usb_to_serial.dart';
import 'package:bxlflutterbgatelib_example/models/vo/mpos_device.dart';
import 'package:flutter/cupertino.dart';
import 'package:flutter/services.dart';
import 'package:path_provider/path_provider.dart';

class MPosPrinterController {
  final MPosControllerPrinter _mPosMainPosPrinterController =
      MPosControllerPrinter();

  late final _mPosPeripheralLabelPrinterController =
      MPosControllerLabelPrinter();
  late final _mPosPeripheralPosPrinterController = MPosControllerPrinter();
  late final _mPosHidController = MPosControllerHid();
  late final _mPosScannerController = MPosControllerScanner();
  late final _mPosRfidController = MPosControllerRfid();
  late final _mPosDallasKeyController = MPosControllerDallasKey();
  late final _mPosNfcController = MPosControllerNfc();
  late final _mPosBcdController = MPosControllerBcd();
  late final _mPosUsbToSerialController = MPosControllerUsbToSerial();
  late final _mPosScaleController = MPosControllerScale();

  /// Android platform only
  final _receivePortMap = <String, ReceivePort>{};
  final _isolateMap = <String, Isolate>{};
  final _receiveSubscriptionSet = <StreamSubscription<dynamic>>{};
  final _rootToken = RootIsolateToken.instance!;

  Future<int> connect(
    MPosDevice device, {
    required int deviceId,
    required int commandMode, // B-gate: 0, Bypass: 1
    int timeout = 3,
    void Function(int)? printerStatusEvent,
    void Function(void)? outputCompletedEvent,
    void Function(List<int>)? dataEvent,
  }) async {
    late int? resultCode;

    if (deviceId == -1 || deviceId == 0) {
      await _mPosMainPosPrinterController.selectInterface(
        device.interfaceType,
        device.address,
      );
      await _mPosMainPosPrinterController.selectCommandMode(commandMode);
      await _mPosMainPosPrinterController.setKeepNetworkConnection(1);

      resultCode = await _mPosMainPosPrinterController.openService(
        deviceId: deviceId,
        timeout: timeout,
      );

      if (resultCode == 0 || resultCode == 1) {
        _mPosMainPosPrinterController.printerStatusEventStream
            .listen(printerStatusEvent);
        _mPosMainPosPrinterController.outputCompletedEventStream
            .listen(outputCompletedEvent);
        _mPosMainPosPrinterController.dataEventStream.listen(dataEvent);

        // call 'asbEnable' with 1 for getting a event for printer status
        await _mPosMainPosPrinterController.asbEnable(1);
      }
    } else if (1 <= deviceId && deviceId <= 9) {
      // Label printer connected via USB peripheral
      _mPosPeripheralLabelPrinterController.selectInterface(
        device.interfaceType,
        device.address,
      );
      _mPosPeripheralLabelPrinterController.selectCommandMode(commandMode);

      resultCode = await _mPosPeripheralLabelPrinterController.openService(
        deviceId: deviceId,
        timeout: timeout,
      );

      if (resultCode == 0 || resultCode == 1) {
        _mPosPeripheralLabelPrinterController.outputCompletedEventStream
            .listen(outputCompletedEvent);
        _mPosPeripheralLabelPrinterController.dataEventStream.listen(dataEvent);
      }
    } else if (11 <= deviceId && deviceId <= 19) {
      // POS printer connected via USB peripheral
      _mPosPeripheralPosPrinterController.selectInterface(
        device.interfaceType,
        device.address,
      );
      _mPosPeripheralPosPrinterController.selectCommandMode(commandMode);

      resultCode = await _mPosPeripheralPosPrinterController.openService(
        deviceId: deviceId,
        timeout: timeout,
      );

      if (resultCode == 0 || resultCode == 1) {
        _mPosPeripheralPosPrinterController.printerStatusEventStream
            .listen(printerStatusEvent);
        _mPosPeripheralPosPrinterController.outputCompletedEventStream
            .listen(outputCompletedEvent);
        _mPosPeripheralPosPrinterController.dataEventStream.listen(dataEvent);

        // call 'asbEnable' with 1 for getting a event for printer status
        await _mPosPeripheralPosPrinterController.asbEnable(1);
      }
    } else if (20 <= deviceId && deviceId <= 29) {
      // HID input device connected via USB peripheral
      _mPosHidController.selectInterface(
        device.interfaceType,
        device.address,
      );
      _mPosHidController.selectCommandMode(commandMode);

      resultCode = await _mPosHidController.openService(
        deviceId: deviceId,
        timeout: timeout,
      );

      if (resultCode == 0 || resultCode == 1) {
        if (Platform.isAndroid) {
          await _listenPeripheralData(
            mPosController: _mPosHidController,
            key: "hid",
            onData: dataEvent,
          );
        }
        _mPosHidController.dataEventStream.listen(dataEvent);
      }
    } else if (40 <= deviceId && deviceId <= 49) {
      // Barcode scanner connected via USB peripheral
      _mPosScannerController.selectInterface(
        device.interfaceType,
        device.address,
      );
      _mPosScannerController.selectCommandMode(commandMode);

      resultCode = await _mPosScannerController.openService(
        deviceId: deviceId,
        timeout: timeout,
      );

      if (resultCode == 0 || resultCode == 1) {
        if (Platform.isAndroid) {
          await _listenPeripheralData(
            mPosController: _mPosScannerController,
            key: "scanner",
            onData: dataEvent,
          );
        }
        _mPosScannerController.dataEventStream.listen(dataEvent);
      }
    } else if (60 <= deviceId && deviceId <= 69) {
      // RFID connected via USB peripheral
      _mPosRfidController.selectInterface(
        device.interfaceType,
        device.address,
      );
      _mPosRfidController.selectCommandMode(commandMode);

      resultCode = await _mPosRfidController.openService(
        deviceId: deviceId,
        timeout: timeout,
      );

      if (resultCode == 0 || resultCode == 1) {
        if (Platform.isAndroid) {
          _listenPeripheralData(
            mPosController: _mPosRfidController,
            key: "rfid",
            onData: dataEvent,
          );
        }
        _mPosRfidController.dataEventStream.listen(dataEvent);
      }
    } else if (70 <= deviceId && deviceId <= 79) {
      // Dallas key reader connected via USB peripheral
      _mPosDallasKeyController.selectInterface(
        device.interfaceType,
        device.address,
      );
      _mPosDallasKeyController.selectCommandMode(commandMode);

      resultCode = await _mPosDallasKeyController.openService(
        deviceId: deviceId,
        timeout: timeout,
      );

      if (resultCode == 0 || resultCode == 1) {
        if (Platform.isAndroid) {
          _listenPeripheralData(
            mPosController: _mPosDallasKeyController,
            key: "dallasKey",
            onData: dataEvent,
          );
        }
        _mPosDallasKeyController.dataEventStream.listen(dataEvent);
      }
    } else if (80 <= deviceId && deviceId <= 89) {
      // NFC connected via USB peripheral
      _mPosNfcController.selectInterface(
        device.interfaceType,
        device.address,
      );
      _mPosNfcController.selectCommandMode(commandMode);

      resultCode = await _mPosNfcController.openService(
        deviceId: deviceId,
        timeout: timeout,
      );

      if (resultCode == 0 || resultCode == 1) {
        if (Platform.isAndroid) {
          _listenPeripheralData(
            mPosController: _mPosNfcController,
            key: "nfc",
            onData: dataEvent,
          );
        }
        _mPosNfcController.dataEventStream.listen(dataEvent);
      }
    } else if (110 <= deviceId && deviceId <= 119) {
      // BCD connected via USB peripheral
      _mPosBcdController.selectInterface(
        device.interfaceType,
        device.address,
      );
      _mPosBcdController.selectCommandMode(commandMode);

      resultCode = await _mPosBcdController.openService(
        deviceId: deviceId,
        timeout: timeout,
      );
    } else if ((100 <= deviceId && deviceId <= 109) &&
        (120 <= deviceId && deviceId <= 129)) {
      // USB to Serial connected via USB peripheral
      _mPosUsbToSerialController.selectInterface(
        device.interfaceType,
        device.address,
      );
      _mPosUsbToSerialController.selectCommandMode(commandMode);

      resultCode = await _mPosUsbToSerialController.openService(
        deviceId: deviceId,
        timeout: timeout,
      );

      if (resultCode == 0 || resultCode == 1) {
        if (Platform.isAndroid) {
          _listenPeripheralData(
            mPosController: _mPosUsbToSerialController,
            key: "rfid",
            onData: dataEvent,
          );
        }
        _mPosUsbToSerialController.dataEventStream.listen(dataEvent);
      }
    } else if (130 <= deviceId && deviceId <= 139) {
      // Scale connected via USB peripheral
      _mPosScaleController.selectInterface(
        device.interfaceType,
        device.address,
      );
      _mPosScaleController.selectCommandMode(commandMode);

      resultCode = await _mPosScaleController.openService(
        deviceId: deviceId,
        timeout: timeout,
      );

      if (resultCode == 0 || resultCode == 1) {
        if (Platform.isAndroid) {
          _listenPeripheralData(
            mPosController: _mPosScaleController,
            key: "scale",
            onData: dataEvent,
          );
        }
        _mPosScaleController.dataEventStream.listen(dataEvent);
      }
    } else {
      debugPrint("Invalidate Device ID");
      return -1;
    }

    if (resultCode == null || (resultCode != 0 && resultCode != 1)) {
      debugPrint("Failed to connect. result code: $resultCode");
    }

    return resultCode ?? -1;
  }

  Future<bool> disconnect({required deviceId, int timeout = 3}) async {
    int? result;

    if (deviceId == -1 || deviceId == 0) {
      if (await _mPosMainPosPrinterController.isOpen() != 0) {
        await _mPosMainPosPrinterController.closeService(timeout: timeout);
      }
    } else if (1 <= deviceId && deviceId <= 9) {
      result = await _mPosPeripheralLabelPrinterController.closeService(
          timeout: timeout);
    } else if (11 <= deviceId && deviceId <= 19) {
      result = await _mPosPeripheralPosPrinterController.closeService(
        timeout: timeout,
      );
    } else if (20 <= deviceId && deviceId <= 29) {
      if (Platform.isAndroid) {
        _isolateMap["hid"]?.kill;
      }
      result = await _mPosHidController.closeService(timeout: timeout);
    } else if (40 <= deviceId && deviceId <= 49) {
      if (Platform.isAndroid) {
        _isolateMap["scanner"]?.kill;
      }
      result = await _mPosScannerController.closeService(timeout: timeout);
    } else if (60 <= deviceId && deviceId <= 69) {
      if (Platform.isAndroid) {
        _isolateMap["rfid"]?.kill;
      }
      result = await _mPosRfidController.closeService(timeout: timeout);
    } else if (70 <= deviceId && deviceId <= 79) {
      if (Platform.isAndroid) {
        _isolateMap["dallasKey"]?.kill;
      }
      result = await _mPosDallasKeyController.closeService(timeout: timeout);
    } else if (80 <= deviceId && deviceId <= 89) {
      if (Platform.isAndroid) {
        _isolateMap["nfc"]?.kill;
      }
      result = await _mPosNfcController.closeService(timeout: timeout);
    } else if (110 <= deviceId && deviceId <= 119) {
      result = await _mPosBcdController.closeService(timeout: timeout);
    } else if ((100 <= deviceId && deviceId <= 109) &&
        (120 <= deviceId && deviceId <= 129)) {
      if (Platform.isAndroid) {
        _isolateMap["usbToSerial"]?.kill;
      }
      result = await _mPosUsbToSerialController.closeService(timeout: timeout);
    } else if (130 <= deviceId && deviceId <= 139) {
      if (Platform.isAndroid) {
        _isolateMap["scale"]?.kill;
      }
      result = await _mPosScaleController.closeService(timeout: timeout);
    } else {
      debugPrint("Invalidate Device ID");
      return false;
    }

    for (final subscription in _receiveSubscriptionSet) {
      subscription.cancel();
    }

    debugPrint("closeService result code: $result");

    if (result != null && (result == 0 || result == 1)) {
      return true;
    } else {
      return false;
    }
  }

  Future<void> disconnectAll() async {
    await _mPosMainPosPrinterController.closeService();
    await _mPosPeripheralLabelPrinterController.closeService();
    await _mPosPeripheralPosPrinterController.closeService();
    await _mPosHidController.closeService();
    await _mPosScannerController.closeService();
    await _mPosRfidController.closeService();
    await _mPosDallasKeyController.closeService();
    await _mPosNfcController.closeService();
    await _mPosBcdController.closeService();
    await _mPosUsbToSerialController.closeService();
    await _mPosScaleController.closeService();

    _isolateMap["hid"]?.kill;
    _isolateMap["scanner"]?.kill;
    _isolateMap["rfid"]?.kill;
    _isolateMap["dallasKey"]?.kill;
    _isolateMap["nfc"]?.kill;
    _isolateMap["usbToSerial"]?.kill;
    _isolateMap["scale"]?.kill;

    for (final subscription in _receiveSubscriptionSet) {
      subscription.cancel();
    }
  }

  Future<int> checkPrinterStatus({required int deviceId}) async {
    MPosControllerPrinter targetPrinter = _checkPosPrinter(deviceId);
    int? status = -1;

    try {
      status = await targetPrinter.checkPrinterStatus();
    } catch (e) {
      debugPrint(e.toString());
    }

    return status!;
  }

  Future<void> printInLineMode({required int deviceId}) async {
    MPosControllerPrinter targetPrinter = _checkPosPrinter(deviceId);

    try {
      await targetPrinter.setTransaction(1 /*Transaction In*/);
      await targetPrinter.setCharacterset(0 /*PC437*/);
      await targetPrinter.setInternationalCharacterset(0 /*USA*/);
      // await targetPrinter.printText('Left\n', alignment: 0);
      // await targetPrinter.printText('Center\n', alignment: 1);
      // await targetPrinter.printText('Right\n', alignment: 2);
      // await targetPrinter.printText('Bitmap Font A\n', fontType: 0);
      // await targetPrinter.printText('Bitmap Font B\n', fontType: 1);
      // await targetPrinter.printText('Bitmap Font C\n', fontType: 2);
      // await targetPrinter.printText('Bold\n', bold: 1);
      // await targetPrinter.printText('Underline\n', underline: 2);
      // await targetPrinter.printText('Reverse\n', reverse: 1);
      // await targetPrinter.printText('Double Size\n',
      //     fontWidth: 1, fontHeight: 1);
      // await targetPrinter.print1DBarcode('{C1234567890', 110 /*Code128*/, 2, 50,
      //     alignment: 0, textPostion: 2);
      // await targetPrinter.printQRCode("http://www.bixolon.com", 205, 4, 51);
      await targetPrinter.printPDF417(
          "http://www.bixolon.com", 201, 0, 0, 2, 4, 4);

      // Image File
      final imageBytes = await rootBundle.load('testfiles/logo.png');
      var base64Data = base64Encode(imageBytes.buffer.asUint8List());
      await targetPrinter.printBase64Image(base64Data, 384, alignment: 1);
      await targetPrinter.cutPaper(65 /* Partial cut with feeds*/);
    } catch (e) {
      debugPrint(e.toString());
    } finally {
      // start Printing.
      await targetPrinter.setTransaction(0 /*Transaction Out,*/);
    }
  }

  Future<void> printInPageMode({required int deviceId}) async {
    MPosControllerPrinter targetPrinter = _checkPosPrinter(deviceId);

    try {
      /*
      await _printer.setPagemode(1 /*PAGE MODE IN*/);
      await _printer.setCharacterset(0);
      await _printer.setInternationalCharacterset(0);
      await _printer.setPagemodePrintArea(0, 0, 384, 400);
      await _printer.setPagemodeDirection(0);
      await _printer.printText('LEFT TO RIGHT');
      await _printer.setPagemodeDirection(1);
      await _printer.printText('BOTTOM TO TOP');
      await _printer.setPagemodeDirection(2);
      await _printer.printText('RIGHT TO LEFT',);
      await _printer.setPagemodeDirection(3);
      await _printer.printText('TOP TO BOTTOM');
      await _printer.setPagemode(0 /*PAGE MODE OUT*/);
    */
      var yPositionInDot = 50;
      await targetPrinter.setPagemode(1 /*PAGE MODE IN*/);
      await targetPrinter.setPagemodePrintArea(0, 0, 384, 384);
      await targetPrinter.setPagemodeDirection(3);
      await targetPrinter.setPagemodePosition(30, yPositionInDot);
      await targetPrinter.printText('PAGE MODE #1');
      yPositionInDot += 30;
      await targetPrinter.setPagemodePosition(30, yPositionInDot);
      await targetPrinter.printText('PAGE MODE #2');
      yPositionInDot += 70;
      await targetPrinter.setPagemodePosition(30, yPositionInDot);
      await targetPrinter.print1DBarcode('{C1234567890', 110, 2, 50);
      yPositionInDot += 30;
      await targetPrinter.setPagemodePosition(30, yPositionInDot);
    } catch (e) {
      debugPrint(e.toString());
    } finally {
      // start Printing.
      await targetPrinter.setPagemode(0 /*PAGE MODE OUT*/);
    }
  }

  Future<int> printPDFFile({required int deviceId}) async {
    MPosControllerPrinter targetPrinter = _checkPosPrinter(deviceId);
    int apiResult = 1000;

    try {
      await targetPrinter.setTransaction(1 /*Transaction In*/);
      String pdfFilePath =
          (await getTemporaryDirectory()).path + '/testPdfFile.pdf';
      final pdfBytes = await rootBundle.load('testfiles/testPdfFile.pdf');
      final buffer = pdfBytes.buffer;
      await File(pdfFilePath).writeAsBytes(
          buffer.asUint8List(pdfBytes.offsetInBytes, pdfBytes.lengthInBytes));
      apiResult = await targetPrinter.printPDFFile(pdfFilePath, 384, 0, 0,
              alignment: 1) ??
          1000;
      //await _printer.cutPaper(65 /* Partial cut with feeds*/);
    } catch (e) {
      debugPrint(e.toString());
    } finally {
      // start Printing.
      await targetPrinter.setTransaction(0 /*Transaction Out,*/);
    }
    return apiResult;
  }

  Future<String?> getFirmwareVersion({required int deviceId}) async {
    MPosControllerPrinter targetPrinter = _checkPosPrinter(deviceId);
    String? resultString = '';

    try {
      resultString = await targetPrinter.getFirmwareVersion();
    } catch (e) {
      debugPrint(e.toString());
    }
    return resultString;
  }

  Future<String?> getModelName({required int deviceId}) async {
    MPosControllerPrinter targetPrinter = _checkPosPrinter(deviceId);
    String? resultString = '';

    try {
      resultString = await targetPrinter.getModelName();
    } catch (e) {
      debugPrint(e.toString());
    }
    return resultString;
  }

  Future<String?> getStatisticsData(int info, {required int deviceId}) async {
    MPosControllerPrinter targetPrinter = _checkPosPrinter(deviceId);
    String? resultString = '';

    try {
      resultString = await targetPrinter.getStatisticsData(info);
    } catch (e) {
      debugPrint(e.toString());
    }
    return resultString;
  }

  Future<int?> sendData({
    required int deviceId,
    required String text,
    required bool isHexString,
  }) async {
    List<int> byteArray;

    if (isHexString == true) {
      byteArray = text
          .replaceAll("\r", " ")
          .replaceAll("\n", " ")
          .replaceAll("\r\n", " ")
          .split(" ")
          .where((String element) => element.isNotEmpty && element.length == 2)
          .map((String element) => int.parse(element, radix: 16))
          .toList();
    } else {
      byteArray = text.replaceAll("\n", "\r\n").codeUnits;
    }

    int? result;

    if (deviceId == -1 || deviceId == 0) {
      result = await _mPosMainPosPrinterController.directIO(byteArray);
    } else if (1 <= deviceId && deviceId <= 9) {
      result = await _mPosPeripheralLabelPrinterController.directIO(byteArray);
    } else if (11 <= deviceId && deviceId <= 19) {
      result = await _mPosPeripheralPosPrinterController.directIO(byteArray);
    } else if (110 <= deviceId && deviceId <= 119) {
      result = await _mPosBcdController.directIO(byteArray);
    } else {
      debugPrint("Invalidate Device ID");
    }

    debugPrint("Send data result code: $result");

    return Future.value(result);
  }

  MPosControllerPrinter _checkPosPrinter(int deviceId) {
    return (deviceId == -1 || deviceId == 0)
        ? _mPosMainPosPrinterController
        : _mPosPeripheralPosPrinterController;
  }

  /// For Android
  Future<void> _listenPeripheralData({
    required dynamic mPosController,
    required String key,
    required Function(List<int>)? onData,
  }) async {
    ReceivePort receivePort = _receivePortMap.putIfAbsent(
      key,
      () => ReceivePort(),
    );
    StreamSubscription subscription = _listenReceivePort(
      receivePort: receivePort,
      onData: onData,
    );
    _receiveSubscriptionSet.add(subscription);
    _isolateMap[key]?.kill();
    _isolateMap[key] = await Isolate.spawn(
      (_IsolateData isolateData) async {
        BackgroundIsolateBinaryMessenger.ensureInitialized(
          isolateData.rootToken,
        );
        while (true) {
          // controller must define getOccuredData method
          List<int>? data = await isolateData.controller.getOccurredData();

          if (data != null) {
            isolateData.sendPort.send(data);
          }

          sleep(const Duration(milliseconds: 100));
        }
      },
      _IsolateData(
        controller: mPosController,
        sendPort: receivePort.sendPort,
        rootToken: _rootToken,
      ),
    );
  }

  static StreamSubscription _listenReceivePort({
    required ReceivePort receivePort,
    required Function(List<int>)? onData,
  }) {
    return receivePort.listen(
      (dynamic message) {
        if (message is List<int>) {
          List<int> byteArray = List.of(message);

          if (byteArray.isNotEmpty) {
            byteArray.removeAt(0);
          }
          onData?.call(Uint8List.fromList(byteArray));
        }
      },
    );
  }
}

/// For Android
class _IsolateData {
  _IsolateData({
    required this.controller,
    required this.sendPort,
    required this.rootToken,
  });

  final dynamic controller;
  final SendPort sendPort;
  final RootIsolateToken rootToken;
}
