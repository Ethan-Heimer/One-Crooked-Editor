#pragma once

#include <cassert>
#include <expected>
#include <format>
#include <map>
#include <set>
#include <string>
#include <vector>

namespace CrookedEditor::Parsing{
    struct Symbol{
        enum class Type{
            TERMINAL,
            NON_TERMINAL,
            LAMBDA
        };
                
        std::string name;
        Type type;

        Symbol(const std::string& name, Type type)
        : name(name), type(type){}

        Symbol(const Symbol& other){
            name = other.name;
            type = other.type;
        }

        Symbol(Symbol&& other){
            name = std::move(other.name);
            type = other.type;
        }

        Symbol& operator=(const Symbol& other){
            name = other.name;
            type = other.type;

            return *this;
        }

        Symbol& operator=(Symbol&& other){
            name = std::move(other.name);
            type = other.type;

            return *this;
        }

        bool operator==(const Symbol& other) const{
            return name == other.name && type == other.type;
        }

        bool operator!=(const Symbol& other) const{
            return name != other.name || type != other.type;
        }

        bool operator==(Type type) const{
            return this->type == type;
        }

        bool operator!=(Type type) const{
            return this->type != type;
        }

        bool operator==(const std::string& name) const{
            return this->name == name;
        }

        bool operator!=(const std::string& name) const{
            return this->name != name;
        }
 
        bool operator<(const Symbol& other) const{
            return name < other.name;
        }
    };

    class Grammar{
        public:
            using ProductionRule = std::vector<Symbol>;
            using ParseTable = std::map<Symbol, std::map<std::string, ProductionRule>>;
            using GrammarRules = std::map<Symbol, std::vector<ProductionRule>>;

            GrammarRules grammarRules;
            ParseTable parseTable;

            const Symbol inputEnd = Symbol("$", Symbol::Type::TERMINAL);
            Symbol startSymbol = inputEnd;

            std::vector<ProductionRule>& operator[](const Symbol& s){
                return grammarRules[s];
            }

            std::set<Symbol> First(Symbol symbol){
                std::set<Symbol> result;
                if(symbol.type == Symbol::Type::TERMINAL || symbol.type == Symbol::Type::LAMBDA){
                    result.insert(symbol);
                    return std::move(result);
                }
                    
                if(!grammarRules.contains(symbol))
                    return std::move(result);

                std::vector<ProductionRule>& rules = grammarRules[symbol];
                for(ProductionRule& rule : rules){
                    Symbol& first = rule[0];
                    if(first == Symbol::Type::TERMINAL || first == Symbol::Type::LAMBDA)
                        goto terminal; 
                    else if(first == Symbol::Type::NON_TERMINAL)
                        goto non_terminal;

                    terminal:
                    result.insert(first);
                    continue;

                    non_terminal:
                    std::set<Symbol> firstSet;
                    for(Symbol& s : rule){
                        firstSet = First(s);
                        result.insert_range(std::move(firstSet));

                        if(!SetContainsLambda(firstSet)){ 
                            break;
                        }
                    }
                    continue;
                }

                return std::move(result);
            }
            
            std::set<Symbol> Follow(const Symbol& symbol){
                std::set<Symbol> result;
                if(symbol == startSymbol) {
                    result.insert(inputEnd);
                }

                for(auto [lhs, rhs] : grammarRules){
                    for(ProductionRule& rule : rhs){
                        for(int i = 0; i < rule.size(); i++){
                            Symbol& currentSymbol = rule[i];
                            if(currentSymbol != symbol){
                                continue;
                            }

                            // B -> aA
                            if(i + 1 == rule.size()){
                                if(lhs != symbol)
                                    result.insert_range(Follow(lhs));
                                continue;
                            }

                            // B -> aAE | E =>* lambda
                            Symbol adjacentSymbol = rule[i+1];
                            auto adjacentFirstSet = First(rule[i+1]);
                            if(lhs != symbol && SetContainsLambda(adjacentFirstSet)){ 
                                size_t j = i+2;
                                for(;j < rule.size(); j++){
                                    Symbol subsequentSymbol = rule[j];
                                    if(subsequentSymbol.type == Symbol::Type::TERMINAL){
                                        result.insert(subsequentSymbol);
                                        break;
                                    }

                                    if(subsequentSymbol.type == Symbol::Type::NON_TERMINAL){
                                        auto subsequentFirstSet = First(subsequentSymbol);
                                        bool hasLambda = SetContainsLambda(subsequentFirstSet);

                                        RemoveLambdaFromSet(subsequentFirstSet);
                                        result.insert_range(std::move(subsequentFirstSet));

                                        if(!hasLambda)
                                            break;
                                    }
                                }

                                if(j == rule.size())
                                    result.insert_range(Follow(lhs));
                            }

                            // B -> aAE
                            RemoveLambdaFromSet(adjacentFirstSet);
                            result.insert_range(adjacentFirstSet);
                        }
                    }
                }

                return std::move(result);
            }

            std::expected<void, std::string> FillParseTable(){
                parseTable = {};
                for(auto& [lhs, rhsList] : grammarRules){
                    for(auto& rhs : rhsList){
                        Symbol& first = rhs[0];
                        if(first == Symbol::Type::LAMBDA)
                            goto lambda;
                        else if(first == Symbol::Type::TERMINAL)
                            goto terminal;
                        else
                            goto nonterminal;

                        //A -> lambda 
                        lambda:
                        for(auto& fs : Follow(lhs)){
                            if(parseTable.contains(lhs) && parseTable[lhs].contains(fs.name))
                                return std::unexpected(std::format("production rule overlap found (lambda condition) lhs {} & symbol {}", lhs.name, fs.name));

                            parseTable[lhs][fs.name] = rhs;
                        }
                        continue;

                        //A -> aB
                        terminal:
                        if(parseTable.contains(lhs) && parseTable[lhs].contains(first.name))
                            return std::unexpected(std::format("production rule overlap found (terminal prefix condition) lhs {} & symbol {}", lhs.name, first.name));

                        parseTable[lhs][first.name] = rhs;
                        continue;

                        // A -> TBH
                        nonterminal:
                        for(auto& s : First(first)){
                            if(s.type == Symbol::Type::LAMBDA){
                                for(auto& fs : Follow(lhs)){
                                    if(parseTable.contains(lhs) && parseTable[lhs].contains(fs.name))
                                        return std::unexpected(std::format("production rule overlap found (non-terminal =>* lambda condition) lhs {} & symbol", lhs.name, fs.name));

                                    parseTable[lhs][fs.name] = rhs;
                                }
                            } else {
                                if(parseTable.contains(lhs) && parseTable[lhs].contains(s.name))
                                    return std::unexpected(std::format("production rule overlap found (non-terminal condition) lhs {} & symbol {}", lhs.name, s.name));

                                parseTable[lhs][s.name] = rhs;
                            }
                        }
                        continue;

                    }
                }

                return {};
            }

        private:
            bool SetContainsLambda(const std::set<Symbol>& set){
                for(auto& element : set){
                    if(element == Symbol::Type::LAMBDA)
                        return true;
                }

                return false;
            }

            void RemoveLambdaFromSet(std::set<Symbol>& set){
                std::erase_if(set, [](const Symbol& symbol){
                    return symbol == Symbol::Type::LAMBDA;
                });
            }
    };
}
