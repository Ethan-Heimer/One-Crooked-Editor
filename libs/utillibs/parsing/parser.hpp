#pragma once

#include "grammar.hpp"
#include <iostream>
#include <stack>
#include <vector>

namespace CrookedEditor::Parsing{
    class Parser{
        public:
            Parser(Grammar& grammar) : grammar(grammar){}

            bool Parse(std::vector<std::string>& tokens){
                tokens.push_back("$");
                size_t cursor = 0;
                std::stack<Symbol> stack;
                stack.push(grammar.inputEnd);
                stack.push(grammar.startSymbol);

                while(!stack.empty()){
                    Symbol top = stack.top();
                    stack.pop();

                    if(tokens[cursor] == "$" && top == grammar.inputEnd)
                        return true;

                    else if(top.type == Symbol::Type::TERMINAL){
                        if(tokens[cursor] == top.name){
                            cursor++;
                            continue;
                        }
                        else{
                            std::cout << "terminals do not match| top: " << top.name << " sym: " << tokens[cursor] << std::endl;
                            return false;
                        }
                    }
                    else{
                        if(!grammar.parseTable.contains(top) || !grammar.parseTable[top].contains(tokens[cursor])){
                            std::cout << "rule not found: top: " << top.name << "sym: " << tokens[cursor] << std::endl;
                            return false;
                        }

                        Grammar::ProductionRule& rule = grammar.parseTable[top][tokens[cursor]];
                        for(int i = rule.size()-1; i >= 0; i--){
                            if(rule[i].type == Symbol::Type::LAMBDA)
                                continue;

                            stack.push(rule[i]);
                        }
                    }
                }

                return false;
            }
        private: 
            Grammar& grammar;
    };
}
