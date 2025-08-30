#include "interpreter.h"

bool interpret(std::istream& input, std::ostream& output) {
    try {
        std::string content((std::istreambuf_iterator<char>(input)),
                            std::istreambuf_iterator<char>());

        Lexer lexer(content);
        std::vector<Token> tokens = lexer.tokenize();

        Parser parser(tokens);
        auto ast = parser.parse();

        Interpreter interpreter(output);
        interpreter.interpret(ast);

        return true;
    } catch (const std::exception& e) {
        output << "Error: " << e.what() << std::endl;
        std::cerr << "Exception: " << e.what() << std::endl;
        return false;
    }
}
