#pragma once

#include <expected>
#include <memory>
#include "istate.hpp"

#include "istate.hpp"

namespace StateMachines{
    template<typename State>
    requires IsState<State>
    class StateMachine{
        public:
            StateMachine(){};

            StateMachine(std::shared_ptr<State> startState) 
                : currentState(startState){
                if(startState)
                    currentState->OnEnter();
            }

            std::expected<void, std::string> SwitchState(std::shared_ptr<State> newState){
                if(currentState == nullptr)
                    return std::unexpected("A null (lost) state was encountered while updating a state machine.");

                currentState->OnExit();
                currentState = newState;
                currentState->OnEnter();

                return {};
            }

            template<typename... Args>
            requires AreArgsForState<State, Args...>
            std::expected<void, std::string> Update(Args&&... args){
                if(currentState == nullptr)
                    return std::unexpected("A null (lost) state was encountered while updating a state machine.");

                currentState->OnUpdate(std::forward<Args>(args)...);
                currentState->Transition();

                return {};
            }

            std::shared_ptr<State> CurrentState() const{
                return currentState;
            }
        private:
            std::shared_ptr<State> currentState;
    };
}
