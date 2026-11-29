#include "requestbus.hpp"
#include "runtimeevents.hpp"

extern "C"{
    void start(Events::RequestBus& requestBus){
        auto _ = requestBus.SendRequest<CrookedEditor::API::RuntimeLog>("Hello from a plugin!");
    }
}
