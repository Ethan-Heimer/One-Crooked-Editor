#include "inputhandler.hpp"
#include "inputevents.hpp"

#include "requestbus.hpp"
#include "resultbatch.hpp"
#include "systemterminatereasons.hpp"

#include <memory>
#include <tuple>
#include <unistd.h>

#include "inputconstants.hpp"
#include "terminalenviormentevents.hpp"

using namespace CrookedEditor;
using namespace CrookedEditor::Systems;

void InputHandler::Start(){ 
    Events::ResultBatch batch;
    batch = SendRequest<API::TermEnterRawMode>();
    batch = AddRequest<API::InputCaptured>();

    LogBatch(batch);
}

bool InputHandler::Update(){
    int input;
    int bytesRead = read(STDIN_FILENO, &input, 1);

    if(bytesRead > 0)
        std::ignore = SendRequest<API::InputCaptured>(input);

    return true;
}

void InputHandler::Stop(API::SystemTerminateReasons reason){
    Events::ResultBatch batch;
    batch = requestBus->RemoveRequest<API::InputCaptured>();
    batch = SendRequest<API::TermExitRawMode>();
    LogBatch(batch);
}

std::shared_ptr<API::ISystem> InputHandler::Instanciate(API::SystemID SID, 
        Events::RequestBus* requestBus) const{
    return std::make_shared<InputHandler>(SID, requestBus);
}
