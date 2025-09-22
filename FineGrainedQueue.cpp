#include "FineGrainedQueue.h"

// Конструктор
FineGrainedQueue::FineGrainedQueue() : head(nullptr), queue_mutex(new std::mutex()) {}

// Деструктор
FineGrainedQueue::~FineGrainedQueue() {
    std::lock_guard<std::mutex> lock(*queue_mutex);
    Node* current = head;
    while (current != nullptr) {
        Node* next_node = current->next;
        delete current;
        current = next_node;
    }
    delete queue_mutex;
}

// Вставка в конец (базовая)
void FineGrainedQueue::insert(int value) {
    Node* new_node = new Node(value);
    std::lock_guard<std::mutex> lock(*queue_mutex);

    if (head == nullptr) {
        head = new_node;
    }
    else {
        Node* current = head;
        current->node_mutex->lock();
        while (current->next != nullptr) {
            Node* next_node = current->next;
            next_node->node_mutex->lock();
            current->node_mutex->unlock();
            current = next_node;
        }
        current->next = new_node;
        current->node_mutex->unlock();
    }
}

// Новый метод: вставка в середину или конец по позиции
void FineGrainedQueue::insertIntoMiddle(int value, int pos) {
    Node* new_node = new Node(value);

    // Предполагается, что очередь не пуста
    std::lock_guard<std::mutex> lock(*queue_mutex);

    Node* current = head;
    current->node_mutex->lock();

    int index = 0;

    // Проходим по узлам, пока не достигнем нужной позиции или конца
    while (current->next != nullptr && index < pos) {
        Node* next_node = current->next;
        next_node->node_mutex->lock();

        // Если достигли нужной позиции для вставки
        if (index + 1 == pos) {
            new_node->next = next_node;
            current->next = new_node;
            next_node->node_mutex->unlock();
            current->node_mutex->unlock();
            return;
        }
        else {
            // Переходим дальше
            current->node_mutex->unlock();
            current = next_node;
            index++;
        }
    }

    // В случае, если достигли конца или pos больше длины, вставляем в конец
    current->next = new_node;
    current->node_mutex->unlock();
}

// Метод для вывода содержимого очереди
void FineGrainedQueue::print() {
    Node* current = head;
    while (current != nullptr) {
        std::cout << current->value << " -> ";
        current = current->next;
    }
    std::cout << "nullptr\n";
}