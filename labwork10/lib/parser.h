#pragma once

#include <memory>
#include <stdexcept>
#include <string>
#include <variant>
#include <vector>

#include "AST.h"
#include "lexer.h"

class Parser {
   public:
    explicit Parser(const std::vector<Token>& tokens)
        : tokens(tokens), current(0) {}

    std::shared_ptr<ASTNode> parse() {
        std::vector<std::shared_ptr<ASTNode>> statements;

        while (!isAtEnd()) {
            std::cout << "[DEBUG] Peek 0: " << peek().toString() << std::endl;
            if (current + 1 < tokens.size())
                std::cout << "[DEBUG] Peek 1: "
                          << tokens[current + 1].toString() << std::endl;
            if (current + 2 < tokens.size())
                std::cout << "[DEBUG] Peek 2: "
                          << tokens[current + 2].toString() << std::endl;

            auto stmt = parseStatement();
            if (stmt) {
                std::cout << "[DEBUG] Parsed statement: " << stmt->toString()
                          << std::endl;
                statements.push_back(stmt);
            } else {
                std::cout << "[DEBUG] Skipped null statement or reached end.\n";
            }
        }

        if (!isAtEnd()) {
            std::cout
                << "[DEBUG] Остались необработанные токены после parse():\n";
            while (!isAtEnd()) {
                std::cout << "  - " << peek().toString() << "\n";
                advance();
            }
        }

        auto block = std::make_shared<BlockNode>(statements);
        std::cout << "[DEBUG] Final BlockNode: " << block->toString()
                  << std::endl;
        return block;
    }

   private:
    const std::vector<Token>& tokens;
    size_t current;

    std::shared_ptr<BlockNode> parseBlock() {
        std::vector<std::shared_ptr<ASTNode>> statements;
        while (!check(TokenType::Keyword, "end") &&
               !check(TokenType::Keyword, "else") && !isAtEnd()) {
            statements.push_back(parseStatement());
        }
        return std::make_shared<BlockNode>(statements);
    }

