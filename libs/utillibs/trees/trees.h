#pragma once

#include <algorithm>
#include <array>
#include <cassert>
#include <expected>
#include <iterator>
#include <queue>
#include <utility>
#include <vector>
#include <memory>

namespace Trees{
    constexpr int NDegree = 0;
    constexpr int Binary = 2;

    template<typename Node>
    concept Is_Node = requires(Node node){
        node.get();

        node->branches;
        node->parent;
        node->RightMostBranch();
        node->RemoveNode(node);
        node->ChildCount();
    };

    template<typename Node>
    concept Is_N_Node = Is_Node<Node> && requires (Node node) {
        Node::NTreeNode;
    };

    template<typename Node>
    concept Is_Binary_Node = Is_Node<Node> && requires(Node node){
        Node::BinaryTreeNode;
        node->left;
        node->right;
    };

    template<typename Node>
    concept Is_Nary_Node = Is_Node<Node> && requires(Node node){
        Node::NaryTreeNode;
    };

    template<typename T, int Degree>
    class TreeNode final : private std::enable_shared_from_this<TreeNode<T, Degree>>{
        public:
            struct NTreeNode{};
            std::weak_ptr<TreeNode> parent{};

            T value{};
            std::array<std::shared_ptr<TreeNode>, Degree> branches{nullptr};

            TreeNode(T&& value) : value(std::forward(value)){};
            TreeNode(T&& value, std::weak_ptr<TreeNode> parent) : value(std::move(value)), parent(parent){};

            std::shared_ptr<TreeNode> SetBranch(size_t index, T&& value){
                assert(index < Degree);

                std::shared_ptr<TreeNode> newNode = make_shared<TreeNode>(std::forward(value), this->weak_from_this());
 
                branches[index] = newNode;
                return std::move(newNode);
            }

            std::shared_ptr<TreeNode> RightMostBranch(){
                if(branches.size() == 0)
                    return nullptr;
                else{
                    for(int i = branches.size() - 1; i > 0; i--){
                        if(branches[i] != nullptr)
                            continue;

                        return branches[i];
                    }
                }
            }

            std::expected<size_t, char> RemoveNode(std::shared_ptr<TreeNode> node){
                size_t index;
                for(index = 0; index < branches.size(); index++){
                    if(branches[index] != node)
                        continue;

                    branches[index] = nullptr;
                    break;
                }

                if(index >= branches.size())
                    return std::unexpected<char>(-1);

                for(int i = index; i < branches.size() - 1; i++){
                    std::swap(branches[i], branches[i+1]);
                }

                return index;
            }

            size_t ChildCount(){
                size_t count = 0;
                for(int i = 0; i < branches.size(); i++){
                    if(branches[i] == nullptr)
                        continue;

                    count ++;
                }

                return count;
            }
    };

    template<typename T>
    class TreeNode<T, Binary> final : private std::enable_shared_from_this<TreeNode<T, Binary>>{
        public:
            struct BinaryTreeNode{};
            T value{};

            std::weak_ptr<TreeNode> parent{};
            std::array<std::shared_ptr<TreeNode>, Binary> branches{nullptr};

            std::shared_ptr<TreeNode>& left = branches[0];
            std::shared_ptr<TreeNode>& right = branches[1];

            TreeNode(T&& value) : value(std::move(value)){};
            TreeNode(T&& value, std::weak_ptr<TreeNode> parent) : value(std::move(value)), parent(parent){};

            std::shared_ptr<TreeNode> SetBranch(size_t index, T&& value){
                assert(index < Binary);
                branches[index] = std::forward<T>(value);
                return branches[index];
            }

            std::shared_ptr<TreeNode> SetLeftBranch(T&& value){
                return SetBranch(0, value);
            }

            std::shared_ptr<TreeNode> SetRightBranch(T&& value){
                return SetBranch(1, value);
            }

            std::shared_ptr<TreeNode> RightMostBranch(){
                if(right)
                    return right;
                if(left)
                    return left;

                return nullptr;
            }

