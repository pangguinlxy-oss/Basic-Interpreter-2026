#pragma once

#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
using Scope = std::unordered_map<std::string, int>;

class VarState {
 public:
  void setValue(const std::string& name, int value);
  int getValue(const std::string& name) const;
  void clear();
  void enterScope();
  void exitScope();
  VarState();
 private:
  std::vector<Scope> scopes_;
};
