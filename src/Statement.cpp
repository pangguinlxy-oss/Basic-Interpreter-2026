#include "Statement.hpp"

#include <iostream>
#include <limits>
#include <sstream>
#include <utility>

#include "Expression.hpp"
#include "Program.hpp"
#include "VarState.hpp"
#include "utils/Error.hpp"

Statement::Statement(std::string source) : source_(std::move(source)) {}

const std::string& Statement::text() const noexcept { return source_; }

// TODO: Imply interfaces declared in the Statement.hpp.
//LetStatement:
LetStatement::LetStatement(std::string source,std::string name, std::unique_ptr<Expression> expression):Statement(source), varName(name), expr(std::move(expression)) {}
LetStatement::~LetStatement() = default;
void LetStatement::execute(VarState& state, Program& program) const{
    state.setValue(varName,expr -> evaluate(state));
}

//PrintStatement:
PrintStatement::PrintStatement(std::string source, std::unique_ptr<Expression> expression): Statement(source),expr(std::move(expression)) {}
PrintStatement::~PrintStatement() = default;
void PrintStatement::execute(VarState& state, Program& program) const {
    std::cout << (expr -> evaluate(state)) << '\n';
}

//InputStatement:
InputStatement::InputStatement(std::string source,std::string name):Statement(source), varName(name){}
bool InputStatement::checkInput(const std::string& line,int& res) const{
    try{
        std::size_t pos;
        int value = std::stoi(line,&pos);
        if(pos != line.size()){
            return false;
        }
        res = value;
        return true;
    }catch(const std::invalid_argument&){
        return false;
    }catch(const std::out_of_range&){
        return false;
    }
}
void InputStatement::execute(VarState& state, Program& program) const {
    while(true){
        std::cout << " ? " ;
        std::string line;
        if(std::getline(std::cin,line)){
            int value;
            if(checkInput(line,value)){
                state.setValue(varName,value);
                return;
            }
            else std::cout << "INVALID NUMBER\n";
        }
    }
}

//GotoStatement:
GotoStatement::GotoStatement(std::string source,int line): Statement(source),targetLine(line){}
void GotoStatement::execute(VarState& state, Program& program) const { program.changePC(targetLine);}

//IfStatement:
IfStatement::IfStatement(std::string source,std::unique_ptr<Expression> left,char op,std::unique_ptr<Expression> right,int targetLine):
    Statement(source),l_expr(std::move(left)),op(op),r_expr(std::move(right)),targetLine((targetLine)) {}
IfStatement::~IfStatement() = default;
void IfStatement::execute(VarState& state, Program& program) const{
    bool res;
    switch(op) {
        case '=' :
        res = (l_expr->evaluate(state) == r_expr -> evaluate(state));
        break;
        case '<' :
        res = (l_expr->evaluate(state) < r_expr -> evaluate(state));
        break;
        case '>' :
        res = (l_expr->evaluate(state) > r_expr -> evaluate(state));
        break;
    }
    if(res) program.changePC(targetLine);
}

//RemStatement:
void RemStatement::execute(VarState& state, Program& program) const {}

//EndStatemenr:
void EndStatement::execute(VarState& state, Program& program) const {
    program.programEnd();
}

//IndentStatement:
void IndentStatement::execute(VarState& state, Program& program) const {
    state.enterScope();
}

//DedentStatement:
void DedentStatement::execute(VarState& state, Program& program) const {
    state.exitScope();
}