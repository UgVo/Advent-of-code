#include <algorithm>
#include <fstream>
#include <iostream>
#include <ostream>
#include <string>
#include <unordered_map>
#include <vector>

typedef std::vector<std::vector<bool>> Input;
struct square {
    size_t top_left_row;
    size_t top_left_col;
    size_t size;
};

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
                for (auto c : line) {
                    switch (c) {
                        case '.':
                            row.push_back(false);
                            break;
                        case '#':
                            row.push_back(true);
                            break;

                        default:
                            break;
                    }
                }
                res.emplace_back(row);
            }
        }
    }

    return res;
}

size_t greyStar(Input input) {
    size_t count = 0;
    std::vector<square> square_list;
    for (size_t i = 0; i < input.size(); ++i) {
        auto current = input[i].begin();
        while (current != input[i].end()) {
            current = std::find(current, input[i].end(), true);
            if (current != input[i].end()) {
                size_t col_coord_left = std::distance(input[i].begin(), current);
                for (size_t x = col_coord_left + 1; x < input[i].size(); ++x) {
                    if (input[i][x]) {
                        size_t dx = x - col_coord_left;
                        int x_1 = x;
                        int y_1 = i + dx;
                        int x_2 = col_coord_left;
                        int y_2 = i + dx;

                        if ((y_1 < input.size()) && (x_1 >= 0) && (y_2 < input.size()) &&
                            (x_2 >= 0) && input[y_1][x_1] && input[y_2][x_2]) {
                            count++;
                        }
                    }
                }
                current++;
            }
        }
    }
    return count;
}

size_t goldStar(Input input) {
    size_t count = 0;
    for (size_t i = 0; i < input.size(); ++i) {
        auto current = input[i].begin();
        while (current != input[i].end()) {
            current = std::find(current, input[i].end(), true);
            if (current != input[i].end()) {
                size_t col_coord_left = std::distance(input[i].begin(), current);
                size_t y = i;
                for (size_t y = i; y < input.size(); ++y) {
                    for (size_t x = col_coord_left + 1; x < input[y].size(); ++x) {
                        if (input[y][x]) {
                            size_t dx = x - col_coord_left;
                            size_t dy = y - i;
                            int x_1 = x - dy;
                            int y_1 = y + dx;
                            int x_2 = col_coord_left - dy;
                            int y_2 = i + dx;

                            if ((y_1 < input.size()) && (x_1 >= 0) && (y_2 < input.size()) &&
                                (x_2 >= 0) && input[y_1][x_1] && input[y_2][x_2]) {
                                count++;
                            }
                        }
                    }
                }
                current++;
            }
        }
    }
    return count;
}