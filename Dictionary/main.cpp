#include "Dict.h"
#include <string>
#include <iostream>
#include "utility"

template<class T>
void testBaseOperationsNums(); // the test of basic operations with dict of nums

void testBaseOperationsStr(); // the test of basic operations with dict of std::string

template<class T>
void testConstructorsNums(); // the test of constructors and special operators of dict

void testConstructorsStr(); //the test of constructors and sprecial operators of dict

template<class T>
void testFeatureNums(); //the test of the most important feature

void testFeatureStr(); //the test of the most important feature

template<class T>
void testExceptionsNums(); //the test of nums exceptions

void testExceptionsStr(); //the test of str exceptions

int main() {
    
    testExceptionsNums<int>();
    testExceptionsStr();
    
    return 0;
}

template<class T>
void testBaseOperationsNums()
{
    
    Dict<T> testDict;
    
    std::cout << "Adding elements to nums dict:" << "\n";
    
    try
    {
        for (int i = 0; i < 10; i++)
        {
            std::cout << i << " ";
            testDict.insertItem(i * M_PI);
        }
    }
    catch (const std::bad_alloc&)
    {
        std::cerr << ERROR_BAD_ALLOC << "\n";
        return;
    }
    
    std::cout << "\n";
    std::cout << "Gotten dict:" << "\n";
    testDict.outAll();
    
    std::cout << "We are going to delete 7th and 9th elements" << "\n";
    testDict.deleteItem(7 * M_PI);
    testDict.deleteItem(9 * M_PI);
    
    std::cout << "Gotten dict:" << "\n";
    testDict.outAll();
    
    std::cout << "Is there 7 * M_PI in dict? - " << testDict.searchItem(7 * M_PI) << "\n";
    std::cout << "Is there 9 * M_PI in dict? - " << testDict.searchItem(9 * M_PI) << "\n";
    
    std::cout << "Let's clear dict" << "\n";
    testDict.clear();
    
    std::cout << "Gotten dict:" << "\n";
    testDict.outAll();
    
}

void testBaseOperationsStr()
{
    Dict<std::string> testDict;
    
    std::string testString = "BGHDAIFKLC";
    
    std::cout << "Adding elements to std::string dict:" << "\n";
    try
    {
        for (int i = 0; i < 10; i++)
        {
            std::cout << testString[i] << " ";
            testDict.insertItem(std::string(1, testString[i]));
        }
    }
    catch (const std::bad_alloc&)
    {
        std::cerr << ERROR_BAD_ALLOC << "\n";
        return;
    }
    std::cout << "\n";
    std::cout << "Gotten dict:" << "\n";
    testDict.outAll();
    
    std::cout << "We are going to delete 7 and 9 chars from testString" << "\n";
    testDict.deleteItem(std::string(1, testString[7]));
    testDict.deleteItem(std::string(1, testString[9]));
    
    std::cout << "Gotten dict:" << "\n";
    testDict.outAll();
    
    std::cout << "Is there 7th in dict? - " << testDict.searchItem(std::string(1, testString[7])) << "\n";
    std::cout << "Is there 9th in dict? - " << testDict.searchItem(std::string(1, testString[9])) << "\n";
    
    std::cout << "Let's clear dict" << "\n";
    testDict.clear();
    
    std::cout << "Gotten dict:" << "\n";
    testDict.outAll();
}

template<class T>
void testConstructorsNums()
{
    std::cout << "Now we are going to test nums constructors" << "\n";
    Dict<T> testDict1;
    
    try
    {
        for (int i = 0; i < 10; i++)
        {
            testDict1.insertItem(i * M_PI);
        }
    }
    catch (const std::bad_alloc&)
    {
        std::cerr << ERROR_BAD_ALLOC << "\n";
        return;
    }
    
    std::cout << "We created int dict" << "\n";
    testDict1.outAll();
    std::cout << "Let's copy it" << "\n";
    Dict<T> testDict2(testDict1);
    std::cout << "We copied our dict" << "\n";
    testDict1.outAll();
    testDict2.outAll();
    std::cout << "Let's do it with = (copy) operator" << "\n";
    testDict2 = testDict1;
    std::cout << "We copied our dict" << "\n";
    testDict1.outAll();
    testDict2.outAll();
    std::cout << "Let's do it with = (move) operator" << "\n";
    testDict2 = Dict<T>(testDict1);
    std::cout << "Now we have only second dict" << "\n";
    testDict1.outAll();
    testDict2.outAll();
}

