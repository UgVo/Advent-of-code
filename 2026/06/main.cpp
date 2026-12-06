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

struct Node {
    size_t index = 0;
    std::set<size_t> neightbours;
};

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

typedef std::map<size_t, Node> Input;

Input parseInput(std::string fileName);

size_t greyStar(Input input);
size_t goldStar(Input input);

void constructGrid(std::vector<std::vector<std::shared_ptr<Node>>> &grid, const Input input);

int main(int, char *[]) {
    Input input = parseInput("input");
    std::cout << "res first star : " << greyStar(input) << std::endl;
    std::cout << "res second star : " << goldStar(input) << std::endl;
}

Input parseInput(std::string fileName) {
    std::ifstream file(fileName);
    std::string line;
    Input res;
    std::regex node_regex("(\\d+)");
    if (file.is_open()) {
        while (file.good()) {
            std::getline(file, line);
            std::vector<size_t> ids;
            if (!line.empty()) {
                for (auto it = std::sregex_iterator(line.begin(), line.end(), node_regex);
                     it != std::sregex_iterator(); ++it) {
                    ids.push_back(std::stoi(it->str()));
                }
                if (!ids.empty()) {
                    if (!res.contains(ids[0])) {
                        res.insert({ids[0], {.index = ids[0]}});
                    }

                    for (auto i : ids) {
                        if (i != ids[0]) {
                            res.at(ids[0]).neightbours.emplace(i);
                            if (!res.contains(i)) {
                                res.insert({i, {.index = i}});
                            }
                            res.at(i).neightbours.emplace(ids[0]);
                        }
                    }
                }
            }
        }
    }

    std::cout << res.size() << std::endl;

    return res;
}

void constructGrid(std::vector<std::vector<std::shared_ptr<Node>>> &grid, Input input) {
    // Find the first one with only two neighbours
    // place it on the top left corner
    // find both it neighbours and place them next to it (on its rigth and below)
    std::set<size_t> nodePlaced;
    std::list<Point> stack;
    size_t gridSize = sqrt(static_cast<double>(input.size()));
    grid.resize(gridSize);
    for (auto &it : grid) {
        it.resize(gridSize);
    }

    Node corner;
    Point currentPoint = {.x = 0, .y = 0};
    for (auto elem : input) {
        if (elem.second.neightbours.size() == 2) {
            corner = elem.second;
            break;
        }
    }

    // fill top and left borders first
    grid[0][0] = std::make_shared<Node>(input.at(corner.index));

    stack.push_back(currentPoint + Point{.x = 1, .y = 0});
    stack.push_back(currentPoint + Point{.x = 0, .y = 1});

    while (!stack.empty()) {
        currentPoint = stack.front();
        stack.pop_front();

        if (currentPoint.x >= gridSize || currentPoint.y >= gridSize) {
            continue;
        }

        size_t prevX;
        size_t prevY;
        Point incr;

        if (currentPoint.y == 0) {
            prevX = currentPoint.x - 1;
            prevY = currentPoint.y;
            incr = Point{.x = 1, .y = 0};
        } else if (currentPoint.x == 0) {
            prevX = currentPoint.x;
            prevY = currentPoint.y - 1;
            incr = Point{.x = 0, .y = 1};
        }

        auto &possibilities = grid[prevY][prevX]->neightbours;
        for (auto it : possibilities) {
            if (input.at(it).neightbours.size() <= 3) {
                grid[currentPoint.y][currentPoint.x] = std::make_shared<Node>(input.at(it));
                possibilities.erase(it);
                grid[currentPoint.y][currentPoint.x]->neightbours.erase(grid[prevY][prevX]->index);

                currentPoint += incr;
                stack.push_back(currentPoint);
                break;
            }
        }
    }

    // fill the rest now
    currentPoint = Point{.x = 0, .y = 0};
    stack.push_back(currentPoint + Point{.x = 1, .y = 1});
    while (!stack.empty()) {
        currentPoint = stack.front();
        stack.pop_front();

        if (currentPoint.x >= gridSize || currentPoint.y >= gridSize) {
            continue;
        }

        Point up = currentPoint + Point{.x = 0, .y = -1};
        Point left = currentPoint + Point{.x = -1, .y = 0};

        auto nodeUp = grid[up.y][up.x];
        auto nodeLeft = grid[left.y][left.x];

        std::set<size_t> intersection;
        std::set_intersection(nodeUp->neightbours.begin(), nodeUp->neightbours.end(),
                              nodeLeft->neightbours.begin(), nodeLeft->neightbours.end(),
                              std::inserter(intersection, intersection.begin()));

        if (intersection.size() == 1) {
            auto index = *intersection.begin();
            grid[currentPoint.y][currentPoint.x] = std::make_shared<Node>(input.at(index));

            nodeUp->neightbours.erase(index);
            grid[currentPoint.y][currentPoint.x]->neightbours.erase(nodeUp->index);

            nodeLeft->neightbours.erase(index);
            grid[currentPoint.y][currentPoint.x]->neightbours.erase(nodeLeft->index);

            stack.push_back(currentPoint + Point{.x = 1, .y = 0});
            stack.push_back(currentPoint + Point{.x = 0, .y = 1});
        }
    }

    std::cout << std::endl;
    for (auto row : grid) {
        for (auto cell : row) {
            if (cell) {
                std::cout << cell->index;
            } else {
                std::cout << "X";
            }
            std::cout << ";";
        }
        std::cout << std::endl;
    }
}

size_t greyStar(Input input) {
    size_t count = 0;

    std::vector<std::vector<std::shared_ptr<Node>>> grid;
    constructGrid(grid, input);

    auto gridSize = grid.size();

    return grid[(gridSize - 1) / 2][(gridSize - 1) / 2]->index;
}

size_t goldStar(Input input) {
    size_t count = 0;

    // Nop, did it by hand, my solution was just a rotation away from the rigth configuration of the
    // three points, so it was easy to count by hand
    // Might try to find a way to compute it programmatically thought

    return count;
}
