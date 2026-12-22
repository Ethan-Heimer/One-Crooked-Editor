#pragma once

#include "ieditable.h"
#include "editorundohandler.h"
#include "ieditormutatorbehavior.h"
#include <memory>

namespace Editor::Mutators {
    class MutatorManager {
        public:
            MutatorManager(IEditable& buffer, UndoHandler& undoHandler) 
                : buffer(buffer), undoHandler(undoHandler){};

            template<typename T>
            std::shared_ptr<T> CreateMutation(){
                return std::make_shared<T>(buffer);
            }

            template<typename... U>
            void DoMutation(std::shared_ptr<IMutatorBehavior<U...>> command, U&&... args){
                command->Do(std::forward<U>(args)...);
                this->undoHandler.AddUndoable(std::move(command));
            }

            template<typename M, typename... U>
            void DoNewMutation(U&&... args){
                std::shared_ptr<IMutatorBehavior<U...>> command = CreateMutation<M>();
                DoMutation(command, std::forward<U>(args)...);
            }

        private:
            Editor::IEditable& buffer;
            UndoHandler& undoHandler;
    };
}
