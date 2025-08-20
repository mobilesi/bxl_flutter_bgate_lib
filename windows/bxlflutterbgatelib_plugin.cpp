#include "bxlflutterbgatelib_plugin.h"

// global
HWND gh_wnd;

namespace bxlflutterbgatelib {

    BxlflutterbgatelibPlugin::BxlflutterbgatelibPlugin() {
        if(!mp_bcd)mp_bcd = new CMPosControllerBCD;
        if (!mp_config)mp_config = new CMPosControllerConfig;
        if (!mp_dallaskey)mp_dallaskey = new CMPosControllerDallasKey;
        if (!mp_hid)mp_hid = new CMPosControllerHID;
        if (!mp_label)mp_label = new CMPosControllerLabelPrinter;
        if (!mp_msr)mp_msr = new CMPosControllerMSR;
        if (!mp_nfc)mp_nfc = new CMPosControllerNFC;
        if (!mp_printer)mp_printer = new CMPosControllerPrinter;
        if (!mp_rfid)mp_rfid = new CMPosControllerRFID;
        if (!mp_scale)mp_scale = new CMPosControllerScale;
        if (!mp_scanner)mp_scanner = new CMPosControllerScanner;
        if (!mp_ttyusb)mp_ttyusb = new CMPosControllerTTYUSB;
        if (!mp_lookup)mp_lookup = new CMPosLookup;
    }

    BxlflutterbgatelibPlugin::~BxlflutterbgatelibPlugin() {
        Destroybxlflutterbgatelib();
    }
    void BxlflutterbgatelibPlugin::Destroybxlflutterbgatelib() {
        if(gh_wnd)gh_wnd = NULL;
        if (mp_bcd) {
            delete mp_bcd;
            mp_bcd = NULL;
        }
        if (mp_config) {
            delete mp_config;
            mp_config = NULL;
        }
        if (mp_dallaskey) {
            mp_dallaskey->dallaskey_data_event_sink = NULL;
            delete mp_dallaskey;
            mp_dallaskey = NULL;
        }
        if (mp_devices) {
            mp_devices->devices_data_event_sink = NULL;
            mp_devices->devices_status_event_sink = NULL;
            delete mp_devices;
            mp_devices = NULL;
        }
        if (mp_hid) {
            mp_hid->hid_data_event_sink = NULL;
            delete mp_hid;
            mp_hid = NULL;
        }
        if (mp_label) {
            mp_label->devices_data_event_sink = NULL;
            mp_label->devices_status_event_sink = NULL;
            delete mp_label;
            mp_label = NULL;
        }
        if (mp_msr) {
            mp_msr->msr_data_event_sink = NULL;
            delete mp_msr;
            mp_msr = NULL;
        }
        if (mp_nfc) {
            mp_nfc->nfc_data_event_sink = NULL;
            delete mp_nfc;
            mp_nfc = NULL;
        }
        if (mp_printer) {
            mp_printer->printer_outputcomplete_event_sink = NULL;
            mp_printer->printer_status_event_sink = NULL;
            delete mp_printer;
            mp_printer = NULL;
        }
        if (mp_rfid) {
            mp_rfid->rfid_data_event_sink = NULL;
            delete mp_rfid;
            mp_rfid = NULL;
        }
        if (mp_scale) {
            mp_scale->scale_data_event_sink = NULL;
            delete mp_scale;
            mp_scale = NULL;
        }
        if (mp_scanner) {
            mp_scanner->scanner_data_event_sink = NULL;
            delete mp_scanner;
            mp_scanner = NULL;
        }
        if (mp_ttyusb) {
            mp_ttyusb->ttyusb_data_event_sink = NULL;
            delete mp_ttyusb;
            mp_ttyusb = NULL;
        }
        if (mp_lookup) {
            delete mp_lookup;
            mp_lookup = NULL;
        }
    }

