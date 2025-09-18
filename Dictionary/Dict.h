#ifndef DICT_H
#define DICT_H
#include <string>
#include <iostream>

const std::string INSERT_AS_FIRST_ELEM = "INSERT_HEAD";
const std::string INSERT_AS_LAST_ELEM = "INSERT_TAIL";

const std::string ERROR_NEW_TAIL = "ERROR: you can't append this item as a new tail, because it is less than current tail";
const std::string ERROR_NEW_HEAD = "ERROR: you can't add this item as a new head, because it is bigger than current head";
const std::string ERROR_DELETION_NODE = "ERROR: you can't delete something by nullptr";
const std::string ERROR_REPLACING_NODES = "ERROR: you can't replace this item with the given one, because it destroys lexico-graphical sortion of dictionary";
const std::string ERROR_ADDING_WORD = "ERROR: you can't add this word to dictionary, because it is already in it";
const std::string ERROR_EMPTY_DICT = "ERROR: the dict is empty";
const std::string ERROR_FIRST_DICT_IS_EMPTY = "ERROR: the first dict is empty";
const std::string ERROR_SECOND_DICT_IS_EMPTY = "ERROR: the second dict is empty";

const std::string ERROR_BAD_ALLOC = "ERROR: can't give so much memory for dict";


template<class T>
class Dict
{
private:
    struct Node
    {
        T item_;
        Node* next_;
 
        Node(T item, Node* next = nullptr) : item_(item), next_(next) { }
    };

    int count_;
    Node* head_;
    Node* tail_;

    // Обмен содержимым между двумя списками
    void swap(Dict& other) noexcept;
    
    // Возвращает указатель на первый элемент списка
    Node* head() const { return head_; }

    // Возвращает указатель на последний элемент списка
    Node* tail() const { return tail_; }

    // Вставка узла в конец списка
    void insertTail(Node* x);

    // Вставка узла в начало списка
    void insertHead(Node* x); // (int item);

    // Удаление узла из списка
    void deleteNode(Node* x);

    // Поиск узла по значению
    Node* searchNode(const T item);
    
    //Поиск предыдущего узла по значению
    Node* searchPrevNode(const T item);
    
    // Замена значения в узле
    void replaceNode(Node* x, const T item);
    
    // Найти ноду, после которой вставим элемент
    Node* searchCorrPlace(Node* x);
    
    void insertNode(Node* x);
    
    void deleteNodes(const Dict* secondDict);
    
    void clearNodes();
    
public:

    // Конструктор по умолчанию - инициализация пустого списка
    Dict();

    // Конструктор копирования - создание копии списка
    Dict(const Dict& srcDict);

    // Оператор присваивания - копирование данных из другого списка
    Dict& operator=(const Dict& right);

    // Конструктор перемещения - перемещение данных из другого списка
    Dict(Dict&& other) noexcept;

    // Оператор перемещения - перемещение данных из другого списка
    Dict& operator=(Dict&& right) noexcept;

    // Получение количества элементов в списке
    int count() const { return count_; }

    // Получение значения первого элемента
    T headItem() const;
    T& headItem();

    // Получение значения последнего элемента
    T tailItem() const;
    T& tailItem();

    // Вставка элемента в начало списка
    void insertHead(const T item);

    // Вставка элемента в конец списка
    void insertTail(const T item);

    // Удаление первого элемента списка
    bool deleteHead();

    // Удаление последнего элемента списка
    bool deleteTail();

    // Удаление элемента по значению
    bool deleteItem(const T item);

    // Поиск элемента по значению
    bool searchItem(const T item);

    // Замена одного значения на другое
    void replaceItem(const T itemOld, const T itemNew);

    // Вывод всех элементов списка
    void outAll();
    
    // Вставить слово в словарь
    void insertItem(const T str);
    
    // Удалить слова из первого словаря, которые содержатся во втором
    void deleteItems(const Dict* secondDict);
    
    void clear();

    // Деструктор - освобождение памяти
    ~Dict();
};

#endif

