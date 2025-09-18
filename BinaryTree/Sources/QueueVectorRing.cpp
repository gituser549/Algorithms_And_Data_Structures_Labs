

#include "QueueVectorRing.h"
#include <iostream>
#include "BinarySearchTree.h"

template<class T>
QueueVectorRing<T>::QueueVectorRing(const int& size) : head_(size / 2), tail_(size / 2), size_(size), factSize_(0)
{
    try
    {
        queue.resize(size);
    }
    catch (const std::length_error&)
    {
        throw QueueVectorRingWrongSize(DEFAULT_QUEUE_VECTOR_RING_WRONG_SIZE_ERROR);
    }
}

template<class T>
QueueVectorRing<T>::~QueueVectorRing() {};

template<class T>
bool QueueVectorRing<T>::isEmpty() { return !factSize_; };

template<class T>
void QueueVectorRing<T>::enQueue(const T& e)
{
    if (isEmpty())
    {
        queue[tail_] = e;
    }
    else if (factSize_ < size_)
    {
        tail_ = (tail_ + 1) % size_;
        queue[tail_] = e;
    }
    else
    {
        try
        {
            throw QueueVectorRingOverflow(DEFAULT_QUEUE_VECTOR_RING_OVERFLOW_ERROR);
        }
        catch (const QueueVectorRingOverflow& error)
        {
            
            try
            {
                queue.resize(size_ * 2);
            }
            catch (const std::length_error&)
            {
                throw QueueVectorRingOverflow(DEFAULT_QUEUE_VECTOR_RING_OVERFLOW_ERROR);
            }
            
            if (head_ > tail_)
            {
                int writeInd = 0;
                for (; (head_ + writeInd) < size_; writeInd++)
                {
                    queue[size_ + head_ + writeInd] = queue[head_ + writeInd];
                    queue[head_ + writeInd] = 0;
                }
                head_ = size_ + head_;
            }
            
            queue[++tail_] = e;
            size_ *= 2;
        }
        
    }
    
    factSize_++;
}

template<class T>
T QueueVectorRing<T>::deQueue()
{
    if (!factSize_)
    {
        throw QueueVectorRingUnderflow(DEFAULT_QUEUE_VECTOR_RING_UNDERFLOW_ERROR);
    }
    
    T returnValue = queue[head_];
    queue[head_] = 0;
    head_ = (head_ != tail_) ? head_ = (head_ + 1) % size_ : head_;
    factSize_--;

    
    return returnValue;
    
}


void testQueueVectorRing()
{
    QueueVectorRing<int>test;
    
    std::cout << "Let's enQueue from 0 to 24:" << "\n";
    for (int i = 0; i < 25; i++)
    {
        std::cout << i << " ";
        test.enQueue(i);
    }
    
    std::cout << "\nLet's see what we've got:\n";
    
    for (int i = 0; i < 25; i++)
    {
        std::cout << test.deQueue() << " ";
    }
    
    std::cout << "\n";
    
}

void testQueueVectorRingExceptions()
{
    QueueVectorRing<int>test;
    
    std::cout << "Let's enQueue from 0 to 24:" << "\n";
    for (int i = 0; i < 25; i++)
    {
        std::cout << i << " ";
        test.enQueue(i);
    }
    
    std::cout << "\nLet's see what we've got:\n";
    
    for (int i = 0; i < 25; i++)
    {
        std::cout << test.deQueue() << " ";
    }
    
    std::cout << "\nLet's deQueue an extra element (we don't have any more in queue):\n";
    
    try
    {
        std::cout << test.deQueue() << "\n";
    }
    catch (const QueueVectorRingUnderflow& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "We will give a negative initialization size for queue:\n";
    
    try
    {
        QueueVectorRing<int> queue(-1);
    }
    catch (const QueueVectorRingWrongSize& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "If you want to do the stress-memory test, type anything except 0:\n";
    bool flag = false;
    std::cin >> flag;
    
    if (flag)
    {
        try
        {
            for (unsigned int i = 0; i < 100000000000; i++)
            {
                test.enQueue(i);
            }
        }
        catch (const QueueVectorRingOverflow& error)
        {
            std::cerr << error.what() << "\n";
        }
    }
    
}

template class QueueVectorRing<int>;
template class QueueVectorRing<char>;
template class QueueVectorRing<BinarySearchTree<int>::Node*>;