    LRESULT CALLBACK WindowProc(HWND hwnd, UINT message, WPARAM w_param, LPARAM l_param) {
        switch (message) {
        case STATUS_EVENT_MSG: {
            EventSinkData* p_temp = (EventSinkData*)l_param;
            flutter::EventSink<flutter::EncodableValue>* event_sink = static_cast<flutter::EventSink<flutter::EncodableValue>*>(p_temp->event_sink);
            if (event_sink)  event_sink->Success(flutter::EncodableValue(p_temp->status));
            delete p_temp;
            return 0;
        }
        case DATA_EVENT_MSG: {
            EventSinkData* p_temp = (EventSinkData*)l_param;
            flutter::EventSink<flutter::EncodableValue>* event_sink = static_cast<flutter::EventSink<flutter::EncodableValue>*>(p_temp->event_sink);

            std::vector<int> int_array;
            const TCHAR* p_pos = p_temp->data;
            while (*p_pos) {
                int_array.push_back(static_cast<int>(*p_pos));
                p_pos++;
            }

            if (event_sink) event_sink->Success(flutter::EncodableValue(int_array));
            delete p_temp;
            return 0;
        }
        case OUTPUTCOMPLETE_EVENT_MSG: {
            EventSinkData* p_temp = (EventSinkData*)l_param;
            flutter::EventSink<flutter::EncodableValue>* event_sink = static_cast<flutter::EventSink<flutter::EncodableValue>*>(p_temp->event_sink);
            if (event_sink) event_sink->Success();
            delete p_temp;
            return 0;
        }
        default:
            return CallWindowProc(BxlflutterbgatelibPlugin::GetInstance()->GetWindowProc(),hwnd, message, w_param, l_param);
        }
    }
    
    // static
    WNDPROC BxlflutterbgatelibPlugin::m_proc = nullptr;
    void BxlflutterbgatelibPlugin::SetWindowProc(HWND ah_wnd) {
        m_proc = reinterpret_cast<WNDPROC>(SetWindowLongPtr(ah_wnd, GWLP_WNDPROC, reinterpret_cast<LONG_PTR>(WindowProc)));
        gh_wnd = ah_wnd;
    }
    // static
    void BxlflutterbgatelibPlugin::RegisterWithRegistrar(
        flutter::PluginRegistrarWindows *registrar) {

        auto& plugin = BxlflutterbgatelibPlugin::GetInstance();

        // Registration Method Channel
        plugin->channel_lookup = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposlookup",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_devices = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/devices",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_config = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/config",
            &flutter::StandardMethodCodec::GetInstance());

