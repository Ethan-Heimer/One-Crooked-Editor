#include "ieditorstate.hpp"

using namespace Editor::States;

void IEditorState::Initalize(std::function<void(std::string_view)> switchState,
    std::shared_ptr<IEditableCursorCommands> cursor, 
    std::shared_ptr<Mutators::MutatorManager> mutationManager,
    std::shared_ptr<Mutators::UndoHandler> undoHandler) {

    this->SwitchState = switchState;
    this->cursor = cursor;
    this->mutationManager = mutationManager;
    this->undoHandler = undoHandler;
};

bool IEditorState::IsInitalized(){
    return cursor && mutationManager && undoHandler;
}
            
void IEditorState::AddAction(const std::string& input, Actions::Action&& action){
    actions.AddAction(input, std::move(action));
}