            std::expected<size_t, char> RemoveNode(std::shared_ptr<TreeNode> node){
                if(node == branches[0]){
                    branches[0] = nullptr;
                    return 0;
                }

                if(node == branches[1]){
                    branches[1] = nullptr;
                    return 1;
                }

                return std::unexpected<char>{-1};

            }

            size_t ChildCount(){
                size_t count = 0;
                for(int i = 0; i < branches.size(); i++){
                    if(branches[i] == nullptr)
                        continue;

                    count ++;
                }

                return count;
            }
    };

    template<typename T>
    class TreeNode<T, NDegree> final : private std::enable_shared_from_this<TreeNode<T, NDegree>>{
        public:
            struct NaryTreeNode{};
            T value{};

            std::weak_ptr<TreeNode> parent{};
            std::vector<std::shared_ptr<TreeNode>> branches{};

            TreeNode(T&& value) : value(std::move(value)){};
            TreeNode(T&& value, std::weak_ptr<TreeNode> parent) : value(std::move(value)), parent(parent){};

            std::shared_ptr<TreeNode> SetBranch(size_t index, T&& value){
                if(index >= branches.size())
                    branches.resize(index+1);

                branches[index] = std::forward<T>(value);
                return branches[index];
            }

            std::shared_ptr<TreeNode> AddBranch(T value){
                std::shared_ptr<TreeNode> newNode = std::make_shared<TreeNode>(std::move(value), this->weak_from_this());
                branches.push_back(newNode);
                return move(newNode);
            }

            std::shared_ptr<TreeNode> RightMostBranch(){
                if(branches.size() == 0)
                    return nullptr;
                else
                    return *(branches.end()-1);
            }

            std::expected<size_t, char> RemoveNode(std::shared_ptr<TreeNode> node){
                auto it = std::find(branches.begin(), branches.end(), node);
                if(it == branches.end())
                    return std::unexpected<char>{-1};

                size_t index = std::distance(branches.begin(), it);
                branches.erase(it);
                return index;
            }

            size_t ChildCount(){
                size_t count = 0;
                for(int i = 0; i < branches.size(); i++){
                    if(branches[i] == nullptr)
                        continue;

                    count ++;
                }

                return count;
            }
    };
     
    template<typename T, int N>
    class Tree final{
        public:
            using Node = TreeNode<T, N>;
            using NodePtr = std::shared_ptr<Node>;

            NodePtr rootNode;

            explicit Tree(T&& defaultValue) noexcept{
                rootNode = make_shared<Node>(std::forward<T>(defaultValue));
            }

            Node DepthFirstSearch(const T& value){
                return DepthFirstSearch(rootNode);
            };

            Node DepthFirstSearch(Node node, const T& value){
                if(node == nullptr) return nullptr;
                
                if(node->value == value)
                    return node;

                for(auto nextNode : node->branches) {
                    auto res = DepthFirstSearch(nextNode, value);
                    if(res != nullptr)
                        return res;
                }

                return nullptr;
            }

            Node BreadthFirstSearch(const T& value){
                return BreadthFirstSearch(value);
            }

            Node BreadthFirstSearch(Node node, const T& value){
                std::queue<Node> unvisitedNodes;

                unvisitedNodes.push(node);
                while(!unvisitedNodes.empty()){
                    auto nextNode = unvisitedNodes.front();
                    unvisitedNodes.pop();

                    if(nextNode == nullptr)
                        continue;

                    if(nextNode->value == value)
                        return nextNode;

                    for(auto node : nextNode->branches){
                        unvisitedNodes.push(node);
                    }
                }

                return nullptr;
            }

            Node FindInNodeBranches(Node node, const T& value){
                for(auto node : node->branches){
                    if(node->value == value)
                        return node;
                }

                return nullptr;
            }
    };

    template<typename T>
    using BinaryTree = Tree<T, Binary>;

    template<typename T>
    using NaryTree = Tree<T, NDegree>;
}