    std::shared_ptr<ASTNode> parseStatement() {
        while (!isAtEnd() && peek().type == TokenType::Symbol &&
               (peek().value == ";" || peek().value == ",")) {
            advance();
        }

        if (isAtEnd()) {
            std::cout << "[DEBUG] End of input reached in parseStatement()\n";
            return nullptr;
        }

        if (match(TokenType::Keyword, "break")) {
            std::cout << "[DEBUG] Parsing break statement\n";
            match(TokenType::Symbol, ";");
            return std::make_shared<BreakStatement>();
        }

        if (match(TokenType::Keyword, "continue")) {
            std::cout << "[DEBUG] Parsing continue statement\n";
            match(TokenType::Symbol, ";");
            return std::make_shared<ContinueStatement>();
        }

        if (match(TokenType::Keyword, "for")) {
            std::cout << "[DEBUG] --- Начало FOR ---\n";
            auto varName = consume(TokenType::Identifier).value;
            consume(TokenType::Keyword, "in");
            consume(TokenType::Identifier, "range");
            consume(TokenType::Symbol, "(");

            auto start = parseExpression();
            consume(TokenType::Symbol, ",");
            auto end = parseExpression();
            consume(TokenType::Symbol, ",");
            auto step = parseExpression();
            consume(TokenType::Symbol, ")");

            auto body = parseBlock();
            consume(TokenType::Keyword, "end");
            consume(TokenType::Keyword, "for");

            std::cout << "[DEBUG] --- Конец FOR ---\n";
            return std::make_shared<ForLoop>(varName, start, end, step, body);
        }

        if (peek().type == TokenType::Nil) {
            advance();
            return std::make_shared<NilLiteral>();
        }

        if (match(TokenType::Keyword, "while")) {
            std::cout << "[DEBUG] --- Начало While ---\n";

            auto condition = parseExpression();
            std::cout << "[DEBUG] Условие While: " << condition->toString()
                      << "\n";

            auto body = parseBlock();
            std::cout << "[DEBUG] Тело While содержит "
                      << body->statements.size() << " инструкций\n";

            if (!match(TokenType::Keyword, "end")) {
                throw std::runtime_error("Expected 'end' after while block");
            }
            if (!match(TokenType::Keyword, "while")) {
                throw std::runtime_error("Expected 'while' after 'end'");
            }

            std::cout << "[DEBUG] --- Конец While ---\n";
            return std::make_shared<WhileLoop>(condition, body);
        }

        if (match(TokenType::Keyword, "if")) {
            std::cout << "[DEBUG] --- Начало IF ---\n";

            auto condition = parseExpression();
            std::cout << "[DEBUG] Условие IF: " << condition->toString()
                      << "\n";

            if (!match(TokenType::Keyword, "then")) {
                throw std::runtime_error("Expected then");
            }

            auto thenBlock = parseBlock();
            std::cout << "[DEBUG] THEN блок содержит "
                      << thenBlock->statements.size() << " инструкций\n";

            std::shared_ptr<ASTNode> elseBlock = nullptr;

            if (match(TokenType::Keyword, "else")) {
                if (check(TokenType::Keyword, "if")) {
                    std::cout << "[DEBUG] ELSE IF вложенный\n";
                    elseBlock = parseStatement();
                    return std::make_shared<IfStatement>(condition, thenBlock,
                                                         elseBlock);
                } else {
                    std::cout << "[DEBUG] ELSE обычный блок\n";
                    elseBlock = parseBlock();
                    std::cout << "[DEBUG] ELSE блок содержит "
                              << std::dynamic_pointer_cast<BlockNode>(elseBlock)
                                     ->statements.size()
                              << " инструкций\n";
                }
            }

            std::cout << "[DEBUG] --- Конец IF ---\n";
            consume(TokenType::Keyword, "end");
            consume(TokenType::Keyword, "if");

            return std::make_shared<IfStatement>(condition, thenBlock,
                                                 elseBlock);
        }

        if (check(TokenType::Identifier) &&
            checkNext(TokenType::Operator, "=") &&
            checkLookahead(2, TokenType::Keyword, "function")) {
            std::string funcName = peek().value;
            std::cout << "[DEBUG] Parsing function declaration: " << funcName
                      << "\n";

            advance();
            consume(TokenType::Operator, "=");
            consume(TokenType::Keyword, "function");

            return parseFunctionDeclarationWithGivenName(funcName);
        }

        if (check(TokenType::Keyword, "function")) {
            std::cout << "[DEBUG] Parsing anonymous function declaration\n";
            advance();
            return parseFunctionDeclaration();
        }

        if (match(TokenType::Keyword, "return")) {
            std::cout << "[DEBUG] Parsing return statement\n";
            auto expr = parseExpression();
            match(TokenType::Symbol, ";");
            return std::make_shared<ReturnStatement>(expr);
        }

        if (check(TokenType::Identifier) && checkNext(TokenType::Operator) &&
            (tokens[current + 1].value == "=" ||
             tokens[current + 1].value == "+=" ||
             tokens[current + 1].value == "-=" ||
             tokens[current + 1].value == "*=" ||
             tokens[current + 1].value == "/=" ||
             tokens[current + 1].value == "%=" ||
             tokens[current + 1].value == "^=")) {
            std::cout << "[DEBUG] Parsing assignment\n";
            return parseAssignment();
        }

        std::cout << "[DEBUG] Parsing expression\n";
        auto expr = parseExpression();
        match(TokenType::Symbol, ";");
        return expr;
    }

    bool checkLookahead(int offset, TokenType type,
                        const std::string& value = "") const {
        if (current + offset >= tokens.size()) return false;
        const Token& t = tokens[current + offset];
        if (t.type != type) return false;
        if (!value.empty() && t.value != value) return false;
        return true;
    }

