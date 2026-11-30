#include <iostream>
#include <memory>
#include <optional>
#include <string>

#include "Lexer.hpp"
#include "Parser.hpp"
#include "Program.hpp"
#include "Token.hpp"
#include "utils/Error.hpp"

int main() {
  Lexer lexer;
  Parser parser;
  Program program;

  std::string line;
  while (std::getline(std::cin, line)) {
    if (line.empty()) {
      continue;
    }
    try {
      // TODO: The main function.
      TokenStream tokens = lexer.tokenize(line);
      if(tokens.empty()) continue;
      const Token* first = tokens.peek();
      if(first -> type != TokenType::NUMBER) {
        if(first -> text == "RUN") {
          if(tokens.size() != 1) throw BasicError("SYNTAX ERROR");
          program.run();
          continue;
        }
        else if(first -> text == "CLEAR") {
          if(tokens.size() != 1) throw BasicError("SYNTAX ERROR");
          program.clear();
          continue;
        }
        else if(first -> text == "LIST"){
          if(tokens.size() != 1) throw BasicError("SYNTAX ERROR");
          program.list();
          continue;
        }
        else if(first -> text == "QUIT") {
          if(tokens.size() != 1) throw BasicError("SYNTAX ERROR");
          return 0;
        }
      }
      ParsedLine parsed = parser.parseLine(tokens,line);
      std::optional<int> line_number = parsed.getLine();
      if(line_number){
        if(parsed.getStatement() == nullptr) program.removeStmt(static_cast<int> (*line_number));
        else {
          program.addStmt(*line_number,parsed.fetchStatement());
        }
      }
      else{
        if(first -> text == "LET" || first -> text == "INPUT" || first -> text == "PRINT" || first -> text == "INDENT" || first -> text == "DEDENT") program.execute(parsed.getStatement());
        else throw BasicError("SYNTAX ERROR");
      }
    } catch (const BasicError& e) {
      std::cout << e.message() << "\n";
    }
  }
  return 0;
}