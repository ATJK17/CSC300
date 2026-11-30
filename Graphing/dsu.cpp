#include "dsu.h"

// every element starts as its own root with size 1
DSU::DSU(int n)
{
    this->n = n;
    parent = new int[n];
    for(int i = 0; i < n; i++)
        parent[i] = -1;
}

DSU::~DSU()
{
    delete[] parent;
}

// follow parents up to the root
int DSU::find(int x)
{
    if(parent[x] < 0)
        return x;
    parent[x] = find(parent[x]);
    return parent[x];
}

bool DSU::unite(int a, int b)
{
    int ra = find(a);
    int rb = find(b);

    if(ra == rb)
        return false; 

    // sizes are stored as negatives, so the more negative value is the bigger the set
    if(parent[ra] > parent[rb])
    {
        int tmp = ra;
        ra = rb;
        rb = tmp;
    }
    parent[ra] += parent[rb];   // combine sizes
    parent[rb] = ra;            // rb now points to ra
    return true;
}

int DSU::setSize(int x)
{
    return -parent[find(x)];
}