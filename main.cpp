#include <map>
#include <vector>
#include <sstream>
#include <iostream>
#include "nodes_and_methods.h"


void parse_arguments(int argc, char* argv[]);

NodeList list;

int main(int argc, char* argv[]) {
    try {
        parse_arguments(argc, argv);

        int action;
        do {
            std::cout << "\nActions:" << std::endl;
            std::cout << "1. Add element" << std::endl;
            std::cout << "2. Display list" << std::endl;
            std::cout << "3. Find element" << std::endl;
            std::cout << "4. Delete first in" << std::endl;
            std::cout << "5. Delete all ins" << std::endl;
            std::cout << "6. Clear list" << std::endl;
            std::cout << "7. Write to file" << std::endl;
            std::cout << "8. Read from file" << std::endl;
            std::cout << "0. Exit" << std::endl;
            std::cout << "Choose action: ";
            std::cin >> action;

            switch (action) {
                case 1: {
                    int el;
                    std::cout << "Enter element: ";
                    std::cin >> el;
                    list.add_element(el);
                    std::cout << "Successfully added" << std::endl;
                    break;
                }
                case 2:
                    list.print();
                    break;
                case 3: {
                    int value;
                    std::cout << "Enter value: ";
                    std::cin >> value;
                    std::vector<int> res = list.find_by_value(value);
                    if (res.empty()) {
                        std::cout << "Value not found" << std::endl;
                    } else {
                        std::cout << "Found at positions: ";
                        for (const auto &el : res) {
                            std::cout << el << " ";
                        }
                        std::cout << std::endl;
                    }
                    break;
                }
                case 4: {
                    int value;
                    std::cout << "Enter value: ";
                    std::cin >> value;
                    if (list.delete_first(value)) {
                        std::cout << "Successfully deleded" << std::endl;
                    } else {
                        std::cout << "Value not found" << std::endl;
                    }
                    break;
                }
                case 5: {
                    int value;
                    std::cout << "Enter value: ";
                    std::cin >> value;
                    int c = list.delete_all(value);
                    if (c == 0) {
                        std::cout << "Value not found" << std::endl;
                    }
                    std::cout << "Deleted " << c << " elements" << std::endl;
                    break;
                }
                case 6:
                    list.clear();
                    std::cout << "Successfully cleared" << std::endl;
                    break;
                case 7: {
                    std::string name;
                    std::cout << "Enter filename: ";
                    std::cin >> name;
                    list.write_to_file(name);
                    break;
                }
                case 8: {
                    std::string name;
                    std::cout << "Enter filename: ";
                    std::cin >> name;
                    list.read_from_file(name);
                    break;
                }
                case 0:
                    std::cout << "Stopping the program..." << std::endl;
                    break;
                default:
                    std::cout << "Invalid action" << std::endl;
            }
        } while (action != 0);
    }
    catch (const std::exception &e) {
        std::cout << "Error: " << e.what() << std::endl;
    }

    list.clear();
    return 0;
}

void parse_arguments(int argc, char* argv[]) {
    std::map<std::string, std::string> arguments;

    for (int i = 1; i < argc; i++) {
        std::string argument = argv[i];

        if (argument == "-t" && i + 1 < argc) {
            arguments["type"] = argv[++i];
        } else if (argument == "-c" && i + 1 < argc) {
            arguments["size"] = argv[++i];
        } else if (argument == "-e" && i + 1 < argc) {
            arguments["elements"] = argv[++i];
        } else {
            throw std::invalid_argument("Invalid argument: " + argument);
        }
    }

    if (arguments.find("type") == arguments.end()) throw std::invalid_argument("-t option is requered");
    if (arguments.find("size") == arguments.end()) throw std::invalid_argument("-c option is requered");
    if (arguments.find("elements") == arguments.end()) throw std::invalid_argument("-e option is requered");

    int type = std::stoi(arguments["type"]);
    if (type < 1 || type > 4) {
        throw std::invalid_argument("Wrong type (must be 1-4)");
    }

    int count = std::stoi(arguments["size"]);
    if (count <= 0) {
        throw std::invalid_argument("Wrong size");
    }
    std::vector<int> arr;
    std::stringstream ss(arguments["elements"]);
    std::string el;

    while (std::getline(ss, el, ',')) {
        arr.push_back(std::stoi(el));
    }

    if (arr.size() != count) {
        throw std::invalid_argument("Wrong number of elements");
    }

    list.init(type, arr);
}