    std::shared_ptr<ASTNode> parseArrayLiteral() {
        consume(TokenType::Symbol, "[");
        std::vector<std::shared_ptr<ASTNode>> elements;

        while (!check(TokenType::Symbol, "]") && !isAtEnd()) {
            elements.push_back(parseExpression());

            if (match(TokenType::Symbol, ",")) {
                continue;
            } else if (!check(TokenType::Symbol, "]")) {
                throw std::runtime_error(
                    "Expected ',' or ']' in array literal");
            }
        }

        consume(TokenType::Symbol, "]");
        return std::make_shared<ArrayLiteral>(elements);
    }

    std::shared_ptr<FunctionDeclaration> parseFunctionDeclarationWithGivenName(
        const std::string& name) {
        consume(TokenType::Symbol, "(");

        std::vector<std::string> parameters;
        if (!check(TokenType::Symbol, ")")) {
            do {
                auto paramToken = consume(TokenType::Identifier);
                parameters.push_back(paramToken.value);
            } while (match(TokenType::Symbol, ","));
        }
        consume(TokenType::Symbol, ")");

        std::vector<std::shared_ptr<ASTNode>> bodyStatements;

        while (!check(TokenType::Keyword, "end") && !isAtEnd()) {
            auto stmt = parseStatement();
            if (stmt) {
                bodyStatements.push_back(stmt);
                std::cout << "[DEBUG] Added statement to function body: "
                          << stmt->toString() << std::endl;
            }
        }

        consume(TokenType::Keyword, "end");
        consume(TokenType::Keyword, "function");

        std::cout << "[DEBUG] Created function '" << name << "' with "
                  << bodyStatements.size() << " statements" << std::endl;

        return std::make_shared<FunctionDeclaration>(
            name, parameters,
            std::make_shared<BlockNode>(std::move(bodyStatements)));
    }

    std::shared_ptr<FunctionDeclaration> parseFunctionDeclarationWithoutName() {
        std::cout << "[DEBUG] Starting parseFunctionDeclarationWithoutName()\n";

        if (!check(TokenType::Symbol, "(")) {
            std::cout << "[ERROR] Expected '(' but found: " << peek().value
                      << "\n";
            throw std::runtime_error("Expected '('");
        }

        consume(TokenType::Symbol, "(");
        std::cout << "[DEBUG] Consumed '('\n";

        std::vector<std::string> parameters;

        if (!check(TokenType::Symbol, ")")) {
            do {
                auto paramToken = consume(TokenType::Identifier);
                parameters.push_back(paramToken.value);
                std::cout << "[DEBUG] Parsed parameter: " << paramToken.value
                          << "\n";
            } while (match(TokenType::Symbol, ","));
        }

        consume(TokenType::Symbol, ")");
        std::cout << "[DEBUG] Consumed ')'\n";

        std::vector<std::shared_ptr<ASTNode>> bodyStatements;
        while (!check(TokenType::Keyword, "end") && !isAtEnd()) {
            bodyStatements.push_back(parseStatement());
            std::cout << "[DEBUG] Parsing statement inside function body\n";
        }

        consume(TokenType::Keyword, "end");
        std::cout << "[DEBUG] Consumed 'end'\n";

        match(TokenType::Keyword, "function");
        std::cout << "[DEBUG] Consumed 'function'\n";

        std::cout << "[DEBUG] Returning FunctionDeclaration\n";
        return std::make_shared<FunctionDeclaration>(
            "", parameters,
            std::make_shared<BlockNode>(std::move(bodyStatements)));
    }

    bool checkNextNext(TokenType type, const std::string& value = "") {
        return current + 2 < tokens.size() &&
               tokens[current + 2].type == type &&
               (value.empty() || tokens[current + 2].value == value);
    }

