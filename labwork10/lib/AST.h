#pragma once

#include <iostream>
#include <memory>
#include <string>
#include <vector>

struct ASTNode {
    virtual ~ASTNode() = default;
    virtual std::string toString() const = 0;
    virtual std::string getValue() const = 0;
};

class ConcreteASTNode : public ASTNode {
   public:
    std::string toString() const override { return "ConcreteASTNode"; }

    std::string getValue() const override { return "Some value"; }
};

struct NumberLiteral : ASTNode {
    std::string value;

    NumberLiteral(const std::string& value) : value(value) {}

    std::string toString() const override { return "Number(" + value + ")"; }
    std::string getValue() const override { return value; }
};

struct Identifier : ASTNode {
    std::string name;

    Identifier(const std::string& name) : name(name) {}

    std::string toString() const override { return "Variable(" + name + ")"; }
    std::string getValue() const override { return name; }
};

struct BinaryExpression : ASTNode {
    std::string op;
    std::shared_ptr<ASTNode> left;
    std::shared_ptr<ASTNode> right;

    BinaryExpression(std::shared_ptr<ASTNode> left, const std::string& op,
                     std::shared_ptr<ASTNode> right)
        : left(left), op(op), right(right) {}

    std::string toString() const override {
        return "Binary(" + left->toString() + " " + op + " " +
               right->toString() + ")";
    }

    std::string getValue() const override { return op; }
};

struct BooleanLiteral : ASTNode {
    bool value;

    BooleanLiteral(bool value) : value(value) {}

    std::string toString() const override { return value ? "true" : "false"; }

    std::string getValue() const override { return value ? "true" : "false"; }
};

struct FunctionDeclaration : ASTNode {
    std::string name;
    std::vector<std::string> parameters;
    std::shared_ptr<ASTNode> body;

    FunctionDeclaration(std::string name, std::vector<std::string> params,
                        std::shared_ptr<ASTNode> body)
        : name(std::move(name)),
          parameters(std::move(params)),
          body(std::move(body)) {}

    std::string toString() const override {
        std::string res = "FunctionDeclaration(" + name + ", [";
        for (size_t i = 0; i < parameters.size(); ++i) {
            res += parameters[i];
            if (i + 1 < parameters.size()) res += ", ";
        }
        res += "], " + body->toString() + ")";
        return res;
    }

    std::string getValue() const override { return toString(); }
};

class BlockNode : public ASTNode {
   public:
    std::vector<std::shared_ptr<ASTNode>> statements;

    BlockNode(std::vector<std::shared_ptr<ASTNode>> stmts)
        : statements(std::move(stmts)) {}

    std::string toString() const override {
        std::string res = "Block(";
        for (const auto& stmt : statements) {
            res += stmt->toString() + ", ";
        }
        if (!statements.empty()) res.pop_back(), res.pop_back();
        return res + ")";
    }
    std::string getValue() const override {
        std::string values;
        for (const auto& stmt : statements) {
            values += stmt->getValue() + ", ";
        }
        if (!values.empty()) values.pop_back(), values.pop_back();
        return values.empty() ? "Empty Block" : values;
    }
};

class UnaryExpression : public ASTNode {
   public:
    std::string operator_;
    std::shared_ptr<ASTNode> operand;

    UnaryExpression(const std::string& op, std::shared_ptr<ASTNode> operand)
        : operator_(op), operand(std::move(operand)) {}

    std::string toString() const override {
        return "Unary(" + operator_ + " " + operand->toString() + ")";
    }

    std::string getValue() const override {
        return operator_ + operand->getValue();
    }
};

struct AnonymousFunction : ASTNode {
    std::vector<std::string> parameters;
    std::shared_ptr<ASTNode> body;

    AnonymousFunction(std::vector<std::string> params,
                      std::vector<std::shared_ptr<ASTNode>> bodyStmts)
        : parameters(std::move(params)),
          body(std::make_shared<BlockNode>(std::move(bodyStmts))) {}
    AnonymousFunction(std::vector<std::string> params,
                      std::shared_ptr<ASTNode> singleStmt)
        : parameters(std::move(params)),
          body(std::make_shared<BlockNode>(
              std::vector<std::shared_ptr<ASTNode>>{std::move(singleStmt)})) {}

    std::string toString() const override {
        std::string res = "AnonymousFunction([";
        for (size_t i = 0; i < parameters.size(); ++i) {
            res += parameters[i];
            if (i + 1 < parameters.size()) res += ", ";
        }
        res += "], " + body->toString() + ")";
        return res;
    }

    std::string getValue() const override { return toString(); }
};

struct FunctionCall : ASTNode {
    std::shared_ptr<ASTNode> target;
    std::vector<std::shared_ptr<ASTNode>> arguments;

    FunctionCall(const std::shared_ptr<ASTNode>& targetExpr,
                 const std::vector<std::shared_ptr<ASTNode>>& args)
        : target(targetExpr), arguments(args) {}

    std::string toString() const override {
        std::string res = "Call(" + target->toString() + ", [";
        for (size_t i = 0; i < arguments.size(); ++i) {
            res += arguments[i]->toString();
            if (i + 1 < arguments.size()) res += ", ";
        }
        res += "])";
        return res;
    }

    std::string getValue() const override { return target->getValue(); }
};

struct Assignment : ASTNode {
    std::string name;
    std::shared_ptr<ASTNode> expression;

    Assignment(const std::string& name, const std::shared_ptr<ASTNode>& expr)
        : name(name), expression(expr) {}

    std::string toString() const override {
        return "Assignment(" + name + ", " + expression->toString() + ")";
    }

