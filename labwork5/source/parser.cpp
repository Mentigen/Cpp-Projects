#include <iostream>
#include <string>
#include <sstream>
#include "parser.h"
#include "game.h"

bool parser(Game& game) {
    while (true) {
        std::string cmd;
        std::getline(std::cin, cmd);

        if (cmd == "exit") {
            std::cout << "ok" << std::endl;
            return false;
        }

        if (cmd == "ping") {
            std::cout << "pong" << std::endl;
            continue;
        }
        else if (cmd == "create master") {
            game.createGame("master");
            continue;
        }
        else if (cmd == "create slave") {
            game.createGame("slave");
            continue;
        }
        else if (cmd == "start") {
            game.startGame();
            continue;
        }
        else if (cmd == "stop") {
            game.stopGame();
            continue;
        }
        else if (cmd.substr(0, 10) == "set width ") {
            game.setFieldWidth(cmd.substr(10));
            continue;
        }
        else if (cmd == "get width") {
            game.getFieldWidth();
            continue;
        }
        else if (cmd.substr(0, 11) == "set height ") {
            game.setFieldHeight(cmd.substr(11));
            continue;
        }
        else if (cmd == "get height") {
            game.getFieldHeight();
            continue;
        }
        else if (cmd.substr(0, 10) == "set count ") {
            std::string rest = cmd.substr(10);
            size_t pos = rest.find(' ');
            if (pos == std::string::npos) {
                std::cout << "failed" << std::endl;
                continue;
            }
            
            std::string typeStr = rest.substr(0, pos);
            std::string countStr = rest.substr(pos + 1);
            
            if (typeStr.find_first_not_of("0123456789") != std::string::npos ||
                countStr.find_first_not_of("0123456789") != std::string::npos) {
                std::cout << "failed" << std::endl;
                continue;
            }
            
            uint64_t type = std::stoull(typeStr);
            if (type < 1 || type > 4) { 
                std::cout << "failed" << std::endl;
                continue;
            }
            type--;
            
            uint64_t count = std::stoull(countStr);
            game.setWarshipCount(type, count);
            continue;
        }
        else if (cmd.substr(0, 10) == "get count ") {
            uint64_t type = std::stoull(cmd.substr(10)) - 1;
            game.getWarshipCount(type);
            continue;
        }
        else if (cmd.substr(0, 12) == "set strategy") {
            game.setStrategy(cmd.substr(13));
            continue;
        }
        if (cmd.substr(0, 5) == "shot ") {
            std::istringstream iss(cmd.substr(5));
            uint64_t x, y;
            if (iss >> x >> y) {
                game.handleShot(x, y);
            } else {
                std::cout << "failed" << std::endl;
            }
            continue;
        } else if (cmd == "finished") {
            std::cout << (game.finished() ? "yes" : "no") << std::endl;
            continue;
        } else if (cmd == "win") {
            std::cout << (game.win() ? "yes" : "no") << std::endl;  
            continue;
        } else if (cmd == "lose") {
            std::cout << (game.lose() ? "yes" : "no") << std::endl;
            continue;
        }
        else if (cmd == "shot") {
            game.shot();
            continue;
        }
        else if (cmd.substr(0, 11) == "set result ") {
            game.setResult(cmd.substr(11));
            continue;
        }
        else if (cmd.substr(0, 5) == "dump ") {
            game.dump(cmd.substr(5));
            continue;
        }
        else if (cmd.substr(0, 5) == "load ") {
            game.load(cmd.substr(5));
            continue;
        }
        else {
            std::cout << "unknown command" << std::endl;
        }
    }
}
