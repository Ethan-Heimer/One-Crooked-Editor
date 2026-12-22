#pragma once

#include <functional>
#include <string>
#include <string_view>

namespace StateMachines{
    template<typename... Args>
    class IState{
        public:
            using ArgsTupleType = std::tuple<Args...>;

            IState(std::function<void(std::string_view)> switchState) : SwitchState(switchState){};

            virtual constexpr std::string StateName() const = 0;

            virtual void OnEnter(){}
            virtual void OnUpdate(Args&&...) = 0;
            virtual void OnExit(){}

            virtual void Transition() = 0;

        protected:
            std::function<void(std::string_view)> SwitchState;
    };

    template<typename T>
    concept IsState = requires (T state) {
        typename T::ArgsTupleType;

        state.OnEnter(); 
        state.OnExit(); 
        state.Transition();
    };

    template<typename T, typename... Args>
    concept AreArgsForState = requires (T state, Args... args) {
        state.OnUpdate(args...);
    };
}
