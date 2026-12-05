#include <math.h>

#include <algorithm>
#include <fstream>
#include <iostream>
#include <ostream>
#include <regex>
#include <set>
#include <string>
#include <vector>

struct Action {
    enum class Type { app, mul, div, rep, oct, rem, nothing };
    Type op;
    int val1;
    int val2;

    void applyAction(std::vector<int> &display) const {
        switch (op) {
            case Type::app:
                display.push_back(val1);
                break;
            case Type::mul: {
                size_t val = Action::from_vector(display);
                display = Action::to_vector(val * val1);
                break;
            }
            case Type::div: {
                size_t val = Action::from_vector(display);
                display = Action::to_vector(val / val1);
                break;
            }
            case Type::rep:
                if (display.empty() && val1 == 0) {
                    display.push_back(val2);
                } else {
                    std::replace(display.begin(), display.end(), val1, val2);
                }

                break;
            case Type::oct:
                to_oct(display);
                break;
            case Type::rem:
                if (!display.empty()) {
                    display.pop_back();
                }
                break;
            case Type::nothing:
                // Dont press any button
                break;

            default:
                break;
        }
    }

    static size_t from_vector(const std::vector<int> &display) {
        size_t res = 0;
        for (size_t i = 0; i < display.size(); ++i) {
            res += display[i] *
                   static_cast<int>(std::pow(10, static_cast<double>(display.size() - i - 1)));
        }
        return res;
    }

    static std::vector<int> to_vector(size_t number) {
        std::vector<int> res;
        while (number != 0) {
            res.push_back(number % 10);
            number = number / 10;
        }
        std::reverse(res.begin(), res.end());
        return res;
    }

    static void to_oct(std::vector<int> &display) {
        size_t number = from_vector(display);
        display.clear();
        while (number != 0) {
            display.push_back(number % 8);
            number = number / 8;
        }
        std::reverse(display.begin(), display.end());
    }
};

std::ostream &operator<<(std::ostream &os, const Action &action) {
    os << '[';
    switch (action.op) {
        case Action::Type::app:
            os << action.val1;
            break;
        case Action::Type::mul: {
            os << "*" << action.val1;
            break;
        }
        case Action::Type::div: {
            os << "/" << action.val1;
            break;
        }
        case Action::Type::rep:
            os << action.val1 << "->" << action.val2;
            break;
        case Action::Type::oct:
            os << "oct";
            break;
        case Action::Type::rem:
            os << "bksp";
            break;
        case Action::Type::nothing:
            os << " ";
            break;

        default:
            break;
    }
    os << ']';
    return os;
}

typedef std::vector<Action> Input;

Input parseInput(std::string fileName);

size_t greyStar(Input input);
size_t goldStar(Input input);

void findOut(std::vector<int> display, const Action &act, Input &input, std::set<size_t> &possibilities);

int main(int, char *[]) {
    Input input = parseInput("input");
    std::cout << "res first star : " << greyStar(input) << std::endl;
    std::cout << "res second star : " << goldStar(input) << std::endl;
}

Input parseInput(std::string fileName) {
    std::regex number("\\[(\\d+)\\]");
    std::regex operation("\\[([\\*/])(\\d+)\\]");
    std::regex replace("\\[(\\d+)->(\\d+)\\]");
    std::regex word("\\[([a-z]+)\\]");
    std::ifstream file(fileName);
    std::string line;
    Input res;

    if (file.is_open()) {
        while (file.good()) {
            std::getline(file, line);
            std::vector<bool> row;
            if (!line.empty()) {
                for (auto it = std::sregex_iterator(line.begin(), line.end(), number);
                     it != std::sregex_iterator(); ++it) {
                    std::smatch match = *it;
                    if (match.size() == 2) {
                        res.push_back({.op = Action::Type::app, .val1 = std::stoi(match[1].str())});
                    }
                }

                for (auto it = std::sregex_iterator(line.begin(), line.end(), operation);
                     it != std::sregex_iterator(); ++it) {
                    std::smatch match = *it;
                    if (match.size() == 3) {
                        int value = std::stoi(match[2].str());
                        switch (match[1].str()[0]) {
                            case '*':
                                res.push_back({.op = Action::Type::mul, .val1 = value});
                                break;

                            case '/':
                                res.push_back({.op = Action::Type::div, .val1 = value});
                                break;
                            default:
                                break;
                        }
                    }
                }

                for (auto it = std::sregex_iterator(line.begin(), line.end(), replace);
                     it != std::sregex_iterator(); ++it) {
                    std::smatch match = *it;
                    if (match.size() == 3) {
                        res.push_back({.op = Action::Type::rep,
                                       .val1 = std::stoi(match[1].str()),
                                       .val2 = std::stoi(match[2].str())});
                    }
                }

                for (auto it = std::sregex_iterator(line.begin(), line.end(), word);
                     it != std::sregex_iterator(); ++it) {
                    std::smatch match = *it;
                    if (match.size() == 2) {
                        Action::Type operation =
                            match[1].str() == "oct" ? Action::Type::oct : Action::Type::rem;
                        res.push_back({.op = operation});
                    }
                }
            }
        }
    }

    return res;
}

size_t greyStar(Input input) {
    size_t count = 0;
    std::set<size_t> possibilities;
    input.push_back({.op = Action::Type::nothing});

    for (auto first : input) {
        for (auto second : input) {
            for (auto third : input) {
                std::vector<int> display;
                first.applyAction(display);
                second.applyAction(display);
                third.applyAction(display);
                auto res = possibilities.emplace(Action::from_vector(display));
            }
        }
    }

    for (auto i : possibilities) {
        count += i;
    }
    return count;
}

size_t goldStar(Input input) {
    size_t count = 0;
    std::set<size_t> possibilities;
    std::vector<int> display;
    findOut(display, {.op = Action::Type::nothing}, input, possibilities);

    for (auto i : possibilities) {
        count += i;
    }

    return count;
}

void findOut(std::vector<int> display, const Action &act, Input &input, std::set<size_t> &possibilities) {
    act.applyAction(display);
    if (display.size() > 4) {
        return;
    } else {
        size_t value = Action::from_vector(display);
        auto res = possibilities.emplace(value);
        if (!res.second) {
            return;
        }
        for (auto &action : input) {
            findOut(display, action, input, possibilities);
        }
    }
    return;
}