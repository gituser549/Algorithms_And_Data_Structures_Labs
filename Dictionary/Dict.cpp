#include "Dict.h"
#include <iostream>


// Dict.cpp - Реализация класса двусвязного списка

// Конструктор по умолчанию - инициализация пустого списка


template<class T>
Dict<T>::Dict() : count_(0), head_(nullptr), tail_(nullptr) {};
 
// Конструктор копирования - создание копии списка
template<class T>
Dict<T>::Dict (const Dict& srcDict): count_(0), head_(nullptr), tail_(nullptr)
{
    insertHead(new Node(srcDict.head_->item_));
    Node* curNode = srcDict.head_->next_;
    while (curNode != nullptr)
    {
        insertTail(new Node(curNode->item_));
        curNode = curNode->next_;
    }
}

// Обмен данными между двумя списками (эффективная операция swap)
template<class T>
void Dict<T>::swap(Dict& other) noexcept
{
    std::swap(head_, other.head_);
    std::swap(tail_, other.tail_);
    std::swap(count_, other.count_);
}

// Оператор присваивания - копирование данных из другого списка
template<class T>
Dict<T>& Dict<T>::operator=(const Dict& right)
{
    if (this != &right) {
        Dict temp(right);  // Создаем временный список
        swap(temp);        // Обмениваем содержимое
    }                    // Временный список будет уничтожен после завершения
    return *this;
}

// Конструктор перемещения - перемещение данных из другого списка
template<class T>
Dict<T>::Dict(Dict&& other) noexcept :
    head_(other.head_),
    tail_(other.tail_),
    count_(other.count_)
{
    other.head_ = nullptr;
    other.tail_ = nullptr;
    other.count_ = 0;
}

// Оператор перемещения - перемещение данных из другого списка
template<class T>
Dict<T>& Dict<T>::operator=(Dict&& right) noexcept
{
    if (this != &right)
    {
        swap(right);
    }
    return *this;
}

// Вставка узла в конец списка
template<class T>
void Dict<T>::insertTail(Node* x)
{
    
    
    if (head_ != nullptr)
    {
        if (x->item_ > tail_->item_)
        {
            tail_->next_ = x;
        }
        else
        {
            delete x;
            throw std::logic_error(ERROR_NEW_TAIL);
        }
    }
    else
    {
        head_ = x;
    }
    tail_ = x;
    count_++;
    
    // TODO: Реализовать добавление элемента в конец списка
}

// Вставка узла в начало списка
template<class T>
void Dict<T>::insertHead(Node* x)
{
    if (head_ == nullptr)
    {
        tail_ = x;
    }
    else
    {
        if (x->item_ < head_->item_)
        {
            x->next_ = head_;
        }
        else
        {
            delete x;
            throw std::logic_error(ERROR_NEW_HEAD);
        }
    }
    head_ = x;
    count_++;
}
 

// Удаление узла из списка
template<class T>
void Dict<T>::deleteNode(Node* x)
{
    if (x == nullptr)
    {
        throw std::logic_error(ERROR_DELETION_NODE);
    }
    
    if (x == head_ || x == tail_)
    {
        if (x == head_)
        {
            head_ = head_->next_;
        }
        if (x == tail_)
        {
            tail_ = searchPrevNode(tail_->item_);
            if (tail_)
            {
                tail_->next_ = nullptr;
            }
        }
    }
    else
    {
        Node* prevNodePtr = searchPrevNode(x->item_);
        Node* nextNodePtr = x->next_;
        
        if (prevNodePtr)
        {
            prevNodePtr->next_ = nextNodePtr;
        }
    }
    
    delete x;  // Удаляем узел
    count_--;   // Уменьшаем количество элементов в списке

}

// Поиск узла по значению
template<class T>
Dict<T>::Node* Dict<T>::searchNode(const T item)
{
    Node* x = head_;
    while (x != nullptr && x->item_ != item)
    {
        x = x->next_;
    }
    return x;
}

//Поиск предыдущего узла по значению
template<class T>
Dict<T>::Node* Dict<T>::searchPrevNode(const T item)
{
    if (count_ < 2 || head_->item_ == item)
    {
        return nullptr;
    }
    Node* x = head_;
    while (x->next_ != nullptr && x->next_->item_ != item)
    {
        x = x->next_;
    }
    return x;
}

// Замена значения в узле
template<class T>
void Dict<T>::replaceNode(Dict<T>::Node* x, const T item)
{
    if (searchPrevNode(x->item_)->item_ < item && x->next_->item_ > item)
    {
        x->item_ = item;
    }
    else
    {
        throw std::logic_error(ERROR_REPLACING_NODES);
    }
    // TODO: Реализовать замену значения в узле
}

template<class T>
Dict<T>::Node* Dict<T>::searchCorrPlace(Node* x)
{
    
    Node* curNode = head_;
    
    while (curNode != nullptr && x->item_ > curNode->item_)
    {
        curNode = curNode->next_;
    }
    
    if (curNode != nullptr && x->item_ == curNode->item_)
    {
        delete x;
        throw std::overflow_error(ERROR_ADDING_WORD);
    }
    else
    {
        return curNode;
    }
    
}

