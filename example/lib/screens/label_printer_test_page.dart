import 'package:bxlflutterbgatelib_example/models/mpos_controller/mpos_label_printer_controller.dart';
import 'package:bxlflutterbgatelib_example/models/vo/label_printer_information.dart';
import 'package:bxlflutterbgatelib_example/models/vo/mpos_device.dart';
import 'package:bxlflutterbgatelib_example/models/vo/mpos_device_id.dart';
import 'package:bxlflutterbgatelib_example/screens/constants.dart';
import 'package:bxlflutterbgatelib_example/screens/device_id_list_page.dart';
import 'package:bxlflutterbgatelib_example/screens/device_lookup_page.dart';
import 'package:bxlflutterbgatelib_example/screens/label_printer_setting_page.dart';
import 'package:bxlflutterbgatelib_example/screens/widgets/custom_gradient_button.dart';
import 'package:bxlflutterbgatelib_example/screens/widgets/custom_progress_indicator.dart';
import 'package:bxlflutterbgatelib_example/screens/widgets/custom_text_field.dart';
import 'package:flutter/material.dart';
import 'package:intl/intl.dart';
import 'dart:io';

class LabelPrinterTestPage extends StatefulWidget {
  const LabelPrinterTestPage({Key? key}) : super(key: key);

  @override
  _LabelPrinterTestPageState createState() => _LabelPrinterTestPageState();
}