    std::shared_ptr<ASTNode> parseFunctionDeclaration() {
        auto nameToken = consume(TokenType::Identifier);
        std::string name = nameToken.value;

        consume(TokenType::Symbol, "(");
        std::vector<std::string> parameters;
        if (!check(TokenType::Symbol, ")")) {
            do {
                auto paramToken = consume(TokenType::Identifier);
                parameters.push_back(paramToken.value);
            } while (match(TokenType::Symbol, ","));
        }
        consume(TokenType::Symbol, ")");

        std::vector<std::shared_ptr<ASTNode>> bodyStatements;
        while (!check(TokenType::Keyword, "end") && !isAtEnd()) {
            bodyStatements.push_back(parseStatement());
        }

        consume(TokenType::Keyword, "end");
        match(TokenType::Keyword, "function");

        return std::make_shared<FunctionDeclaration>(
            name, parameters,
            std::make_shared<BlockNode>(std::move(bodyStatements)));
    }

    std::shared_ptr<ASTNode> parseAssignment() {
        std::string name = advance().value;
        std::string op = consume(TokenType::Operator).value;
        auto expr = parseExpression();
        match(TokenType::Symbol, ";");

        if (op == "=") {
            return std::make_shared<Assignment>(name, expr);
        } else if (op == "+=" || op == "-=" || op == "*=" || op == "/=" ||
                   op == "^=" || op == "%=") {
            std::string binOp = op.substr(0, op.size() - 1);
            auto left = std::make_shared<Identifier>(name);
            auto binExpr =
                std::make_shared<BinaryExpression>(left, binOp, expr);
            return std::make_shared<Assignment>(name, binExpr);
        } else {
            throw std::runtime_error("Unsupported assignment operator: " + op);
        }
    }

    int getPrecedence(const std::string& op) {
        if (op == "^") return 15;
        if (op == "*" || op == "/" || op == "%") return 10;
        if (op == "+" || op == "-") return 5;
        if (op == "==" || op == "!=" || op == ">" || op == "<" || op == ">=" ||
            op == "<=")
            return 1;
        if (op == "and") return -5;  
        if (op == "or") return -10;  
        return 0;
    }

    std::shared_ptr<ASTNode> parseExpression(int precedence = 0) {
        auto left = parsePrimary();

        while (!isAtEnd()) {
            if ((peek().type == TokenType::Operator) ||
                (peek().type == TokenType::Keyword &&
                 (peek().value == "and" || peek().value == "or"))) {
                std::string op = peek().value;
                int opPrecedence = getPrecedence(op);

                if (opPrecedence >= precedence) {
                    advance(); 

                    int nextPrecedence =
                        (op == "^") ? opPrecedence : opPrecedence + 1;

                    auto right = parseExpression(nextPrecedence);
                    left = std::make_shared<BinaryExpression>(left, op, right);
                } else {
                    break;
                }
            } else {
                break;
            }
        }

        return left;
    }

    std::shared_ptr<ASTNode> parsePrimary() {
        std::shared_ptr<ASTNode> expr;

        if (match(TokenType::Keyword, "function")) {
            return parseAnonymousFunction();
        } else if (match(TokenType::Keyword, "not")) {
            auto operand = parsePrimary();
            return std::make_shared<UnaryExpression>("not", operand);
        } else if (match(TokenType::Number)) {
            return std::make_shared<NumberLiteral>(previous().value);
        } else if (match(TokenType::String)) {
            return std::make_shared<StringLiteral>(previous().value);
        } else if (match(TokenType::Identifier)) {
            expr = std::make_shared<Identifier>(previous().value);
        } else if (match(TokenType::Symbol, "(")) {
            expr = parseExpression();
            consume(TokenType::Symbol, ")");
        } else if (match(TokenType::Boolean)) {
            bool value = (previous().value == "true");
            return std::make_shared<BooleanLiteral>(value);
        } else if (match(TokenType::Nil, "nil")) {
            return std::make_shared<NilLiteral>();
        } else if (check(TokenType::Symbol, "[")) {
            return parseArrayLiteral();
        } else {
            throw std::runtime_error("Unexpected token in expression: " +
                                     peek().value);
        }

        while (true) {
            if (match(TokenType::Symbol, "[")) {
                if (match(TokenType::Symbol, ":")) {
                    std::shared_ptr<ASTNode> end = nullptr;
                    if (!check(TokenType::Symbol, "]")) {
                        end = parseExpression();
                    }
                    consume(TokenType::Symbol, "]");
                    expr = std::make_shared<SliceAccess>(expr, nullptr, end);
                } else {
                    auto start = parseExpression();

                    if (match(TokenType::Symbol, ":")) {
                        std::shared_ptr<ASTNode> end = nullptr;
                        if (!check(TokenType::Symbol, "]")) {
                            end = parseExpression();
                        }
                        consume(TokenType::Symbol, "]");
                        expr = std::make_shared<SliceAccess>(expr, start, end);
                    } else {
                        consume(TokenType::Symbol, "]");
                        expr = std::make_shared<IndexAccess>(expr, start);
                    }
                }
            } else if (match(TokenType::Symbol, "(")) {
                std::vector<std::shared_ptr<ASTNode>> args;
                if (!check(TokenType::Symbol, ")")) {
                    do {
                        args.push_back(parseExpression(0));
                    } while (match(TokenType::Symbol, ","));
                }
                consume(TokenType::Symbol, ")");
                expr = std::make_shared<FunctionCall>(expr, args);
            } else {
                break;
            }
        }

        return expr;
    }

