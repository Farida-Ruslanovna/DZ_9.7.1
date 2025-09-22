// DZ_29.7.1.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include "FineGrainedQueue.h"

int main() {
	
	setlocale(LC_ALL, "");
    // Создаем очередь
    FineGrainedQueue queue;

    // Вставляем начальные элементы
    queue.insert(10);
    queue.insert(20);
    queue.insert(30);

    // Вставляем в середину (например, на позицию 1)
    queue.insertIntoMiddle(15, 1);

    // Вставляем в конец, если pos больше длины (например, 10)
    queue.insertIntoMiddle(99, 10);

    // Выводим содержимое очереди
    queue.print();

    return 0;
}