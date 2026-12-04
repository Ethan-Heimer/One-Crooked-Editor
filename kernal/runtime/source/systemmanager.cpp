#include <cstdlib>
#include <exception>
#include <functional>
#include <iostream>
#include <memory>
#include <map>
#include <mutex>
#include <sstream>
#include <thread>
#include <vector>
#include <ranges>

#include "requestbus.hpp"
#include "resultbatch.hpp"
#include "runtimeevents.hpp"
#include "runtimeresourcemanager.hpp"
#include "systemmanagerevents.hpp"
#include "systemstartoptions.hpp"
#include "systemterminatereasons.hpp"
#include "systemtypes.hpp"

#include "applicationtypes.hpp"
#include "isystem.hpp"
#include "systemmanager.hpp"

using namespace CrookedEditor::Runtime;
using namespace Events;

struct SystemManager::Impl{
    struct SystemExecInfo{
        std::shared_ptr<API::ISystem> system;
        API::ThreadHandle threadHandle = API::EmptyHandle;
    };

    std::mutex systemsLock;

    RuntimeResourceManager& resourceManager;
    RequestBus& requestBus;

    API::SystemID nextSID = API::NoSID+1;

    std::map<API::SystemID, SystemExecInfo> systems;
    std::vector<API::SystemID> removeQueue;

    Impl(RuntimeResourceManager& resourceManager, RequestBus& requestBus) 
        : resourceManager(resourceManager), requestBus(requestBus){
        ResultBatch batch;
        batch = requestBus.AddRequest<API::SystemManagerStartSystem>(
                [&](const API::ISystem& system, API::SystemStartOptions opts){
            return StartSystem(system, opts);
        });

        batch = requestBus.AddRequest<API::SystemManagerStopSystem>([&](const API::SystemID& id){
            return StopSystem(id, API::SystemTerminateReasons::Requested);
        });

        batch = requestBus.AddRequest<API::SystemManagerSleepSystem>([&](const API::SystemID& id){
            return SleepSystem(id);
        });

        batch = requestBus.AddRequest<API::SystemManagerWakeSystem>([&](const API::SystemID& id){
            return WakeSystem(id);
        });

        batch.Log<API::RuntimeLog>(requestBus);
    }

    void ExecuteSystemQueue(){
        ForEverySystem([&](API::SystemID SID, const SystemExecInfo& info){
            if(info.threadHandle != API::EmptyHandle)
                return;

            if(!info.system->IsExecutable() || info.system->IsAsleep())
                return;

            bool result = ExecuteUpdate(info.system);
            if(!result)
                removeQueue.push_back(SID);
        });

        for(auto SID : removeQueue){
            StopSystem(SID, API::SystemTerminateReasons::ExecutionEnded);
        }
    }

    API::SystemID StartSystem(const API::ISystem& system, API::SystemStartOptions opts){
        API::SystemID SID = nextSID;
        std::shared_ptr<API::ISystem> newSystem = system.Instanciate(nextSID, &requestBus);

        if(!newSystem->IsExecutable())
            return API::NoSID;

        API::ThreadHandle threadHandle = API::EmptyHandle;
        newSystem->Start();

        if(opts == API::SystemStartOptions::Threaded)
            threadHandle = CreateSystemThread(SID, newSystem);

        AddToSystems(SID, newSystem, threadHandle);

        nextSID++;
        return SID;
    };

    bool StopSystem(API::SystemID SID, API::SystemTerminateReasons reason){ 
        if(!DoesSystemExist(SID))
            return false;

        SystemExecInfo& info = systems[SID];
        if(info.threadHandle != API::EmptyHandle)
            resourceManager.KillThread(info.threadHandle);

        RemoveFromSystems(SID, reason);
        return true;
    } 

    void StopAll(){
        auto keyView = std::views::keys(systems);
        std::vector<API::SystemID> ids{keyView.begin(), keyView.end()};

        int count = 0;
        for(auto& id : ids){
            StopSystem(id, API::SystemTerminateReasons::ShutDown);
        }

        systems = {};
    }

