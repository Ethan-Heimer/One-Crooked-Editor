#pragma once

#include <expected>
#include <memory>
#include <string_view>

#include "ieditable.h"
#include "editormutatormanager.h"
#include "ieditorstate.hpp"

namespace Editor::States{
    class StateContext final{
        public:
            StateContext(std::shared_ptr<IEditable> buffer,
                    std::shared_ptr<Mutators::MutatorManager> commandManager, 
                    std::shared_ptr<Mutators::UndoHandler> undoHandler);
            ~StateContext();

            void AddState(std::shared_ptr<IEditorState> state, std::string* stateName);
            void ChangeState(std::string_view name);

            void Start();
            void Update(const std::string& input);

            std::string CurrentStateName(); 
            std::expected<void, std::string> AddActionToState(const std::string& name, 
                    const std::string& input, std::function<void()> action);

            private:

                struct Impl;
                std::unique_ptr<Impl> pImpl;
    };
}
