#pragma once

#include <memory>
#include <string_view>

#include "ieditable.h"
#include "editormutations/editormutatormanager.h"
#include "ieditorstate.h"

namespace Editor::States{
    class StateContext final{
        public:
            StateContext(std::shared_ptr<IEditable> buffer,
                    std::shared_ptr<Mutators::MutatorManager> commandManager, 
                    std::shared_ptr<Mutators::UndoHandler> undoHandler);
            ~StateContext();

            template<typename S, typename... Args>
            void AddState(std::string* stateName, Args&&... args){
                AddState(std::make_shared<S>(std::forward<Args>(args)...), stateName);
            }

            void AddState(std::shared_ptr<IEditorState> state, std::string* stateName);
            void ChangeState(std::string_view name);

            void Start();
            void Update(const std::string& input);

            std::string CurrentStateName(); 

            private:

                struct Impl;
                std::unique_ptr<Impl> pImpl;
    };
}
