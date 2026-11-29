#pragma once

#include "isystem.hpp"

namespace  CrookedEditor::Systems{
    class PluginLauncher : public API::ISystem{
        public:
            PluginLauncher();
            PluginLauncher(API::SystemID SID, Events::RequestBus* eventBus); 

            ~PluginLauncher();

            API::SystemStartOptions Start();
            bool Update();
            void Stop(API::SystemTerminateReasons reason);

            std::shared_ptr<API::ISystem> Instanciate(API::SystemID SID, 
                    Events::RequestBus* requestBus) const;

        private:
            struct Impl;
            std::unique_ptr<Impl> pImpl;
    };
}
