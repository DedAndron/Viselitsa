#include "functions.h"
#include <iostream>

static int choice() {
	int userChoice = 0;
	std::cout << "\nSelect a function: ";
	std::cin >> userChoice;
	return userChoice;
}

ProgramTimer::ProgramTimer()
{
	startTime = 0;
	endTime = 0;
	running = false;
}

void ProgramTimer::start()
{
	running = true;
	startTime = clock();
}

void ProgramTimer::stop()
{
	if (running) {
		endTime = clock();
		running = false;
	}
}

double ProgramTimer::getTime() const
{
	if (running) {
		return double(clock() - startTime) / CLOCKS_PER_SEC;
	}
	else
		return double(endTime - startTime) / CLOCKS_PER_SEC;
}

static std::ostream& operator<<(std::ostream& os, const std::vector<char>& v)
{
	for (size_t i = 0; i < v.size(); ++i) {
		os << v[i];
		if (i + 1 < v.size())
			os << ' ';
	}
	return os;
}

std::vector<std::string> Viselitsa::load_words(const std::string& filename)
{
	std::ifstream file;
	std::string patch = filename;
	file.open(patch);
	if (file.is_open()) {
		std::vector<std::string> words_list;
		std::string word;
		while (file >> word) {
			words_list.push_back(word);
		}
		return words_list;
		file.close();
	}
	else {
		std::cerr << "Failed to open file: " << filename << std::endl;
	}
}

std::string Viselitsa::rand_word(const std::vector<std::string>& words) {
    if (words.empty()) return "";
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, words.size() - 1);
    return words[dis(gen)];
}

std::vector<char> Viselitsa::split_word(const std::string& word)
{
	std::vector<char>letters_list;
	for (int i = 0; i < word.size(); i++) {
		letters_list.push_back(word[i]);
	}
	return letters_list;
}
std::vector<char> Viselitsa::close_word(const std::vector<char>& letters) {
	std::vector<char>open;
	open.resize(letters.size(), '_');
	return open;
}

bool Viselitsa::find_word(const std::vector<char>& letters, std::vector<char>& openned, int& attempts)
{
	char let;
	std::cout << "\nEnter letter:" << std::endl;
	std::cin >> let;
	bool found = false;
	for (size_t i = 0; i < letters.size(); ++i) {
		if (letters[i] == let) {
			openned[i] = let;
			found = true;
		}
	}
	if (found) {
		std::cout << "\nThere is a leter" << std::endl;
	}
	else {
		std::cout << "\nThere is no leter" << std::endl;
		--attempts;
	}

	return found;
}

int Viselitsa::start_game()
{
	ProgramTimer gameTimer;
	gameTimer.start();
	std::vector<std::string> words = load_words("dictionary.txt");
	if (words.empty()) {
		std::cerr << "File is empty or dont found. Close game." << std::endl;
		return 1;
	}
	int attempts = 6;
	std::string word = rand_word(words);
	std::vector<char> letters = split_word(word);
	std::vector<char> openned = close_word(letters);
	do {
		std::cout << openned << "            " << "Atempts: " << attempts << std::endl;
		find_word(letters, openned, attempts);
	} while (attempts != 0 && openned != letters);
	if (openned == letters && attempts != 0) {
		std::cout << "\nGreat Job! You Win" << std::endl << "Hidden word: " << word << std::endl;
	}
	else {
		std::cout << "\nYou Loose" << std::endl << "Hidden word: " << word << std::endl;
	}
	gameTimer.stop();
	std::cout << "Game time: " << gameTimer.getTime() << " sec.\n";
	main_menu();
	return 0;
}

int main_menu()
{
	Viselitsa v;
	int userChoice = 0;
	do {
		std::cout << "\n=== Game menu ===" << std::endl;
		std::cout << "1. Start" << std::endl;
		std::cout << "2. Exit" << std::endl;
		int userChoice = choice();
		switch (userChoice) {
		case 1:
			std::cout << std::endl;
			v.start_game();
			break;
		case 2:
			return 1;
		default:
			std::cout << std::endl;
			std::cout << "Invalid choice!" << std::endl;
		};
	} while (userChoice != 2);
	return 0;
}


