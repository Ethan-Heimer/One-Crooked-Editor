#pragma once

#include "editoraction.h"
#include <string>
#include <memory>

namespace Editor::Actions{
    class ActionTree final{
        public:
            ActionTree();
            ~ActionTree();

            ActionTree& AddAction(std::string strokes, Action action);
            void TraverseToNextAction(char key);

        private:
            struct Impl;
            std::unique_ptr<Impl> pImpl;
    };
}
