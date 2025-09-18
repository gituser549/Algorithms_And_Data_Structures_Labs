

#include "HashTable.h"
#include <iostream>

const std::string ERROR_BAD_SIZE = "ERROR: size must be >= 1";
const std::string ERROR_FULLNESS_FACTOR = "ERROR: fullness factor >= 0.7";
const std::string ERROR_EMPTY_TABLE = "ERROR: empty table";
const std::string ERROR_STRING_MUST_BE_STRING = "ERROR: key and value cant be nullptrs";
const std::string ERROR_TABLE_OVERFLOW = "ERROR: you changed code and ruined fullness factor fule";

const std::string ERROR_INCORRECT_SIZE = "ERROR: size must be >= 0";
const std::string ERROR_ARRAY_NULLPTR = "ERROR: array cant be nullptr";
const std::string ERROR_INCORRECT_EL_NUM= "ERROR: num of elem in array cant be less than 0";

HashTable::Record::Record() :
    key_(nullptr),
    value_(nullptr),
    occupied_(false),
    deleted_(false)
{};

HashTable::Record::Record(const char* key, const char* value) :
    occupied_(true),
    deleted_(false)
{
    if (!key || !value)
    {
        throw std::logic_error(ERROR_STRING_MUST_BE_STRING);
    }
    key_ = copyCString(key);
    value_ = copyCString(value);
}

HashTable::Record::~Record()
{
    delete[] key_;
    delete[] value_;
}

HashTable::HashTable(HashSize size) : number_(0)
{
    if (size < 1)
    {
        throw std::underflow_error(ERROR_BAD_SIZE);
    }
    else
    {
        size_ = size;
        table_ = new Record[size];
    }
}

HashTable::~HashTable()
{
    delete[] table_;
}

HashTable::HashSize HashTable::getHash(const char* key) const
{
    if (!key)
    {
        throw std::logic_error(ERROR_STRING_MUST_BE_STRING);
    }
    
    HashSize hashSum = 0, P = MINIMAL_PRIME_NUMBER;
    while (*key)
    {
        hashSum += *key * P;
        key++;
    }
    return (hashSum) % size_;
}

HashTable::HashSize HashTable::searchInTableFunc(const char *key) const
{
    if (!key)
    {
        throw std::logic_error(ERROR_STRING_MUST_BE_STRING);
    }
    bool end = false;
    bool error = false;
    bool* checkedEls = new bool[size_];
    HashSize numChecked = 0;
    
    for (HashSize i = 0; i < size_; i++)
    {
        checkedEls[i] = false;
    }
    
    HashSize hash = getHash(key);
    HashSize curIndex = hash;
    HashSize lastToInsert = -1;
    
    for (HashSize i = 0; !end; i++)
    {
        curIndex = (hash + i*i) % size_;
        if (table_[curIndex].occupied_ && areStringsEqual(key, table_[curIndex].key_))
        {
            end = true;
        }
        else if ((!table_[curIndex].occupied_ && !table_[curIndex].deleted_)
                 || numChecked == number_)
        {
            end = true;
            error = true;
        }
        else if (!checkedEls[curIndex])
        {
            checkedEls[curIndex] = true;
            numChecked++;
        }
        
        if (!table_[curIndex].occupied_)
        {
            lastToInsert = curIndex;
        }
        
    }
    
    delete[] checkedEls;
    
    if (error && lastToInsert == -1)
    {
        throw std::overflow_error(ERROR_TABLE_OVERFLOW);
    }
    
    return (error ? lastToInsert : curIndex);
}

bool HashTable::searchInTable(const char *key) const
{
    return areStringsEqual(table_[searchInTableFunc(key)].key_, key);
}

bool HashTable::insert(const Record& data)
{
    if ((static_cast<double>(number_) / size_) >= 0.7)
    {
        throw std::overflow_error(ERROR_FULLNESS_FACTOR);
    }
    else if (!data.key_ || !data.value_)
    {
        throw std::logic_error(ERROR_STRING_MUST_BE_STRING);
    }
    
    HashSize insIndex = searchInTableFunc(data.key_);
    bool inserted = false;
    
    if (!table_[insIndex].occupied_)
    {
        table_[insIndex].key_ = copyCString(data.key_);
        table_[insIndex].value_ = copyCString(data.value_);
        table_[insIndex].occupied_ = true;
        table_[insIndex].deleted_ = false;
        number_++;
        inserted = true;
    }
    
    return inserted;
}

bool HashTable::insert(const char* key, const char* value)
{
    if ((static_cast<double>(number_) / size_) >= 0.7)
    {
        throw std::overflow_error(ERROR_FULLNESS_FACTOR);
    }
    else if (!key || !value)
    {
        throw std::logic_error(ERROR_STRING_MUST_BE_STRING);
    }
    return insert(HashTable::Record(key, value));
}

bool HashTable::remove(const HashSize removeIndex)
{
    bool deleted = false;

    if (table_[removeIndex].occupied_)
    {
        delete[] table_[removeIndex].key_;
        delete[] table_[removeIndex].value_;
        table_[removeIndex].key_ = nullptr;
        table_[removeIndex].value_ = nullptr;
        table_[removeIndex].occupied_ = false;
        table_[removeIndex].deleted_ = true;
        number_--;
        deleted = true;
    }
    
    return deleted;
}

