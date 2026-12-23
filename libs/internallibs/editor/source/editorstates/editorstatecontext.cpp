#include "editorstatecontext.h"
#include "ieditable.h"
#include "ieditorstate.hpp"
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
        Impl(std::shared_ptr<IEditable> buffer, std::shared_ptr<MutatorManager> commandManager,
                std::shared_ptr<UndoHandler> undoHandler) 
            : buffer(buffer), commandManager(commandManager), undoHandler(undoHandler){}; 

        void AddState(std::shared_ptr<IEditorState> state, std::string* stateName){
            state->Initalize([this](std::string_view stateName){this->ChangeState(stateName);}, 
                    buffer, commandManager, undoHandler);

            if(!stateMachine.CurrentState())
                stateMachine = StateMachine<IEditorState>{state};

            std::string name = state->StateName();
            states[name] = std::move(state);

            if(stateName != nullptr)
                *stateName = name;
        }

        void Update(const std::string& input){
            if(auto currentState = stateMachine.CurrentState(); 
                    currentState && currentState->IsInitalized())
                auto _ = stateMachine.Update(input);
        }
        
        void ChangeState(std::string_view state){
            if(states.contains(state.data()))
                auto _ = stateMachine.SwitchState(states[state.data()]);
        }

        std::string CurrentStateName(){
            return stateMachine.CurrentState()->StateName();
        }

        std::expected<void, std::string> AddActionToState(const std::string& name, 
                const std::string& input, std::function<void()> action){
            if(!states.contains(name))
                return std::unexpected("State Does Not Exist");
                
            std::shared_ptr<IEditorState> state = states[name];
            state->AddAction(input, action);

            return {};
        };

    private:
        std::map<std::string, std::shared_ptr<IEditorState>> states;
        StateMachine<IEditorState> stateMachine{};

        std::shared_ptr<IEditable> buffer;
        std::shared_ptr<MutatorManager> commandManager;
        std::shared_ptr<UndoHandler> undoHandler;
};

StateContext::StateContext(std::shared_ptr<IEditable> buffer, 
        std::shared_ptr<Mutators::MutatorManager> commandManager, 
        std::shared_ptr<Mutators::UndoHandler> undoHandler) 
    : pImpl(std::make_unique<Impl>(buffer, commandManager, undoHandler)){}

StateContext::~StateContext() = default;

void StateContext::Update(const std::string& input){
    pImpl->Update(input);
}

void StateContext::ChangeState(const std::string_view state){
    pImpl->ChangeState(state);
}

void StateContext::AddState(std::shared_ptr<IEditorState> state, std::string* stateName){
    pImpl->AddState(state, stateName);
}
std::expected<void, std::string> StateContext::AddActionToState(const std::string& name, 
    const std::string& input, std::function<void()> action){
    return pImpl->AddActionToState(name, input, action);
}

std::string StateContext::CurrentStateName(){
    return pImpl->CurrentStateName();
}
