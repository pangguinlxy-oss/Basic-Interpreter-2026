// TODO: Imply interfaces declared in the Program.hpp.
#include "Program.hpp"
#include "utils/Error.hpp"
Program::Program(): programCounter_(-1),programEnd_(false),jump(false) {}

void Program::addStmt(int line,std::unique_ptr<Statement> stmt){
    recorder_.add(line,std::move(stmt));
}

void Program::removeStmt(int line){
    recorder_.remove(line);
}

void Program::run(){
    int line = recorder_.nextLine(0);
    while(line != -1){
        programCounter_ = line;
        execute(recorder_.get(line));
        if(programEnd_) {
            resetAfterRun();
            return;
        }
        if(jump) {
            line = programCounter_;
            jump = false;
        }
        else line = recorder_.nextLine(line);
    }
    resetAfterRun();
}

void Program::list() const{
    recorder_.printLines();
}

void Program::clear(){
    recorder_.clear();
    vars_.clear();
}

void Program::execute(const Statement* stmt){
    stmt -> execute(vars_,*this);
}

int Program::getPC() const noexcept{
    return programCounter_;
}

void Program::changePC(int line){
    if(recorder_.hasLine(line)) {
        jump = true;
        programCounter_ = line;
    }
    else throw BasicError("LINE NUMBER ERROR");
}

void Program::programEnd() {
    programEnd_ = true;
}

void Program::resetAfterRun() noexcept{
    programCounter_ = -1;
    programEnd_ = false;
    jump = false;                        
}
