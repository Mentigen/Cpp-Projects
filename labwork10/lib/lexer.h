#pragma once
#include <string>
#include <vector>
#include <cctype>
#include <stdexcept>
#include <sstream>
#include <unordered_map>
#include <memory>
#include <unordered_set>
#include <iostream>
#include <functional> 

enum class TokenType {
    Number,
    String,
    Identifier,
    Keyword,
    Operator,
    Symbol,
    EndOfFile,
    Boolean,
    Nil,
};

struct Position {
    int line = 1;
    int column = 1;
    Position(int line, int column) : line(line), column(column) {}
};

struct Token {
    TokenType type;
    std::string value;
    Position position;
    std::string toString() const {
        return "Token(" + std::to_string(static_cast<int>(type)) + ", \"" + value + "\")";
    }
};
std::ostream& operator<<(std::ostream& os, const Token& token);


class Lexer {
public:
    Lexer(const std::string& input) : input_(input), pos_(0), current_(' ') {}
    Lexer() = default;

std::vector<Token> tokenize() {
    std::vector<Token> tokens;
    advance(); 

    while (!isAtEnd()) {
        skipWhitespaceAndComments();
        if (isAtEnd()) break;

        Position start = currentPosition(); 
        std::cout << "[DEBUG] Current char: '" << current_ << "' at position: " << start.line << ":" << start.column << std::endl;

        if ((current_ == '+' || current_ == '-') &&
            (std::isdigit(peek()) || (peek() == '.' && pos_ < input_.size() && std::isdigit(input_[pos_])))) {
            std::string value = readNumber();
            tokens.push_back(Token{TokenType::Number, value, start});
            std::cout << "[DEBUG] Number token: " << value << std::endl;
        }

        else if (std::isdigit(current_) || (current_ == '.' && std::isdigit(peek()))) {
            std::string value = readNumber();
            tokens.push_back(Token{TokenType::Number, value, start});
            std::cout << "[DEBUG] Number token: " << value << std::endl;
        }
        else if (std::isalpha(current_)) {
            std::string word = extractWhile([](char c) { 
                return std::isalnum(c) || c == '_'; 
            });

            if (word == "true" || word == "false") {
                tokens.emplace_back(TokenType::Boolean, word, start);
                std::cout << "[DEBUG] Boolean: " << word << "\n";
            }
            else if (word == "nil") {
                tokens.emplace_back(TokenType::Nil, word, start);
                std::cout << "[DEBUG] Nil: " << word << "\n";
            }
            else if (word == "and" || word == "or" || word == "not") {
                tokens.emplace_back(TokenType::Keyword, word, start);
                std::cout << "[DEBUG] Logical operator: " << word << "\n";
            }
            else if (keywords_.count(word)) {
                tokens.emplace_back(TokenType::Keyword, word, start);
                std::cout << "[DEBUG] Keyword: " << word << "\n";
            }
            else {
                tokens.emplace_back(TokenType::Identifier, word, start);
                std::cout << "[DEBUG] Identifier: " << word << "\n";
            }
            continue;
        }

        else if (std::isalpha(current_) || current_ == '_') {
            std::string word = readIdentifier();
            TokenType type = keywords_.count(word) ? TokenType::Keyword : TokenType::Identifier;
            tokens.push_back(Token{type, word, start});
            std::cout << "[DEBUG] Identifier/Keyword token: " << word << std::endl;
        }

        else if (current_ == '"') {
            std::string str = readString();
            tokens.push_back(Token{TokenType::String, str, start});
            std::cout << "[DEBUG] String token: " << str << std::endl;
        }

        else if (isOperatorStart(current_)) {
            std::string op = readOperator();
            tokens.push_back(Token{TokenType::Operator, op, start});
            std::cout << "[DEBUG] Operator token: " << op << std::endl;
        }

        else if (current_ == '=') {
            std::string op(1, current_);
            tokens.push_back(Token{TokenType::Operator, op, start});
            advance();
            std::cout << "[DEBUG] Operator token: " << op << std::endl;
        }

        else if (current_ == ';' || current_ == ',' || current_ == '(' || current_ == ')' || 
                current_ == '[' || current_ == ']') {
            std::string sym(1, current_);
            tokens.push_back(Token{TokenType::Symbol, sym, start});
            advance();
            std::cout << "[DEBUG] Symbol token: " << sym << std::endl;
        }

        else {
            throw std::runtime_error("Invalid character: " + std::string(1, current_));
        }
    }

    tokens.push_back(Token{TokenType::EndOfFile, "", currentPosition()});
    return tokens;
}

std::string extractWhile(std::function<bool(char)> predicate) {
    std::string result;
    while (!isAtEnd() && predicate(current_)) {
        result += current_;
        advance();
    }
    return result;
}

bool isOperatorStart(char c) const {
    return c == '=' || c == '<' || c == '>' || c == '!' || c == '+' 
           || c == '-' || c == '*' || c == '/' || c == '&' || c == '|'
           || c == '^' || c == '%' || c == ':';

}

std::string readOperator() {
    std::string op(1, current_);
    advance();

    if ((op == "=" && current_ == '=') || (op == "<" && current_ == '=') ||
        (op == ">" && current_ == '=') || (op == "!" && current_ == '=') ||
        (op == "&" && current_ == '&') || (op == "|" && current_ == '|') ||
        ((op == "+" || op == "-" || op == "*" || op == "/" || op == "%" || op == "^") && current_ == '=')) {
        op += current_;
        advance();
    }

    return op;
}


private:
    const std::string input_;
    size_t pos_;
    char current_;
    int line_ = 1;
    int column_ = 0;

