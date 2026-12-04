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
    TerminalRenderer& terminalRenderer;
    TerminalInterface terminalInterface;
    Rendering::TUIRenderer renderer;

    PingPongRingBuffer<std::unique_ptr<IRenderCommand>, 65536>  commands;

    Events::ResultBatch batch;
    Impl(TerminalRenderer& terminalRenderer)
    : terminalRenderer(terminalRenderer){
        terminalInterface = MakeTerminalInterface(*terminalRenderer.requestBus);
    }

    void Start(){
        batch = terminalRenderer.AddRequest<API::PublishRenderCommand>([&](const IRenderCommand& command){
            commands.Produce(command.Clone());
        });
        terminalRenderer.LogBatch(batch);

        renderer.Start(terminalInterface);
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
                
        return true;
    };

    void Stop(API::SystemTerminateReasons reasons){
        renderer.Stop(terminalInterface);

        batch = terminalRenderer.RemoveRequest<API::PublishRenderCommand>();
        terminalRenderer.LogBatch(batch);
    }
};

TerminalRenderer::TerminalRenderer() : API::ISystem(){};
TerminalRenderer::TerminalRenderer(API::SystemID SID, Events::RequestBus* requestBus)
    : ISystem(SID, requestBus),
    pImpl(std::make_unique<Impl>(*this)) {}

TerminalRenderer::~TerminalRenderer(){};

void TerminalRenderer::Start(){
    if(!pImpl)
        return;

    pImpl->Start();
}

bool TerminalRenderer::Update(){
    if(!pImpl)
        return false;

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
