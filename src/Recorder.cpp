// TODO: Imply interfaces declared in the Recorder.hpp.
#include "Recorder.hpp"
#include "Statement.hpp"
#include <iostream>

Recorder::~Recorder(){
    clear();
}
void Recorder::add(int line, std::unique_ptr<Statement> stmt){
    if(statements.find(line) != statements.end()) {
        statements[line] = std::move(stmt);
    }
    else statements.insert({line,std::move(stmt)});
}

void Recorder::remove(int line){
    if(statements.find(line) != statements.end()) {
        statements.erase(line);
    }
}

const Statement* Recorder::get(int line) const noexcept{
    auto it = statements.find(line);
    if(it == statements.end()) return nullptr;
    else return (it -> second).get();
}

bool Recorder::hasLine(int line) const noexcept {
    auto it = statements.find(line);
    return it != statements.end();
}

void Recorder::clear() noexcept{
    statements.clear();
}

void Recorder::printLines() const {
    for(auto it = statements.begin(); it != statements.end(); ++it){
        std::cout << (it -> second).get() -> text() << '\n';
    }
}

int Recorder::nextLine(int line) const noexcept{
    auto it = statements.upper_bound(line);
    if(it == statements.end()) return -1;
    else return it -> first;
}