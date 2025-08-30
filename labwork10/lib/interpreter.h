#pragma once

#include <algorithm>
#include <cmath>
#include <functional>
#include <iostream>
#include <memory>
#include <sstream>
#include <stdexcept>
#include <unordered_map>
#include <variant>

#include "AST.h"
#include "lexer.h"
#include "parser.h"

using FunctionPtr = std::shared_ptr<FunctionDeclaration>;

struct ValueType;
using Value = ValueType;
using List = std::vector<Value>;

struct ValueType : std::variant<std::monostate, std::string, FunctionPtr, List,
                                bool, double> {
    using variant::variant;
};

class Environment {
   public:
    std::unordered_map<std::string, Value> variables;
    bool breakFlag = false;
    bool continueFlag = false;
    std::shared_ptr<Environment> parent = nullptr;

    void set(const std::string& name, const Value& value) {
        variables[name] = value;
    }

    Value get(const std::string& name) const {
        auto it = variables.find(name);
        if (it != variables.end()) return it->second;

        if (parent) return parent->get(name);

        throw std::runtime_error("Undefined variable: " + name);
    }
};

struct BuiltinFunction : public FunctionDeclaration {
    std::function<Value(const std::vector<Value>&)> implementation;

    BuiltinFunction(std::function<Value(const std::vector<Value>&)> impl)
        : FunctionDeclaration("builtin", {}, nullptr),
          implementation(std::move(impl)) {}

    Value execute(const std::vector<Value>& args) {
        return implementation(args);
    }
};

bool interpret(std::istream& input, std::ostream& output);

class Interpreter {
   public:
    explicit Interpreter(std::ostream& outStream) : out(outStream) {
        initStandardLibrary();
    }

    void interpret(const std::shared_ptr<ASTNode>& node) {
        exec(node, globalEnv);
    }

   private:
    std::ostream& out;
    Environment globalEnv;

