#include "editorcontext.h"
#include "ieditorstate.h"

using namespace Editor;

EditorContext::EditorContext( 
    FileHandling::FileHandler&& fileHandler, const States::IEditorState& startState, std::string fileName) 
        : fileHandler(std::forward<FileHandling::FileHandler>(fileHandler)){

    this->fileHandler.fileName = fileName;
    this->buffer = this->fileHandler.LoadFromFile();

    this->undoHandler = std::make_shared<Mutators::UndoHandler>();
    this->mutationManager = std::make_shared<Mutators::MutatorManager>(*buffer, *undoHandler);
    this->stateContext = std::make_shared<States::StateContext>(startState, buffer, 
            mutationManager, undoHandler);
}

EditorContext::EditorContext(EditorContext&& other){
    fileHandler = std::move(other.fileHandler);

    undoHandler = std::move(other.undoHandler);
    mutationManager = std::move(other.mutationManager);

    stateContext = std::move(other.stateContext);

    buffer = std::move(other.buffer);
    
}

EditorContext& EditorContext::operator=(EditorContext&& other){
    fileHandler = std::move(other.fileHandler);

    undoHandler = std::move(other.undoHandler);
    mutationManager = std::move(other.mutationManager);
    stateContext = std::move(other.stateContext);

    buffer = std::move(other.buffer);
               
    return *this;
}

void EditorContext::Update(const std::string& input){
    this->stateContext->Update(input);
}

std::string EditorContext::CurrentModeName(){
    return this->stateContext->CurrentStateName();
}

void EditorContext::SaveBuffer(){
    this->fileHandler.SaveToFile(*buffer);
}
