#include <iostream>
#include <string.h>
#include <thread>

#include "towers.h"

class towers;

int main(int argc, char **argv) {

    for (int i = 1; i < argc; i++){
        if(strcmp(argv[i], "--help") == 0){
            std::cout << "Welcome to the towers of hanoi game.\n"
                         "Your task is to move all the disks\n"
                         "from the most left tower to the most right tower.\n"
                         "You can move the disks by entering numbers.\n"
                         "the most left tower is 1 and the one right to it is 2 and so on\n";
            return 0;
        }
    }

    bool valid = false;
    int num;
    while(!valid) {
        std::string mode;
        std::cout << R"(Choose your difficulty "easy" or "hard")" << std::endl;
        std::cin >> mode;
        if(mode == "easy") {
            num = 4;
            valid = true;
        }
        else if(mode == "hard") {
            num = 3;
            valid = true;
        }
        else {
            std::cout << "Wrong mode" << std::endl;
            mode.clear();
        }
    }

    auto inputThread = [](towers& player) {
        bool q = false;
        while (!q) {
            player.input();
            q = player.get_quit();
        }
    };
    auto outputThread = [](towers& player) {
        bool q = false;
        while (!q) {
            player.display();
            q = player.get_quit();
        }
    };
    auto computeThread = [](towers& player) {
        bool q = false;
        while (!q) {
            player.compute();
            q = player.get_quit();
        }
    };
    
    towers PP(num);
    std::thread t1(inputThread, std::ref(PP));
    std::thread t2(computeThread, std::ref(PP));
    std::thread t3(outputThread, std::ref(PP));

    t1.join();
    t2.join();
    t3.join();

    if(PP.get_won()) {
        std::cout << "Congratulations for winning" << std::endl;
        std::cout << "Your time: " << PP.get_time() << "seconds" << std::endl;
    }
    if(PP.get_over()) {
        std::cout << "You have exceeded the move limit. Game over!" << std::endl;
    }
    std::cout << "\rExit main thread\n";
    return 0;
}
