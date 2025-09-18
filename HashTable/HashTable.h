
#ifndef HASH_TABLE_H
#define HASH_TABLE_H

#include <iostream>

class HashTable
{
    using HashSize = int;
private:
    
    static const HashSize DEFAULT_TABLE_SIZE = 20;
    static const HashSize MINIMAL_PRIME_NUMBER = 53;
    
    struct Record
    {
        char* key_;
        char* value_;
        bool occupied_;
        bool deleted_;
        Record();
        Record(const char* key, const char* value);
        Record(const Record&) = delete;
        Record(Record&&) = delete;
        Record& operator=(const Record&) = delete;
        Record& operator=(Record&&) = delete;
        Record& operator=(const char* value);
        ~Record();
    };
    
    HashSize size_;
    HashSize number_;
    Record* table_;
    
    int getHash(const char* key) const;
    bool insert(const Record& data);
    bool remove(const HashSize removeInd);
    HashSize searchInTableFunc(const char* key) const;
    
public:
    HashTable(HashSize size = DEFAULT_TABLE_SIZE);
    HashTable(const HashTable&) = delete;
    HashTable(HashTable&&) = delete;
    HashTable& operator=(const HashTable&) = delete;
    HashTable& operator=(HashTable&&) = delete;
    ~HashTable();
    bool insert(const char* key, const char* value);
    bool remove(const char* key);
    bool searchInTable(const char* key) const;
    bool isEmpty() const;
    std::ostream& outputWithEqualHashes(std::ostream& out) const;
    friend std::ostream& operator<<(std::ostream& out, const HashTable& table);
    friend std::ostream& operator<<(std::ostream& out, const Record& record);
    Record& operator[](const char* key);
};

bool areStringsEqual(const char* str1, const char* str2);
char* copyCString(const char* str);
int getLen(const char* str);
void sortOneElem(int* array, int elInd);
int searchBin(int elem, int* array, int size);

#endif
