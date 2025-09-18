

#include "BinarySearchTree.h"
#include "QueueVectorRing.h"
#include "StackList.h"

template <class T>
T max(T arg1, T arg2)
{
    return (arg1 >= arg2) ? arg1 : arg2;
}

template <class T>
T min(T arg1, T arg2)
{
    return (arg1 < arg2) ? arg1 : arg2;
}

template <class T>
BinarySearchTree<T>::BinarySearchTree() : root_(nullptr) {};

template <class T>
BinarySearchTree<T>::~BinarySearchTree()
{
    Node* current = nullptr;
    QueueVectorRing<Node*> queue;
    
    if (root_)
    {
        current = root_;
        queue.enQueue(current);
    }
    
    while (!queue.isEmpty())
    {
        current = queue.deQueue();
        if (current->left_)
        {
            queue.enQueue(current->left_);
        }
        if (current->right_)
        {
            queue.enQueue(current->right_);
        }
        delete current;
    }
}

template <class T>
BinarySearchTree<T>::BinarySearchTree(BinarySearchTree<T>&& src) noexcept :
    root_(src.root_)
{
    src.root_ = nullptr;
}

template <class T>
void BinarySearchTree<T>::swap(BinarySearchTree<T>& src)
{
    std::swap(root_, src.root_);
}

template <class T>
BinarySearchTree<T>& BinarySearchTree<T>::operator=(BinarySearchTree<T>&& src) noexcept
{
    if (this != &src)
    {
        BinarySearchTree<T> temp(std::move(src));
        swap(temp);
    }
    return *this;
}

template <class T>
bool BinarySearchTree<T>::searchIterativeKey(const T& key) const
{
    return searchIterative(key);
}

template <class T>
BinarySearchTree<T>::Node* BinarySearchTree<T>::searchIterative(const T& key) const
{

    Node* current = root_;
    
    while (current)
    {
        if (current->key_ == key)
        {
            return current;
        }
        else if (current->key_ > key)
        {
            current = current->left_;
        }
        else if (current->key_ < key)
        {
            current = current->right_;
        }
    }
    
    return nullptr;
    
}

template <class T>
BinarySearchTree<T>::Node* BinarySearchTree<T>::searchIterativeParent(const T& key) const
{

    Node* current = root_;
    Node* prevNode = nullptr;
    
    while (current)
    {
        if (current->key_ == key)
        {
            return prevNode;
        }
        else if (current->key_ > key)
        {
            prevNode = current;
            current = current->left_;
        }
        else if (current->key_ < key)
        {
            prevNode = current;
            current = current->right_;
        }
    }
    
    return nullptr;
    
}

template <class T>
bool BinarySearchTree<T>::insert(const T& key)
{
    
    bool endQuality = false;
    
    if (searchIterative(key))
    {
        return endQuality;
    }
    
    if (!root_)
    {
        try
        {
            root_ = new Node(key);
        }
        catch (const std::bad_alloc&)
        {
            throw std::length_error(ERROR_CANT_ALLOC_SO_MUCH_MEMORY);
        }
        endQuality = true;
    }
    
    Node* current = root_;
    
    while (!endQuality)
    {
        if (current->key_ > key)
        {
            if (current->left_)
            {
                current = current->left_;
            }
            else
            {
                try
                {
                    current->left_ = new Node(key);
                }
                catch (const std::bad_alloc&)
                {
                    throw std::length_error(ERROR_CANT_ALLOC_SO_MUCH_MEMORY);
                }
                current->left_->p_ = current;
                endQuality = true;
            }
        }
        else if (current->key_ < key)
        {
            if (current->right_)
            {
                current = current->right_;
            }
            else
            {
                try
                {
                    current->right_ = new Node(key);
                }
                catch (const std::bad_alloc&)
                {
                    throw std::length_error(ERROR_CANT_ALLOC_SO_MUCH_MEMORY);
                }
                current->right_->p_ = current;
                endQuality = true;
            }
        }
    }
    
    return endQuality;
}

template <class T>
bool BinarySearchTree<T>::removeKey(const T& key)
{
    return remove(key);
}


template <class T>
bool BinarySearchTree<T>::remove(const T& key)
{
    Node* toRemove = searchIterative(key);
    
    if (!toRemove)
    {
        return false;
    }

    Node* toRemoveParent = searchIterativeParent(toRemove->key_);
    
    if (toRemove->isNil())
    {
        if (toRemove == root_)
        {
            root_ = nullptr;
        }
        else
        {
            (toRemove == toRemoveParent->left_) ? toRemoveParent->left_ = nullptr : toRemoveParent->right_ = nullptr;
        }
    }
    else
    {
        Node* nodeExchange = (toRemove->left_) ? getMax(toRemove->left_) : getMin(toRemove->right_);
        Node* nodeExchangeParent = searchIterativeParent(nodeExchange->key_);
        
        // смена указателя на узел-на-замену у его родителя
        if (nodeExchangeParent == toRemove)
        {
            (nodeExchange == getMax(toRemove->left_)) ? nodeExchangeParent->left_ = nullptr : nodeExchangeParent->right_ = nullptr;
        }
        else
        {
            (nodeExchange == getMax(toRemove->left_)) ? nodeExchangeParent->right_ = nodeExchange->left_ : nodeExchangeParent->left_ = nodeExchange->right_;
        }
        
        
        nodeExchange->p_ = toRemoveParent;
        nodeExchange->left_ = toRemove->left_;
        nodeExchange->right_ = toRemove->right_;
        
        // указатель у родителя удаляемого элемента на новый элемент (появившийся вместо удаляемого)
        if (toRemove == root_)
        {
            root_ = nodeExchange;
        }
        else
        {
            (toRemove == toRemoveParent->left_) ? toRemoveParent->left_ = nodeExchange : toRemoveParent->right_ = nodeExchange;
        }
        
    }
    
    delete toRemove;
    
    return true;
    
}

