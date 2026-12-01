#include <string>
#include <vector>
#include "parser/astnode.hpp"
#include "parser/stmt.hpp"
#include "parser/expr.hpp"
#include "parser/parser.hpp"

Token& Parser::peek(int offset) {
	return tokens[pos + offset];
}

bool Parser::eof(int offset) {
	return pos + offset >= tokens.size();
}

Stmt Parser::parseNextStatement() {
	if (peek().type == TokenType::KEYWORD) {
		if (peek().val == "echo") {
			return parseEchoStatement();
		}
	}
}

Expr Parser::parseExpression() {
	if (peek().type == TokenType::STRING) {
		LiteralExpr expr;
		expr.val = peek().val;
		pos++; // Consume the string token
		return expr;
	}
}

Stmt Parser::parseEchoStatement() {
	pos++; // Consume 'echo' keyword
	if (peek().type == TokenType::TERMINATOR || eof()) {
		parserErrors.emplace_back("Expected expression after 'echo'", peek().line, peek().col);
		return EchoStmt(Expr());
	}
	Expr expr = parseExpression();
	return EchoStmt(expr);
}

void Parser::parse() {
	while (!eof()) {
		statements.push_back(parseNextStatement());
	}
}