bool HashTable::remove(const char* key)
{
    if (isEmpty())
    {
        throw std::logic_error(ERROR_EMPTY_TABLE);
    }
    return remove(searchInTableFunc(key));
}

std::ostream& HashTable::outputWithEqualHashes(std::ostream& out) const
{
    if (isEmpty())
    {
        throw std::logic_error(ERROR_EMPTY_TABLE);
    }
    HashSize checked[number_];
    for (HashSize i = 0; i < number_; i++)
    {
        checked[i] = 0;
    }
    
    HashSize lastCheckedInd = -1;
    for (HashSize i = 0; i < size_; i++)
    {
        if (table_[i].occupied_)
        {
            HashSize hash = getHash(table_[i].key_);
            if (searchBin(hash, checked, lastCheckedInd + 1) == -1)
            {
                out << "{" << hash << "} : " << table_[i].value_;
                for (HashSize j = i + 1; j < size_; j++)
                {
                    if (table_[j].occupied_ && getHash(table_[j].key_) == hash)
                    {
                        out << " " << table_[j].value_;
                    }
                }
                out << "\n";
                checked[++lastCheckedInd] = hash;
                sortOneElem(checked, lastCheckedInd);
            }
        }
    }
    
    return out;
}


void sortOneElem(int* array, int elInd)
{
    if (elInd < 0)
    {
        throw std::length_error(ERROR_INCORRECT_EL_NUM);
    }
    else if (!array)
    {
        throw std::logic_error(ERROR_ARRAY_NULLPTR);
    }
    for (int i = elInd; (i - 1) >= 0 && array[i - 1] > array[i]; i--)
    {
        int temp = array[i - 1];
        array[i - 1] = array[i];
        array[i] = temp;
    }
}

int searchBin(int elem, int* array, int size)
{
    if (size < 0)
    {
        throw std::length_error(ERROR_INCORRECT_SIZE);
    }
    else if (!array)
    {
        throw std::logic_error(ERROR_ARRAY_NULLPTR);
    }
    
    int ans = -1, left = 0, right = size - 1;
    while ((left <= right) && (ans == -1))
    {
        int curInd = (left + right) / 2;
        if (array[curInd] == elem)
        {
            ans = curInd;
        }
        else if (array[curInd] > elem)
        {
            right = curInd - 1;
        }
        else if (array[curInd] < elem)
        {
            left = curInd + 1;
        }
    }
    return ans;
}

std::ostream& operator<<(std::ostream& out, const HashTable& table)
{
    if (table.isEmpty())
    {
        throw std::length_error(ERROR_EMPTY_TABLE);
    }
    
    for (HashTable::HashSize i = 0; i < table.size_; i++)
    {
        if (table.table_[i].occupied_)
        {
            out << table.table_[i] << "\n";
        }
    }
    return out;
}

HashTable::Record& HashTable::operator[](const char* key)
{
    if (!key)
    {
        throw std::logic_error(ERROR_STRING_MUST_BE_STRING);
    }
    HashSize searchRes = searchInTableFunc(key);
    double fullnessFactor = static_cast<double>(number_) / size_;
    if (!areStringsEqual(table_[searchRes].key_, key) &&
        !(fullnessFactor >= 0.7))
    {
        table_[searchRes].key_ = copyCString(key);
        table_[searchRes].value_ = copyCString("");
        table_[searchRes].occupied_ = true;
        table_[searchRes].deleted_ = false;
        number_++;
    }
    else if (!table_[searchRes].occupied_ && fullnessFactor >= 0.7)
    {
        throw std::overflow_error(ERROR_FULLNESS_FACTOR);
    }
    return table_[searchRes];
}

HashTable::Record& HashTable::Record::operator=(const char* value)
{
    if (!value)
    {
        throw std::logic_error(ERROR_STRING_MUST_BE_STRING);
    }
    delete[] value_;
    value_ = copyCString(value);
    return *this;
}

bool HashTable::isEmpty() const
{
    return !number_;
}

std::ostream& operator<<(std::ostream& out, const HashTable::Record& record)
{
    out << "[" << record.key_ << "] : " << record.value_;
    return out;
}

bool areStringsEqual(const char* str1, const char* str2)
{
    
    bool result = true;
    if (!str1 || !str2)
    {
        result = false;
    }
    
    while (result && *str1 && *str2)
    {
        if (*str1 != *str2)
        {
            result = false;
            break;
        }
        str1++;
        str2++;
    }
    
    if (str1 && str2 && *str1 != *str2)
    {
        result = false;
    }
    
    return result;
}

char* copyCString(const char* str)
{
    if (!str)
    {
        throw std::logic_error(ERROR_STRING_MUST_BE_STRING);
    }
    int size = 0;
    char* retStr = new char[getLen(str) + 1];
    while (*str)
    {
        retStr[size++] = *str;
        str++;
    }
    retStr[size] = '\0';
    return retStr;
}

int getLen(const char* str)
{
    if (!str)
    {
        throw std::length_error(ERROR_STRING_MUST_BE_STRING);
    }
    int size = 0;
    while (*str++)
    {
        size++;
    }
    return size;
}
