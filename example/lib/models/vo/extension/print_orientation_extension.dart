import 'package:bxlflutterbgatelib_example/models/vo/print_orientation.dart';

extension PrintOrientationExtension on PrintOrientation {
  int get convertedInteger {
    switch (this) {
      case PrintOrientation.topToBottom:
        return 0;
      case PrintOrientation.bottomToTop:
        return 1;
      default:
        return 0;
    }
  }

  String get convertedText {
    switch (this) {
      case PrintOrientation.topToBottom:
        return 'T';
      case PrintOrientation.bottomToTop:
        return 'B';
      default:
        return '';
    }
  }
}