void testConstructorsStr()
{
    std::cout << "Now we are going to test std::string constructors" << "\n";
    Dict<std::string> testDict1;
    
    std::string testString = "BGHDAIFKLC";
    
    try
    {
        for (int i = 0; i < 10; i++)
        {
            testDict1.insertItem(std::string(1, testString[i]));
        }
    }
    catch (const std::bad_alloc&)
    {
        std::cerr << ERROR_BAD_ALLOC << "\n";
        return;
    }
    
    std::cout << "We created int dict" << "\n";
    testDict1.outAll();
    std::cout << "Let's copy it" << "\n";
    Dict<std::string> testDict2(testDict1);
    std::cout << "We copied our dict" << "\n";
    testDict1.outAll();
    testDict2.outAll();
    std::cout << "Let's do it with = (copy) operator" << "\n";
    testDict2 = testDict1;
    std::cout << "We copied our dict" << "\n";
    testDict1.outAll();
    testDict2.outAll();
    std::cout << "Let's do it with = (move) operator" << "\n";
    testDict2 = Dict<std::string>(testDict1);
    std::cout << "Now we have only second dict" << "\n";
    testDict1.outAll();
    testDict2.outAll();
    
}

template<class T>
void testFeatureNums()
{
    std::cout << "Now we are going to test nums feature" << "\n";
    Dict<T> testDict1;
    
    try
    {
        for (int i = 0; i < 10; i++)
        {
            testDict1.insertItem(i * M_PI);
        }
    }
    catch (const std::bad_alloc&)
    {
        std::cerr << ERROR_BAD_ALLOC << "\n";
        return;
    }
    
    std::cout << "We created first dict" << "\n";
    testDict1.outAll();
    
    Dict<T> testDict2;
    
    try
    {
        for (int i = 5; i < 20; i++)
        {
            testDict2.insertItem(i * M_PI);
        }
    }
    catch (const std::bad_alloc&)
    {
        std::cerr << ERROR_BAD_ALLOC << "\n";
        return;
    }
    
    std::cout << "We created second dict" << "\n";
    testDict2.outAll();
    
    std::cout << "Let's remove from first dict elements, that are in the second one" << "\n";
    testDict1.deleteItems(&testDict2);
    
    std::cout << "Let's check dicts" << "\n";
    testDict1.outAll();
    testDict2.outAll();
}

void testFeatureStr()
{
    
    std::cout << "Now we are going to test string feature" << "\n";
    Dict<std::string> testDict1;
    
    std::string testString = "BGHDAIFKLC1234567890";
    
    try
    {
        for (int i = 0; i < 10; i++)
        {
            testDict1.insertItem(std::string(1, testString[i]));
        }
    }
    catch (const std::bad_alloc&)
    {
        std::cerr << ERROR_BAD_ALLOC << "\n";
        return;
    }
    
    std::cout << "We created first dict" << "\n";
    testDict1.outAll();
    
    Dict<std::string> testDict2;
    
    try
    {
        for (int i = 5; i < 20; i++)
        {
            testDict2.insertItem(std::string(1, testString[i]));
        }
    }
    catch (const std::bad_alloc&)
    {
        std::cerr << ERROR_BAD_ALLOC << "\n";
        return;
    }
    
    std::cout << "We created second dict" << "\n";
    testDict2.outAll();
    
    std::cout << "Let's remove from first dict elements, that are in the second one" << "\n";
    testDict1.deleteItems(&testDict2);
    
    std::cout << "Let's check dicts" << "\n";
    testDict1.outAll();
    testDict2.outAll();
    
}

