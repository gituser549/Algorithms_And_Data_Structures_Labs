
#ifndef BINARY_SEARCH_TREE_H
#define BINARY_SEARCH_TREE_H

#include <iostream>

const std::string ERROR_EMPTY_TREE = "ERROR: empty tree";
const std::string ERROR_CANT_ALLOC_SO_MUCH_MEMORY = "ERROR: can't allocate so much memory";

template <class T>
class BinarySearchTree
{
private:
    
    struct Node
    {
        T key_;
        Node* left_;
        Node* right_;
        Node* p_;
        // Конструктор узла
        Node(T key, Node* left = nullptr, Node* right = nullptr, Node* p = nullptr) : key_(key), left_(left), right_(right), p_(p) { };
        bool isNil() const;
    };

    Node* root_;
    
    void swap(BinarySearchTree<T>& src);
    // 1.2 Функция поиска адреса узла по ключу в бинарном дереве поиска
    Node* searchIterative (const T& key) const;
    // 4.2 Рекурсивная функция для вывода структуры дерева в выходной поток
    void output(std::ostream& out, Node* root) const;
    // 5.2 Рекурсивная функция определения количества узлов дерева
    int getNumberOfNodes(const Node* node) const;
    // 6.2 Рекурсивная функция определения высоты дерева
    int getHeight(const Node* node) const;
    // 8.2 Рекурсивная функция для инфиксного обхода узлов дерева.
    void inorderWalk(Node* node) const;
    // 3.2 Удаление элемента
    bool remove(const T& key);
    // Поиск максимума
    Node* getMax(Node* root) const;
    // Поиск минимума
    Node* getMin(Node* root) const;
    // Проверка, есть ли одинаковые ключи
    bool areAnyEqual(Node* current, bool flag) const;
    // Проверка, является ли узел листом
    //bool isNil() const;
    // Поиск родителя узла
    Node* searchIterativeParent(const T& key) const;
    
public:
    
    BinarySearchTree();// "по умолчанию" создает пустое дерево
    BinarySearchTree(const BinarySearchTree<T> & src) = delete;
    BinarySearchTree(BinarySearchTree<T>&& src) noexcept;
    BinarySearchTree <T>& operator= (const BinarySearchTree <T>& src) = delete;
    BinarySearchTree <T>& operator= (BinarySearchTree <T>&& src) noexcept;
    ~BinarySearchTree();
    // 1.1 Функция поиска по ключу в бинарном дереве поиска
    bool searchIterativeKey (const T& key) const;
    // 2 Вставка нового элемента в дерево: true, если элемент добавлен;
    // false, если элемент уже был
    bool insert(const T& key);
    // 3.1 Удаление элемента c заданным ключом, не нарушающее порядок элементов
    // true, если элемент удален; false, если элемента не было
    bool removeKey(const T& key);
    // 4.1 Вывод структуры (строкового изображения дерева) в выходной поток out,
    // использовать скобки, чтобы показать структуру дерева
    void output(std::ostream& out) const;
    // 5.1 Определение количества узлов дерева
    int getNumberOfNodes () const;
    // 6.1 Определение высоты дерева
    int getHeight() const;
    // 7 Инфиксный обход дерева (итеративный)
    void inorderWalkIterative () const;
    // 8.1 Инфиксный обход дерева (рекурсивный)
    void inorderWalk() const;
    // 9 Обход двоичного дерева по уровням (в ширину).
    void walkByLevels() const;
    // Проверка, есть ли одинаковые ключи
    bool areAnyEqualTree(BinarySearchTree<T>* chTree) const;
};

#endif
