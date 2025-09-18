
#include <iostream>
#include "HashTable.h"

void testSupportFeaturesHT();
void testExceptionsSupportFeaturesHT();
void testBasicOperationsHT();
void testExceptionsBasicOperationsHT();

int main()
{
    testSupportFeaturesHT();
    std::cout << "\n";
    testExceptionsSupportFeaturesHT();
    std::cout << "\n";
    testBasicOperationsHT();
    std::cout << "\n";
    testExceptionsBasicOperationsHT();
    std::cout << "\n";
    return EXIT_SUCCESS;
}


void testSupportFeaturesHT()
{
    std::cout << "Let's try to copy rvalue string to lvalue: " << "\n";
    char* test = copyCString("copiedstr");
    std::cout << "Let's see, what we've got: " << test << "\n";
    std::cout << "Length of str: " << getLen(test) << "\n";
    
    std::cout << "Let's copy that string to another: " << "\n";
    char* test1 = copyCString(test);
    std::cout << "Let's see, what we've got: " << test1 << "\n";
    std::cout << "Length of str: " << getLen(test1) << "\n";
    
    std::cout << "Let's see, whether strings are equal: " << std::boolalpha << areStringsEqual(test, test1) << "\n";
    
    std::cout << "Let's see, whether strings are equal to 'teststr': " << std::boolalpha << areStringsEqual(test, "teststr") << "\n";
    
    delete[] test;
    delete[] test1;
    
    
    std::cout << "Let's make an array and sort it step by step: " << "\n";
    int array[10] { 0 };
    int checkElement = 0;
    for (int i = 0; i < 10; i++)
    {
        int ins = random() % 35;
        std::cout << "We insert: " << ins << "\n";
        array[i] = ins;
        sortOneElem(array, i);
        checkElement = ins;
    }
    std::cout << "Let's see what we've got through it: " << "\n";
    for (int i = 0; i < 10; i++)
    {
        std::cout << array[i] << " ";
    }
    std::cout << "\n";
    
    std::cout << "Let's check do we have " << checkElement << " in array: " << std::boolalpha << ((searchBin(checkElement, array, 10) != -1) ? true : false) << "\n";
    
    std::cout << "Let's check do we have 20 in array: " << std::boolalpha << ((searchBin(20, array, 10) != -1) ? true : false) << "\n";
}

void testExceptionsSupportFeaturesHT()
{
    std::cout << "Let's try to copy nullptr string to lvalue: " << "\n";
    char* test = nullptr;
    try
    {
        test = copyCString(nullptr);
    }
    catch(const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's try to know size of nullptr: " << "\n";
    try
    {
        getLen(test);
    }
    catch(const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's see do nullptr equal with 'teststr': " << std::boolalpha << areStringsEqual(test, "teststr") << "\n";
    
    int array[20] { 0 };
    int* array1 = nullptr;
    std::cout << "Let's try to sort element by less than 0 index: " << "\n";
    try
    {
        sortOneElem(array, -5);
    }
    catch (const std::length_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's try to sort element in nullptr array: " << "\n";
    try
    {
        sortOneElem(array1, 1);
    }
    catch (const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's check do we have 7 in first array: " << std::boolalpha << searchBin(7, array, 20) << "\n";
    
}

void testBasicOperationsHT()
{
    
    HashTable test(10);
    
    std::cout << "We created empty hash table, let's see, whether it is really empty: " << std::boolalpha << test.isEmpty() << "\n";
    
    test.insert("first record", "data1");
    test["second-third record"] = "data2";
    test.insert("third-second record", "data3");
    test["fourth record"] = "data4";
    test.insert("fifth record", "data5");
    test["sixth record"] = "data6";
    test.insert("seventh record", "data7");
    
    std::cout << "Let's see, what we got: " << "\n";
    std::cout << test;
    
    std::cout << "Let's see, what record have same hashes: " << "\n";
    test.outputWithEqualHashes(std::cout);
    
    std::cout << "Let's see, what we got as 'fourth record: " << "\n";
    std::cout << test["fourth record"] << "\n";
    
    std::cout << "Let's remove 'fourth record' from table: " << "\n";
    test.remove("fourth record");
    std::cout << "Do we have 'fourth record' in table: " << std::boolalpha << test.searchInTable("fourth record") << "\n";
    
    std::cout << "Now we have that table: " << "\n";
    std::cout << test;
    
}

void testExceptionsBasicOperationsHT()
{
    
    std::cout << "Let's try to create hash table with -5 size: " << "\n";
    try
    {
        HashTable test(-5);
    }
    catch (const std::underflow_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    HashTable test(5);
    std::cout << "Let's search 'element' in empty table: " << std::boolalpha << test.searchInTable("element") << "\n";
    
    std::cout << "Let's find with equal hashes in empty table: " << "\n";
    try
    {
        test.outputWithEqualHashes(std::cout);
    }
    catch (const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's search remove 'element' from empty table: " << std::boolalpha << test.searchInTable("element") << "\n";
    
    std::cout << "Let's try to insert nullptr by nullptr to table: " << "\n";
    try
    {
        test.insert(nullptr, nullptr);
    }
    catch (const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's insert to much elements to test: " << "\n";
    test["fir"] = "new";
    test["sec"] = "new";
    test["thi"] = "new";
    test["fou"] = "new";
    try
    {
        test["fif"] = "new";
    }
    catch (const std::overflow_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "Let's try to remove 'element' from table: " << std::boolalpha << test.remove("element") << "\n";
    
}
