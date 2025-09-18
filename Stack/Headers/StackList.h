
#ifndef STACK_LIST_H
#define STACK_LIST_H

#include <iostream>
#include "Stack.h"


const std::string ERROR_FIRST_OPERATION = "ERROR: first symbol can't be an operation";
const std::string ERROR_OPEN_BRACKET_AFTER_DIGIT = "ERROR: open bracket can't stand after a digit in expression";
const std::string ERROR_TWO_DIGITS_IN_A_ROW = "ERROR: two digits can't be in a row";
const std::string ERROR_TWO_OPERATIONS_IN_A_ROW = "ERROR: two operations can't be in a row";
const std::string ERROR_OPERATION_AFTER_CLOSE_BRACKET = "ERROR: there is an operation before a close bracket in expression";
const std::string ERROR_LAST_SYMB_IS_OPERATION = "ERROR: last symbol can't be an operation";
const std::string ERROR_BALANCE_BRACKETS = "ERROR: the string has brackets disbalance";
const std::string ERROR_UNDEFINED_SYMBOL = "ERROR: you've given an undefined symbol";
const std::string ERROR_DIGIT_AFTER_CLOSE_BRACKET = "ERROR: there is a digit after close bracket in expression";

const std::string ERROR_DEFAULT_STACK_UNDERFLOW = "ERROR: stack underflow";
const std::string ERROR_DEFAULT_STACK_OVERFLOW = "ERROR: stack overflow";


template <class T>
class StackList : Stack<T>
{
public:
    StackList();
    ~StackList();
    StackList(const StackList&) = delete;
    StackList(StackList&&) = delete;
    StackList& operator=(const StackList&) = delete;
    StackList& operator=(StackList&&) = delete;
    void push(const T& e); // Добавление элемента в стек
    T pop(); // Удаление верхнего элемента
    bool isEmpty(); // Проверка стека на пустоту
private:
    
    struct Node
    {
        T item_;
        Node* next_;
 
        Node(T item, Node* next = nullptr) : item_(item), next_(next) { }
    };
    
    Node* head_;
    
};

void getPostfixFromInfix(const char* infix, char* postfix);

void testStackList();
void testStackListFeature();
void testStackListExceptions();

class StackUnderflow : public std::exception
{
private:
    const std::string errorMessage_;
public:
    StackUnderflow(std::string errorMessage = ERROR_DEFAULT_STACK_UNDERFLOW) : errorMessage_(errorMessage) {};
    const char* what() const noexcept override { return errorMessage_.c_str(); }
};

class StackOverflow : public std::exception
{
private:
    const std::string errorMessage_;
public:
    StackOverflow(const std::string errorMessage = ERROR_DEFAULT_STACK_OVERFLOW) : errorMessage_(errorMessage) {};
    const char* what() const noexcept override { return errorMessage_.c_str(); }
};


#endif
