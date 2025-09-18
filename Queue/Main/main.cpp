
#include "Stack.h"
#include "StackList.h"
#include "QueueVectorRing.h"

#include <iostream>

int main()
{
    
    // Stack test
    testStackList();
    testStackListFeature();
    testStackListExceptions();
    
    // Queue test
    testQueueVectorRing();
    testQueueVectorRingExceptions();
    
    return 0;
    
}
