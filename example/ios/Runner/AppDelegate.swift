import UIKit
import Flutter

import frameworkMPosSDK

@UIApplicationMain
@objc class AppDelegate: FlutterAppDelegate {
    override func application(
        _ application: UIApplication,
        didFinishLaunchingWithOptions launchOptions: [UIApplication.LaunchOptionsKey: Any]?
    ) -> Bool {
        debugPrint("MPOS SDK Version: ", MPosLibVersion.getInfo())
        
        // Open the file 'AppDelegate.swift' located under Runner > Runner in the Project navigator.
        GeneratedPluginRegistrant.register(with: self)
        return super.application(application, didFinishLaunchingWithOptions: launchOptions)
    }
}
