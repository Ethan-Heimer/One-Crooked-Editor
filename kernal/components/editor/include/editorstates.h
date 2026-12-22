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
    }; \

namespace CrookedEditor::States{
    class EditorState : public Editor::States::IEditorState{
        public:
            EditorState(Events::RequestBus& requestBus) : requestBus(requestBus){};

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
        private:
            std::shared_ptr<Mutators::InsertModeMutator> insertModeMutator{};
    };
}
