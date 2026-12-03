#pragma once

#include "isystem.hpp"
#include "runtimeresourcemanager.hpp"
#include "requestbus.hpp"
#include "systemstartoptions.hpp"
#include "systemtypes.hpp"

namespace CrookedEditor::Runtime{
    class SystemManager final{
        public:
            SystemManager(RuntimeResourceManager& application, 
                    Events::RequestBus& requestBus);

            ~SystemManager();

            void ExecuteSystemQueue();

            bool StopSystem(API::SystemID system);
            void StopAll();

            bool SleepSystem(API::SystemID system);
            bool WakeSystem(API::SystemID system);

            template<typename T>
            [[nodiscard("Returned ID should be observed")]]
            API::SystemID StartSystem(API::SystemStartOptions opts){
                return StartSystemP(T{}, opts);
            }

        protected:
            API::SystemID StartSystemP(const API::ISystem& system, 
                    API::SystemStartOptions opts);

        private:
            struct Impl;
            std::unique_ptr<Impl> pImpl;

    };
}
