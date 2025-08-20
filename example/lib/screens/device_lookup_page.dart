import 'dart:convert';

import 'package:bxlflutterbgatelib/mpos_lookup.dart';
import 'package:bxlflutterbgatelib_example/models/vo/mpos_device.dart';
import 'package:flutter/material.dart';

import 'constants.dart';

class DeviceLookupPage extends StatefulWidget {
  const DeviceLookupPage({
    required int interfaceType,
    Key? key,
  })  : _interfaceType = interfaceType,
        super(key: key);

  final int _interfaceType;

  @override
  _DeviceLookupPageState createState() => _DeviceLookupPageState();
}

class _DeviceLookupPageState extends State<DeviceLookupPage> {
  List<MPosDevice>? _deviceList;
  bool _isRefresh = false;

  @override
  void initState() {
    super.initState();
    refreshDeviceList();
  }

  @override
  Widget build(BuildContext context) {
    return Scaffold(
      appBar: PreferredSize(
        preferredSize: const Size.fromHeight(50),
        child: AppBar(
          title: const Text('Device Discovery'),
          flexibleSpace: kAppbarGradient,
          actions: [
            Padding(
              padding: const EdgeInsets.symmetric(horizontal: 5),
              child: IconButton(
                  onPressed: () {
                    if (!_isRefresh) {
                      refreshDeviceList();
                    }
                  },
                  icon: const Icon(Icons.refresh)),
            ),
          ],
        ),
      ),
      body: _deviceList != null
          ? (_deviceList!.isNotEmpty
              ? ListView.builder(
                  itemCount: _deviceList!.length,
                  itemBuilder: _buildRow,
                )
              : const Center(
                  child: Text('No Devices Found'),
                ))
          : const Center(
              child: CircularProgressIndicator(
                color: Colors.orange,
              ),
            ),
    );
  }

  Widget _buildRow(BuildContext context, int i) {
    MPosDevice device = _deviceList!.elementAt(i);
    IconData iconData = Icons.usb;
    if (device.interfaceType == 1 || device.interfaceType == 2) {
      iconData = Icons.network_wifi;
    } else if (device.interfaceType == 4 || device.interfaceType == 8) {
      iconData = Icons.bluetooth;
    }

    return Container(
      margin: const EdgeInsets.all(5),
      decoration: BoxDecoration(
        borderRadius: const BorderRadius.all(Radius.circular(10)),
        gradient: kOrangeGradientDecoration,
      ),
      child: ListTile(
        onTap: () => Navigator.pop(context, device),
        title: Row(
          children: [
            Icon(
              iconData,
              color: Colors.white,
            ),
            const SizedBox(
              width: 20,
              height: 70,
            ),
            Column(
              crossAxisAlignment: CrossAxisAlignment.start,
              children: [
                Text(
                  device.deviceName,
                  style: const TextStyle(
                      color: Colors.white, fontWeight: FontWeight.bold),
                ),
                Text(
                  device.address,
                  style: const TextStyle(color: Colors.white),
                ),
              ],
            ),
          ],
        ),
      ),
    );
  }

  void refreshDeviceList() async {
    _isRefresh = true;

    setState(() {
      _deviceList = null;
    });

    List<MPosDevice> deviceList = [];

    switch (widget._interfaceType) {
      case 0:
        deviceList.addAll(await _lookupBluetoothInterface());
        deviceList.addAll(await _lookupBLEInterface());
        break;
      case 1:
        deviceList.addAll(await _lookupNetworkInterface());
        break;
      case 2:
        deviceList.addAll(await _lookupUSBInterface());
        break;
      case 3:
        deviceList.addAll(await _lookupBluetoothInterface());
        deviceList.addAll(await _lookupBLEInterface());
        deviceList.addAll(await _lookupNetworkInterface());
        deviceList.addAll(await _lookupUSBInterface());
        break;
    }

    // Update State
    setState(() {
      _deviceList = deviceList;
    });

    _isRefresh = false;
  }

  Future<List<MPosDevice>> _lookupBluetoothInterface() async {
    String? jsonString = await MPosLookup.getBluetoothDevices() ?? '[]';
    Iterable l = json.decode(jsonString);
    List<MPosDevice> deviceList = List<MPosDevice>.from(l.map(
      (device) => MPosDevice.fromJson(device),
    ));

    return deviceList;
  }

  Future<List<MPosDevice>> _lookupBLEInterface() async {
    String? jsonString = await MPosLookup.getBLEDevices() ?? '[]';
    Iterable l = json.decode(jsonString);
    List<MPosDevice> deviceList = List<MPosDevice>.from(l.map(
      (device) => MPosDevice.fromJson(device),
    ));

    return deviceList;
  }

  Future<List<MPosDevice>> _lookupNetworkInterface() async {
    String? jsonString = await MPosLookup.getNetworkDevices() ?? '[]';
    Iterable l = json.decode(jsonString);
    List<MPosDevice> deviceList = List<MPosDevice>.from(l.map(
      (device) => MPosDevice.fromJson(device),
    ));

    return deviceList;
  }

  Future<List<MPosDevice>> _lookupUSBInterface() async {
    String? jsonString = await MPosLookup.getUSBDevices() ?? '[]';
    Iterable l = json.decode(jsonString);
    List<MPosDevice> deviceList = List<MPosDevice>.from(l.map(
      (device) => MPosDevice.fromJson(device),
    ));

    return deviceList;
  }
  Future<List<MPosDevice>> _lookupSerialInterface() async {
    String? jsonString = await MPosLookup.getSerialDevices() ?? '[]';
    Iterable l = json.decode(jsonString);
    List<MPosDevice> deviceList = List<MPosDevice>.from(l.map(
          (device) => MPosDevice.fromJson(device),
    ));

    return deviceList;
  }
}
