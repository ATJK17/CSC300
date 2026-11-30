#ifndef DSU_H
#define DSU_H

class DSU
{
    private:
        int* parent;  
        int n;         

    public:
        DSU(int n);
        ~DSU();

        int find(int x);          
        bool unite(int a, int b);   
        int setSize(int x);          
};

#endif