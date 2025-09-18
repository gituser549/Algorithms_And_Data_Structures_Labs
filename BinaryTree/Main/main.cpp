


#include <iostream>
#include "BinarySearchTree.h"

void testBasicOperationsBST();
void testBasicOperationsRandomBST();
void testExceptionsBST();
void testFeatureBST();

int main()
{
    testBasicOperationsBST();
    testBasicOperationsRandomBST();
    testExceptionsBST();
    testFeatureBST();
    
    return 0;
}


void testBasicOperationsBST()
{
    
    std::cout << "\n//////////////// | TESTING BASIC OPERATIONS WITH TREES | ////////////////\n\n";
    
    BinarySearchTree<int> test;
    std::cout << "We're making tree by inserting those keys: ";
    int example[] = { 8, 3, 10, 6, 4, 7, 1, 14, 13};
    for (int i : example)
    {
        std::cout << i << " ";
        test.insert(i);
    }
    
    std::cout << "\n";
    std::cout << "Let's check do we have 7 in tree: " << test.searchIterativeKey(7) << "\n";
    std::cout << "Let's check the structure of tree: ";
    test.output(std::cout);
    std::cout << "Let's do iterative infix traversal: ";
    test.inorderWalkIterative();
    std::cout << "\n";
    std::cout << "Let's do recursive infix traversal: ";
    test.inorderWalk();
    std::cout << "\n";
    std::cout << "Let's do walk by levels: ";
    test.walkByLevels();
    std::cout << "\n";
    std::cout << "Let's get the height of tree: " << test.getHeight() << "\n";
    std::cout << "Let's get the number of nodes in tree: " << test.getNumberOfNodes() << "\n";
    std::cout << "Let's remove 6 from tree and then test previous features: " << test.removeKey(6) << "\n";
    std::cout << "Let's check do we have 7 in tree: " << test.searchIterativeKey(7) << "\n";
    std::cout << "Let's check the structure of tree: ";
    test.output(std::cout);
    std::cout << "Let's do iterative infix traversal: ";
    test.inorderWalkIterative();
    std::cout << "\n";
    std::cout << "Let's do recursive infix traversal: ";
    test.inorderWalk();
    std::cout << "\n";
    std::cout << "Let's do walk by levels: ";
    test.walkByLevels();
    std::cout << "\n";
    std::cout << "Let's get the height of tree: " << test.getHeight() << "\n";
    std::cout << "Let's get the number of nodes in tree: " << test.getNumberOfNodes() << "\n";
    std::cout << "Now let's test relocation constructor: " << "\n";
    BinarySearchTree<int> test1 = std::move(test);
    std::cout << "Let's check the tree we've got: ";
    test1.output(std::cout);
    std::cout << "Now let's test relocation assignment operator: " << "\n";
    BinarySearchTree<int> test2;
    test2 = std::move(test1);
    std::cout << "Let's check the tree we've got: ";
    test2.output(std::cout);
    
    std::cout << "\n///////////// | END OF TESTING BASIC OPERATIONS WITH TREES | /////////////\n\n";
}

void testBasicOperationsRandomBST()
{
    std::cout << "\n//////////////// | TESTING BASIC OPERATIONS WITH TREES | ////////////////\n\n";
    
    BinarySearchTree<int> test;
    std::cout << "We're making tree by inserting those keys: ";
    int insertKey = 0;
    const int border = random() % 10 + 2;
    const int checkKeyInd = border - 2;
    int checkKey = 0;
    
    for (int i = 0; i < border; i++)
    {
        insertKey = random() % 100;
        
        std::cout << insertKey << " ";
        if (i == checkKeyInd) checkKey = insertKey;
        test.insert(insertKey);
    }
    
    std::cout << "\n";
    std::cout << "Let's check do we have 7 in tree: " << test.searchIterativeKey(7) << "\n";
    std::cout << "Let's check the structure of tree: ";
    test.output(std::cout);
    std::cout << "Let's do iterative infix traversal: ";
    test.inorderWalkIterative();
    std::cout << "\n";
    std::cout << "Let's do recursive infix traversal: ";
    test.inorderWalk();
    std::cout << "\n";
    std::cout << "Let's do walk by levels: ";
    test.walkByLevels();
    std::cout << "\n";
    std::cout << "Let's get the height of tree: " << test.getHeight() << "\n";
    std::cout << "Let's get the number of nodes in tree: " << test.getNumberOfNodes() << "\n";
    std::cout << "BORDER: " << border << "\n";
    std::cout << "Let's remove existing element from tree and then test previous features: " << test.removeKey(checkKey) << "\n";
    std::cout << "Now we have: ";
    test.output(std::cout);
    std::cout << "Let's check do we have 7 in tree: " << test.searchIterativeKey(7) << "\n";
    std::cout << "Let's check the structure of tree: ";
    test.output(std::cout);
    std::cout << "Let's do iterative infix traversal: ";
    test.inorderWalkIterative();
    std::cout << "\n";
    std::cout << "Let's do recursive infix traversal: ";
    test.inorderWalk();
    std::cout << "\n";
    std::cout << "Let's do walk by levels: ";
    test.walkByLevels();
    std::cout << "\n";
    std::cout << "Let's get the height of tree: " << test.getHeight() << "\n";
    std::cout << "Let's get the number of nodes in tree: " << test.getNumberOfNodes() << "\n";
    std::cout << "Now let's test relocation constructor: " << "\n";
    BinarySearchTree<int> test1 = std::move(test);
    std::cout << "Let's check the tree we've got: ";
    test1.output(std::cout);
    std::cout << "Now let's test relocation assignment operator: " << "\n";
    BinarySearchTree<int> test2;
    test2 = std::move(test1);
    std::cout << "Let's check the tree we've got: ";
    test2.output(std::cout);
    
    std::cout << "\n///////////// | END OF TESTING BASIC OPERATIONS WITH TREES | /////////////\n\n";
}

