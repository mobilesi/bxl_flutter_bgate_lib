#ifndef FLUTTER_PLUGIN_BXLFLUTTERBGATELIB_PLUGIN_H_
#define FLUTTER_PLUGIN_BXLFLUTTERBGATELIB_PLUGIN_H_

#include "DLL_FILE/MPosControllerDevices.h"
#include "DLL_FILE/MPosControllerBCD.h"
#include "DLL_FILE/MPosControllerConfig.h"
#include "DLL_FILE/MPosControllerDallasKey.h"
#include "DLL_FILE/MPosControllerHID.h"
#include "DLL_FILE/MPosControllerLabelPrinter.h"
#include "DLL_FILE/MPosControllerMSR.h"
#include "DLL_FILE/MPosControllerNFC.h"
#include "DLL_FILE/MPosControllerPrinter.h"
#include "DLL_FILE/MPosControllerRFID.h"
#include "DLL_FILE/MPosControllerScale.h"
#include "DLL_FILE/MPosControllerScanner.h"
#include "DLL_FILE/MPosControllerTTYUSB.h"
#include "DLL_FILE/MPosLookup.h"


namespace bxlflutterbgatelib{
    class BxlflutterbgatelibPlugin : public flutter::Plugin {
    private:
        CMPosControllerBCD*             mp_bcd = NULL;
        CMPosControllerConfig*          mp_config = NULL;
        CMPosControllerDallasKey*       mp_dallaskey = NULL;
        CMPosControllerDevices*         mp_devices = NULL;
        CMPosControllerHID*             mp_hid = NULL;
        CMPosControllerLabelPrinter*    mp_label = NULL;
        CMPosControllerMSR*             mp_msr = NULL;
        CMPosControllerNFC*             mp_nfc = NULL;
        CMPosControllerPrinter*         mp_printer = NULL;
        CMPosControllerRFID*            mp_rfid = NULL;
        CMPosControllerScale*           mp_scale = NULL;
        CMPosControllerScanner*         mp_scanner = NULL;
        CMPosControllerTTYUSB*          mp_ttyusb = NULL;
        CMPosLookup*                    mp_lookup = NULL;
        
        // Method Channels
        std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> channel_lookup;
        std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> channel_devices;
        std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> channel_config;
        std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> channel_printer;
        std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> channel_bcd;
        std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> channel_label;

        std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> channel_dallaskey;
        std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> channel_hid;
        std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> channel_msr;
        std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> channel_nfc;
        std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> channel_rfid;
        std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> channel_scale;
        std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> channel_scanner;
        std::unique_ptr<flutter::MethodChannel<flutter::EncodableValue>> channel_ttyusb;

        // Event Channels
        std::unique_ptr<flutter::EventChannel<flutter::EncodableValue>> channel_printer_status_event;
        std::unique_ptr<flutter::EventChannel<flutter::EncodableValue>> channel_printer_outputcomplete_event;

        std::unique_ptr<flutter::EventChannel<flutter::EncodableValue>> channel_devices_status_event;
        std::unique_ptr<flutter::EventChannel<flutter::EncodableValue>> channel_devices_data_event;

        std::unique_ptr<flutter::EventChannel<flutter::EncodableValue>> channel_dallaskey_data_event;
        std::unique_ptr<flutter::EventChannel<flutter::EncodableValue>> channel_hid_data_event;
        std::unique_ptr<flutter::EventChannel<flutter::EncodableValue>> channel_msr_data_event;
        std::unique_ptr<flutter::EventChannel<flutter::EncodableValue>> channel_nfc_data_event;
        std::unique_ptr<flutter::EventChannel<flutter::EncodableValue>> channel_rfid_data_event;
        std::unique_ptr<flutter::EventChannel<flutter::EncodableValue>> channel_scale_data_event;
        std::unique_ptr<flutter::EventChannel<flutter::EncodableValue>> channel_scanner_data_event;
        std::unique_ptr<flutter::EventChannel<flutter::EncodableValue>> channel_ttyusb_data_event;


        static WNDPROC m_proc;
        
    public:
        void Destroybxlflutterbgatelib();
        static std::unique_ptr<BxlflutterbgatelibPlugin>& GetInstance() {
            static std::unique_ptr<BxlflutterbgatelibPlugin> instance = std::make_unique<BxlflutterbgatelibPlugin>();
            return instance;
        }

        static void SetWindowProc(HWND ah_wnd);
        static WNDPROC GetWindowProc() { return m_proc; };

     public:
      static void RegisterWithRegistrar(flutter::PluginRegistrarWindows *registrar);
      BxlflutterbgatelibPlugin();
      virtual ~BxlflutterbgatelibPlugin();
    };

  // namespace bxlflutterbgatelib
}
#endif  // FLUTTER_PLUGIN_BXLFLUTTERBGATELIB_PLUGIN_H_
