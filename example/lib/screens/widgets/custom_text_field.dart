import 'package:flutter/material.dart';

class CustomTextField extends StatelessWidget {
  const CustomTextField({
    required TextEditingController controller,
    bool readOnly = false,
    Key? key,
  })  : _controller = controller,
        _readOnly = readOnly,
        super(key: key);

  final TextEditingController _controller;
  final bool _readOnly;

  @override
  Widget build(BuildContext context) {
    return Card(
      shape: RoundedRectangleBorder(
          side: const BorderSide(color: Colors.orange, width: 2.0),
          borderRadius: BorderRadius.circular(8.0)),
      child: SingleChildScrollView(
        child: Padding(
          padding: const EdgeInsets.all(8.0),
          child: TextField(
            controller: _controller,
            maxLines: null,
            readOnly: _readOnly,
            decoration: const InputDecoration(border: InputBorder.none),
          ),
        ),
      ),
    );
  }
}
