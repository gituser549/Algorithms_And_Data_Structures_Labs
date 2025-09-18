
#include "StackList.h"
#include <iostream>
#include <iterator>
#include "BinarySearchTree.h"

template <class T>
StackList<T>::StackList() : head_(nullptr) {};

template <class T>
StackList<T>::~StackList()
{
    Node* current = head_;
    Node* next = nullptr;
    while (current)
    {
        next = current->next_;
        delete current;
        current = next;
    }
}

template <class T>
bool StackList<T>::isEmpty()
{
    return !head_;
}

template <class T>
void StackList<T>::push(const T& e)
{
    if (isEmpty())
    {
        try
        {
            head_ = new Node(e);
        }
        catch (std::bad_alloc&)
        {
            throw StackOverflow(ERROR_DEFAULT_STACK_OVERFLOW);
        }
    }
    else
    {
        try
        {
            Node* secondNode = head_;
            head_ = new Node(e);
            head_->next_ = secondNode;
        }
        catch (const std::bad_alloc&)
        {
            throw StackOverflow(ERROR_DEFAULT_STACK_OVERFLOW);
        }
    }
}

template <class T>
T StackList<T>::pop()
{
    if (isEmpty())
    {
        throw StackUnderflow(ERROR_DEFAULT_STACK_UNDERFLOW);
    }
    else
    {
        T poppedValue = head_->item_;
        Node* secondNode = head_->next_;
        delete head_;
        head_ = secondNode;
        return poppedValue;
    }
}

void getPostfixFromInfix(const char* infix, char* postfix)
{
    
    enum class SYMBOLS_CLASSES { BEGIN, DIGIT, OPERATION, OPEN_BRACKET, CLOSE_BRACKET };
    
    StackList<char> forExpr;
    StackList<char> brackets;
    
    SYMBOLS_CLASSES prevSymb = SYMBOLS_CLASSES::BEGIN;
    
    int writeInd = 0;
    for (int i = 0; infix[i] != '\0'; i++)
    {
        switch (infix[i])
        {
            case '(':
            {
                if (prevSymb == SYMBOLS_CLASSES::DIGIT)
                {
                    throw std::logic_error(ERROR_OPEN_BRACKET_AFTER_DIGIT);
                    break;
                }
                forExpr.push('(');
                brackets.push('(');
                prevSymb = SYMBOLS_CLASSES::OPEN_BRACKET;
                break;
            }
            case ')':
            {
                
                if (prevSymb == SYMBOLS_CLASSES::OPERATION)
                {
                    throw std::logic_error(ERROR_OPERATION_AFTER_CLOSE_BRACKET);
                }
                
                if (brackets.isEmpty())
                {
                    throw StackUnderflow(ERROR_DEFAULT_STACK_UNDERFLOW);
                }
                
                char elem = forExpr.pop();
                while (elem != '(')
                {
                    postfix[writeInd++] = elem;
                    elem = forExpr.pop();
                }
                brackets.pop();
                prevSymb = SYMBOLS_CLASSES::CLOSE_BRACKET;
                break;
            }
            case '+': case '-':
            {
                
                if (prevSymb == SYMBOLS_CLASSES::BEGIN)
                {
                    throw std::logic_error(ERROR_FIRST_OPERATION);
                }
                else if (prevSymb == SYMBOLS_CLASSES::OPERATION)
                {
                    throw std::logic_error(ERROR_TWO_OPERATIONS_IN_A_ROW);
                }
                
                char elem = ' ';
                while (!forExpr.isEmpty() && elem != '(')
                {
                    elem = forExpr.pop();
                    if (elem == '(')
                    {
                        forExpr.push('(');
                    }
                    else
                    {
                        postfix[writeInd++] = elem;
                    }
                }
                forExpr.push(infix[i]);
                prevSymb = SYMBOLS_CLASSES::OPERATION;
                break;
            }
            case '*': case '/':
            {
                
                if (prevSymb == SYMBOLS_CLASSES::BEGIN)
                {
                    throw std::logic_error(ERROR_FIRST_OPERATION);
                }
                else if (prevSymb == SYMBOLS_CLASSES::OPERATION)
                {
                    throw std::logic_error(ERROR_TWO_OPERATIONS_IN_A_ROW);
                }
                
                char elem = ' ';
                while (!forExpr.isEmpty() && elem != '(' && elem != '+' && elem != '-')
                {
                    elem = forExpr.pop();
                    if (elem == '(' || elem == '+' || elem == '-')
                    {
                        forExpr.push(elem);
                    }
                    else
                    {
                        postfix[writeInd++] = elem;
                    }
                }
                forExpr.push(infix[i]);
                prevSymb = SYMBOLS_CLASSES::OPERATION;
                break;
            }
            default:
            {
                
                if (!isdigit(infix[i]))
                {
                    throw std::logic_error(ERROR_UNDEFINED_SYMBOL);
                    break;
                }
                else if (prevSymb == SYMBOLS_CLASSES::DIGIT)
                {
                    throw std::logic_error(ERROR_TWO_DIGITS_IN_A_ROW);
                    break;
                }
                else if (prevSymb == SYMBOLS_CLASSES::CLOSE_BRACKET)
                {
                    throw std::logic_error(ERROR_DIGIT_AFTER_CLOSE_BRACKET);
                    break;
                }
                    
                prevSymb = SYMBOLS_CLASSES::DIGIT;
                postfix[writeInd++] = infix[i];
                
                break;
                
            }
        }

    }

    if (prevSymb == SYMBOLS_CLASSES::OPERATION)
    {
        throw std::logic_error(ERROR_LAST_SYMB_IS_OPERATION);
    }
    
    if (!brackets.isEmpty())
    {
        throw std::logic_error(ERROR_BALANCE_BRACKETS);
    }
    
    while (!forExpr.isEmpty())
    {
        postfix[writeInd++] = forExpr.pop();
    }
    postfix[writeInd] = '\0';
    
}


