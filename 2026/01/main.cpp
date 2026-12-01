#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <unordered_map>
#include <vector>
#include <ostream>

typedef std::vector<std::pair<int, int>> Input; // ID , Quantity 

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
    std::unordered_map<int, int> item_map;
    Input res;
    if (file.is_open()) {
        while (file.good()) {
            std::getline(file, line);
            if (!line.empty()) {
                int index = atoi(line.c_str());
                std::cout << index << std::endl;
                if (item_map.contains(index)) {
                    int count = item_map.at(index);
                    item_map.at(index) = count +1;
                } else {
                    item_map.insert(std::make_pair(index, 1));
                }
            }
        }
    }

    std::copy(item_map.begin(), item_map.end(), std::back_inserter(res));
    std::sort(res.begin(), res.end(),
              [](std::pair<int, int> a, std::pair<int, int> b) {
                  return a.second > b.second;
              });

    return res;
}

size_t greyStar(Input input) {
    size_t number_to_keep = 3;
    size_t count = 1;
    for (size_t i = 0; i < number_to_keep; ++i) {
        count *= input[i].first;
    }
    return count;
}

size_t goldStar(Input input) {
    size_t number_to_keep = 3;
    size_t count = 1;
    for (size_t i = 0; i < number_to_keep; ++i) {
        count *= input[input.size() - 1 - i].first;
    }
    return count;
}