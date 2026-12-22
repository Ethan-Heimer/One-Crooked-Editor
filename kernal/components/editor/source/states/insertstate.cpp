#include <cctype>
#include <memory>

#include "editorstates.h"
#include "editorconstants.h"

using namespace Editor::States;
using namespace Editor::Actions;
using namespace CrookedEditor::States;
using namespace CrookedEditor::Mutators;

constexpr string InsertState::StateName() const{
    return Constants::InsertState;
}

void InsertState::OnEnter(){
    insertModeMutator = mutationManager->CreateMutation<InsertModeMutator>();
    actions
    .AddAction("\x1b", [this](){
        nextState = Constants::NormalState;
    })
    .AddAction({127}, [this](){
        if(cursor->IsCursorAtBeginningOfLine()){
            insertModeMutator->DoAction<DeleteLineAction>();
        }
        else
            insertModeMutator->DoAction<DeleteCharacterAction>();
    })
    .AddAction("\n", [this](){
        insertModeMutator->DoAction<NewLineAction>();
    })
    .AddAction("\r", [this](){
        insertModeMutator->DoAction<NewLineAction>();
    })
    .AddAction({10}, [this](){ 
        cursor->GotoNextLine();
    })
    .AddAction({11}, [this](){ 
        cursor->GotoPreviousLine();
    })
    .AddAction({8}, [this](){ 
        cursor->MoveCursorLeft();
    })
    .AddAction({12}, [this](){ 
        cursor->MoveCursorRight();
    })
    .AddAction("\t", [this](){
        for(int i = 0; i < 4; i++){
            insertModeMutator->DoAction<InsertCharacterAction>(static_cast<char>(' '));
        }
    });    
}

void InsertState::OnUpdate(const std::string& input){
    nextState = StateName();

    for(const char c : input){
        actions.TraverseToNextAction(c);

        if(std::isprint(c)){
            insertModeMutator->DoAction<InsertCharacterAction>(c);
        }
    }
}

void InsertState::OnExit(){
}

void InsertState::Transition(){
    if(nextState != StateName()){
        SwitchState(nextState);
    }
}
std::shared_ptr<Editor::States::IEditorState> InsertState::InitalizeNew(
    std::function<void(std::string_view)> switchState,
    std::shared_ptr<Editor::IEditableCursorCommands> cursor, 
    std::shared_ptr<Editor::Mutators::MutatorManager> mutationManager,
    std::shared_ptr<Editor::Mutators::UndoHandler> undoHandler) const{
        return std::make_shared<InsertState>(this->requestBus, switchState, cursor, mutationManager, undoHandler);
}
