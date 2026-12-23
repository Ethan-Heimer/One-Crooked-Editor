#pragma once

#include <cassert>
#include <cmath>
#include <functional>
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

            bool IsInitalized() const;
            void Update(const std::string& input);

            void SaveBuffer();
            std::string CurrentModeName();

            std::expected<void, std::string> AddActionToState(const std::string& name,
                    const std::string& input, std::function<void()> action);
 
            template<typename S, typename... Args>
            void AddState(std::string* stateName, Args&&... args){
                assert(stateContext && "Editor Context: State Context is null");

                stateContext->AddState(std::make_shared<S>(std::forward<Args>(args)...), stateName);
            }

    };
}