template <class T>
BinarySearchTree<T>::Node* BinarySearchTree<T>::getMax(Node* root) const
{
    if (!root)
    {
        return nullptr;
        //throw std::logic_error(ERROR_EMPTY_TREE);
    }
    
    while (root->right_)
    {
        root = root->right_;
    }
    
    return root;
}

template <class T>
BinarySearchTree<T>::Node* BinarySearchTree<T>::getMin(Node* root) const
{
    if (!root)
    {
        return nullptr;
        //throw std::logic_error(ERROR_EMPTY_TREE);
    }
    
    while (root->left_)
    {
        root = root->left_;
    }
    
    return root;
}

template <class T>
void BinarySearchTree<T>::output(std::ostream& out) const
{
    output(out, root_);
}

template <class T>
void BinarySearchTree<T>::output(std::ostream& out, Node* root) const
{
    if (!root_)
    {
        throw std::logic_error(ERROR_EMPTY_TREE);
    }
    
    if (!root)
    {
        return;
    }
    else
    {
        out << "(" << root->key_;
        
        if (root->left_ && root->right_)
        {
            out << " (";
            output(out, root->left_);
            out << " ";
            output(out, root->right_);
            out << ")";
        }
        else if (root->left_)
        {
            out << " (";
            output(out, root->left_);
            out << " (*))";
        }
        else if (root->right_)
        {
            out << " ((*) ";
            output(out, root->right_);
            out << ")";
        }
        
        out << ")";
    }
    
    if (root == root_)
    {
        out << "\n";
    }
}

template <class T>
int BinarySearchTree<T>::getNumberOfNodes () const
{
    return getNumberOfNodes(root_);
}

template <class T>
int BinarySearchTree<T>::getNumberOfNodes(const Node* node) const
{
    if (!node)
    {
        return 0;
    }
    else
    {
        return 1 + getNumberOfNodes(node->left_) + getNumberOfNodes(node->right_);
    }
}

template <class T>
int BinarySearchTree<T>::getHeight() const
{
    return getHeight(root_);
}

template <class T>
int BinarySearchTree<T>::getHeight(const Node* node) const
{
    if (!node)
    {
        return 0;
    }
    if (node->isNil())
    {
        return 1;
    }
    else
    {
        return max(1 + getHeight(node->left_), 1 + getHeight(node->right_));
    }
}


template <class T>
void BinarySearchTree<T>::inorderWalkIterative () const
{
    if (!root_)
    {
        throw std::logic_error(ERROR_EMPTY_TREE);
    }
    Node* current = root_;
    StackList<Node*> stack;
    
    while (!stack.isEmpty() || current)
    {
        if (current)
        {
            stack.push(current);
            current = current->left_;
        }
        else
        {
            current = stack.pop();
            std::cout << current->key_ << " ";
            current = current->right_;
        }
    }
    
}

template <class T>
void BinarySearchTree<T>::inorderWalk() const
{
    return inorderWalk(root_);
}

template <class T>
void BinarySearchTree<T>::inorderWalk(Node* node) const
{
    if (!root_)
    {
        throw std::logic_error(ERROR_EMPTY_TREE);
    }
    
    if (!node)
    {
        return;
    }

    inorderWalk(node->left_);
    std::cout << node->key_ << " ";
    inorderWalk(node->right_);
}

template <class T>
void BinarySearchTree<T>::walkByLevels() const
{
    
    if (!root_)
    {
        throw std::logic_error(ERROR_EMPTY_TREE);
    }
    
    Node* current = root_;
    QueueVectorRing<Node*> queue;
    queue.enQueue(current);
    while (!queue.isEmpty())
    {
        current = queue.deQueue();
        std::cout << current->key_ << " ";
        if (current->left_)
        {
            queue.enQueue(current->left_);
        }
        if (current->right_)
        {
            queue.enQueue(current->right_);
        }
    }
}

template <class T>
bool BinarySearchTree<T>::areAnyEqualTree(BinarySearchTree<T>* chTree) const
{
    if (chTree->root_ == root_)
    {
        return true;
    }
    else
    {
        return areAnyEqual(chTree->root_, false);
    }
}

template <class T>
bool BinarySearchTree<T>::areAnyEqual(Node* current, bool flag) const
{
    
    if (!current)
    {
        return false;
    }

    flag = flag || areAnyEqual(current->left_, flag) || searchIterative(current->key_) || areAnyEqual(current->right_, flag);
    
    return flag;
    
}

template <class T>
bool BinarySearchTree<T>::Node::isNil() const
{
    return !left_ && !right_;
}

template class BinarySearchTree<int>;
//template class BinarySearchTree<float>;
