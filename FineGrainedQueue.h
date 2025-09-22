#ifndef FINEGRAINFQUEUE_H
#define FINEGRAINFQUEUE_H

#include "Node.h"
#include <mutex>
#include <iostream>

class FineGrainedQueue
{
public:
    Node* head;               // Указатель на первый узел очереди
    std::mutex* queue_mutex;  // Мьютекс для защиты всей очереди при вставке и освобождении

    // Конструктор
    FineGrainedQueue();
    // Деструктор
    ~FineGrainedQueue();

    // Методы
    void insert(int value);
    void insertIntoMiddle(int value, int pos);
    void print();
};

#endif