    std::shared_ptr<ASTNode> parseFunctionCall(const std::string& name) {
        consume(TokenType::Symbol, "(");
        std::vector<std::shared_ptr<ASTNode>> args;

        if (!check(TokenType::Symbol, ")")) {
            args.push_back(parseExpression());
            while (match(TokenType::Symbol, ",")) {
                args.push_back(parseExpression());
            }
        }

        consume(TokenType::Symbol, ")");

        return std::make_shared<FunctionCall>(
            std::make_shared<Identifier>(name), args);
    }

    std::shared_ptr<ASTNode> parseAnonymousFunction() {
        consume(TokenType::Symbol, "(");
        std::vector<std::string> parameters;

        while (peek().type == TokenType::Identifier) {
            parameters.push_back(advance().value);
            if (check(TokenType::Symbol, ",")) {
                advance();
            }
        }

        consume(TokenType::Symbol, ")");

        consume(TokenType::Keyword, "return");
        auto expr = parseExpression();
        auto returnStmt = std::make_shared<ReturnStatement>(expr);

        consume(TokenType::Keyword, "end");
        consume(TokenType::Keyword, "function");

        std::vector<std::shared_ptr<ASTNode>> bodyStmts = {returnStmt};
        return std::make_shared<AnonymousFunction>(parameters, bodyStmts);
    }

    const Token& peek() const { return tokens[current]; }

    const Token& previous() const { return tokens[current - 1]; }

    const Token& advance() {
        if (!isAtEnd()) ++current;
        return tokens[current - 1];
    }

    bool match(TokenType type, const std::string& value = "") {
        if (check(type, value)) {
            advance();
            return true;
        }
        return false;
    }

    bool check(TokenType type, const std::string& value = "") const {
        if (isAtEnd()) return false;
        const Token& t = peek();
        if (t.type != type) return false;
        if (!value.empty() && t.value != value) return false;
        return true;
    }

    bool checkNext(TokenType type, const std::string& value = "") const {
        if (current + 1 >= tokens.size()) return false;
        const Token& t = tokens[current + 1];
        if (t.type != type) return false;
        if (!value.empty() && t.value != value) return false;
        return true;
    }

    Token consume(TokenType type, const std::string& value = "") {
        if (value == "end function") {
            if (!check(TokenType::Keyword, "end")) {
                throw std::runtime_error("Expected 'end'");
            }
            advance();

            if (!check(TokenType::Keyword, "function")) {
                throw std::runtime_error("Expected 'function' after 'end'");
            }
            advance();

            return tokens[current - 2];
        }

        if (!check(type, value)) {
            throw std::runtime_error("Expected " + value);
        }
        return advance();
    }

    bool isAtEnd() const {
        return current >= tokens.size() || peek().type == TokenType::EndOfFile;
    }
};