        plugin->channel_printer = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/printer",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_bcd = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/bcd",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_label = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/labelprinter",
            &flutter::StandardMethodCodec::GetInstance());

        plugin->channel_dallaskey = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/dallaskey",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_hid = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/hid",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_msr = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/msr",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_nfc = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/nfc",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_rfid = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/rfid",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_scale = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/scale",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_scanner = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/scanner",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_ttyusb = std::make_unique<flutter::MethodChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/usbtoserial",
            &flutter::StandardMethodCodec::GetInstance());

        // SetMessageHandle
        plugin->channel_lookup->SetMethodCallHandler(
            [plugin_pointer = plugin.get()](const auto& call, auto result) {
                plugin_pointer->mp_lookup->HandleMethodCallLookup(call, std::move(result));
            });
        plugin->channel_devices->SetMethodCallHandler(
            [plugin_pointer = plugin.get()](const auto& call, auto result) {
                plugin_pointer->mp_devices->HandleMethodCallDevices(call, std::move(result));
            });
        plugin->channel_config->SetMethodCallHandler(
            [plugin_pointer = plugin.get()](const auto& call, auto result) {
                plugin_pointer->mp_config->HandleMethodCallConfig(call, std::move(result));
            });
        plugin->channel_printer->SetMethodCallHandler(
            [plugin_pointer = plugin.get()](const auto& call, auto result) {
                plugin_pointer->mp_printer->HandleMethodCallPrinter(call, std::move(result));
            });
        plugin->channel_bcd->SetMethodCallHandler(
            [plugin_pointer = plugin.get()](const auto& call, auto result) {
                plugin_pointer->mp_bcd->HandleMethodCallBCD(call, std::move(result));
            });
        plugin->channel_label->SetMethodCallHandler(
            [plugin_pointer = plugin.get()](const auto& call, auto result) {
                plugin_pointer->mp_label->HandleMethodCallLabelPrinter(call, std::move(result));
            });

        plugin->channel_dallaskey->SetMethodCallHandler(
            [plugin_pointer = plugin.get()](const auto& call, auto result) {
                plugin_pointer->mp_dallaskey->HandleMethodCallDallaskey(call, std::move(result));
            });
        plugin->channel_hid->SetMethodCallHandler(
            [plugin_pointer = plugin.get()](const auto& call, auto result) {
                plugin_pointer->mp_hid->HandleMethodCallHID(call, std::move(result));
            });
        plugin->channel_msr->SetMethodCallHandler(
            [plugin_pointer = plugin.get()](const auto& call, auto result) {
                plugin_pointer->mp_msr->HandleMethodCallMSR(call, std::move(result));
            });
        plugin->channel_nfc->SetMethodCallHandler(
            [plugin_pointer = plugin.get()](const auto& call, auto result) {
                plugin_pointer->mp_nfc->HandleMethodCallNFC(call, std::move(result));
            });
        plugin->channel_rfid->SetMethodCallHandler(
            [plugin_pointer = plugin.get()](const auto& call, auto result) {
                plugin_pointer->mp_rfid->HandleMethodCallRFID(call, std::move(result));
            });
        plugin->channel_scale->SetMethodCallHandler(
            [plugin_pointer = plugin.get()](const auto& call, auto result) {
                plugin_pointer->mp_scale->HandleMethodCallScale(call, std::move(result));
            });
        plugin->channel_scanner->SetMethodCallHandler(
            [plugin_pointer = plugin.get()](const auto& call, auto result) {
                plugin_pointer->mp_scanner->HandleMethodCallScanner(call, std::move(result));
            });
        plugin->channel_ttyusb->SetMethodCallHandler(
            [plugin_pointer = plugin.get()](const auto& call, auto result) {
                plugin_pointer->mp_ttyusb->HandleMethodCallTTYUSB(call, std::move(result));
            });

        // Registration Event Channel
        plugin->channel_printer_status_event = std::make_unique<flutter::EventChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/printer/status",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_printer_outputcomplete_event = std::make_unique<flutter::EventChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/printer/outputcompleted",
            &flutter::StandardMethodCodec::GetInstance());

        plugin->channel_devices_status_event = std::make_unique<flutter::EventChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/devices/status",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_devices_data_event = std::make_unique<flutter::EventChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/devices/data",
            &flutter::StandardMethodCodec::GetInstance());

        plugin->channel_dallaskey_data_event = std::make_unique<flutter::EventChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/dallaskey/data",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_hid_data_event = std::make_unique<flutter::EventChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/hid/data",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_msr_data_event = std::make_unique<flutter::EventChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/msr/data",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_nfc_data_event = std::make_unique<flutter::EventChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/nfc/data",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_rfid_data_event = std::make_unique<flutter::EventChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/rfid/data",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_scale_data_event = std::make_unique<flutter::EventChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/scale/data",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_scanner_data_event = std::make_unique<flutter::EventChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/scanner/data",
            &flutter::StandardMethodCodec::GetInstance());
        plugin->channel_ttyusb_data_event = std::make_unique<flutter::EventChannel<flutter::EncodableValue>>(
            registrar->messenger(), "com.bixolon.mposcontroller/usbtoserial/data",
            &flutter::StandardMethodCodec::GetInstance());



        //// Event µî·Ï
        auto printer_status_event_handler =
            std::make_unique<flutter::StreamHandlerFunctions<flutter::EncodableValue>>(
                [plugin_pointer = plugin.get()]
                    (const flutter::EncodableValue* arguments,
                    std::unique_ptr<flutter::EventSink<flutter::EncodableValue>>&& events)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_printer->printer_status_event_sink = std::move(events);
                    plugin_pointer->mp_printer->setStatusUpdateEvent(plugin_pointer->mp_printer->StatusUpdateEvent);
                    return nullptr;
                },
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                        plugin_pointer->mp_printer->printer_status_event_sink = NULL;
                    return nullptr;
                });

        auto printer_output_event_handler =
            std::make_unique<flutter::StreamHandlerFunctions<flutter::EncodableValue>>(
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments,
                    std::unique_ptr<flutter::EventSink<flutter::EncodableValue>>&& events)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_printer->printer_outputcomplete_event_sink = std::move(events);
                    plugin_pointer->mp_printer->setOutputCompletedEvent(plugin_pointer->mp_printer->OutputCompleteEvent);
                    return nullptr;
                },
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_printer->printer_outputcomplete_event_sink = NULL;
                    return nullptr;
                });

        auto devices_status_event_handler =
            std::make_unique<flutter::StreamHandlerFunctions<flutter::EncodableValue>>(
                [plugin_pointer = plugin.get()]
                (const flutter::EncodableValue* arguments,
                    std::unique_ptr<flutter::EventSink<flutter::EncodableValue>>&& events)
                    -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_devices->devices_status_event_sink = std::move(events);
                        plugin_pointer->mp_devices->setStatusUpdateEvent(plugin_pointer->mp_devices->StatusUpdateEvent);
                        return nullptr;
                    },
                    [plugin_pointer = plugin.get()](
                        const flutter::EncodableValue* arguments)
                    -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_devices->devices_status_event_sink = NULL;
                    return nullptr;
                });

        auto devices_data_event_handler =
            std::make_unique<flutter::StreamHandlerFunctions<flutter::EncodableValue>>(
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments,
                    std::unique_ptr<flutter::EventSink<flutter::EncodableValue>>&& events)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_devices->devices_data_event_sink = std::move(events);
                    plugin_pointer->mp_devices->setDataEvent(plugin_pointer->mp_devices->DataEvent);
                    return nullptr;
                },
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_devices->devices_data_event_sink = NULL;
                    return nullptr;
                });

        auto dallaskey_data_event_handler =
            std::make_unique<flutter::StreamHandlerFunctions<flutter::EncodableValue>>(
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments,
                    std::unique_ptr<flutter::EventSink<flutter::EncodableValue>>&& events)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_dallaskey->dallaskey_data_event_sink = std::move(events);
                    plugin_pointer->mp_dallaskey->setDataEvent(plugin_pointer->mp_dallaskey->DataEvent);
                    return nullptr;
                },
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_dallaskey->dallaskey_data_event_sink = NULL;
                    return nullptr;
                });

        auto hid_data_event_handler =
            std::make_unique<flutter::StreamHandlerFunctions<flutter::EncodableValue>>(
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments,
                    std::unique_ptr<flutter::EventSink<flutter::EncodableValue>>&& events)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_hid->hid_data_event_sink = std::move(events);
                    plugin_pointer->mp_hid->setDataEvent(plugin_pointer->mp_hid->DataEvent);
                    return nullptr;
                },
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_hid->hid_data_event_sink = NULL;
                    return nullptr;
                });

        auto msr_data_event_handler =
            std::make_unique<flutter::StreamHandlerFunctions<flutter::EncodableValue>>(
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments,
                    std::unique_ptr<flutter::EventSink<flutter::EncodableValue>>&& events)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_msr->msr_data_event_sink = std::move(events);
                    plugin_pointer->mp_msr->setDataEvent(plugin_pointer->mp_msr->DataEvent);
                    return nullptr;
                },
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_msr->msr_data_event_sink = NULL;
                    return nullptr;
                });

        auto nfc_data_event_handler =
            std::make_unique<flutter::StreamHandlerFunctions<flutter::EncodableValue>>(
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments,
                    std::unique_ptr<flutter::EventSink<flutter::EncodableValue>>&& events)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_nfc->nfc_data_event_sink = std::move(events);
                    plugin_pointer->mp_nfc->setDataEvent(plugin_pointer->mp_nfc->DataEvent);
                    return nullptr;
                },
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_nfc->nfc_data_event_sink = NULL;
                    return nullptr;
                });

        auto rfid_data_event_handler =
            std::make_unique<flutter::StreamHandlerFunctions<flutter::EncodableValue>>(
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments,
                    std::unique_ptr<flutter::EventSink<flutter::EncodableValue>>&& events)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_rfid->rfid_data_event_sink = std::move(events);
                    plugin_pointer->mp_rfid->setDataEvent(plugin_pointer->mp_rfid->DataEvent);
                    return nullptr;
                },
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_rfid->rfid_data_event_sink = NULL;
                    return nullptr;
                });

        auto scale_data_event_handler =
            std::make_unique<flutter::StreamHandlerFunctions<flutter::EncodableValue>>(
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments,
                    std::unique_ptr<flutter::EventSink<flutter::EncodableValue>>&& events)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_scale->scale_data_event_sink = std::move(events);
                    plugin_pointer->mp_scale->setDataEvent(plugin_pointer->mp_scale->DataEvent);
                    return nullptr;
                },
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_scale->scale_data_event_sink = NULL;
                    return nullptr;
                });

        auto scanner_data_event_handler =
            std::make_unique<flutter::StreamHandlerFunctions<flutter::EncodableValue>>(
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments,
                    std::unique_ptr<flutter::EventSink<flutter::EncodableValue>>&& events)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_scanner->scanner_data_event_sink = std::move(events);
                    plugin_pointer->mp_scanner->setDataEvent(plugin_pointer->mp_scanner->DataEvent);
                    return nullptr;
                },
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_scanner->scanner_data_event_sink = NULL;
                    return nullptr;
                });

        auto ttyusb_data_event_handler =
            std::make_unique<flutter::StreamHandlerFunctions<flutter::EncodableValue>>(
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments,
                    std::unique_ptr<flutter::EventSink<flutter::EncodableValue>>&& events)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_ttyusb->ttyusb_data_event_sink = std::move(events);
                    plugin_pointer->mp_ttyusb->setDataEvent(plugin_pointer->mp_ttyusb->DataEvent);
                    return nullptr;
                },
                [plugin_pointer = plugin.get()](
                    const flutter::EncodableValue* arguments)
                -> std::unique_ptr<flutter::StreamHandlerError<flutter::EncodableValue>> {
                    plugin_pointer->mp_ttyusb->ttyusb_data_event_sink = NULL;
                    return nullptr;
                });

        // Registration Event Handler
        plugin->channel_printer_status_event->SetStreamHandler(std::move(printer_status_event_handler));
        plugin->channel_printer_outputcomplete_event->SetStreamHandler(std::move(printer_output_event_handler));
        plugin->channel_devices_status_event->SetStreamHandler(std::move(devices_status_event_handler));
        plugin->channel_devices_data_event->SetStreamHandler(std::move(devices_data_event_handler));

        plugin->channel_dallaskey_data_event->SetStreamHandler(std::move(dallaskey_data_event_handler));
        plugin->channel_hid_data_event->SetStreamHandler(std::move(hid_data_event_handler));
        plugin->channel_msr_data_event->SetStreamHandler(std::move(msr_data_event_handler));
        plugin->channel_nfc_data_event->SetStreamHandler(std::move(nfc_data_event_handler));
        plugin->channel_rfid_data_event->SetStreamHandler(std::move(rfid_data_event_handler));
        plugin->channel_scale_data_event->SetStreamHandler(std::move(scale_data_event_handler));
        plugin->channel_scanner_data_event->SetStreamHandler(std::move(scanner_data_event_handler));
        plugin->channel_ttyusb_data_event->SetStreamHandler(std::move(ttyusb_data_event_handler));

        registrar->AddPlugin(std::move(plugin));
    }
 // namespace bxlflutterbgatelib
}
