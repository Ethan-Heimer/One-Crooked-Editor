#include "editormutations/editorundohandler.h"
#include "ieditormutatorbehavior.h"

#include <memory>
#include <stack>

using namespace Editor::Mutators;
using namespace std;

struct UndoHandler::Impl{
    /*
     * Todo: Make undo Tree one day
     */

    stack<std::shared_ptr<IUndoable>> undoStack;
    stack<std::shared_ptr<IUndoable>> redoStack;

    void Undo(){
        if(undoStack.empty())
            return;

        auto command = std::move(undoStack.top());
        undoStack.pop();

        command->Undo();
        redoStack.push(std::move(command));
    }

    void Redo(){
        if(redoStack.empty())
            return;

        auto command = std::move(redoStack.top());
        redoStack.pop();

        command->Redo();
        undoStack.push(std::move(command)); 
    }

    void AddUndoable(std::shared_ptr<IUndoable> command){
        undoStack.push(std::move(command));
        redoStack = {};
    }
};

UndoHandler::UndoHandler() : pImpl(std::make_unique<Impl>()){};
UndoHandler::~UndoHandler() = default;

void UndoHandler::Undo(){
    pImpl->Undo();
}

void UndoHandler::Redo(){
    pImpl->Redo();
}

void UndoHandler::AddUndoable(std::shared_ptr<IUndoable> command){
    pImpl->AddUndoable(std::move(command));
}
