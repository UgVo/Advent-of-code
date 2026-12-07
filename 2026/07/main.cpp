#include <math.h>

#include <algorithm>
#include <fstream>
#include <iostream>
#include <list>
#include <ostream>
#include <regex>
#include <set>
#include <string>
#include <vector>

struct Point {
    int x = 0;
    int y = 0;

    Point operator+(const Point &other) {
        Point point;
        point.x = x + other.x;
        point.y = y + other.y;
        return point;
    }

    Point &operator+=(const Point &other) {
        x += other.x;
        y += other.y;
        return (*this);
    }
};

struct Location {
    enum class Type { relativ, between, absolut };

    std::string name;
    std::string other1;
    std::string other2;
    Point pos;

    Type type;
};

struct Input {
    std::vector<Location> absolut;
    std::list<Location> others;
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
    std::regex absolut("^([A-Z]+) is at (\\d+),(\\d+)$");
    std::regex relativ("^([A-Z]+) is ([\\+\\-]\\d+),([\\+\\-]\\d+) from ([A-Z]+)$");
    std::regex between("^([A-Z]+) is between ([A-Z]+) and ([A-Z]+)$");
    if (file.is_open()) {
        while (file.good()) {
            std::getline(file, line);
            std::vector<size_t> ids;
            if (!line.empty()) {
                for (auto it = std::sregex_iterator(line.begin(), line.end(), absolut);
                     it != std::sregex_iterator(); ++it) {
                    Location newLoc = {
                        .name = (*it)[1].str(),
                        .pos = {.x = std::stoi((*it)[2].str()), .y = std::stoi((*it)[3].str())},
                        .type = Location::Type::absolut};

                    res.absolut.emplace_back(newLoc);
                }

                for (auto it = std::sregex_iterator(line.begin(), line.end(), relativ);
                     it != std::sregex_iterator(); ++it) {
                    Location newLoc = {
                        .name = (*it)[1].str(),
                        .other1 = (*it)[4].str(),
                        .pos = {.x = std::stoi((*it)[2].str()), .y = std::stoi((*it)[3].str())},
                        .type = Location::Type::relativ};

                    res.others.emplace_back(newLoc);
                }

                for (auto it = std::sregex_iterator(line.begin(), line.end(), between);
                     it != std::sregex_iterator(); ++it) {
                    Location newLoc = {.name = (*it)[1].str(),
                                       .other1 = (*it)[2].str(),
                                       .other2 = (*it)[3].str(),
                                       .type = Location::Type::between};

                    res.others.emplace_back(newLoc);
                }
            }
        }
    }

    return res;
}

size_t greyStar(Input input) {
    size_t count = 0;
    bool foundShovel = false;
    bool foundBarrel = false;

    std::map<std::string, Point> map;
    for (auto &it : input.absolut) {
        map.emplace(it.name, it.pos);
    }

    while (!input.others.empty() && !foundShovel && !foundBarrel) {
        Location current = input.others.front();
        // std::cout << "Current : " << current.name << std::endl;
        input.others.pop_front();
        switch (current.type) {
            case Location::Type::relativ:
                if (map.contains(current.other1)) {
                    Point other = map.at(current.other1);
                    map.emplace(current.name, current.pos + other);
                    if (current.name == "SHOVEL") {
                        std::cout << "SHOVEL : " << map[current.name].x << "," <<  map[current.name].y << std::endl;
                        foundShovel = true;
                    } else if (current.name == "X") {
                        std::cout << "X : " << map[current.name].x << "," <<  map[current.name].y << std::endl;
                        foundBarrel = true;
                    }
                } else {
                    input.others.emplace_back(current);
                }
                break;
            case Location::Type::between:
                if (map.contains(current.other1) && map.contains(current.other2)) {
                    Point other1 = map.at(current.other1);
                    Point other2 = map.at(current.other2);
                    map.emplace(current.name, Point{.x=(other1.x + other2.x)/2, .y=(other1.y + other2.y)/2});
                    if (current.name == "SHOVEL") {
                        std::cout << "SHOVEL : " << map[current.name].x << "," << map[current.name].y << std::endl;
                        foundShovel = true;
                    } else if (current.name == "X") {
                        std::cout << "X : " << map[current.name].x << "," <<  map[current.name].y << std::endl;
                        foundBarrel = true;
                    }
                } else {
                    input.others.emplace_back(current);
                }
                break;

            default:
                break;
        }
    }

    // for (auto &it : map) {
    //     std::cout << it.first << " (" << it.second.x << "," << it.second.y << ")" << std::endl;
    // }

    return count;
}

size_t goldStar(Input input) {
    size_t count = 0;

    return count;
}
