#pragma once

struct Node {
    int data;
    Node* next;
    Node* prev;
    Node(int value);
};

struct NodeList {
    Node* head = nullptr;
    Node* tail = nullptr;
    int size = 0;
    int type = 0;

    void clear();
    void init(int list_type, const std::vector<int>& elements);
    void add_element(int value);
    void print() const;
    std::vector<int> find_by_value(int value) const;
    bool delete_first(int value);
    int delete_all(int value);
    void write_to_file(const std::string& filename) const;
    void read_from_file(const std::string& filename);
    std::string get_type() const;
};
