#include "pluginlauncher.hpp"
#include "requestbus.hpp"
#include "runtimeevents.hpp"
#include "systemtypes.hpp"
#include <format>
#include <memory>
#include <string_view>

#include <filesystem>
#include <dlfcn.h>
#include <vector>

using namespace CrookedEditor::Systems;

struct PluginLauncher::Impl{
    PluginLauncher& pluginLauncher;
    std::vector<void*> plugins;

    Impl(PluginLauncher& pluginLauncher) : pluginLauncher(pluginLauncher){};

    void Start(){
        LaunchPlugins("plugins");
        pluginLauncher.Sleep();
    }

    bool Update(){
        pluginLauncher.Sleep();
        return true;
    }
    
    void Stop(API::SystemTerminateReasons reason){
        for(auto& plugin : plugins){
            dlclose(plugin);
        }
    }

    void LaunchPlugins(std::string_view path){
        for(const auto& file : std::filesystem::directory_iterator(path)){    
            if(bool isPlugin = file.path().extension() == ".so" || file.path().extension() == ".dylib"; isPlugin){
                auto _ = pluginLauncher.SendRequest<API::RuntimeLog>(std::format("Attepting to load: {}", file.path().string()));

                void* plugin = dlopen(file.path().string().c_str(), RTLD_LAZY);
                if(!plugin){
                    _ = pluginLauncher.SendRequest<API::RuntimeLog>(
                            std::format("Failed to open {}!", 
                            file.path().string()));
                    continue;
                }

                void* entry = dlsym(plugin, "start");
                if(!entry){
                    _ = pluginLauncher.SendRequest<API::RuntimeLog>(
                            std::format("Entry for {} not found! (missing 'extern C'?)", 
                            file.path().string()));
                    continue;
                }

                dlerror();

                void(*func)(Events::RequestBus&) = reinterpret_cast<void(*)(Events::RequestBus&)>(entry);
                func(*pluginLauncher.requestBus);
                
                plugins.push_back(plugin);

                _ = pluginLauncher.SendRequest<API::RuntimeLog>(
                        std::format("{} Loaded!", 
                        file.path().string()));
            }
        }
    };
};

PluginLauncher::PluginLauncher() : API::ISystem(){};
PluginLauncher::PluginLauncher(API::SystemID SID, Events::RequestBus* requestBus)
    : API::ISystem(SID, requestBus), pImpl(std::make_unique<Impl>(*this)){}

PluginLauncher::~PluginLauncher() = default;

void PluginLauncher::Start(){
    if(!pImpl)
        return;

    pImpl->Start();
}

bool PluginLauncher::Update(){
    if(!pImpl)
        return false;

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