template<class T>
void testExceptionsNums()
{
    Dict<T> testDict1;
    
    std::cout << "Let's clear empty dict" << "\n";
    try
    {
        testDict1.clear();
    }
    
    catch (std::length_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's check do we have enough memory" << "\n";
    try
    {
        for (int i = 0; i < 10; i++)
        {
            testDict1.insertItem(i * M_PI);
        }
    }
    catch (std::bad_alloc&)
    {
        std::cerr << ERROR_BAD_ALLOC << "\n";
        return;
    }
    
    Dict<T> testDict2;
    
    std::cout << "We created empty second dict, let's try deleteItems from first" << "\n";
    try
    {
        testDict1.deleteItems(&testDict2);
    }
    catch (std::length_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's check do we have enough memory" << "\n";
    try
    {
        for (int i = 0; i < 10; i++)
        {
            testDict2.insertItem(i * M_PI);
        }
    }
    catch (std::bad_alloc&)
    {
        std::cerr << ERROR_BAD_ALLOC << "\n";
        return;
    }
    
    testDict1.clear();
    
    
    std::cout << "Let's try to use deleteItems with first empty dict" << "\n";
    try
    {
        testDict1.deleteItems(&testDict2);
    }
    catch (std::length_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's try to check head of empty dict" << "\n";
    try
    {
        testDict1.headItem();
    }
    catch (std::length_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's try to check tail of empty dict" << "\n";
    try
    {
        testDict1.tailItem();
    }
    catch (std::length_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    testDict1.insertItem(1);
    
    std::cout << "Let's try to append second '1' to first dict" << "\n";
    try
    {
        testDict1.insertItem(1);
    }
    catch (std::overflow_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    
    testDict1.insertItem(3);
    testDict1.insertItem(5);
    
    std::cout << "Let's try to replace '3' in '1 3 5' dict with '7'" << "\n";
    try
    {
        testDict1.replaceItem(3, 7);
    }
    catch (std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's try to insert '4' as head in '1 3 5' dict" << "\n";
    try
    {
        testDict1.insertHead(4);
    }
    catch (std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's try to insert '4' as tail in '1 3 5' dict" << "\n";
    try
    {
        testDict1.insertTail(4);
    }
    catch (std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
}



void testExceptionsStr()
{
    Dict<std::string> testDict1;
    
    std::string testString = "BGHDAIFKLC";
    
    std::cout << "Let's clear empty dict" << "\n";
    try
    {
        testDict1.clear();
    }
    catch (const std::length_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's check do we have enough memory" << "\n";
    try
    {
        for (int i = 0; i < 10; i++)
        {
            testDict1.insertItem(std::string(1, testString[i]));
        }
    }
    catch (std::bad_alloc&)
    {
        std::cerr << ERROR_BAD_ALLOC << "\n";
        return;
    }
    
    Dict<std::string> testDict2;
    
    std::cout << "We created empty second dict, let's try deleteItems from first" << "\n";
    try
    {
        testDict1.deleteItems(&testDict2);
    }
    catch (std::length_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's check do we have enough memory" << "\n";
    try
    {
        for (int i = 0; i < 10; i++)
        {
            testDict2.insertItem(std::string(1, testString[i]));
        }
    }
    catch (std::bad_alloc&)
    {
        std::cerr << ERROR_BAD_ALLOC << "\n";
        return;
    }
    
    testDict1.clear();
    
    
    std::cout << "Let's try to use deleteItems with first empty dict" << "\n";
    try
    {
        testDict1.deleteItems(&testDict2);
    }
    catch (std::length_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's try to check head of empty dict" << "\n";
    try
    {
        testDict1.headItem();
    }
    catch (std::length_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's try to check tail of empty dict" << "\n";
    try
    {
        testDict1.tailItem();
    }
    catch (std::length_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    testDict1.insertItem(std::string(1, 'B'));
    
    std::cout << "Let's try to append second '1' to first dict" << "\n";
    try
    {
        testDict1.insertItem(std::string(1, 'B'));
    }
    catch (std::overflow_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    
    testDict1.insertItem(std::string(1, 'A'));
    testDict1.insertItem(std::string(1, 'H'));
    
    std::cout << "Let's try to replace 'K' in 'A B H' dict with 'B'" << "\n";
    try
    {
        testDict1.replaceItem(std::string(1, 'B'), std::string(1, 'K'));
    }
    catch (std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's try to insert 'D' as head in 'A B H' dict" << "\n";
    try
    {
        testDict1.insertHead(std::string(1, 'D'));
    }
    catch (std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's try to insert 'D' as tail in 'A B H' dict" << "\n";
    try
    {
        testDict1.insertTail(std::string(1, 'D'));
    }
    catch (std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
}
 