    void initStandardLibrary() {
        globalEnv.set(
            "abs",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 1)
                    throw std::runtime_error("abs() takes exactly 1 argument");
                if (!std::holds_alternative<double>(args[0]))
                    throw std::runtime_error("abs() requires a number");
                return std::abs(std::get<double>(args[0]));
            }));

        globalEnv.set(
            "ceil",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 1)
                    throw std::runtime_error("ceil() takes exactly 1 argument");
                if (!std::holds_alternative<double>(args[0]))
                    throw std::runtime_error("ceil() requires a number");
                return std::ceil(std::get<double>(args[0]));
            }));

        globalEnv.set(
            "floor",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 1)
                    throw std::runtime_error(
                        "floor() takes exactly 1 argument");
                if (!std::holds_alternative<double>(args[0]))
                    throw std::runtime_error("floor() requires a number");
                return std::floor(std::get<double>(args[0]));
            }));

        globalEnv.set(
            "round",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 1)
                    throw std::runtime_error(
                        "round() takes exactly 1 argument");
                if (!std::holds_alternative<double>(args[0]))
                    throw std::runtime_error("round() requires a number");
                return std::round(std::get<double>(args[0]));
            }));

        globalEnv.set(
            "sqrt",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 1)
                    throw std::runtime_error("sqrt() takes exactly 1 argument");
                if (!std::holds_alternative<double>(args[0]))
                    throw std::runtime_error("sqrt() requires a number");
                double value = std::get<double>(args[0]);
                if (value < 0)
                    throw std::runtime_error(
                        "sqrt() requires a non-negative number");
                return std::sqrt(value);
            }));

        globalEnv.set(
            "rnd",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 1)
                    throw std::runtime_error("rnd() takes exactly 1 argument");
                if (!std::holds_alternative<double>(args[0]))
                    throw std::runtime_error("rnd() requires a number");
                int max = static_cast<int>(std::get<double>(args[0]));
                if (max <= 0)
                    throw std::runtime_error(
                        "rnd() requires a positive number");
                return static_cast<double>(std::rand() % max);
            }));

        globalEnv.set(
            "parse_num",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 1)
                    throw std::runtime_error(
                        "parse_num() takes exactly 1 argument");
                if (!std::holds_alternative<std::string>(args[0]))
                    throw std::runtime_error("parse_num() requires a string");
                const std::string& str = std::get<std::string>(args[0]);
                try {
                    return std::stod(str);
                } catch (const std::exception&) {
                    return std::monostate{};
                }
            }));

        globalEnv.set(
            "to_string",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 1)
                    throw std::runtime_error(
                        "to_string() takes exactly 1 argument");
                if (std::holds_alternative<double>(args[0])) {
                    return std::to_string(std::get<double>(args[0]));
                }
                throw std::runtime_error("to_string() requires a number");
            }));

        globalEnv.set(
            "len",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 1)
                    throw std::runtime_error("len() takes exactly 1 argument");
                if (std::holds_alternative<std::string>(args[0])) {
                    return static_cast<double>(
                        std::get<std::string>(args[0]).length());
                } else if (std::holds_alternative<List>(args[0])) {
                    return static_cast<double>(std::get<List>(args[0]).size());
                }
                throw std::runtime_error("len() requires a string or list");
            }));

        globalEnv.set(
            "lower",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 1)
                    throw std::runtime_error(
                        "lower() takes exactly 1 argument");
                if (!std::holds_alternative<std::string>(args[0]))
                    throw std::runtime_error("lower() requires a string");
                std::string result = std::get<std::string>(args[0]);
                std::transform(result.begin(), result.end(), result.begin(),
                               [](unsigned char c) { return std::tolower(c); });
                return result;
            }));

        globalEnv.set(
            "upper",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 1)
                    throw std::runtime_error(
                        "upper() takes exactly 1 argument");
                if (!std::holds_alternative<std::string>(args[0]))
                    throw std::runtime_error("upper() requires a string");
                std::string result = std::get<std::string>(args[0]);
                std::transform(result.begin(), result.end(), result.begin(),
                               [](unsigned char c) { return std::toupper(c); });
                return result;
            }));

        globalEnv.set(
            "split",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 2)
                    throw std::runtime_error(
                        "split() takes exactly 2 arguments");
                if (!std::holds_alternative<std::string>(args[0]))
                    throw std::runtime_error(
                        "split() first argument must be a string");
                if (!std::holds_alternative<std::string>(args[1]))
                    throw std::runtime_error(
                        "split() second argument must be a string");

                const std::string& str = std::get<std::string>(args[0]);
                const std::string& delim = std::get<std::string>(args[1]);

                List result;
                size_t start = 0;
                size_t end = str.find(delim);

                while (end != std::string::npos) {
                    result.push_back(str.substr(start, end - start));
                    start = end + delim.length();
                    end = str.find(delim, start);
                }

                result.push_back(str.substr(start));
                return result;
            }));

        globalEnv.set(
            "join",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 2)
                    throw std::runtime_error(
                        "join() takes exactly 2 arguments");
                if (!std::holds_alternative<List>(args[0]))
                    throw std::runtime_error(
                        "join() first argument must be a list");
                if (!std::holds_alternative<std::string>(args[1]))
                    throw std::runtime_error(
                        "join() second argument must be a string");

                const List& list = std::get<List>(args[0]);
                const std::string& delim = std::get<std::string>(args[1]);

                std::string result;
                for (size_t i = 0; i < list.size(); ++i) {
                    if (std::holds_alternative<std::string>(list[i])) {
                        result += std::get<std::string>(list[i]);
                    } else if (std::holds_alternative<double>(list[i])) {
                        double num = std::get<double>(list[i]);
                        std::string numStr = std::to_string(num);
                        numStr.erase(numStr.find_last_not_of('0') + 1,
                                     std::string::npos);
                        if (numStr.back() == '.') numStr.pop_back();
                        result += numStr;
                    } else if (std::holds_alternative<bool>(list[i])) {
                        result += std::get<bool>(list[i]) ? "true" : "false";
                    } else {
                        throw std::runtime_error(
                            "join() can only join strings, numbers, or "
                            "booleans");
                    }

                    if (i < list.size() - 1) {
                        result += delim;
                    }
                }

                return result;
            }));

        globalEnv.set(
            "println",
            createBuiltinFunction([this](
                                      const std::vector<Value>& args) -> Value {
                if (args.size() != 1)
                    throw std::runtime_error(
                        "println() takes exactly 1 argument");

                if (std::holds_alternative<std::string>(args[0])) {
                    out << std::get<std::string>(args[0]) << std::endl;
                } else if (std::holds_alternative<double>(args[0])) {
                    out << std::get<double>(args[0]) << std::endl;
                } else if (std::holds_alternative<bool>(args[0])) {
                    out << (std::get<bool>(args[0]) ? "true" : "false")
                        << std::endl;
                } else if (std::holds_alternative<List>(args[0])) {
                    out << valueToString(args[0]) << std::endl;
                } else if (std::holds_alternative<std::monostate>(args[0])) {
                    out << "nil" << std::endl;
                } else {
                    out << "<unknown type>" << std::endl;
                }

                return std::monostate{};
            }));

        globalEnv.set(
            "replace",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 3)
                    throw std::runtime_error(
                        "replace() takes exactly 3 arguments");
                if (!std::holds_alternative<std::string>(args[0]))
                    throw std::runtime_error(
                        "replace() first argument must be a string");
                if (!std::holds_alternative<std::string>(args[1]))
                    throw std::runtime_error(
                        "replace() second argument must be a string");
                if (!std::holds_alternative<std::string>(args[2]))
                    throw std::runtime_error(
                        "replace() third argument must be a string");

                const std::string& str = std::get<std::string>(args[0]);
                const std::string& old_str = std::get<std::string>(args[1]);
                const std::string& new_str = std::get<std::string>(args[2]);

                if (old_str.empty()) {
                    std::string result;
                    for (char c : str) {
                        result += new_str + c;
                    }
                    result += new_str;
                    return result;
                }

                std::string result = str;
                size_t pos = 0;

                while ((pos = result.find(old_str, pos)) != std::string::npos) {
                    result.replace(pos, old_str.length(), new_str);
                    pos += new_str.length();
                }

                return result;
            }));

        globalEnv.set(
            "range",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 3)
                    throw std::runtime_error(
                        "range() takes exactly 3 arguments");
                if (!std::holds_alternative<double>(args[0]))
                    throw std::runtime_error(
                        "range() first argument must be a number");
                if (!std::holds_alternative<double>(args[1]))
                    throw std::runtime_error(
                        "range() second argument must be a number");
                if (!std::holds_alternative<double>(args[2]))
                    throw std::runtime_error(
                        "range() third argument must be a number");

                double start = std::get<double>(args[0]);
                double end = std::get<double>(args[1]);
                double step = std::get<double>(args[2]);

                if (step == 0)
                    throw std::runtime_error("range() step cannot be 0");

                List result;
                if ((step > 0 && start < end) || (step < 0 && start > end)) {
                    for (double i = start; (step > 0) ? (i < end) : (i > end);
                         i += step) {
                        result.push_back(i);
                    }
                }

                return result;
            }));

        globalEnv.set(
            "push",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 2)
                    throw std::runtime_error(
                        "push() takes exactly 2 arguments");
                if (!std::holds_alternative<List>(args[0]))
                    throw std::runtime_error(
                        "push() first argument must be a list");

                List list = std::get<List>(args[0]);
                list.push_back(args[1]);

                return list;
            }));

        globalEnv.set(
            "pop",
            createBuiltinFunction([this](
                                      const std::vector<Value>& args) -> Value {
                if (args.size() != 1)
                    throw std::runtime_error("pop() takes exactly 1 argument");
                if (!std::holds_alternative<List>(args[0]))
                    throw std::runtime_error("pop() argument must be a list");

                List list = std::get<List>(args[0]);

                if (list.empty())
                    throw std::runtime_error("Cannot pop from an empty list");

                Value last = list.back();
                list.pop_back();

                return last;
            }));

        globalEnv.set(
            "insert",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 3)
                    throw std::runtime_error(
                        "insert() takes exactly 3 arguments");
                if (!std::holds_alternative<List>(args[0]))
                    throw std::runtime_error(
                        "insert() first argument must be a list");
                if (!std::holds_alternative<double>(args[1]))
                    throw std::runtime_error(
                        "insert() second argument must be a number");

                List list = std::get<List>(args[0]);
                int index = static_cast<int>(std::get<double>(args[1]));

                if (index < 0) index += list.size();
                if (index < 0 || index > static_cast<int>(list.size()))
                    throw std::runtime_error("Index out of bounds");

                list.insert(list.begin() + index, args[2]);
                return list;
            }));

        globalEnv.set(
            "remove",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 2)
                    throw std::runtime_error(
                        "remove() takes exactly 2 arguments");
                if (!std::holds_alternative<List>(args[0]))
                    throw std::runtime_error(
                        "remove() first argument must be a list");
                if (!std::holds_alternative<double>(args[1]))
                    throw std::runtime_error(
                        "remove() second argument must be a number");

                List list = std::get<List>(args[0]);
                int index = static_cast<int>(std::get<double>(args[1]));

                if (index < 0) index += list.size();
                if (index < 0 || index >= static_cast<int>(list.size()))
                    throw std::runtime_error("Index out of bounds");

                list.erase(list.begin() + index);
                return list;
            }));

        globalEnv.set(
            "sort",
            createBuiltinFunction([](const std::vector<Value>& args) -> Value {
                if (args.size() != 1)
                    throw std::runtime_error("sort() takes exactly 1 argument");
                if (!std::holds_alternative<List>(args[0]))
                    throw std::runtime_error("sort() argument must be a list");

                List list = std::get<List>(args[0]);

                if (!list.empty()) {
                    bool allNumbers = true;
                    bool allStrings = true;

                    for (const auto& item : list) {
                        allNumbers &= std::holds_alternative<double>(item);
                        allStrings &= std::holds_alternative<std::string>(item);

                        if (!allNumbers && !allStrings) {
                            throw std::runtime_error(
                                "sort() can only be applied to lists of all "
                                "numbers or all strings");
                        }
                    }

                    if (allNumbers) {
                        std::sort(list.begin(), list.end(),
                                  [](const Value& a, const Value& b) {
                                      return std::get<double>(a) <
                                             std::get<double>(b);
                                  });
                    } else if (allStrings) {
                        std::sort(list.begin(), list.end(),
                                  [](const Value& a, const Value& b) {
                                      return std::get<std::string>(a) <
                                             std::get<std::string>(b);
                                  });
                    }
                }

                return list;
            }));

        globalEnv.set(
            "read",
            createBuiltinFunction(
                [this](const std::vector<Value>& args) -> Value {
                    if (!args.empty())
                        throw std::runtime_error("read() takes no arguments");

                    std::string input;
                    std::getline(std::cin, input);
                    return input;
                }));

        globalEnv.set(
            "stacktrace",
            createBuiltinFunction([this](
                                      const std::vector<Value>& args) -> Value {
                if (!args.empty())
                    throw std::runtime_error("stacktrace() takes no arguments");

                return std::string(
                    "stacktrace() - call stack information not available");
            }));

        globalEnv.set(
            "print",
            createBuiltinFunction([this](
                                      const std::vector<Value>& args) -> Value {
                if (args.size() != 1)
                    throw std::runtime_error(
                        "print() takes exactly 1 argument");

                if (std::holds_alternative<std::string>(args[0])) {
                    out << "\"" << std::get<std::string>(args[0]) << "\"";
                } else if (std::holds_alternative<double>(args[0])) {
                    out << std::get<double>(args[0]);
                } else if (std::holds_alternative<bool>(args[0])) {
                    out << (std::get<bool>(args[0]) ? "true" : "false");
                } else if (std::holds_alternative<List>(args[0])) {
                    out << valueToString(args[0]);
                } else if (std::holds_alternative<std::monostate>(args[0])) {
                    out << "nil";
                } else {
                    out << "<unknown type>";
                }

                return std::monostate{};
            }));
    }

    Value createBuiltinFunction(
        std::function<Value(const std::vector<Value>&)> impl) {
        return std::make_shared<BuiltinFunction>(std::move(impl));
    }

    int getPrecedence(const std::string& op) {
        if (op == "^") return 15;
        if (op == "*" || op == "/" || op == "%") return 10;
        if (op == "+" || op == "-") return 5;
        if (op == "==" || op == "!=" || op == ">" || op == "<" || op == ">=" ||
            op == "<=")
            return 1;
        return 0;
    }

    std::string valueToString(const Value& v) {
        if (std::holds_alternative<std::monostate>(v)) {
            return "nil";
        }
        if (std::holds_alternative<std::string>(v)) {
            std::string raw = std::get<std::string>(v);
            std::string escaped;
            for (char c : raw) {
                if (c == '\"')
                    escaped += "\\\"";
                else if (c == '\\')
                    escaped += "\\\\";
                else
                    escaped += c;
            }
            return "\"" + escaped + "\"";
        }

        if (std::holds_alternative<double>(v)) {
            return std::to_string(std::get<double>(v));
        }
        if (std::holds_alternative<bool>(v)) {
            return std::get<bool>(v) ? "true" : "false";
        }
        if (std::holds_alternative<List>(v)) {
            const auto& list = std::get<List>(v);
            std::string result = "[";
            for (size_t i = 0; i < list.size(); ++i) {
                result += valueToString(list[i]);
                if (i + 1 < list.size()) result += ", ";
            }
            result += "]";
            return result;
        }
        if (std::holds_alternative<FunctionPtr>(v)) {
            return "<function>";
        }

        throw std::runtime_error("Unsupported value in valueToString");
    }

    Value evalValue(const std::shared_ptr<ASTNode>& node, Environment& env) {
        if (auto num = std::dynamic_pointer_cast<NumberLiteral>(node)) {
            return std::stod(num->value);
        } else if (auto str = std::dynamic_pointer_cast<StringLiteral>(node)) {
            return std::string(str->value);
        } else if (auto id = std::dynamic_pointer_cast<Identifier>(node)) {
            return env.get(id->name);
        } else if (auto funcExpr =
                       std::dynamic_pointer_cast<AnonymousFunction>(node)) {
            return FunctionPtr(std::make_shared<FunctionDeclaration>(
                "", funcExpr->parameters, funcExpr->body));
        } else if (auto funcDecl =
                       std::dynamic_pointer_cast<FunctionDeclaration>(node)) {
            return funcDecl;
        } else if (auto boolean =
                       std::dynamic_pointer_cast<BooleanLiteral>(node)) {
            return boolean->getValue() == "true";
        } else if (auto list = std::dynamic_pointer_cast<ArrayLiteral>(node)) {
            List values;
            for (const auto& element : list->elements) {
                Value val = evalValue(element, env);
                values.push_back(val);
            }
            return values;
        } else if (auto index = std::dynamic_pointer_cast<IndexAccess>(node)) {
            Value container = evalValue(index->object, env);
            Value indexVal = evalValue(index->index, env);

            int idx;

            if (std::holds_alternative<std::string>(indexVal)) {
                idx = std::stod(std::get<std::string>(indexVal));
            } else if (std::holds_alternative<double>(indexVal)) {
                idx = std::get<double>(indexVal);
            } else {
                throw std::runtime_error(
                    "Index must evaluate to a string or double");
            }

            if (std::holds_alternative<List>(container)) {
                const auto& vec = std::get<List>(container);
                if (idx < 0) idx += vec.size();
                if (idx < 0 || idx >= static_cast<int>(vec.size()))
                    throw std::runtime_error("Index out of bounds");

                return vec[idx];
            } else if (std::holds_alternative<std::string>(container)) {
                const auto& str = std::get<std::string>(container);
                if (idx < 0) idx += str.size();
                if (idx < 0 || idx >= static_cast<int>(str.size()))
                    throw std::runtime_error("Index out of bounds");

                return std::string(1, str[idx]);
            }

            std::cout << "[DEBUG] Container type: " << container.index()
                      << ", value: " << valueToString(container) << std::endl;
            throw std::runtime_error("Trying to index non-list value");
        }

        else if (auto call = std::dynamic_pointer_cast<FunctionCall>(node)) {
            try {
                if (auto id =
                        std::dynamic_pointer_cast<Identifier>(call->target)) {
                    if (id->name == "pop") {
                        if (call->arguments.size() != 1) {
                            throw std::runtime_error(
                                "pop() takes exactly 1 argument");
                        }

                        auto listArg = call->arguments[0];
                        if (auto listId = std::dynamic_pointer_cast<Identifier>(
                                listArg)) {
                            Value listVal = env.get(listId->name);
                            if (!std::holds_alternative<List>(listVal)) {
                                throw std::runtime_error(
                                    "pop() argument must be a list");
                            }

                            List list = std::get<List>(listVal);
                            if (list.empty()) {
                                throw std::runtime_error(
                                    "Cannot pop from an empty list");
                            }

                            Value last = list.back();

                            list.pop_back();
                            env.set(listId->name, list);

                            return last;
                        }
                    }
                }

                Value target = evalValue(call->target, env);

                std::vector<Value> args;
                for (const auto& arg : call->arguments) {
                    args.push_back(evalValue(arg, env));
                }

                if (std::holds_alternative<FunctionPtr>(target)) {
                    auto funcPtr = std::get<FunctionPtr>(target);

                    if (auto builtinFunc =
                            std::dynamic_pointer_cast<BuiltinFunction>(
                                funcPtr)) {
                        return builtinFunc->execute(args);
                    }

                    if (args.size() != funcPtr->parameters.size()) {
                        throw std::runtime_error(
                            "Function expects " +
                            std::to_string(funcPtr->parameters.size()) +
                            " arguments, but got " +
                            std::to_string(args.size()));
                    }

                    auto funcEnv = std::make_shared<Environment>();
                    funcEnv->parent = std::make_shared<Environment>(env);

                    for (size_t i = 0; i < funcPtr->parameters.size(); ++i) {
                        funcEnv->set(funcPtr->parameters[i], args[i]);
                    }

                    std::string resultStr = exec(funcPtr->body, *funcEnv);

                    if (resultStr == "true") return true;
                    if (resultStr == "false") return false;
                    if (resultStr == "nil") return std::monostate{};

                    try {
                        return std::stod(resultStr);
                    } catch (...) {
                        if (resultStr.size() >= 2 && resultStr.front() == '"' &&
                            resultStr.back() == '"') {
                            return resultStr.substr(1, resultStr.size() - 2);
                        }
                        return resultStr;
                    }
                } else {
                    throw std::runtime_error(
                        "Cannot call non-function value: " +
                        call->target->toString() +
                        ", type: " + std::to_string(target.index()));
                }
            } catch (const std::exception& e) {
                throw std::runtime_error(
                    "Function call error: " + std::string(e.what()) + " in " +
                    call->toString());
            }
        }

        if (auto bin = std::dynamic_pointer_cast<BinaryExpression>(node)) {
            const std::string& op = bin->op;

            if (op == "and") {
                Value lhsVal = evalValue(bin->left, env);
                if (!std::holds_alternative<bool>(lhsVal)) {
                    throw std::runtime_error(
                        "Left side of 'and' must be a boolean");
                }

                if (!std::get<bool>(lhsVal)) {
                    return false;
                }

                Value rhsVal = evalValue(bin->right, env);
                if (!std::holds_alternative<bool>(rhsVal)) {
                    throw std::runtime_error(
                        "Right side of 'and' must be a boolean");
                }

                return std::get<bool>(rhsVal);
            } else if (op == "or") {
                Value lhsVal = evalValue(bin->left, env);
                if (!std::holds_alternative<bool>(lhsVal)) {
                    throw std::runtime_error(
                        "Left side of 'or' must be a boolean");
                }

                if (std::get<bool>(lhsVal)) {
                    return true;
                }

                Value rhsVal = evalValue(bin->right, env);
                if (!std::holds_alternative<bool>(rhsVal)) {
                    throw std::runtime_error(
                        "Right side of 'or' must be a boolean");
                }

                return std::get<bool>(rhsVal);
            }

            Value lhsVal = evalValue(bin->left, env);
            Value rhsVal = evalValue(bin->right, env);

            if (std::holds_alternative<List>(lhsVal)) {
                if (op == "+" && std::holds_alternative<List>(rhsVal)) {
                    List result = std::get<List>(lhsVal);
                    const List& rhs = std::get<List>(rhsVal);
                    result.insert(result.end(), rhs.begin(), rhs.end());
                    return result;
                }
                if (op == "*" && std::holds_alternative<double>(rhsVal)) {
                    List result;
                    const List& list = std::get<List>(lhsVal);
                    int count = static_cast<int>(std::get<double>(rhsVal));
                    for (int i = 0; i < count; i++) {
                        result.insert(result.end(), list.begin(), list.end());
                    }
                    return result;
                }
            }

            if (std::holds_alternative<double>(lhsVal) &&
                std::holds_alternative<List>(rhsVal) && op == "*") {
                List result;
                int count = static_cast<int>(std::get<double>(lhsVal));
                const List& list = std::get<List>(rhsVal);
                for (int i = 0; i < count; ++i)
                    result.insert(result.end(), list.begin(), list.end());
                return result;
            }

            if ((std::holds_alternative<std::monostate>(lhsVal) ||
                 std::holds_alternative<std::monostate>(rhsVal))) {
                if (op == "==") {
                    return std::holds_alternative<std::monostate>(lhsVal) &&
                           std::holds_alternative<std::monostate>(rhsVal);
                } else if (op == "!=") {
                    return !(std::holds_alternative<std::monostate>(lhsVal) &&
                             std::holds_alternative<std::monostate>(rhsVal));
                }
            }

            Value result;

            if (std::holds_alternative<double>(lhsVal) &&
                std::holds_alternative<double>(rhsVal)) {
                double lhs = std::get<double>(lhsVal);
                double rhs = std::get<double>(rhsVal);

                if (op == "+") return lhs + rhs;
                if (op == "-") return lhs - rhs;
                if (op == "*") return lhs * rhs;
                if (op == "/") {
                    if (rhs == 0) throw std::runtime_error("Division by zero");
                    return lhs / rhs;
                }
                if (op == "%") {
                    if (rhs == 0) throw std::runtime_error("Modulo by zero");
                    return std::fmod(lhs, rhs);
                }
                if (op == "^") return std::pow(lhs, rhs);

                if (op == "==") return lhs == rhs;
                if (op == "!=") return lhs != rhs;
                if (op == "<") return lhs < rhs;
                if (op == "<=") return lhs <= rhs;
                if (op == ">") return lhs > rhs;
                if (op == ">=") return lhs >= rhs;
            } else if (auto slice =
                           std::dynamic_pointer_cast<SliceAccess>(node)) {
                Value container = evalValue(slice->object, env);

                int start = 0;
                int end = 0;

                if (std::holds_alternative<std::string>(container)) {
                    const std::string& s = std::get<std::string>(container);
                    end = s.size();

                    if (slice->start) {
                        Value startVal = evalValue(slice->start, env);
                        start = std::get<double>(startVal);
                    }
                    if (slice->end) {
                        Value endVal = evalValue(slice->end, env);
                        end = std::get<double>(endVal);
                    }

                    if (start < 0) start += s.size();
                    if (end < 0) end += s.size();
                    start = std::clamp(start, 0, (int)s.size());
                    end = std::clamp(end, 0, (int)s.size());

                    if (start > end) return std::string("");

                    return s.substr(start, end - start);
                }

                if (std::holds_alternative<List>(container)) {
                    const List& list = std::get<List>(container);
                    end = list.size();

                    if (slice->start) {
                        Value startVal = evalValue(slice->start, env);
                        start = std::get<double>(startVal);
                    }
                    if (slice->end) {
                        Value endVal = evalValue(slice->end, env);
                        end = std::get<double>(endVal);
                    }

                    if (start < 0) start += list.size();
                    if (end < 0) end += list.size();
                    start = std::clamp(start, 0, (int)list.size());
                    end = std::clamp(end, 0, (int)list.size());

                    List result;
                    for (int i = start; i < end; ++i) {
                        result.push_back(list[i]);
                    }
                    return valueToString(Value(result));
                }

                throw std::runtime_error(
                    "Срез можно применять только к строкам и спискам");
            }

            else if (std::holds_alternative<std::string>(lhsVal) &&
                     std::holds_alternative<std::string>(rhsVal)) {
                const auto& lhs = std::get<std::string>(lhsVal);
                const auto& rhs = std::get<std::string>(rhsVal);

                if (op == "+") return lhs + rhs;
                if (op == "-") {
                    if (lhs.size() >= rhs.size() &&
                        lhs.substr(lhs.size() - rhs.size()) == rhs) {
                        return lhs.substr(0, lhs.size() - rhs.size());
                    }
                    return lhs;
                }
                if (op == "==") return lhs == rhs;
                if (op == "!=") return lhs != rhs;
            } else if (std::holds_alternative<std::string>(lhsVal) &&
                       std::holds_alternative<double>(rhsVal) && op == "*") {
                const auto& str = std::get<std::string>(lhsVal);
                double count = std::get<double>(rhsVal);
                std::string result;
                for (int i = 0; i < count; ++i) result += str;
                return result;
            } else if (std::holds_alternative<double>(lhsVal) &&
                       std::holds_alternative<std::string>(rhsVal) &&
                       op == "*") {
                int count = std::get<double>(lhsVal);
                const auto& str = std::get<std::string>(rhsVal);
                std::string result;
                for (int i = 0; i < count; ++i) result += str;
                return result;
            } else {
                throw std::runtime_error(
                    "Unsupported operand types for operator '" + op + "'");
            }
        }

        std::cout << "[DEBUG] FALLTHROUGH evalValue\n";
        throw std::runtime_error("Unsupported expression in evalValue()");
    }

    std::string eval(const std::shared_ptr<ASTNode>& node, Environment& env) {
        if (auto num = std::dynamic_pointer_cast<NumberLiteral>(node)) {
            std::cout << "Evaluating Number: " << num->value << "\n";
            return num->value;
        }
        if (auto nilLit = std::dynamic_pointer_cast<NilLiteral>(node)) {
            return "nil";
        }

        if (auto id = std::dynamic_pointer_cast<Identifier>(node)) {
            Value val = env.get(id->name);

            if (std::holds_alternative<double>(val)) {
                return std::to_string(std::get<double>(val));
            } else if (std::holds_alternative<bool>(val)) {
                return std::get<bool>(val) ? "true" : "false";
            } else if (std::holds_alternative<std::string>(val)) {
                return std::get<std::string>(val);
            } else if (std::holds_alternative<FunctionPtr>(val)) {
                return std::get<FunctionPtr>(val)->toString();
            } else if (std::holds_alternative<std::monostate>(val)) {
                return "nil";
            } else if (std::holds_alternative<List>(val)) {
                return valueToString(val);
            }

            throw std::runtime_error("Unsupported type in Identifier");
        }

        if (auto bin = std::dynamic_pointer_cast<BinaryExpression>(node)) {
            Value result = evalValue(node, env);

            if (std::holds_alternative<double>(result)) {
                return std::to_string(std::get<double>(result));
            } else if (std::holds_alternative<bool>(result)) {
                return std::get<bool>(result) ? "true" : "false";
            } else if (std::holds_alternative<std::string>(result)) {
                return std::get<std::string>(result);
            } else if (std::holds_alternative<std::monostate>(result)) {
                return "nil";
            } else if (std::holds_alternative<List>(result)) {
                return valueToString(result);
            } else if (std::holds_alternative<FunctionPtr>(result)) {
                return "<function>";
            }

            return valueToString(result);
        }

        if (auto array = std::dynamic_pointer_cast<ArrayLiteral>(node)) {
            std::vector<Value> values;
            for (auto& elem : array->elements) {
                values.push_back(evalValue(elem, env));
            }
            return valueToString(Value(values));
        }

        if (auto call = std::dynamic_pointer_cast<FunctionCall>(node)) {
            Value funcValue;

            if (auto id = std::dynamic_pointer_cast<Identifier>(call->target)) {
                funcValue = env.get(id->name);

                if (id->name == "print") {
                    if (call->arguments.size() != 1) {
                        throw std::runtime_error(
                            "print() takes exactly 1 argument");
                    }

                    Value argValue = evalValue(call->arguments[0], env);

                    if (std::holds_alternative<std::string>(argValue)) {
                        std::string str = std::get<std::string>(argValue);
                        if (str == "true" || str == "false") {
                            out << str;
                        } else {
                            out << "\"" << str << "\"";
                        }
                    } else if (std::holds_alternative<double>(argValue)) {
                        out << std::get<double>(argValue);
                    } else if (std::holds_alternative<bool>(argValue)) {
                        out << (std::get<bool>(argValue) ? "true" : "false");
                    } else if (std::holds_alternative<List>(argValue)) {
                        out << valueToString(argValue);
                    } else if (std::holds_alternative<std::monostate>(
                                   argValue)) {
                        out << "nil";
                    } else {
                        out << "<unknown type>";
                    }

                    return "";
                }
            } else {
                funcValue = evalValue(call->target, env);
            }

            std::vector<Value> args;
            for (const auto& arg : call->arguments) {
                args.push_back(evalValue(arg, env));
            }

            if (std::holds_alternative<FunctionPtr>(funcValue)) {
                auto funcPtr = std::get<FunctionPtr>(funcValue);

                if (auto builtinFunc =
                        std::dynamic_pointer_cast<BuiltinFunction>(funcPtr)) {
                    Value result = builtinFunc->execute(args);
                    return valueToString(result);
                }

                if (args.size() != funcPtr->parameters.size()) {
                    throw std::runtime_error(
                        "Function expects " +
                        std::to_string(funcPtr->parameters.size()) +
                        " arguments, but got " + std::to_string(args.size()));
                }

                auto funcEnv = std::make_shared<Environment>();
                funcEnv->parent = std::make_shared<Environment>(env);

                for (size_t i = 0; i < funcPtr->parameters.size(); ++i) {
                    funcEnv->set(funcPtr->parameters[i], args[i]);
                }

                return exec(funcPtr->body, *funcEnv);
            }

            throw std::runtime_error("Cannot call non-function value: " +
                                     call->target->toString());
        }

        if (auto exprStmt =
                std::dynamic_pointer_cast<ExpressionStatement>(node)) {
            return eval(exprStmt->expression, env);
        }

        throw std::runtime_error("Unsupported expression in eval(): " +
                                 node->toString());
    }

    std::string exec(const std::shared_ptr<ASTNode>& node, Environment& env) {
        if (auto block = std::dynamic_pointer_cast<BlockNode>(node)) {
            std::string lastResult;
            for (const auto& stmt : block->statements) {
                if (auto nestedFunc =
                        std::dynamic_pointer_cast<FunctionDeclaration>(stmt)) {
                    env.set(nestedFunc->name, nestedFunc);
                    lastResult = "";
                } else {
                    lastResult = exec(stmt, env);
                    if (env.breakFlag || env.continueFlag) {
                        break;
                    }
                }
            }
            return lastResult;
        } else if (auto ret =
                       std::dynamic_pointer_cast<ReturnStatement>(node)) {
            return eval(ret->expression, env);
        } else if (auto breakStmt =
                       std::dynamic_pointer_cast<BreakStatement>(node)) {
            env.breakFlag = true;
            return "";
        } else if (auto continueStmt =
                       std::dynamic_pointer_cast<ContinueStatement>(node)) {
            env.continueFlag = true;
            return "";
        } else if (auto assign = std::dynamic_pointer_cast<Assignment>(node)) {
            Value val = evalValue(assign->expression, env);
            env.set(assign->name, val);
            std::cout << "[DEBUG] Присвоено: " << assign->name << " = "
                      << valueToString(val) << ", тип = " << val.index()
                      << std::endl;
            return valueToString(val);
        } else if (auto ifStmt = std::dynamic_pointer_cast<IfStatement>(node)) {
            Value condValue = evalValue(ifStmt->condition, env);
            std::cout << "[DEBUG] IF условие = "
                      << ifStmt->condition->toString() << ", значение = ";
            if (std::holds_alternative<bool>(condValue)) {
                std::cout << (std::get<bool>(condValue) ? "true" : "false");
            } else if (std::holds_alternative<double>(condValue)) {
                std::cout << std::get<double>(condValue);
            } else if (std::holds_alternative<std::string>(condValue)) {
                std::cout << std::get<std::string>(condValue);
            } else {
                std::cout << "<unsupported type>";
            }
            std::cout << ", тип = " << condValue.index() << std::endl;
            if (!std::holds_alternative<bool>(condValue)) {
                throw std::runtime_error("Условие должно быть boolean");
            }
            if (std::get<bool>(condValue)) {
                std::cout << "[DEBUG] THEN блок выполняется\n";
                return exec(ifStmt->thenBlock, env);
            } else if (ifStmt->elseBlock) {
                std::cout << "[DEBUG] ELSE блок выполняется\n";
                return exec(ifStmt->elseBlock, env);
            }
            return "";
        } else if (auto forLoop = std::dynamic_pointer_cast<ForLoop>(node)) {
            double start = std::stod(eval(forLoop->start, env));
            double end = std::stod(eval(forLoop->end, env));
            double step = std::stod(eval(forLoop->step, env));

            bool loopVarExists =
                env.variables.find(forLoop->varName) != env.variables.end();
            Value oldLoopVarValue;
            if (loopVarExists) {
                oldLoopVarValue = env.variables[forLoop->varName];
            }

            std::string result;
            for (double i = start; i < end; i += step) {
                env.set(forLoop->varName, i);
                result = exec(forLoop->body, env);

                if (env.breakFlag) {
                    env.breakFlag = false;
                    break;
                }
                if (env.continueFlag) {
                    env.continueFlag = false;
                    continue;
                }
            }

            if (loopVarExists) {
                env.set(forLoop->varName, oldLoopVarValue);
            } else {
                env.variables.erase(forLoop->varName);
            }

            return result;
        } else if (auto whileLoop =
                       std::dynamic_pointer_cast<WhileLoop>(node)) {
            std::string result;
            Environment loopEnv = env;

            while (true) {
                Value condValue = evalValue(whileLoop->condition, loopEnv);

                std::cout << "[DEBUG] WHILE условие = "
                          << whileLoop->condition->toString()
                          << ", значение = ";

                if (std::holds_alternative<bool>(condValue)) {
                    std::cout << (std::get<bool>(condValue) ? "true" : "false");
                } else {
                    std::cout << "<non-boolean>";
                }
                std::cout << ", тип = " << condValue.index() << std::endl;

                bool condBool;
                if (std::holds_alternative<bool>(condValue)) {
                    condBool = std::get<bool>(condValue);
                } else if (std::holds_alternative<double>(condValue)) {
                    condBool = std::get<double>(condValue) != 0;
                } else {
                    throw std::runtime_error(
                        "While condition must be a boolean or number");
                }

                if (!condBool) {
                    break;
                }

                result = exec(whileLoop->body, loopEnv);

                if (loopEnv.breakFlag) {
                    loopEnv.breakFlag = false;
                    break;
                }
                if (loopEnv.continueFlag) {
                    loopEnv.continueFlag = false;
                    continue;
                }
            }

            return result;
        } else if (auto funcDecl =
                       std::dynamic_pointer_cast<FunctionDeclaration>(node)) {
            env.set(funcDecl->name, funcDecl);
            return "";
        } else if (auto exprStmt =
                       std::dynamic_pointer_cast<ExpressionStatement>(node)) {
            return eval(exprStmt->expression, env);
        } else {
            return eval(node, env);
        }
    }
};