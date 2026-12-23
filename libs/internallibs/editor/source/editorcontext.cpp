#include "editorcontext.h"

using namespace Editor;

EditorContext::EditorContext( 
    FileHandling::FileHandler&& fileHandler,std::string fileName) 
        : fileHandler(std::forward<FileHandling::FileHandler>(fileHandler)){

    this->fileHandler.fileName = fileName;
    this->buffer = this->fileHandler.LoadFromFile();

    this->undoHandler = std::make_shared<Mutators::UndoHandler>();
    this->mutationManager = std::make_shared<Mutators::MutatorManager>(*buffer, 
            *undoHandler);
    this->stateContext = std::make_shared<States::StateContext>(buffer, 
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

bool EditorContext::IsInitalized() const{
    return undoHandler && mutationManager && stateContext && buffer;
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

std::expected<void, std::string> EditorContext::AddActionToState(const std::string& name,
    const std::string& input, std::function<void()> action){
    return stateContext->AddActionToState(name, input, action);
}