class _LabelPrinterTestPageState extends State<LabelPrinterTestPage>
    with ChangeNotifier {
  final LabelPrinterInformation _printerLabelInfo = LabelPrinterInformation();
  late final MPosLabelPrinterController _labelPrinterController =
      MPosLabelPrinterController(labelInfo: _printerLabelInfo);

  final TextEditingController _outputTextEditingController =
      TextEditingController();

  MPosDevice? deviceInfo;
  int? _deviceId = -1;
  bool _isOpen = false;
  bool _showWaiting = false;

  @override
  void dispose() async {
    _labelPrinterController.disconnect();
    _outputTextEditingController.dispose();

    super.dispose();
  }

  @override
  Widget build(BuildContext context) {
    return GestureDetector(
      onTap: () => FocusManager.instance.primaryFocus?.unfocus(),
      child: Scaffold(
        appBar: PreferredSize(
          preferredSize: const Size.fromHeight(50),
          child: AppBar(
            title: const Text(
              'Label Printing',
              style: TextStyle(fontWeight: FontWeight.bold, fontSize: 23),
            ),
            flexibleSpace: kAppbarGradient,
            actions: [
              Padding(
                padding: const EdgeInsets.symmetric(horizontal: 10),
                child: IconButton(
                    onPressed: () {
                      Navigator.push(
                          context,
                          MaterialPageRoute(
                              builder: (context) => LabelPrinterSettingPage(
                                    labelInfo: _printerLabelInfo,
                                  )));
                    },
                    icon: const Icon(Icons.settings)),
              ),
            ],
          ),
        ),
        body: Stack(
          children: _showWaiting
              ? [
                  _testButtonWidgets(context),
                  const CustomProgressIndicator(label: 'Waiting...')
                ]
              : [_testButtonWidgets(context)],
        ),
      ),
    );
  }

  Widget _testButtonWidgets(BuildContext context) {
    return Positioned.fill(
        child: SingleChildScrollView(
      child: Align(
        alignment: Alignment.center,
        child: Column(
          children: [
            Padding(
              padding: const EdgeInsets.all(10),
              child: SizedBox(
                height: 200,
                child: CustomTextField(
                  controller: _outputTextEditingController,
                ),
              ),
            ),
            const Divider(),
            Padding(
              padding: const EdgeInsets.all(5),
              child: Row(
                mainAxisAlignment: MainAxisAlignment.center,
                children: [
                  const SizedBox(width: 10),
                  CustomGradientButton(
                      buttonLabel: 'Discovery',
                      onPressed: () {
                        _callDeviceMethod(context, 'discoveryDevice');
                      }),
                  const SizedBox(width: 10),
                  CustomGradientButton(
                      buttonLabel: 'Device ID List',
                      onPressed: (deviceInfo?.address == null)
                          ? null
                          : () =>
                              _callDeviceMethod(context, 'getDeviceIdList')),
                  const SizedBox(width: 10),
                ],
              ),
            ),
            Padding(
              padding: const EdgeInsets.all(5),
              child: Row(
                mainAxisAlignment: MainAxisAlignment.center,
                children: [
                  const SizedBox(width: 10),
                  CustomGradientButton(
                      buttonLabel: 'Open',
                      onPressed: (deviceInfo?.address == null || _isOpen)
                          ? null
                          : () => _callDeviceMethod(context, 'openDevice')),
                  const SizedBox(width: 10),
                  CustomGradientButton(
                      buttonLabel: 'Close',
                      onPressed: _isOpen
                          ? () => _callDeviceMethod(context, 'closeDevice')
                          : null),
                  const SizedBox(
                    width: 10,
                  ),
                ],
              ),
            ),
            const Divider(),
            Padding(
              padding: const EdgeInsets.all(5),
              child: Row(
                mainAxisAlignment: MainAxisAlignment.center,
                children: [
                  const SizedBox(width: 10),
                  CustomGradientButton(
                      buttonLabel: 'Check Printer Status',
                      onPressed: _isOpen
                          ? () =>
                              _callDeviceMethod(context, 'checkPrinterStatus')
                          : null),
                  const SizedBox(width: 10),
                ],
              ),
            ),
            const Divider(),
            Padding(
              padding: const EdgeInsets.all(5),
              child: Row(
                mainAxisAlignment: MainAxisAlignment.center,
                children: [
                  const SizedBox(width: 10),
                  CustomGradientButton(
                      buttonLabel: 'Print Label',
                      onPressed: _isOpen
                          ? () => _callDeviceMethod(context, 'printLabel')
                          : null),
                  const SizedBox(width: 10),
                ],
              ),
            ),
            Padding(
              padding: const EdgeInsets.all(5),
              child: Row(
                mainAxisAlignment: MainAxisAlignment.center,
                children: [
                  const SizedBox(width: 10),
                  CustomGradientButton(
                      buttonLabel: Platform.isWindows
                          ? 'Print 2DBarcode'
                          : 'Print Label (PDF File)',
                      onPressed: _isOpen
                          ? () => _callDeviceMethod(
                              context,
                              Platform.isWindows
                                  ? 'print2DBarcode'
                                  : 'printPDFFile')
                          : null),
                  const SizedBox(width: 10),
                ],
              ),
            ),
            const Divider(),
            Padding(
              padding: const EdgeInsets.all(5),
              child: Row(
                mainAxisAlignment: MainAxisAlignment.center,
                children: [
                  const SizedBox(width: 10),
                  CustomGradientButton(
                      buttonLabel: 'Model Name',
                      onPressed: _isOpen
                          ? () => _callDeviceMethod(context, 'getModelName')
                          : null),
                  const SizedBox(width: 10),
                  CustomGradientButton(
                      buttonLabel: 'Firmware Version',
                      onPressed: _isOpen
                          ? () =>
                              _callDeviceMethod(context, 'getFirmwareVersion')
                          : null),
                  const SizedBox(
                    width: 10,
                  ),
                ],
              ),
            ),
            const Divider(),
            Padding(
              padding: const EdgeInsets.all(5),
              child: Row(
                mainAxisAlignment: MainAxisAlignment.center,
                children: [
                  const SizedBox(width: 10),
                  CustomGradientButton(
                      buttonLabel: 'drawImageFile',
                      onPressed: _isOpen
                          ? () => _callDeviceMethod(context, 'drawImageFile')
                          : null),
                  const SizedBox(width: 10),
                ],
              ),
            ),
          ],
        ),
      ),
    ));
  }

  void _callDeviceMethod(BuildContext context, String methodName) async {
    if (_showWaiting) {
      return;
    }

    _showProgressWidget(true);

    switch (methodName) {
      case 'discoveryDevice':
        _discoveryDevice(context);
        break;
      case 'getDeviceIdList':
        _getDeviceIdList(context);
        break;
      case 'openDevice':
        _openDevice(context);
        break;
      case 'closeDevice':
        _closeDevice(context);
        break;
      case 'checkPrinterStatus':
        _checkPrinterStatus(context);
        break;
      case 'printLabel':
        _printLabel(context);
        break;
      case 'printPDFFile':
        _printPDFFile(context);
        break;
      case 'getModelName':
        _getModelName(context);
        break;
      case 'getFirmwareVersion':
        _getFirmwareVersion(context);
        break;
      case 'rfidCalibration':
        _rfidCalibration(context);
        break;
      case 'rfidTagWriting':
        _rfidTagWriting(context);
        break;
      case 'print2DBarcode':
        _print2DBarcode(context);
        break;
      case 'drawImageFile':
        _drawImageFile(context);
    }

    _showProgressWidget(false);
  }

  void _openDevice(BuildContext context) async {
    if (deviceInfo == null) {
      return;
    }

    final result = await _labelPrinterController.connect(
      deviceInfo!,
      deviceId: _deviceId ?? -1,
      timeout: 3,
      outputCompletedEvent: _outputCompletedMessage,
      dataEvent: _dataMessage,
    );
    if (result == 0 || result == 1) {
      setState(() {
        _isOpen = true;
        _outputTextEditingController.text += 'Connected with the printer\r\n';
      });
    } else {
      setState(() {
        _outputTextEditingController.text +=
            'Failed in connecting with the printer, ERR CODE: $result\r\n';
      });
    }
  }

  void _closeDevice(BuildContext context) async {
    await _labelPrinterController.disconnect(timeout: 3).then((value) {
      setState(() {
        _isOpen = false;
        _outputTextEditingController.text +=
            'Disconnected with the printer\r\n';
      });
    });
  }

  void _checkPrinterStatus(BuildContext context) async {
    var status = await _labelPrinterController.checkPrinterStatus();
    _updatePrinterStatusMessage(status);
  }

  void _printLabel(BuildContext context) async {
    await _labelPrinterController.printLabel();
  }

  void _printPDFFile(BuildContext context) async {
    int result = await _labelPrinterController.printPDFFile();
    if (result != 0) {
      setState(() {
        _outputTextEditingController.text +=
            'Failed in printing PDF file, ERR CODE: $result\r\n';
      });
    }
  }

  void _print2DBarcode(BuildContext context) async {
    await _labelPrinterController.print2DBarcode();
  }

  void _drawImageFile(BuildContext context) async {
    int result = await _labelPrinterController.drawImageFile();
    if (result != 0) {
      setState(() {
        _outputTextEditingController.text +=
            'Failed Draw Image file, ERR CODE: $result\r\n';
      });
    }
  }

  void _rfidCalibration(BuildContext context) async {
    await _labelPrinterController.rfidCalibration();
  }

  void _rfidTagWriting(BuildContext context) async {
    await _labelPrinterController.rfidTagWriting();
  }

  void _getFirmwareVersion(BuildContext context) async {
    final resultString = await _labelPrinterController.getFirmwareVersion();
    setState(() {
      _outputTextEditingController.text += '$resultString\r\n';
    });
  }

  void _getModelName(BuildContext context) async {
    final resultString = await _labelPrinterController.getModelName();
    setState(() {
      _outputTextEditingController.text += '$resultString\r\n';
    });
  }

  void _discoveryDevice(BuildContext context) async {
    _closeDevice(context);
    final device = await Navigator.push(
        context,
        MaterialPageRoute(
            builder: (context) => const DeviceLookupPage(interfaceType: 3)));
    setState(() {
      deviceInfo = device;
    });
    if (device != null) {
      _deviceId = -1;
    }
    _outputTextEditingController.text +=
        '${deviceInfo?.deviceName}, ${deviceInfo?.address}, ${deviceInfo?.interfaceType}\r\n';
  }

  void _getDeviceIdList(BuildContext context) async {
    MPosDeviceId? deviceId = await Navigator.push(
        context,
        MaterialPageRoute(
          builder: (context) => DeviceIdListPage(printerInfo: deviceInfo),
        ));

    if (deviceId != null) {
      setState(() {
        _deviceId = deviceId.deviceId;
      });
    }

    _outputTextEditingController.text +=
        '${deviceInfo?.deviceName}, ${deviceInfo?.address}, ${deviceInfo?.interfaceType}\r\n';
  }

  void _showProgressWidget(bool printing) {
    setState(() {
      if (printing) {
        _showWaiting = printing;
        return;
      }
      Future.delayed(const Duration(milliseconds: 500), () {
        setState(() {
          _showWaiting = printing;
        });
      });
    });
  }

  void _updatePrinterStatusMessage(int status) {
    setState(() {
      if (status == 0) {
        _outputTextEditingController.text += 'NORMAL ($status)\r\n';
      } else if (status < 0) {
        _outputTextEditingController.text +=
            'Failed in checking the printer status ($status)\r\n';
      } else {
        if (status & 1 != 0) {
          _outputTextEditingController.text += 'PAPER EMPTY ($status)\r\n';
        }
        if (status & 2 != 0) {
          _outputTextEditingController.text += 'COVER OPEN ($status)\r\n';
        }
        if (status & 4 != 0) {
          _outputTextEditingController.text += 'CUTTER JAM ($status)\r\n';
        }
        if (status & 8 != 0) {
          _outputTextEditingController.text += 'TPH OVER-HEAT ($status)\r\n';
        }
        if (status & 16 != 0) {
          _outputTextEditingController.text += 'GAP ERROR ($status)\r\n';
        }
        if (status & 32 != 0) {
          _outputTextEditingController.text += 'RIBBON END ($status)\r\n';
        }
        if (status & 64 != 0) {
          _outputTextEditingController.text += 'BUILDING LABEL ($status)\r\n';
        }
        if (status & 128 != 0) {
          _outputTextEditingController.text += 'PRINTING LABEL ($status)\r\n';
        }
        if (status & 256 != 0) {
          _outputTextEditingController.text += 'LABEL PAUSED ($status)\r\n';
        }
        if (status & 512 != 0) {
          _outputTextEditingController.text += 'BOARD OVER-HEAT ($status)\r\n';
        }
        if (status & 1024 != 0) {
          _outputTextEditingController.text += 'MOTOR OVER-HEAT ($status)\r\n';
        }
        if (status & 2048 != 0) {
          _outputTextEditingController.text +=
              'WAITING FOR LABEL TAKEN ($status)\r\n';
        }
        if (status & 4096 != 0) {
          _outputTextEditingController.text +=
              'RFID WRITING ERROR ($status)\r\n';
        }
      }
    });
  }

  void _outputCompletedMessage(void _) {
    setState(() {
      _outputTextEditingController.text += 'OutputCompletedEvent received\n';
    });
  }

  void _dataMessage(List<int> dataArray) {
    String dataString = dataArray
        .map((int element) => element.toRadixString(16).padLeft(2, "0"))
        .join(" ");

    setState(() {
      _outputTextEditingController.text +=
          "${DateFormat("HH:mm:ss").format(DateTime.now())}\n"
          "Data Received: $dataString\n\n";
    });

    debugPrint("Data Received: ${dataArray.toString()}");
  }
}
