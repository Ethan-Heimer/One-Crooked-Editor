#include "pluginlauncher.hpp"
#include "requestbus.hpp"
#include "runtimeevents.hpp"
#include "systemstartoptions.hpp"
#include "systemtypes.hpp"
#include <format>
#include <memory>
#include <string_view>

#include <filesystem>
#include <dlfcn.h>

using namespace CrookedEditor::Systems;

struct PluginLauncher::Impl{
    Events::RequestBus& requestBus;
    Impl(Events::RequestBus& requestBus) : requestBus(requestBus){};

    API::SystemStartOptions Start(){
        LaunchPlugins("plugins");
        return API::SystemStartOptions{.SeperateThread = true, .SkipUpdateLoop = true};
    }

    bool Update(){
        return true;
    }
    
    void Stop(API::SystemTerminateReasons reason){}

    void LaunchPlugins(std::string_view path){
        for(const auto& file : std::filesystem::directory_iterator(path)){    
            if(bool isPlugin = file.path().extension() == ".so" || file.path().extension() == ".dylib"; isPlugin){
                auto _ = requestBus.SendRequest<API::RuntimeLog>(std::format("Attepting to load: {}", file.path().string()));

                void* plugin = dlopen(file.path().string().c_str(), RTLD_LAZY);
                if(!plugin){
                    _ = requestBus.SendRequest<API::RuntimeLog>(
                            std::format("Failed to open {}!", 
                            file.path().string()));
                    continue;
                }

                void* entry = dlsym(plugin, "start");
                if(!entry){
                    _ = requestBus.SendRequest<API::RuntimeLog>(
                            std::format("Entry for {} not found! (missing 'extern C'?)", 
                            file.path().string()));
                    continue;
                }

                dlerror();

                void(*func)(Events::RequestBus&) = reinterpret_cast<void(*)(Events::RequestBus&)>(entry);
                func(requestBus);

                _ = requestBus.SendRequest<API::RuntimeLog>(
                        std::format("{} Loaded!", 
                        file.path().string()));

                dlclose(plugin);
            }
        }
    };
};

PluginLauncher::PluginLauncher() : API::ISystem(){};
PluginLauncher::PluginLauncher(API::SystemID SID, Events::RequestBus* requestBus)
    : API::ISystem(SID, requestBus), pImpl(std::make_unique<Impl>(*requestBus)){}

PluginLauncher::~PluginLauncher() = default;

CrookedEditor::API::SystemStartOptions PluginLauncher::Start(){
    if(!pImpl)
        return API::SystemStartOptions{.SeperateThread = false, .SkipUpdateLoop = true};

    return pImpl->Start();
}

bool PluginLauncher::Update(){
    if(!pImpl)
        return true;

    return pImpl->Update();
}

void PluginLauncher::Stop(API::SystemTerminateReasons reason){
    if(pImpl)
        pImpl->Stop(reason);
}

std::shared_ptr<CrookedEditor::API::ISystem> PluginLauncher::Instanciate(CrookedEditor::API::SystemID SID, 
    Events::RequestBus* requestBus) const{
    return std::make_unique<PluginLauncher>(SID, requestBus);
}
