#pragma once

#include "ieditormutatorbehavior.h"
#include "ieditable.h"
#include <memory>
#include <utility>
#include <vector>

namespace CrookedEditor::Mutators {
    struct ActionToken{
        Editor::IEditable& buffer;

        ActionToken(Editor::IEditable& buffer) : buffer(buffer){}
        virtual ~ActionToken(){};
        virtual void RedoSelf() = 0;
        virtual void UndoSelf() = 0;

        virtual std::unique_ptr<ActionToken> Clone() const = 0;
    };

    struct InsertCharacterAction : public ActionToken{
        char addedCharacter{};

        int cursorRow{};
        int cursorCol{};

        InsertCharacterAction(Editor::IEditable& buffer, char character);
        InsertCharacterAction(const InsertCharacterAction& other);
        InsertCharacterAction(InsertCharacterAction&& other);

        void UndoSelf() override;
        void RedoSelf() override;
        std::unique_ptr<ActionToken> Clone() const override;
    };

    struct DeleteCharacterAction : public ActionToken{
        char removedCharacter{};

        int cursorRow{};
        int cursorCol{};

        DeleteCharacterAction(Editor::IEditable& buffer);
        DeleteCharacterAction(const DeleteCharacterAction& other);
        DeleteCharacterAction(DeleteCharacterAction&& other);

        void UndoSelf() override;
        void RedoSelf() override;
        virtual std::unique_ptr<ActionToken> Clone() const override;
    };

    struct NewLineAction : public ActionToken{
        int cursorRow{};
        int cursorCol{};

        NewLineAction(Editor::IEditable& buffer);
        NewLineAction(const NewLineAction& other);
        NewLineAction(NewLineAction&& other);

        void UndoSelf() override;
        void RedoSelf() override;
        std::unique_ptr<ActionToken> Clone() const override;
    };

    struct DeleteLineAction : public ActionToken{
        int cursorRow{};
        int textInsertedCol{};

        DeleteLineAction(Editor::IEditable& buffer);
        DeleteLineAction(const DeleteLineAction& other);
        DeleteLineAction(DeleteLineAction&& other);

        void UndoSelf() override;
        void RedoSelf() override;

        std::unique_ptr<ActionToken> Clone() const override;
    };

    class InsertModeMutator : public Editor::Mutators::IMutatorBehavior<const ActionToken&> {
        public:
            InsertModeMutator(Editor::IEditable& editable);
            InsertModeMutator(const InsertModeMutator& other);
            InsertModeMutator(InsertModeMutator&& other);
 
            template<typename T, typename... U>
            void DoAction(U... args){
                Do(T{buffer, std::forward<U>(args)...});
            }

            void Do(const ActionToken& token) override;
            void Undo() override;
            void Redo() override;

        private:
            std::vector<std::unique_ptr<ActionToken>> undoStack{};
    };     
}