    const std::unordered_map<std::string, bool> keywords_ = {
        {"if", true}, {"else", true}, {"then", true}, {"end", true},
        {"function", true}, {"while", true}, {"for", true}, {"in", true},
        {"return", true}, {"and", true}, {"or", true}, {"not", true},
        {"true", true}, {"false", true}, {"nil", true}, {"break", true}, {"continue", true}
    };

    char peek() const {
        return (pos_ < input_.size()) ? input_[pos_] : '\0';
    }

    char peekNext() const {
        return (pos_ + 1 < input_.size()) ? input_[pos_ + 1] : '\0';
    }



void advance() {
    if (pos_ < input_.size()) {
        current_ = input_[pos_++];  
    } else {
        current_ = '\0'; 
    }

    if (current_ == '\n') {
        line_++;         
        column_ = 1;    
    } else {
        column_++;       
    }
}
void skipWhitespaceAndComments() {
    while (true) {
        while (std::isspace(current_)) {
            advance();
        }

        if (current_ == '/' && peek() == '/') {
            advance(); 
            advance();
            while (current_ != '\n' && !isAtEnd()) {
                advance();
            }
        }

        else if (current_ == '/' && peek() == '*') {
            advance(); 
            advance(); 
            while (!isAtEnd()) {
                if (current_ == '*' && peek() == '/') {
                    advance(); 
                    advance(); 
                    break;
                }
                advance();
            }
        }
        else {
            break; 
        }
    }
}


std::string readNumber() {
    std::stringstream ss;

    if (current_ == '+' || current_ == '-') {
        ss << current_;
        advance();
    }

    bool dotSeen = false;
    bool eSeen = false;

    while (std::isdigit(current_) || current_ == '.' || current_ == 'e' || current_ == 'E') {
        if (current_ == '.') {
            if (dotSeen) {
                throw std::runtime_error("Invalid number format: multiple dots");
            }
            if (eSeen) {
                throw std::runtime_error("Invalid number format: dot after exponent");
            }
            dotSeen = true;
            ss << current_;
            advance();
        }
        else if ((current_ == 'e' || current_ == 'E') && !eSeen) {
            eSeen = true;
            ss << current_;
            advance();

            if (current_ == '+' || current_ == '-') {
                ss << current_;
                advance();
            }

            if (!std::isdigit(current_)) {
                throw std::runtime_error("Invalid exponent format");
            }

            while (std::isdigit(current_)) {
                ss << current_;
                advance();
            }

            break;
        }
        else if (std::isdigit(current_)) {
            ss << current_;
            advance();
        }
        else {
            break;
        }
    }

    std::string result = ss.str();
    if (result.empty()) {
        throw std::runtime_error("Failed to read a valid number");
    }
    return result;
}


    std::string readIdentifier() {
        std::string result;
        while (std::isalnum(current_) || current_ == '_') {
            result += current_;
            advance();
        }
        return result;
    }

std::string readString() {
    std::string result;
    advance(); 

    while (current_ != '"' && !isAtEnd()) {
        if (current_ == '\\') {
            advance();
            if (current_ == 'n') result += '\n';
            else if (current_ == 't') result += '\t';
            else if (current_ == '\\') result += '\\';
            else if (current_ == '"') result += '"';
            else result += current_;
        } else {
            result += current_;
        }
        advance();
    }

    if (current_ != '"') {
        throw std::runtime_error("Unterminated string literal");
    }

    advance(); 
    return result;
}


    bool isAtEnd() const {
        return current_ == '\0';
    }

    Position currentPosition() const {
        return Position{line_, column_};
    }

    void validateCharacter() {
        if (!std::isalnum(current_) && !isOperatorStart(current_) && current_ != '"' && current_ != ' ' && current_ != '\t' && current_ != '\n') {
            throw std::runtime_error("Invalid character: " + std::string(1, current_));
        }
    }
};

inline bool operator==(const Position& lhs, const Position& rhs) {
    return lhs.line == rhs.line && lhs.column == rhs.column;
}

inline bool operator==(const Token& lhs, const Token& rhs) {
    return lhs.type == rhs.type &&
           lhs.value == rhs.value &&
           lhs.position == rhs.position;
}

inline bool operator!=(const Token& lhs, const Token& rhs) {
    return !(lhs == rhs);
}
