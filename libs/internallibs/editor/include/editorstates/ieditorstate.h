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

            IEditorState(std::function<void(std::string_view)> switchState,
                    std::shared_ptr<IEditableCursorCommands> cursor, 
                    std::shared_ptr<Mutators::MutatorManager> mutationManager,
                    std::shared_ptr<Mutators::UndoHandler> undoHandler)
                : BaseStateType(switchState), cursor(cursor), 
                mutationManager(mutationManager), undoHandler(undoHandler){}

            bool IsInitialized(){
                return cursor && mutationManager && undoHandler;
            }

            virtual std::shared_ptr<IEditorState> InitalizeNew(
                    std::function<void(std::string_view)> switchState,
                    std::shared_ptr<IEditableCursorCommands> cursor, 
                    std::shared_ptr<Mutators::MutatorManager> mutationManager,
                    std::shared_ptr<Mutators::UndoHandler> undoHandler) const = 0;
        protected:
            std::shared_ptr<IEditableCursorCommands> cursor;
            std::shared_ptr<Mutators::MutatorManager> mutationManager;
            std::shared_ptr<Mutators::UndoHandler> undoHandler;
    };
}