template class StackList<int>;
template class StackList<char>;
template class StackList<BinarySearchTree<int>::Node*>;


void testStackList()
{
    
    StackList<int> test;
    
    std::cout << "Let's push to stack from 0 to 24:" << "\n";
    for (int i = 0; i < 25; i++)
    {
        std::cout << i << " ";
        test.push(i);
    }
    
    std::cout << "\nLet's see what we've got:\n";
    
    for (int i = 0; i < 25; i++)
    {
        std::cout << test.pop() << " ";
    }
    
    std::cout << "\n";
    
}

void testStackListFeature()
{
 
    std::string testStr = "1+3*2/(1+1+4)";
    
    char postfix[30];
    
    std::cout << "We've got that expression: " << testStr << "\n";
    getPostfixFromInfix(testStr.c_str(), postfix);
    std::cout << "We've got postfix expression: " << postfix << "\n";
    
    // "ERROR: last symbol can't be an operation"

    testStr = "1+3/";
    std::cout << "We've got that expression: " << testStr << "\n";
    try
    {
        getPostfixFromInfix(testStr.c_str(), postfix);
    }
    catch (const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    // "ERROR: the string has brackets disbalance"
    
    testStr = "1+3+(";
    std::cout << "We've got that expression: " << testStr << "\n";
    try
    {
        getPostfixFromInfix(testStr.c_str(), postfix);
    }
    catch (const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    // "ERROR: stack underflow"
     
    testStr = "1+3+(2+3))";
    std::cout << "We've got that expression: " << testStr << "\n";
    try
    {
        getPostfixFromInfix(testStr.c_str(), postfix);
    }
    catch (const StackUnderflow& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    // "ERROR: first symbol can't be an operation"
    
    testStr = "+1+2/5";
    std::cout << "We've got that expression: " << testStr << "\n";
    try
    {
        getPostfixFromInfix(testStr.c_str(), postfix);
    }
    catch (const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    // "ERROR: two digits can't be in a row"
    
    testStr = "1+2+(3/4)+12+3+7";
    std::cout << "We've got that expression: " << testStr << "\n";
    try
    {
        getPostfixFromInfix(testStr.c_str(), postfix);
    }
    catch (const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    // "ERROR: two operations can't be in a row"
    
    testStr = "1+2+-4/5";
    std::cout << "We've got that expression: " << testStr << "\n";
    try
    {
        getPostfixFromInfix(testStr.c_str(), postfix);
    }
    catch (const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    // "ERROR: there is an operation before a close bracket in expression"
    
    testStr = "3/(8+4)-1+8+)";
    std::cout << "We've got that expression: " << testStr << "\n";
    try
    {
        getPostfixFromInfix(testStr.c_str(), postfix);
    }
    catch (const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    // "ERROR: you've given an undefined symbol"
    testStr = "3+4/(5*1/7*3)-B+3-4";
    std::cout << "We've got that expression: " << testStr << "\n";
    try
    {
        getPostfixFromInfix(testStr.c_str(), postfix);
    }
    catch (const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    // "ERROR: open bracket can't stand after a digit in expression"
    testStr = "3+4+7+7(8/3*5)";
    std::cout << "We've got that expression: " << testStr << "\n";
    try
    {
        getPostfixFromInfix(testStr.c_str(), postfix);
    }
    catch (const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
}

void testStackListExceptions()
{
    StackList<int> test;
    
    std::cout << "Let's push to stack from 0 to 24:\n";
    for (int i = 0; i < 25; i++)
    {
        std::cout << i << " ";
        test.push(i);
    }
    std::cout << "\nLet's see what we've got:\n";
    
    for (int i = 0; i < 25; i++)
    {
        std::cout << test.pop() << " ";
    }
    
    std::cout << "\nLet's pop an extra element (we don't have any more in stack):\n";
    
    try
    {
        std::cout << test.pop() << "\n";
    }
    catch (const StackUnderflow& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "If you want to do a stress-memory test, type anything except 0:\n";
    bool flag = false;
    std::cin >> flag;
    
    if (flag)
    {
        try
        {
            for (unsigned int i = 0; i < 100000000000; i++)
            {
                test.push(i);
            }
        }
        catch (const StackOverflow& error)
        {
            std::cerr << error.what() << "\n";
        }
    }

}

