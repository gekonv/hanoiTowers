//
// Created by honza on 27.09.2024.
//

#include "towers.h"

#include <condition_variable>
#include <iostream>
#include <mutex>
#include <vector>

towers::towers(int num) {
    over = false;
    quit = false;
    won = false;
    inputReady = true;
    numOfTowers = num;
    start = std::clock();
    moveCount = 0;
    time = 0;
}

void towers::input() {
    std::unique_lock<std::mutex> lock(mutex);
    std::vector<int>* from;
    std::vector<int>* to;
    inputCV.wait(lock, [this] { return !inputReady || get_quit() || get_won();});
    //user input from where to take disk from
    while(true) {
        std::cout << "Select from where (1 - 4), 'u' to undo turn or 'q' to quit: " << std::endl;
        char c = '\0';
        std::cin >> c;
        if(c == 'q') {
            set_quit(true);
            lock.unlock();
            inputCV.notify_all();
            return;
        }
        if (c == 'u') {
            undo();
            continue;
        }
        int index = c - '1';
        if (index >= 0 && index < numOfTowers) {
            //checks if the tower is empty or not
            if (towerList[index]->empty()) {
                std::cout << "Tower " << (index + 1) << " is empty." << std::endl;
            }
            else {
                from = towerList[index];
                break;
            }
        }
        else {
            std::cout << "Invalid input" << std::endl;
        }
    }
    //user input where to move the disk to
    while(true) {
        char n = '\0';
        std::cout << "Select to where (1 - 4), 'u' to undo turn or 'q' to quit: " << std::endl;
        std::cin >> n;
        if(n == 'q') {
            set_quit(true);
            break;
        }
        if (n == 'u') {
            undo();
            continue;
        }

        int index = n - '1';
        if (index >= 0 && index < numOfTowers) {
            //checks if the disk is smaller then the one placing on
            if (!towerList[index]->empty() && from->back() > towerList[index]->back()) {
                std::cout << "You can't place a wider disk on a thinner one." << std::endl;
                continue;
            }
            else {
                to = towerList[index];
                break;
            }
        }
        else {
            std::cout << "Invalid input" << std::endl;
        }
    }
    lock.unlock();
    if(!get_quit()) {
        moveCount++;
        inputReady = true;
        move_disk(from, to);
    }
    inputCV.notify_all();
}

void towers::display() {
    std::unique_lock<std::mutex> lock(mutex);
    inputCV.wait(lock, [this] { return inputReady || get_quit() || get_won();});
    std::cout << "\x1B[2J\x1B[H";
    if(won || quit) {
        inputReady = false;
        inputCV.notify_all();
        return;
    }
    std::cout << "Moves " << moveCount << "/20" << std::endl;
    for(int i = 5; i >= 0; i--) {
        std::string line = "";
        for(int t = 0; t < numOfTowers; ++t) {
            if(towerList[t]->size() > i) {
                line += disk_width((*towerList[t])[i]);
            }
            else {
                line += "     |     ";
            }
            if(t < numOfTowers - 1) {
                line += "  ";
            }
        }
        std::cout << line << std::endl;
    }
    inputReady = false;
    inputCV.notify_all();

}
void towers::compute() {
    if(won || quit) {
        return;
    }
    if (moveCount > 20) {
        set_over(true);
        set_quit(true);
        return;
    }
    bool emptyExceptRight = true;
    for(int i = 0; i < numOfTowers - 1; ++i) {
        if(!towerList[i]->empty()) {
            emptyExceptRight = false;
        }
    }
    if(emptyExceptRight) {
        time = static_cast<double>(((std::clock() - start) / (double) CLOCKS_PER_SEC));
        set_quit(true);
        set_won(true);
    }
}

std::string towers::disk_width(int width) {
    //draws the disks
    std::string res;
    switch (width) {
        case 1:
            res += "    -|-    ";
            break;
        case 2:
            res += "   --|--   ";
            break;
        case 3:
            res += "  ---|---  ";
            break;
        case 4:
            res += " ----|---- ";
            break;
        case 5:
            res += "-----|-----";
            break;
    }
    return res;
}
void towers::move_disk(std::vector<int>* from, std::vector<int>* to) {
    int tmp = from->back();
    from->pop_back();
    to->emplace_back(tmp);
    moveHistory.push_back({from, to});
}
void towers::undo() {
    //if there was no previous move then returns
    if (moveHistory.empty()) {
        std::cout << "No moves to undo!" << std::endl;
        return;
    }
    //reverts the last move
    auto lastMove = moveHistory.back();
    moveHistory.pop_back();
    int disk = lastMove.second->back();
    lastMove.second->pop_back();
    lastMove.first->emplace_back(disk);
    //displays the undo
    std::cout << "\x1B[2J\x1B[H";
    std::cout << "Moves " << moveCount << "/20" << std::endl;
    for(int i = 5; i >= 0; i--) {
        std::string line = "";
        for(int t = 0; t < numOfTowers; ++t) {
            if(towerList[t]->size() > i) {
                line += disk_width((*towerList[t])[i]);
            }
            else {
                line += "     |     ";
            }
            if(t < numOfTowers - 1) {
                line += "  ";
            }
        }
        std::cout << line << std::endl;
    }
}
double towers::get_time() const {
    return time;
}
void towers::set_over(const bool qq) {
    over = qq;
}
bool towers::get_over() const {
    return over;
}
void towers::set_won(const bool qq) {
    won = qq;
}
bool towers::get_won() const {
    return won;
}
void towers::set_quit(const bool qq) {
    quit = qq;
}
bool towers::get_quit() const {
    return quit;
}