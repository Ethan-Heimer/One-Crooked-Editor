#include "editorstatecontext.h"
#include "ieditable.h"
#include "ieditorstate.h"
#include "statemachine.hpp"

#include <functional>
#include <map>
#include <string_view>

using namespace Editor::States;
using namespace StateMachines;
using namespace Editor;
using namespace Mutators;

struct StateContext::Impl{
    public:
        Impl(const IEditorState& startState, std::shared_ptr<IEditable> buffer, std::shared_ptr<MutatorManager> commandManager,
                std::shared_ptr<UndoHandler> undoHandler) 
            : buffer(buffer), commandManager(commandManager), 
            undoHandler(undoHandler){
                std::string stateName;
                AddState(startState, &stateName);

                std::shared_ptr<IEditorState> startingState = states[stateName];
                stateMachine = StateMachine<IEditorState>{startingState};
            }; 

        void AddState(const IEditorState& stateType, std::string* stateName){
            std::shared_ptr<IEditorState> newState 
                = stateType.InitalizeNew(
                        [this](std::string_view stateName){this->ChangeState(stateName);}, 
                        buffer, commandManager, undoHandler);

            std::string name = newState->StateName();
            states[newState->StateName()] = std::move(newState);

            if(stateName != nullptr)
                *stateName = name;
        }

        void Update(const std::string& input){
            auto _ = stateMachine.Update(input);
        }
        
        void ChangeState(std::string_view state){
            auto _ = stateMachine.SwitchState(states[state.data()]);
        }

        std::string CurrentStateName(){
            return stateMachine.CurrentState()->StateName();
        }

    private:
        std::map<std::string, std::shared_ptr<IEditorState>> states;
        StateMachine<IEditorState> stateMachine{};

        std::shared_ptr<IEditable> buffer;
        std::shared_ptr<MutatorManager> commandManager;
        std::shared_ptr<UndoHandler> undoHandler;
};

StateContext::StateContext(const IEditorState& startState, std::shared_ptr<IEditable> buffer, 
        std::shared_ptr<Mutators::MutatorManager> commandManager, 
        std::shared_ptr<Mutators::UndoHandler> undoHandler) 
    : pImpl(std::make_unique<Impl>(startState, buffer, commandManager, undoHandler)){}

StateContext::~StateContext() = default;

void StateContext::Update(const std::string& input){
    pImpl->Update(input);
}

void StateContext::ChangeState(const std::string_view state){
    pImpl->ChangeState(state);
}

void StateContext::AddState(const IEditorState& stateType, std::string* stateName){
    pImpl->AddState(stateType, stateName);
}

std::string StateContext::CurrentStateName(){
    return pImpl->CurrentStateName();
}
