#include "editoractiontree.h"

#include <cassert>
#include <memory>
#include <optional>
#include <utility>
#include <vector>

using namespace Editor::Actions;

struct KeyStroke{
    char stroke{};
    std::optional<Action> action{};

    KeyStroke(char stroke) : stroke(stroke){};
    KeyStroke(char stroke, Action action) : 
        stroke(stroke), action(std::move(action)){}

    KeyStroke(const KeyStroke& other) = delete;
    KeyStroke(KeyStroke&& other) : action(std::move(other.action)){
        stroke = other.stroke;

        other.stroke = '\0';
    }

    bool operator==(const KeyStroke& other){
        return this->stroke == other.stroke;
    };

    bool operator!=(const KeyStroke& other){
        return this->stroke != other.stroke;
    };

    bool operator==(const char& stroke){
        return this->stroke == stroke;
    };

    bool operator!=(const char& stroke){
        return this->stroke != stroke;
    };

    void Invoke(){
        if(action.has_value())
            action->Invoke();
    }
};

struct Node{
    KeyStroke data;
    Node(KeyStroke&& data) : data(std::move(data)){};
    
    std::vector<std::shared_ptr<Node>> children;

    std::shared_ptr<Node> FindStrokeInChildren(char stroke){
        for(auto& child : children){
            if(child->data.stroke == stroke)
                return child;
        }

        return nullptr;
    }

    std::shared_ptr<Node> AddChild(KeyStroke&& stroke){
        auto child = std::make_shared<Node>(std::move(stroke));
        children.emplace_back(child);
        return std::move(child);
    };
};

struct ActionTree::Impl{
    std::shared_ptr<Node> rootNode = std::make_shared<Node>(' ');
    std::shared_ptr<Node> currentKeyStroke = rootNode;

    void AppendAction(std::string strokes, Action action){
        AddAction(rootNode, strokes, std::move(action));
    };

    void AddAction(std::shared_ptr<Node> currentNode, std::string strokes, Action action){
        if(strokes.empty()){
            currentNode->data.action = std::move(action);
            return;
        }
        
        char stroke = strokes[0];
        std::shared_ptr<Node> nextNode = nullptr;
        if(!currentNode->children.empty())
            nextNode = currentNode->FindStrokeInChildren(stroke);

        if(nextNode == nullptr){
            nextNode = currentNode->AddChild(stroke);
        }

        AddAction(nextNode, strokes.substr(1, strokes.length()), std::move(action));
    }

    void InvokeNextAction(char key){
        std::shared_ptr<Node> nextNode = currentKeyStroke->FindStrokeInChildren(key);
        if(nextNode == nullptr){
            ResetCurrentAction();
            return;
        }

        nextNode->data.Invoke();
        currentKeyStroke = nextNode;

        if(currentKeyStroke->children.empty()){
            ResetCurrentAction();
        };
    };

    void ResetCurrentAction(){ 
        currentKeyStroke = rootNode;   
    };
};

ActionTree::ActionTree() : pImpl(std::make_unique<ActionTree::Impl>()){};
ActionTree::~ActionTree(){}

ActionTree& ActionTree::AddAction(std::string strokes, Action action){
    pImpl->AppendAction(strokes, std::move(action));
    return *this;
}

void ActionTree::TraverseToNextAction(char key){
    pImpl->InvokeNextAction(key);
}
