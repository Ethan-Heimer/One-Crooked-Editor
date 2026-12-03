#include "runtimecore.hpp"
#include "configconstants.hpp"
#include "configtypes.hpp"
#include "pluginlauncher.hpp"
#include "runtimeevents.hpp"
#include "inputhandler.hpp"
#include "systemmanagerevents.hpp"
#include "systemstartoptions.hpp"
#include "systemtypes.hpp"
#include "terminalrenderer.hpp"
#include "texteditor.hpp"

#include <algorithm>
#include <fstream>
#include <string_view>

using namespace CrookedEditor;
using namespace Events;

static void ParseArgs(int argc, char** argv, Runtime::ConfigVault& vault);
static void AddSystemID(API::SystemID id, std::string_view name, Runtime::ConfigVault& vault);

RuntimeCore::RuntimeCore(int argc, char** argv){
    bool quit = false;
    std::ofstream log{"debug.log"};

    ParseArgs(argc, argv, ConfigVault);

    std::ignore = RequestBus.AddRequest<API::RuntimeQuit>([&](){
        quit = true;
    });

    std::ignore = RequestBus.AddRequest<API::RuntimeLog>([&](const std::string& message){
        log << message << std::endl;
    });

    API::SystemID id;
    id = SystemManager.StartSystem<Systems::InputHandler>(API::SystemStartOptions::Threaded);
    AddSystemID(id, API::InputHandlerID, ConfigVault);

    id = SystemManager.StartSystem<Systems::TerminalRenderer>(API::SystemStartOptions::Threaded);
    AddSystemID(id, API::TerminalRendererID, ConfigVault);
    
    id = SystemManager.StartSystem<Systems::TextEditor>(API::SystemStartOptions::Threaded);
    AddSystemID(id, API::TextEditorID, ConfigVault);

    id = SystemManager.StartSystem<Systems::PluginLauncher>(API::SystemStartOptions::Threaded);
    AddSystemID(id, API::PluginLauncherID, ConfigVault);

    while(!quit){
        ResourceManager.CleanUp();
        SystemManager.ExecuteSystemQueue();
       
        std::this_thread::sleep_for(std::chrono::milliseconds(1));
    }

    log << "Quitting..." << std::endl;
    SystemManager.StopAll();
    ResourceManager.Quit();

    std::ignore = RequestBus.RemoveRequest<API::RuntimeLog>();
    std::ignore = RequestBus.RemoveRequest<API::RuntimeQuit>();
}

static void ParseArgs(int argc, char** argv, Runtime::ConfigVault& vault){
    for(int i = 0; i < argc; i++){
        std::stringstream stream{argv[i]};

        std::string key, value;

        std::getline(stream, key, '=');
        std::getline(stream, value);
        
        if(value.empty()) 
            continue;

        if(std::all_of(value.begin(), value.end(), [](auto& c){
            return std::isdigit(c);
        })){
            int number = std::stoi(value);
            vault.AddValue(key, number);
        }else if(value == "true"){
            vault.AddValue(key, true);
        } else if(value == "false"){
            vault.AddValue(key, false);
        } else {
            vault.AddValue(key, value.c_str());
        }
    }
}

static void AddSystemID(API::SystemID id, std::string_view name, Runtime::ConfigVault& vault){
   vault.AddValue(name.data(), id);
}
