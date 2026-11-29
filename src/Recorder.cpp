// TODO: Imply interfaces declared in the Recorder.hpp.
#include "Recorder.hpp"
#include "Statement.hpp"
#include <iostream>

Recorder::~Recorder(){
    clear();
}
void Recorder::add(int line, Statement* stmt){
    if(statements.find(line) != statements.end()) {
        delete statements[line];
        statements[line] = stmt;
    }
    else statements.insert({line,stmt});
}

void Recorder::remove(int line){
    if(statements.find(line) != statements.end()) {
        delete statements[line];
        statements.erase(line);
    }
}

const Statement* Recorder::get(int line) const noexcept{
    auto it = statements.find(line);
    if(it == statements.end()) return nullptr;
    else return it -> second;
}

bool Recorder::hasLine(int line) const noexcept {
    auto it = statements.find(line);
    return it != statements.end();
}

void Recorder::clear() noexcept{
    for(auto item: statements) delete item.second;
    statements.clear();
}

void Recorder::printLines() const {
    for(auto item: statements){
        std::cout << item.second -> text() <<'\n';
    }
}

int Recorder::nextLine(int line) const noexcept{
    auto it = statements.upper_bound(line);
    if(it == statements.end()) return -1;
    else return it -> first;
}