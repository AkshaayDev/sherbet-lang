#ifndef PARSER_HPP
#define PARSER_HPP

#include <string>
#include <vector>
#include "parser/astnode.hpp"
#include "parser/stmt.hpp"
#include "parser/expr.hpp"

struct ParserError {
	std::string message;
	int line;
	int col;
	ParserError(std::string message, int line, int col):
		message(message), line(line), col(col) {}
};

class Parser {
private:
	std::vector<Token> tokens;
	int pos;

	inline Token& peek(int offset = 0);
	inline bool eof(int offset = 0);

	Stmt parseNextStatement();
	Expr parseExpression();

	Stmt parseEchoStatement();
public:
	std::vector<Stmt> statements;
	std::vector<ParserError> parserErrors;
	Parser(const std::vector<Token>& tokens):
		tokens(tokens), pos(0) {}
	void parse();
};

#endif
