#pragma once

#include "insertmutator.hpp"
#include "ieditorstate.hpp"
#include "requestbus.hpp"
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
