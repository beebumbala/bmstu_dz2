#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include "nodes_and_methods.h"

Node::Node(int value): data(value), next(nullptr), prev(nullptr) {}

void NodeList::clear() {
    Node* curr = head;

    while (curr) {
        Node* temp = curr;
        curr = curr->next;
        delete temp;
        if (curr == head) {
            break;
        }
    }

    head = nullptr;
    tail = nullptr;
    size = 0;
}

void NodeList::init(int list_type, const std::vector<int>& elements) {
    clear();
    type = list_type;

    for (int value : elements) {
        add_element(value);
    }
}

void NodeList::add_element(int value) {
    Node* temp = new Node(value);

    if (!tail) {
        head = temp;
        tail = temp;

        if (type == 3 || type == 4) {
            temp->next = temp;
            if (type == 4) {
                temp->prev = temp;
            }
        }
    } else {
        switch (type) {
            case 1:
                tail->next = temp;
                tail = temp;
                break;
            case 2:
                temp->prev = tail;
                tail->next = temp;
                tail = temp;
                break;
            case 3:
                tail->next = temp;
                temp->next = head;
                tail = temp;
                break;
            case 4:
                tail->next = temp;
                temp->prev = tail;
                temp->next = head;
                head->prev = temp;
                tail = temp;
                break;
        }
    }
    ++size;
}

void NodeList::print() const {
    if (!head) {
        std::cout << "List is empty" << std::endl;
        return;
    }

    Node* curr = head;
    int c = 0;
    std::string del = (type == 1 || type == 3) ? " -> " : " <-> ";

    switch (type) {
        case 1:
        case 2:
            while (curr) {
                std::cout << curr->data;
                if (curr->next) std::cout << del;
                curr = curr->next;
            }
            std::cout << std::endl;
            break;

        case 3:
        case 4:
            do {
                // debug-moment std::cout << curr->prev->data << ' ' << curr->data << ' ' << curr->next->data << std::endl;
                std::cout << curr->data;
                if (c < size - 1) std::cout << del;
                curr = curr->next;
                c++;
            } while (c < size);
            std::cout << del << "..." << std::endl;
            break;
    }
}

std::vector<int> NodeList::find_by_value(int value) const {
    std::vector<int> res;

    if (!head) return res;

    Node* curr = head;
    int pos = 1;

    switch (type) {
        case 1:
        case 2:
            while (curr) {
                if (curr->data == value) {
                    res.push_back(pos);
                }
                curr = curr->next;
                pos++;
            }
            break;

        case 3:
        case 4:
            do {
                if (curr->data == value) {
                    res.push_back(pos);
                }
                curr = curr->next;
                pos++;
            } while (pos < size);
            break;
    }
    return res;
}

bool NodeList::delete_first(int value) {
    if (!head) return false;

    Node* current = head;
    Node* previous = nullptr;

    while (current && current->data != value) {
        previous = current;
        current = current->next;
        if (current == head) {
            return false;
        }
    }

    if (!current) return false;

    if (!previous) {
        head = head->next;
        if (!head) tail = nullptr;
        else if (type == 3 || type == 4) {
            tail->next = head;
            if (type == 4) head->prev = tail;
        }
    } else {
        previous->next = current->next;
        if (!previous->next || (current == tail && type == 4)) tail = previous;
        if ((type == 2 || type == 4) && current->next) {
            current->next->prev = previous;
        }
    }
    delete current;
    size--;
    return true;
}

int NodeList::delete_all(int value) {
    int count = 0;
    while (delete_first(value)) {
        count++;
    }
    return count;
}

std::string NodeList::get_type() const {
    switch (type) {
        case 1: return ">";
        case 2: return "<>";
        case 3: return ">0";
        case 4: return "<>0";
        default: return "Unknown";
    }
}

void NodeList::write_to_file(const std::string& filename) const {
    if (!head) {
        std::cout << "List is empty" << std::endl;
        return;
    }

    std::ofstream file(filename);
    if (!file.is_open()) {
        std::cout << "Error opening the file" << std::endl;
        return;
    }
    file << get_type() << std::endl;

    Node* curr = head;
    int count = 0;

    do {
        file << curr->data;
        if (count < size - 1) file << ",";
        curr = curr->next;
        count++;
    } while (count < size);

    file.close();
    std::cout << "Saved to " << filename << std::endl;
}

void NodeList::read_from_file(const std::string& filename) {
    if (head) {
        std::cout << "List already exists, clear it firstly" << std::endl;
        return;
    }

    std::ifstream fs(filename);
    if (!fs.is_open()) {
        std::cout << "Error opening the file" << std::endl;
        return;
    }
    std::string list_type;
    std::getline(fs, list_type);

    if (list_type == ">") type = 1;
    else if (list_type == "<>") type = 2;
    else if (list_type == ">0") type = 3;
    else if (list_type == "<>0") type = 4;
    else {
        std::cout << "Invalid list type" << std::endl;
        return;
    }

    std::string value;
    std::vector<int> elements;
    while (std::getline(fs, value, ',')) {
        try {
            elements.push_back(std::stoi(value));
        } catch (const std::invalid_argument& e) {
            std::cout << "Invalid number in list, try again: " << value << std::endl;
            return;
        }
    }
    fs.close();
    for (int el : elements) {
        add_element(el);
    }
    std::cout << "Successfully read, type of list: " << get_type() << std::endl;
}