template<class T>
void Dict<T>::insertNode(Node* x)
{
    Node* borderNode = searchCorrPlace(x);
    
    if (borderNode == head_ || !count_)
    {
        insertHead(x);
    }
    else if (!borderNode && head_)
    {
        insertTail(x);
    }
    else
    {
        
        Node* prevNode = searchPrevNode(borderNode->item_);
        prevNode->next_ = x;
        x->next_ = borderNode;
        
        count_++;
    }
     
}

// Удалить аналогичные ноды из первого словаря нодам из второго
template<class T>
void Dict<T>::deleteNodes(const Dict<T>* secondDict)
{
    
    if (secondDict == this)
    {
        this->clear();
        return;
    }
    
    Node* secDictNodePtr = secondDict->head_;
    while (secDictNodePtr != nullptr)
    {
        Node* firDictNodePtr = head_;
        while (firDictNodePtr != nullptr && (firDictNodePtr->item_ <= secDictNodePtr->item_))
        {
            Node* checkingNodePtr = firDictNodePtr;
            firDictNodePtr = firDictNodePtr->next_;
            
            if (checkingNodePtr->item_ == secDictNodePtr->item_)
            {
                deleteNode(checkingNodePtr);
            }
        }
        secDictNodePtr = secDictNodePtr->next_;
    }
}

// Очистить словарь
template<class T>
void Dict<T>::clearNodes()
{
    Node* curNode = head_;
    Node* forDel = curNode;
    while (curNode != nullptr)
    {
        curNode = curNode->next_;
        deleteNode(forDel);
        forDel = curNode;
    }
}

// Получение значения первого элемента
template<class T>
T Dict<T>::headItem() const
{
    if (head_ != nullptr) {
        return head_->item_;
    }
    throw std::length_error(ERROR_EMPTY_DICT);
}

template<class T>
T& Dict<T>::headItem()
{
    if (head_ != nullptr) {
        return head_->item_;
    }
    throw std::length_error(ERROR_EMPTY_DICT);
}

// Получение значения последнего элемента
template<class T>
T Dict<T>::tailItem() const
{
    if (tail_ != nullptr) {
        return tail_->item_;
    }
    throw std::length_error(ERROR_EMPTY_DICT);
}

template<class T>
T& Dict<T>::tailItem()
{
    if (tail_ != nullptr) {
        return tail_->item_;
    }
    throw std::length_error(ERROR_EMPTY_DICT);
}

// Вставка значения в начало списка
template<class T>
void Dict<T>::insertHead(const T item)
{
    insertHead(new Node(item));  // Создаем новый узел и вставляем его в начало
}

// Вставка значения в конец списка
template<class T>
void Dict<T>::insertTail(const T item)
{
    insertTail(new Node(item));  // Создаем новый узел и вставляем его в конец
}

// Удаление первого элемента списка
template<class T>
bool Dict<T>::deleteHead()
{
    if (head_ == nullptr) {
        return false;  // Список пуст, нечего удалять
    }
    deleteNode(head_);
    return true;  // Удаление успешно
}

// Удаление последнего элемента списка
template<class T>
bool Dict<T>::deleteTail()
{
    if (tail_ == nullptr)
    {
        return false;
    }
    deleteNode(tail_);
    // TODO: Реализовать удаление последнего элемента списка
    return true;
}

// Удаление элемента по значению
template<class T>
bool Dict<T>::deleteItem(const T item)
{
    if (searchNode(item) == nullptr)
    {
        return false;
    }
    deleteNode(searchNode(item));
    // TODO: Реализовать удаление элемента по значению
    return true;
}

// Поиск элемента по значению
template<class T>
bool Dict<T>::searchItem(const T item)
{
    return (searchNode(item) != nullptr);  // Возвращаем true, если элемент найден
}

// Замена одного значения на другое
template<class T>
void Dict<T>::replaceItem(const T itemOld, const T itemNew)
{
    replaceNode(searchNode(itemOld), itemNew);
    // TODO: Реализовать замену значения в списке
}

// Вывод всех элементов списка
template<class T>
void Dict<T>::outAll()
{
    Node* current = head_;
    std::cout << count() << ": ";
    while (current != nullptr)
    {
        std::cout << current->item_ << " ";  // Выводим значение текущего элемента
        current = current->next_;  // Переходим к следующему элементу
    }
    if (!head_)
    {
        std::cout << "You gave an empty dict" << "\n";
    }
    std::cout << std::endl;
}

// Вставить слово в словарь
template<class T>
void Dict<T>::insertItem(const T str)
{
    insertNode(new Node(str));
}

template<class T>
void Dict<T>::deleteItems(const Dict* secondDict)
{
    if (count_ < 1)
    {
        throw std::length_error(ERROR_FIRST_DICT_IS_EMPTY);
    }
    else if (secondDict->count_ < 1)
    {
        throw std::length_error(ERROR_SECOND_DICT_IS_EMPTY);
    }
    else
    {
        deleteNodes(secondDict);
    }
}

template<class T>
void Dict<T>::clear()
{
    if (!count_)
    {
        throw std::length_error(ERROR_EMPTY_DICT);
    }
    clearNodes();
}

// Деструктор - освобождение памяти
template<class T>
Dict<T>::~Dict()
{
    Node* current = nullptr;
    Node* next = head_;
    while (next != nullptr)
    {
        current = next;
        next = next->next_;  // Переходим к следующему элементу
        delete current;  // Удаляем текущий элемент
    }
}

template class Dict<int>;
template class Dict<float>;
template class Dict<std::string>;
