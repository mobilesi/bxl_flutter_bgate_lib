#include "include/bxlflutterbgatelib/bxlflutterbgatelib_plugin_c_api.h"

#include <flutter/plugin_registrar_windows.h>

#include "bxlflutterbgatelib_plugin.h"

void BxlflutterbgatelibPluginCApiRegisterWithRegistrar(
    FlutterDesktopPluginRegistrarRef registrar) {
    auto plugin_registrar = flutter::PluginRegistrarManager::GetInstance()
        ->GetRegistrar<flutter::PluginRegistrarWindows>(registrar);
    if (plugin_registrar == nullptr) {
        return;
    }
    // Set up WindowProc
    bxlflutterbgatelib::BxlflutterbgatelibPlugin::GetInstance()->SetWindowProc(plugin_registrar->GetView()->GetNativeWindow());

    bxlflutterbgatelib::BxlflutterbgatelibPlugin::RegisterWithRegistrar(plugin_registrar);

}