    std::string getValue() const override { return expression->getValue(); }
};

struct ReturnStatement : ASTNode {
    std::shared_ptr<ASTNode> expression;

    ReturnStatement(std::shared_ptr<ASTNode> expr)
        : expression(std::move(expr)) {}

    std::string toString() const override {
        return "Return(" + expression->toString() + ")";
    }

    std::string getValue() const override { return expression->getValue(); }
};

struct PrintStatement : ASTNode {
    std::shared_ptr<ASTNode> expression;

    PrintStatement(std::shared_ptr<ASTNode> expr)
        : expression(std::move(expr)) {}

    std::string toString() const override {
        return "Print(" + expression->toString() + ")";
    }

    std::string getValue() const override { return expression->getValue(); }
};

struct StringLiteral : ASTNode {
    std::string value;

    StringLiteral(const std::string& value) : value(value) {}

    std::string toString() const override { return "String(" + value + ")"; }

    std::string getValue() const override { return value; }
};
struct ArrayLiteral : ASTNode {
    std::vector<std::shared_ptr<ASTNode>> elements;

    ArrayLiteral(const std::vector<std::shared_ptr<ASTNode>>& elements)
        : elements(elements) {}

    std::string toString() const override {
        std::string result = "Array([";
        for (size_t i = 0; i < elements.size(); ++i) {
            result += elements[i]->toString();
            if (i + 1 < elements.size()) result += ", ";
        }
        result += "])";
        return result;
    }

    std::string getValue() const override { return "array"; }
};
struct IndexAccess : ASTNode {
    std::shared_ptr<ASTNode> object;
    std::shared_ptr<ASTNode> index;

    IndexAccess(std::shared_ptr<ASTNode> object, std::shared_ptr<ASTNode> index)
        : object(object), index(index) {}

    std::string toString() const override {
        return "IndexAccess(" + object->toString() + "[" + index->toString() +
               "])";
    }

    std::string getValue() const override { return "index_access"; }
};

class IfStatement : public ASTNode {
   public:
    std::shared_ptr<ASTNode> condition;
    std::shared_ptr<BlockNode> thenBlock;
    std::shared_ptr<ASTNode> elseBlock;

    IfStatement(std::shared_ptr<ASTNode> cond,
                std::shared_ptr<BlockNode> thenBlk,
                std::shared_ptr<ASTNode> elseBlk = nullptr)
        : condition(std::move(cond)),
          thenBlock(std::move(thenBlk)),
          elseBlock(std::move(elseBlk)) {}

    std::string toString() const override {
        std::string elseStr =
            elseBlock ? ", else: " + elseBlock->toString() : "";
        return "IfStatement(condition: " + condition->toString() +
               ", then: " + thenBlock->toString() + elseStr + ")";
    }
    std::string getValue() const override { return ""; }
};

class ForLoop : public ASTNode {
   public:
    std::string varName;
    std::shared_ptr<ASTNode> start;
    std::shared_ptr<ASTNode> end;
    std::shared_ptr<ASTNode> step;
    std::shared_ptr<BlockNode> body;

    ForLoop(const std::string& varName, std::shared_ptr<ASTNode> start,
            std::shared_ptr<ASTNode> end, std::shared_ptr<ASTNode> step,
            std::shared_ptr<BlockNode> body)
        : varName(varName), start(start), end(end), step(step), body(body) {}

    std::string toString() const override {
        return "ForLoop(" + varName + ", " + start->toString() + ", " +
               end->toString() + ", " + step->toString() + ", " +
               body->toString() + ")";
    }
    std::string getValue() const override { return ""; }
};

class WhileLoop : public ASTNode {
   public:
    std::shared_ptr<ASTNode> condition;
    std::shared_ptr<ASTNode> body;

    WhileLoop(std::shared_ptr<ASTNode> condition, std::shared_ptr<ASTNode> body)
        : condition(std::move(condition)), body(std::move(body)) {}

    std::string toString() const override {
        std::string result = "WhileLoop (";
        result += "Condition: " + condition->toString();
        result += ", Body: " + body->toString();
        result += ")";
        return result;
    }

    std::string getValue() const override { return "WhileLoop"; }
};

struct NilLiteral : public ASTNode {
    std::string toString() const override { return "nil"; }

    std::string getValue() const override { return "nil"; }
};

struct SliceAccess : ASTNode {
    std::shared_ptr<ASTNode> object;
    std::shared_ptr<ASTNode> start;  
    std::shared_ptr<ASTNode> end;     

    SliceAccess(std::shared_ptr<ASTNode> obj, std::shared_ptr<ASTNode> s,
                std::shared_ptr<ASTNode> e)
        : object(std::move(obj)), start(std::move(s)), end(std::move(e)) {}

    std::string toString() const override {
        return "SliceAccess(" + object->toString() + ", " +
               (start ? start->toString() : "nil") + ", " +
               (end ? end->toString() : "nil") + ")";
    }

    std::string getValue() const override { return ""; }
};
struct BreakStatement : ASTNode {
    std::string toString() const override { return "Break()"; }

    std::string getValue() const override { return "break"; }
};

struct ContinueStatement : ASTNode {
    std::string toString() const override { return "Continue()"; }

    std::string getValue() const override { return "continue"; }
};
struct ExpressionStatement : ASTNode {
    std::shared_ptr<ASTNode> expression;

    ExpressionStatement(std::shared_ptr<ASTNode> expr)
        : expression(std::move(expr)) {}

    std::string toString() const override {
        return "ExpressionStatement(" + expression->toString() + ")";
    }

    std::string getValue() const override { return expression->getValue(); }
};
