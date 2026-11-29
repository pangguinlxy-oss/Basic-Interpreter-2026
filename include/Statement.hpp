#pragma once

#include <memory>
#include <string>

#include "Expression.hpp"

class Program;
class VarState;

class Statement {
 public:
  explicit Statement(std::string source);
  virtual ~Statement() = default;

  virtual void execute(VarState& state, Program& program) const = 0;

  const std::string& text() const noexcept;

 private:
  std::string source_;
};

// TODO: Other statement types derived from Statement, e.g., GOTOStatement,
// LetStatement, etc.
class LetStatement: public Statement {
  public:
  explicit LetStatement(std::string source,std::string name, Expression* expression);
  ~LetStatement();
  void execute(VarState& state, Program& program) const override;
  private:
  std::string varName;
  Expression* expr;
};

class PrintStatement: public Statement {
  public:
  explicit PrintStatement(std::string source, Expression* expression);
  ~PrintStatement();
  void execute(VarState& state, Program& program) const override;
  private:
  Expression* expr;
};

class InputStatement: public Statement {
  public:
  explicit InputStatement(std::string source,std::string name);
  ~InputStatement() = default;
  void execute(VarState& state, Program& program) const override;
  private:
  std::string varName;
  bool checkInput(const std::string& line,int& res) const;
};

class GotoStatement: public Statement {
  public:
  explicit GotoStatement(std::string source,int line);
  ~GotoStatement() = default;
  void execute(VarState& state, Program& program) const override;
  private:
  int targetLine;
};

class IfStatement: public Statement {
  public:
  explicit IfStatement(std::string source,Expression*,char op,Expression*,int targetLine);
  ~IfStatement();
  void execute(VarState& state, Program& program) const override;
  private:
  Expression* l_expr;
  Expression* r_expr;
  char op;
  int targetLine;
};

class RemStatement: public Statement{
  public:
  explicit RemStatement(std::string source): Statement(source){}
  ~RemStatement() = default;
  void execute(VarState& state, Program& program) const override;
};

class EndStatement: public Statement{
  public:
  explicit EndStatement(std::string source): Statement(source){}
  ~EndStatement() = default;
  void execute(VarState& state, Program& program) const override;
};