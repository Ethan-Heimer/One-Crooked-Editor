#include "grammar.hpp"
#include "parser.hpp"
#include <string>
#include <vector>

using namespace CrookedEditor::Parsing;

int main(){
    Grammar grammar{};

    Symbol Lambda{"", Symbol::Type::LAMBDA};
   
    Symbol S{"S", Symbol::Type::NON_TERMINAL};
    Symbol Animal{"A", Symbol::Type::NON_TERMINAL};
    Symbol Emotion{"E", Symbol::Type::NON_TERMINAL};

    Symbol Dog{"Dog", Symbol::Type::TERMINAL};
    Symbol Cat{"Cat", Symbol::Type::TERMINAL};
    Symbol Bunny{"Bunny", Symbol::Type::TERMINAL};

    Symbol is{"is", Symbol::Type::TERMINAL};

    Symbol Happy{"happy", Symbol::Type::TERMINAL};
    Symbol Sad{"sad", Symbol::Type::TERMINAL};
    Symbol Angry{"angry", Symbol::Type::TERMINAL};

    grammar[S] = {{Animal, is, Emotion}};
    grammar[Animal] = {{Dog}, {Cat}, {Bunny}};
    grammar[Emotion] = {{Happy}, {Sad}, {Angry}};

    grammar.startSymbol = S;
    auto res = grammar.FillParseTable();

    if(!res.has_value()){
        std::cout << res.error() << std::endl;
        return 0;
    }

    Parser parser{grammar};

    std::vector<std::string> tokens{"Dog", "is", "happy"};

    bool result = parser.Parse(tokens);
    std::cout << result << std::endl;
}
