#include "terminalrenderer.hpp"
#include "rendererevents.hpp"
#include "resultbatch.hpp"
#include "runtimeevents.hpp"
#include "terminalinterface.hpp"
#include "tuirenderer.hpp"

#include "pingpongringbuffer.hpp"
#include "terminalinterfacehelper.hpp"

#include <cassert>
#include <memory>
#include <stdexcept>

using namespace CrookedEditor::Systems;
using namespace CrookedEditor::Renderer;
using namespace Rendering::Commands;
using namespace Queues;
using namespace Rendering;

struct TerminalRenderer::Impl{
    API::SystemID SID;
    Events::RequestBus* requestBus;

    TerminalInterface terminalInterface;
    Rendering::TUIRenderer renderer;

    PingPongRingBuffer<std::unique_ptr<IRenderCommand>, 65536>  commands;

    Events::ResultBatch batch;
    Impl(API::SystemID SID, Events::RequestBus* requestBus)
    : requestBus(requestBus){
        terminalInterface = MakeTerminalInterface(*requestBus);
    }

    API::SystemStartOptions Start(){
        batch = requestBus->AddRequest<API::PublishRenderCommand>([&](const IRenderCommand& command){
            commands.Produce(command.Clone());
        });
        batch.Log<API::RuntimeLog>(*requestBus);

        renderer.Start(terminalInterface);

        return API::SystemStartOptions{.SeperateThread = true};
    }

    bool Update(){
        commands.SwapBuffers();

        bool doDisplay = false;

        std::unique_ptr<IRenderCommand> command{};     
        while(commands.Consume(command)){
            if(command == nullptr)
                throw std::runtime_error{"A rendering command of nullptr encountered"};

            renderer.DoCommand(*command);
            doDisplay = true;
        }
        
        if(doDisplay)
            renderer.Display(terminalInterface);
                
        return false;
    };

    void Stop(API::SystemTerminateReasons reasons){
        renderer.Stop(terminalInterface);

        batch = requestBus->RemoveRequest<API::PublishRenderCommand>();
        batch.Log<API::RuntimeLog>(*requestBus);
    }
};

TerminalRenderer::TerminalRenderer() : API::ISystem(){};
TerminalRenderer::TerminalRenderer(API::SystemID SID, Events::RequestBus* requestBus)
    : ISystem(SID, requestBus),
    pImpl(std::make_unique<Impl>(SID, requestBus)) {}

TerminalRenderer::~TerminalRenderer(){};

CrookedEditor::API::SystemStartOptions TerminalRenderer::Start(){
    if(!pImpl)
        return API::SystemStartOptions{.SeperateThread = false, .SkipUpdateLoop = true};

    return pImpl->Start();
}

bool TerminalRenderer::Update(){
    if(!pImpl)
        return true;

    return pImpl->Update();
}

void TerminalRenderer::Stop(CrookedEditor::API::SystemTerminateReasons reason){
    if(pImpl)
        pImpl->Stop(reason);
}

std::shared_ptr<CrookedEditor::API::ISystem> TerminalRenderer::Instanciate(CrookedEditor::API::SystemID SID, 
        Events::RequestBus* requestBus) const{
    return std::make_shared<TerminalRenderer>(SID, requestBus);
}
