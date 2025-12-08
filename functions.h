#pragma once
#include <fstream>
#include <vector>
#include <string>
#include <random>
#include <ctime>

class ProgramTimer {
private:
    clock_t startTime;
    clock_t endTime;
    bool running;
public:
    ProgramTimer();

    void start();

    void stop();

    double getTime() const;
};


class Viselitsa {
    std::vector<std::string> words;
    std::string word;
    std::vector<char> letters;
    std::vector<char> openned;
public:
    std::vector<std::string> load_words(const std::string& filename);

    std::string rand_word(const std::vector<std::string>& words);

    std::vector<char> split_word(const std::string& word);

    std::vector<char> close_word(const std::vector<char>& letters);

    bool find_word(const std::vector<char>& letters,
        std::vector<char>& opened, int& attemps);

    int start_game();
};



int main_menu();