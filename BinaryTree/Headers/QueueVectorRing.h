

 
#ifndef QUEUE_VECTOR_RING_H
#define QUEUE_VECTOR_RING_H
 
#include "Queue.h"
#include <vector>
 

const int DEFAULT_SIZE = 3;
const std::string DEFAULT_QUEUE_VECTOR_RING_UNDERFLOW_ERROR = "ERROR: queue vector ring underflow";
const std::string DEFAULT_QUEUE_VECTOR_RING_OVERFLOW_ERROR = "ERROR: queue vector ring overflow";
const std::string DEFAULT_QUEUE_VECTOR_RING_WRONG_SIZE_ERROR = "ERROR: you've given a wrong size for queue vector ring";


 template<class T>
 class QueueVectorRing : Queue<T>
 {
 public:
     QueueVectorRing(const int& size = DEFAULT_SIZE);
     ~QueueVectorRing();
     QueueVectorRing(const QueueVectorRing&) = delete;
     QueueVectorRing(QueueVectorRing&&) = delete;
     QueueVectorRing& operator=(QueueVectorRing&&) = delete;
     QueueVectorRing& operator=(const QueueVectorRing&) = delete;
     void enQueue(const T& e); // Добавление элемента в очередь
     T deQueue(); // Удаление элемента из очереди
     bool isEmpty(); // Проверка очереди на пустоту
 private:
     int head_;
     int tail_;
     int size_;
     int factSize_;
     std::vector<T> queue;
 };
 
void testQueueVectorRing();
void testQueueVectorRingExceptions();

class QueueVectorRingUnderflow : public std::exception
{
private:
    const std::string errorMessage_;
public:
    QueueVectorRingUnderflow(const std::string errorMessage = DEFAULT_QUEUE_VECTOR_RING_UNDERFLOW_ERROR) : errorMessage_(errorMessage) {};
    const char* what() const noexcept override { return errorMessage_.c_str(); };
};


class QueueVectorRingOverflow : public std::exception
{
private:
    const std::string errorMessage_;
public:
    QueueVectorRingOverflow(const std::string errorMessage = DEFAULT_QUEUE_VECTOR_RING_OVERFLOW_ERROR) : errorMessage_(errorMessage) {};
    const char* what() const noexcept override { return errorMessage_.c_str(); };
};

class QueueVectorRingWrongSize : public std::exception
{
private:
    const std::string errorMessage_;
public:
    QueueVectorRingWrongSize(const std::string errorMessage = DEFAULT_QUEUE_VECTOR_RING_OVERFLOW_ERROR) : errorMessage_(errorMessage) {};
    const char* what() const noexcept override { return errorMessage_.c_str(); };
};

 #endif

