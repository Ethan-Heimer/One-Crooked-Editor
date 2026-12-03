#include "requestbus.hpp"
#include "runtimeevents.hpp"
#include "isystem.hpp"
#include "systemtypes.hpp"
#include "systemmanagerevents.hpp"

#include "configevents.hpp"
#include "configconstants.hpp"

#include <cstddef>
#include <memory>

using namespace CrookedEditor::API;

class SystemTest : public ISystem{
    public: 
        using ISystem::ISystem;

        void Start() override{}

        bool Update() override{
            counter++; 

            if(counter == 5000){
                auto res = requestBus->SendRequest<ConfigGetValue>(TextEditorID);
                if(!res.has_value())
                    return false;

                SystemID editorId = 0;
                editorId = std::get<size_t>(res.value());

                auto _ = requestBus->SendRequest<SystemManagerSleepSystem>(editorId);
            } else if(counter == 10000){
                auto res = requestBus->SendRequest<ConfigGetValue>(TextEditorID);
                if(!res.has_value())
                    return false;

                SystemID editorId = 0;
                editorId = std::get<size_t>(res.value());

                auto _ = requestBus->SendRequest<SystemManagerWakeSystem>(editorId);
            }
                
            return false;
        }

        void Stop(SystemTerminateReasons r) override{}

        std::shared_ptr<ISystem> Instanciate(SystemID id, Events::RequestBus* requestBus) const override{
            std::shared_ptr<ISystem> sys = std::make_shared<SystemTest>(id, requestBus);
            sys->Wake();
            return sys;
        };

    private:
        int counter = 0;
};

extern "C"{
    void start(Events::RequestBus& requestBus){
        auto _ = requestBus.SendRequest<CrookedEditor::API::RuntimeLog>("Hello from a plugin!");
        auto res = requestBus.SendRequest<CrookedEditor::API::SystemManagerStartSystem>(SystemTest{}, SystemStartOptions::Sequential);
        if(res.has_value())
           _ = requestBus.SendRequest<CrookedEditor::API::RuntimeLog>(std::format("System ID: {}", res.value()));
    }
}
