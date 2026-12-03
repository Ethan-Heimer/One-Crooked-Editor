#pragma once

#include "isystem.hpp"
#include "requestbus.hpp"
#include "systemstartoptions.hpp"
#include "systemtypes.hpp"
namespace CrookedEditor::API{
    struct SystemManagerStartSystem 
        : public Events::IRequest<SystemID, ISystem, SystemStartOptions>{};

    struct SystemManagerStopSystem 
        : public Events::IRequest<bool, SystemID>{};

    struct SystemManagerSleepSystem 
        : public Events::IRequest<bool, SystemID>{};

    struct SystemManagerWakeSystem 
        : public Events::IRequest<bool, SystemID>{};
}
