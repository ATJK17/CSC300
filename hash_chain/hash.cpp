#include "hash.h"

HashTable::HashTable(int size, float loadfactorThreshold)
{

    tableSize = size;
    elementCount = 0;
    threshold = loadfactorThreshold;
    table = new vector<pair<string, int>>[tableSize];

}

HashTable::~HashTable()
{

    delete[] table;

}

int HashTable::hash(const string& key)
{

    unsigned int hashValue = 0;
    for(char c : key)
    {
        hashValue = (hashValue * 31 + c);
    }

    return hashValue % tableSize;
}

void HashTable::insert(const string& key, int value)
{
    int index = hash(key);

    // Check if it already exists
    for(auto pair: table[index]){
        if(pair.first == key){
            pair.second = value;
            return;
        }
    }

    float alpha = (float)(elementCount + 1) / tableSize;

    if(alpha > threshold)
        resizeTable();

    table[index].push_back(make_pair(key, value));
    elementCount++;
}

void HashTable::resizeTable()
{
    int oldTableSize = tableSize;
    tableSize *= 2;

    //create a new table
    vector<pair<string, int>>* newTable = new vector<pair<string, int>>[tableSize];

    //Rehash all elements from the old hash table



}

bool HashTable::search(const string& key, int value)
{
    int index = hash(key);

    for(const auto& pair : table[index]){
        if(pair.first == key && value == pair.second){
            return true;
        }
    }

    return false;       
}

bool HashTable::remove(const string& key)
{
    int index = hash(key);
    auto& listAtIndex = table[index];

    for(auto it = listAtIndex.begin(); it != listAtIndex.end(); ++it){
        if(it -> first == key){
            listAtIndex.erase(it);
            elementCount--;
            return true;
        }
    }

        return false;
}