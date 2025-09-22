#ifndef NODE_H
#define NODE_H

#include <mutex>

// Структура узла очереди
struct Node
{
    int value;             // Значение, хранимое в узле
    Node* next;            // Указатель на следующий узел
    std::mutex* node_mutex; // Мьютекс для защиты этого узла

    // Конструктор узла
    Node(int val);
    // Деструктор узла
    ~Node();
};

#endif