    bool SleepSystem(API::SystemID id){
        if(!systems.contains(id))
            return false;
        
        auto& info = systems.at(id);
        if(info.system->IsAsleep())
            return false;

        info.system->Sleep();
        return true;

    }

    bool WakeSystem(API::SystemID id){
        if(!systems.contains(id))
            return false;
        
        auto& info = systems.at(id);
        if(!info.system->IsAsleep())
            return false;

        info.system->Wake();
        return true;

    }

    void RemoveFromSystems(API::SystemID SID, API::SystemTerminateReasons reason){
        if(!DoesSystemExist(SID))
            return;

        std::lock_guard<std::mutex> lock{systemsLock};

        if(systems[SID].system){
            requestBus.SendRequest<API::RuntimeLog>(std::format("Stopping: {}", SID));
            systems[SID].system->Stop(reason);
            systems.erase(SID);
        }
    }

    void AddToSystems(API::SystemID SID, std::shared_ptr<API::ISystem>& system, 
            API::ThreadHandle threadHandle){
        if(DoesSystemExist(SID) && SID != API::NoSID)
            return;

        std::lock_guard<std::mutex> lock{systemsLock};
        systems.emplace(SID, SystemExecInfo{system, threadHandle});
    }

    bool DoesSystemExist(API::SystemID SID){
        if(SID == API::NoSID)
            return false;

        std::lock_guard<std::mutex> lock{systemsLock};
        return systems.contains(SID);
    }

    void ForEverySystem(std::function<void(API::SystemID SID, const SystemExecInfo& info)> callback){
        std::lock_guard<std::mutex> lock{systemsLock};
        for(const auto& [SID, info] : systems){
            callback(SID, info);
        };
    }

    API::ThreadHandle CreateSystemThread(API::SystemID SID, std::shared_ptr<API::ISystem>& system){
        return resourceManager.SpawnThread([this, SID, system](const std::atomic<bool>& quit){
            while(!quit){
                if(bool canRun = system->IsExecutable() && !system->IsAsleep(); canRun){
                    bool result = ExecuteUpdate(system);
                    if(!result)
                        RemoveFromSystems(SID, API::SystemTerminateReasons::ExecutionEnded);
                    
                }
                std::this_thread::sleep_for(std::chrono::milliseconds(1));
            }

        });
    }

    bool ExecuteUpdate(const std::shared_ptr<API::ISystem>& system){
        try{
            return system->Update();
        } catch (const std::exception& e) {
            std::stringstream log;
            log << "An Error Occured and system of ID ";
            log << system->GetSID();
            log << " has been shutdown: ";
            log << e.what();

            std::ignore = requestBus.SendRequest<API::RuntimeLog>(log.str());
            return true; 
        }
    }
};

SystemManager::SystemManager(RuntimeResourceManager& resourceManager, RequestBus& runtimeRequestBus) 
    : pImpl(std::make_unique<Impl>(resourceManager, runtimeRequestBus)){}

SystemManager::~SystemManager() = default;

CrookedEditor::API::SystemID SystemManager::StartSystemP(const API::ISystem& system,
        CrookedEditor::API::SystemStartOptions opts){
    return pImpl->StartSystem(system, opts);
}

bool SystemManager::StopSystem(API::SystemID SID){
    return pImpl->StopSystem(SID, API::SystemTerminateReasons::Requested);
}

bool SystemManager::SleepSystem(API::SystemID id){
    return pImpl->SleepSystem(id);
}

bool SystemManager::WakeSystem(API::SystemID id){
    return pImpl->WakeSystem(id);
}
    
void SystemManager::ExecuteSystemQueue(){
    pImpl->ExecuteSystemQueue();
}

void SystemManager::StopAll(){
    pImpl->StopAll();
}
