#include "editorconstants.h"
#include "editorevents.hpp"
#include "editorstates.h"
#include "editoractions/editoraction.h"
#include "newlinemutator.hpp"
#include "runtimeevents.hpp"

using namespace CrookedEditor::States;
using namespace CrookedEditor::Mutators;

constexpr string NormalState::StateName() const{
    return Constants::NormalState;
}

void NormalState::OnEnter(){
    constexpr int jumpBy = 10;
    actions
    .AddAction("j", [this](){ 
        cursor->GotoNextLine();
    })
    .AddAction("k", [this](){ 
        cursor->GotoPreviousLine();
    })
    .AddAction("J", [this](){ 
        for(int i = 0; i < jumpBy; i++)
            cursor->GotoNextLine();
    })
    .AddAction("K", [this](){ 
        for(int i = 0; i < jumpBy; i++)
            cursor->GotoPreviousLine();
    })
    .AddAction("h", [this](){ 
        cursor->MoveCursorLeft();
    })
    .AddAction("l", [this](){ 
        cursor->MoveCursorRight();
    })
    .AddAction("i", [this](){ 
        nextState = Constants::InsertState;
    })
    .AddAction("o", [this](){ 
        mutationManager->DoMutation<NewLineMutator>();
        nextState = Constants::InsertState;
    })
    .AddAction("u", [this](){ 
        undoHandler->UndoMutator();
    })
    .AddAction("r", [this](){ 
        undoHandler->RedoMutator();
    })
    .AddAction(":w", [this](){ 
        auto _ = requestBus.SendRequest<API::EditorSaveBuffer>();
    })
    .AddAction(":q", [this](){ 
        auto _ = requestBus.SendRequest<API::RuntimeQuit>();
    })
    .AddAction(":wq", [this](){ 
        auto _ = requestBus.SendRequest<API::RuntimeQuit>();
        _ = requestBus.SendRequest<API::EditorSaveBuffer>();
    });
}

void NormalState::OnUpdate(const std::string& input){
    nextState = StateName();
    for(auto c : input){
        actions.TraverseToNextAction(c);
    }
}

void NormalState::Transition(){
    if(nextState != StateName()){
        SwitchState(nextState);
    }
};

std::shared_ptr<Editor::States::IEditorState> NormalState::InitalizeNew(
    std::function<void(std::string_view)> switchState,
    std::shared_ptr<Editor::IEditableCursorCommands> cursor, 
    std::shared_ptr<Editor::Mutators::MutatorManager> mutationManager,
    std::shared_ptr<Editor::Mutators::UndoHandler> undoHandler) const{
        return std::make_shared<NormalState>(this->requestBus, switchState, cursor, mutationManager, undoHandler);
}
