#pragma once

#include "editoractiontree.h"
#include "insertmutator.hpp"
#include "ieditorstate.h"
#include "requestbus.hpp"
#include <functional>
#include <memory>

#define NewEditorState(Name) \
    class Name : public EditorState{ \
        public: \
            using EditorState::EditorState; \
            constexpr std::string StateName() const override; \
            void OnUpdate(const std::string& input) override; \
            void Transition() override; \
            void OnEnter() override; \
            std::shared_ptr<Editor::States::IEditorState> InitalizeNew( \
                    std::function<void(std::string_view)> switchState, \
                    std::shared_ptr<Editor::IEditableCursorCommands> cursor, \
                    std::shared_ptr<Editor::Mutators::MutatorManager> mutationManager, \
                    std::shared_ptr<Editor::Mutators::UndoHandler> undoHandler) const override;\
    }; \

namespace CrookedEditor::States{
    class EditorState : public Editor::States::IEditorState{
        public:
            EditorState(Events::RequestBus& requestBus) : requestBus(requestBus){};

            EditorState(Events::RequestBus& requestBus,
                    std::function<void(std::string_view)> switchState,
                    std::shared_ptr<Editor::IEditableCursorCommands> cursor, 
                    std::shared_ptr<Editor::Mutators::MutatorManager> mutationManager,
                    std::shared_ptr<Editor::Mutators::UndoHandler> undoHandler)
                : Editor::States::IEditorState(switchState, cursor, mutationManager, undoHandler),
                    requestBus(requestBus){};

            std::string nextState{};
            Editor::Actions::ActionTree actions{};
            Events::RequestBus& requestBus;
    };

    NewEditorState(NormalState);

    class InsertState : public EditorState{
        public: 
            using EditorState::EditorState;
            constexpr std::string StateName() const override;
            void OnUpdate(const std::string& input) override;
            void Transition() override;
            void OnEnter() override;
            void OnExit() override;

            virtual std::shared_ptr<Editor::States::IEditorState> InitalizeNew(
                    std::function<void(std::string_view)> switchState,
                    std::shared_ptr<Editor::IEditableCursorCommands> cursor, 
                    std::shared_ptr<Editor::Mutators::MutatorManager> mutationManager,
                    std::shared_ptr<Editor::Mutators::UndoHandler> undoHandler) const override;

        private:
            Mutators::InsertModeMutator* insertModeMutator{};
    };
}
