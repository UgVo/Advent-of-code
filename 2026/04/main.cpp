#include <algorithm>
#include <fstream>
#include <iostream>
#include <ostream>
#include <string>
#include <unordered_map>
#include <vector>

typedef std::vector<std::string> Input;

Input parseInput(std::string fileName);

size_t greyStar(Input input);
size_t goldStar(Input input);

int main(int, char *[]) {
    Input input = parseInput("input");
    std::cout << "res first star : " << greyStar(input) << std::endl;
    std::cout << "res second star : " << goldStar(input) << std::endl;
}

Input parseInput(std::string fileName) {
    std::ifstream file(fileName);
    std::string line;
    Input res;
    if (file.is_open()) {
        while (file.good()) {
            std::getline(file, line);
            std::vector<bool> row;
            if (!line.empty()) {
                res.push_back(line);
            }
        }
    }

    return res;
}

size_t greyStar(Input input) {
    size_t count = 0;
    for (auto line : input) {
        size_t i = 1;
        for (i = 1; i < line.size(); ++i) {
            bool flag = true;

            for (size_t j = 0; j < i; ++j) {
                size_t k = 1;
                char ref = line[j];
                while (k * i + j < line.size()) {
                    if (ref == '?' && line[k * i + j] != '?') {
                        ref = line[k * i + j];
                    }
                    if (line[k * i + j] != ref && line[k * i + j] != '?') {
                        flag = false;
                        break;
                    }
                    k++;
                }
            }

            if (flag) {
                break;
            } else {
            }
        }
        count += i;
    }

    return count;
}

size_t goldStar(Input input) {
    size_t count = 0;
    std::string full;
    for (auto line : input) {
        full += line;
    }

    size_t i = 1;
    for (i = 1; i < full.size(); ++i) {
        bool flag = true;

        for (size_t j = 0; j < i; ++j) {
            size_t k = 1;
            char ref = full[j];
            while (k * i + j < full.size()) {
                if (ref == '?' && full[k * i + j] != '?') {
                    ref = full[k * i + j];
                }
                if (full[k * i + j] != ref && full[k * i + j] != '?') {
                    flag = false;
                    break;
                }
                k++;
            }
        }

        if (flag) {
            break;
        }
    }
    count += i;

    return count;
}