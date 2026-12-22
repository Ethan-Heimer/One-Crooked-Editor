#pragma once

#include <functional>
#include <memory>
#include <string_view>

#include "editormutatormanager.h"
#include "ieditablecursorcommands.h"
#include "editormutations/editorundohandler.h"
#include "istate.hpp"

namespace Editor::States{
    using BaseStateType = StateMachines::IState<const std::string&>;

    class IEditorState : public BaseStateType{
        public:
            IEditorState() : BaseStateType([](std::string_view){}){};

            void Initalize(std::function<void(std::string_view)> switchState,
                    std::shared_ptr<IEditableCursorCommands> cursor, 
                    std::shared_ptr<Mutators::MutatorManager> mutationManager,
                    std::shared_ptr<Mutators::UndoHandler> undoHandler) {

                this->SwitchState = switchState;
                this->cursor = cursor;
                this->mutationManager = mutationManager;
                this->undoHandler = undoHandler;
            };

            bool IsInitalized(){
                return cursor && mutationManager && undoHandler;
            }


        protected:
            std::shared_ptr<IEditableCursorCommands> cursor;
            std::shared_ptr<Mutators::MutatorManager> mutationManager;
            std::shared_ptr<Mutators::UndoHandler> undoHandler;
    };
}
