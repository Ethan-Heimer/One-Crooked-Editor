#pragma once

#include <memory>
#include "ieditormutatorbehavior.h"

namespace Editor::Mutators {
    class UndoHandler final{
        public: 
            UndoHandler();
            ~UndoHandler();

            void AddUndoable(std::shared_ptr<IUndoable> undoable);

            void Undo();
            void Redo(); 

        private:
            struct Impl;
            std::unique_ptr<Impl> pImpl;
    };
}
