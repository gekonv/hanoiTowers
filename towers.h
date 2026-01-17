//
// Created by honza on 27.09.2024.
//

#ifndef TOWERS_H
#define TOWERS_H
#include <condition_variable>
#include <mutex>
#include <string>
#include <vector>

class towers {
    public:
        /*
         * constructor
         */
        towers(int num);
        /*
         * input thread
         */
        void input();
        /*
         * display thread
         */
        void display();
        /*
         * computing thread
         */
        void compute();
        std::string disk_width(int width);
        // function to move disks
        void move_disk(std::vector<int>* from, std::vector<int>* to);
        // function to undo previous move
        void undo();
        // function to get needed time to finish game
        double get_time() const;
        void set_over(bool qq);
        bool get_over() const;
        void set_won(bool qq);
        bool get_won() const;
        void set_quit(bool qq);
        bool get_quit() const;
    private:
        bool over;
        double time;
        int moveCount;
        int numOfTowers;
        bool quit;
        bool won;
        bool inputReady;
        std::clock_t start;
        std::condition_variable inputCV;
        std::mutex mutex;
        std::vector<int> tower1 = {3,2,1};
        std::vector<int> tower2 = {};
        std::vector<int> tower3 = {};
        std::vector<int> tower4 = {};
        std::vector<int>* towerList[4] = {&tower1, &tower2, &tower3, &tower4};
        std::vector<std::pair<std::vector<int>*, std::vector<int>*>> moveHistory;

};


#endif //TOWERS_H