void testExceptionsBST()
{
    
    std::cout << "\n////////////////// | TESTING EXCEPTIONS OF TREES | ///////////////////\n\n";
    
    BinarySearchTree<int> test;
    std::cout << "We've made an empty tree named test" << "\n";
    std::cout << "Let's try to find 5 in empty tree: " << test.searchIterativeKey(5) << "\n";
    std::cout << "Let's try to do iterative infix traversal: " << "\n";
    try
    {
        test.inorderWalkIterative();
    }
    catch (const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    std::cout << "Let's try to do recursive infix traversal: " << "\n";
    try
    {
        test.inorderWalk();
    }
    catch (const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    std::cout << "Let's try to do walk by levels: " << "\n";
    try
    {
        test.walkByLevels();
    }
    catch (const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    std::cout << "Let's get height of tree: " << test.getHeight() << "\n";
    std::cout << "Let's get number of nodes in tree: " << test.getNumberOfNodes() << "\n";
    std::cout << "Let's try to remove an unexisting key (5) from tree: " << test.removeKey(5) << "\n";
    std::cout << "Let's try to output an empty tree: " << "\n";
    try
    {
        test.output(std::cout);
    }
    catch (const std::logic_error& error)
    {
        std::cerr << error.what() << "\n";
    }
    
    std::cout << "\n////////////// | END OF TESTING EXCEPTIONS OF TREES | ////////////////\n\n";
}

void testFeatureBST()
{
    std::cout << "\n////////////////// | TESTING SPECIAL FEATURE OF TREES | ///////////////////\n\n";
    
    BinarySearchTree<int> test;
    std::cout << "We're making tree by inserting those keys: ";
    int example[] = { 8, 3, 10, 6, 4, 7, 1, 14, 13};
    for (int i : example)
    {
        std::cout << i << " ";
        test.insert(i);
    }
    std::cout << "\n";
    
    BinarySearchTree<int> test1;
    std::cout << "We're making the next tree by inserting those keys: ";
    int example1[] = { 225, 121, 49, 9, 64, 512, 4};
    for (int i : example1)
    {
        std::cout << i << " ";
        test1.insert(i);
    }
    std::cout << "\n";
    
    std::cout << "Let's check do we have equal keys in gotten trees: " << test.areAnyEqualTree(&test1) << "\n";
    
    BinarySearchTree<int> test2;
    std::cout << "We're making the next tree by inserting those keys: ";
    int example2[] = { 225, 121, 49, 9, 64, 512, 144, 169, 289};
    for (int i : example2)
    {
        std::cout << i << " ";
        test2.insert(i);
    }
    std::cout << "\n";
    
    std::cout << "Let's check do we have equal keys in first and third trees: " << test.areAnyEqualTree(&test2) << "\n";
    std::cout << "Let's check do we have equal keys in second and third trees: " << test1.areAnyEqualTree(&test2) << "\n";
    
    std::cout << "Let's check do we have equal keys in first and first (?) trees: " << test.areAnyEqualTree(&test) << "\n";
    
    std::cout << "\n////////////// | END OF TESTING SPECIAL FEATURE OF TREES | ////////////////\n\n";
}
