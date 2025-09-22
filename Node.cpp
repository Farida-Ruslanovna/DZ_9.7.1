#include "Node.h"

// Реализация конструктора
Node::Node(int val) : value(val), next(nullptr), node_mutex(new std::mutex()) {}

// Реализация деструктора
Node::~Node() {
    delete node_mutex; // Освобождение памяти мьютекса
}