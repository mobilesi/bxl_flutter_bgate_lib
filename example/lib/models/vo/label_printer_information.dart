import 'package:bxlflutterbgatelib_example/models/vo/extension/label_media_type_extension.dart';
import 'package:bxlflutterbgatelib_example/models/vo/extension/print_orientation_extension.dart';
import 'package:bxlflutterbgatelib_example/models/vo/label_media_type.dart';
import 'package:bxlflutterbgatelib_example/models/vo/print_orientation.dart';

class LabelPrinterInformation {
  int labelWidth = 52;
  int labelHeight = 75;

  int dpi = 203;

  int orientation = PrintOrientation.topToBottom.convertedInteger;
  int mediaType = LabelMediaType.gap.convertedInteger;

  int cutEnable = 0;

  static LabelPrinterInformation fromJson(Map<String, dynamic> json) {
    var printerLabelInfo = LabelPrinterInformation();

    printerLabelInfo.labelWidth = json['label_width'];
    printerLabelInfo.labelHeight = json['label_height'];
    printerLabelInfo.cutEnable = json['cut_enable'];
    printerLabelInfo.mediaType = json['media_type'];
    printerLabelInfo.orientation = json['orientation'];

    return printerLabelInfo;
  }
}
