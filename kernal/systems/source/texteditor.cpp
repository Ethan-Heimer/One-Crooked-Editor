#include "texteditor.hpp"
#include "bufferfilehandler.h"

#include "configconstants.hpp"
#include "configevents.hpp"
#include "editorconstants.h"
#include "editorevents.hpp"
#include "editorstates.h"
#include "rendererevents.hpp"
#include "requestbus.hpp"
#include "resultbatch.hpp"
#include "inputevents.hpp"

#include "rendereditorcommand.hpp"
#include "ringbuffer.hpp"

#include "editorcontext.h"
#include "editorvisualstate.hpp"
#include "isystem.hpp"

#include "runtimeevents.hpp"
#include "systemterminatereasons.hpp"

#include "inputconstants.hpp"
#include "terminalenviormentevents.hpp"

#include <memory>
#include <sstream>
#include <string>

using namespace CrookedEditor::Systems;
using namespace CrookedEditor::Buffers;

using namespace Editor;
using namespace Editor::States;

using namespace CrookedEditor::Components;
using namespace Rendering::Commands;

struct TextEditor::Impl{
    TextEditor& textEditor;
    TextEditorVisualState visualState{};

    std::string fileName;
    EditorContext context;

    Queues::RingBuffer<int, 256> inputBuffer;

    std::stringstream inputStream;
    std::function<void(int)> inputListener = [&](int input){ 
        inputBuffer.Push(input);
    };

    Events::ResultBatch batch;
    Impl(TextEditor& textEditor) : textEditor(textEditor){};

    void Start(){
        auto request = textEditor.SendRequest<API::ConfigGetValue>(API::FileArgName);
        if(request.has_value()){
            fileName = std::get<std::string>(request.value()); 
        } else {
            fileName = "newfile.txt";
        }

        batch = textEditor.AddRequest<API::EditorSaveBuffer>([this](){
            if(context.IsInitalized())
                context.SaveBuffer();
        });

        context = EditorContext{BufferFileInterpreter{}, fileName};

        context.AddState<States::NormalState>(nullptr, *textEditor.requestBus);
        context.AddState<States::InsertState>(nullptr, *textEditor.requestBus);

        context.AddActionToState(Constants::NormalState, "db", [this](){
            textEditor.SendRequest<API::RuntimeLog>("Custom Action!!");
        });

        batch = textEditor.ListenForEvent<API::InputCaptured>(inputListener);
        textEditor.LogBatch(batch);
    }

    bool Update(){
        if(!context.IsInitalized())
            return true;

        int key;
        while(inputBuffer.Consume(key)){
            if(key != API::NoInput)
                inputStream << static_cast<char>(key);
        }

        context.Update(std::move(inputStream.str()));
        inputStream.str("");

        auto response = textEditor.SendRequest<API::TermGetSize>();
        std::pair<int, int> size;
        if(response.has_value())
            size = response.value();
 
        Renderer::RenderEditorCommand renderEditorCommand{*context.buffer, visualState, size.first, size.second};
        batch = textEditor.SendRequest<API::PublishRenderCommand>(std::move(renderEditorCommand));
        textEditor.LogBatch(batch);

        return true;
    }

    void Stop(API::SystemTerminateReasons reasons){
        batch = textEditor.RemoveEventListener<API::InputCaptured>(inputListener);
        textEditor.LogBatch(batch);
    }
};

TextEditor::TextEditor() : API::ISystem(){};
TextEditor::TextEditor(API::SystemID SID, Events::RequestBus* requestBus) 
    : ISystem(SID, requestBus), pImpl(std::make_unique<Impl>(*this)){
}

TextEditor::~TextEditor() = default;

void TextEditor::Start(){
    if(!pImpl)
        return;

    pImpl->Start();
}

bool TextEditor::Update(){
    if(!pImpl)
        return false;

    return pImpl->Update();
}

void TextEditor::Stop(CrookedEditor::API::SystemTerminateReasons reasons){
    if(pImpl)
        pImpl->Stop(reasons);
}

std::shared_ptr<CrookedEditor::API::ISystem> TextEditor::Instanciate(CrookedEditor::API::SystemID SID, 
        Events::RequestBus* requestBus) const{
    return std::make_shared<TextEditor>(SID, requestBus);
}
