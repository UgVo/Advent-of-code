#include <algorithm>
#include <fstream>
#include <iostream>
#include <ostream>
#include <string>
#include <unordered_map>
#include <vector>

typedef std::vector<int> Input;  // ID , Quantity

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
            if (!line.empty()) {
                for (auto c : line) {
                    switch (c) {
                        case 'r':
                            res.push_back(0);
                            break;
                        case 'o':
                            res.push_back(1);
                            break;
                        case 'y':
                            res.push_back(2);
                            break;
                        case 'g':
                            res.push_back(3);
                            break;
                        case 'b':
                            res.push_back(4);
                            break;
                        case 'v':
                            res.push_back(5);
                            break;
                        default:
                            break;
                    }
                }
            }
        }
    }

    return res;
}

size_t greyStar(Input input) {
    int current = 0;
    size_t count = 0;
    for (auto instruct : input) {
        if (instruct == current) {
            count += 6;
        } else if (instruct > current) {
            count += instruct - current;
        } else {  // instruct < current
            count += 6 - (current - instruct);
        }
        current = instruct;
    }
    return count;
}

size_t goldStar(Input input) {
    int current = 0;
    size_t count = 0;
    std::vector<int> actual_program;
    while (!input.empty()) {
        for (int i = 0; i < 6; ++i) {
            int best_instruct_candidate = (current - i) % 6;
            if (best_instruct_candidate < 0) {
                best_instruct_candidate += 6;
            }
            auto it = std::find(input.begin(), input.end(), best_instruct_candidate);
            if (it != input.end()) {
                auto instruct = (*it);
                if (instruct == current) {
                    count += 6;
                } else if (instruct > current) {
                    count += instruct - current;
                } else {  // instruct < current
                    count += 6 - (current - instruct);
                }
                current = instruct;
                actual_program.push_back(instruct);

                input.erase(it);
                break;
            }
        }
    }

    return count;
}