#pragma once

#include "ieditable.h"

namespace Editor::Mutators {
    class IUndoable {
        public: 
            virtual void Undo() = 0;
            virtual void Redo() = 0;
    };

    template<typename... Args>
    class IMutatorBehavior : public IUndoable{
        public:
            IMutatorBehavior(IEditable& buffer) : buffer(buffer){}
            IMutatorBehavior(const IMutatorBehavior& other) : buffer(other.buffer){}
            IMutatorBehavior(IMutatorBehavior&& other) : buffer(other.buffer){}

            virtual ~IMutatorBehavior() = default;
 
            virtual void Do(Args&&... args) = 0;

        protected:
            IEditable& buffer;

    };
}
