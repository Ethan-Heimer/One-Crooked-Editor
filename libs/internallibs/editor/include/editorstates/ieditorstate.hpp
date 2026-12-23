#pragma once

#include <functional>
#include <memory>
#include <string_view>

#include "editoractiontree.h"
#include "editormutatormanager.h"
#include "ieditablecursorcommands.h"
#include "editormutations/editorundohandler.h"
#include "istate.hpp"

namespace Editor::States{
    using BaseStateType = StateMachines::IState<const std::string&>;

    class IEditorState : public BaseStateType{
        public:
            Actions::ActionTree actions;
            IEditorState() : BaseStateType([](std::string_view){}){};

            void Initalize(std::function<void(std::string_view)> switchState,
                    std::shared_ptr<IEditableCursorCommands> cursor, 
                    std::shared_ptr<Mutators::MutatorManager> mutationManager,
                    std::shared_ptr<Mutators::UndoHandler> undoHandler);

            bool IsInitalized();
            void AddAction(const std::string& input, Actions::Action&& action);

        protected:
            std::shared_ptr<IEditableCursorCommands> cursor;
            std::shared_ptr<Mutators::MutatorManager> mutationManager;
            std::shared_ptr<Mutators::UndoHandler> undoHandler;
    };
}
