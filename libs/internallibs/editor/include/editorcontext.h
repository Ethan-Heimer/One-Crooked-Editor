#pragma once

#include <memory>
#include <string>
#include "editorfilehandler.h"
#include "editorstatecontext.h"
#include "editorundohandler.h"
#include "ieditable.h"
#include "editormutatormanager.h"

namespace Editor{
    class EditorContext{
        public:
            FileHandling::FileHandler fileHandler;

            std::shared_ptr<Mutators::UndoHandler> undoHandler;
            std::shared_ptr<Mutators::MutatorManager> mutationManager;
            std::shared_ptr<States::StateContext> stateContext;

            std::shared_ptr<IEditable> buffer;

            EditorContext(){};
            EditorContext(FileHandling::FileHandler&& fileHandler, std::string fileName);

            EditorContext(const EditorContext& other) = delete;
            EditorContext(EditorContext&& other);

            EditorContext& operator=(const EditorContext& other) = delete;
            EditorContext& operator=(EditorContext&& other);

            void Update(const std::string& input);
            std::string CurrentModeName();

            void SaveBuffer();
    };
}

