#include "graph.h"

Graph::Graph(int maxV)
{
    maxVertices = maxV;
    numVertices = 0;

    vertices = nullptr;
    adjMatrix = new int*[maxVertices]; // pointer of rows
    // each int* stores a row
    for(int i = 0; i < maxVertices; i++)
    {
        adjMatrix[i] = new int[maxVertices];
        for(int j = 0; j < maxVertices; j++)
            adjMatrix[i][j] = 0;
    }

    visited = new bool[maxVertices] {false};
}

Graph::~Graph()
{
    delete[] visited;
    for(int i = 0; i < maxVertices; i++)
        delete[] adjMatrix[i];

    delete[] adjMatrix;
    
    vertex* tempVertex;
    while(vertices)
    {
        // delete every neighbor first
        edge* tempEdge;
        while(vertices->aHead)
        {
            tempEdge = vertices->aHead;
            vertices->aHead = vertices->aHead->eNext;
            delete tempEdge;
        }

        tempVertex = vertices;
        vertices = vertices->vNext;
        delete tempVertex;
    }
}

void Graph::addVertex(char data)
{
    if(numVertices >= maxVertices)
    {
        cout << "Max number of vertices reached :(" << endl;
        return;
    }

    // add at the beg of a linked list
    vertex* newVertex = new vertex;
    newVertex->data = data;
    newVertex->vNext = vertices;
    newVertex->aHead = nullptr;
    vertices = newVertex;
    numVertices++;
}


void Graph::addEdge(char src, char dest, int weight)
{
    // find those vertices
    vertex* srcVertex = vertices;
    vertex* destVertex = vertices;

    while(srcVertex && srcVertex->data != src)
    {
        srcVertex = srcVertex->vNext;
    }
    while(destVertex && destVertex->data != dest)
    {
        destVertex = destVertex->vNext;
    }

    if(!srcVertex || !destVertex)
    {
        cout << "Invalid vertex/vertices" << endl;
        return;
    }

    // found - add edge
    edge* newEdge1 = new edge;
    newEdge1->dest = destVertex;
    newEdge1->weight = weight;
    newEdge1->eNext = srcVertex->aHead;
    srcVertex->aHead = newEdge1;

    // only for undirected
    edge* newEdge2 = new edge;
    newEdge2->dest = srcVertex;
    newEdge2->weight = weight;
    newEdge2->eNext = destVertex->aHead;
    destVertex->aHead = newEdge2;

    //adj matrix
    int srcIndex = srcVertex->data - 'A';
    int destIndex = destVertex->data - 'A';
    adjMatrix[srcIndex][destIndex] = weight;
    adjMatrix[destIndex][srcIndex] = weight;

}

void Graph::removeVertex(char data)
{
    // find the vertex
    vertex* temp = vertices;
    vertex* prev = nullptr;
    while(temp && temp->data != data)
    {
        prev = temp;
        temp = temp->vNext;
    }

    if(!temp)
    {
        cout << "Invalid Vertex!" << endl;
        return;
    }


    // remove the vertex from the list of all the other vertices
    for(vertex* v = vertices; v != nullptr; v = v->vNext)
    {
        edge* e = v->aHead;
        edge* prevEdge = nullptr;
        while(e)
        {
            if(e->dest->data == data)
            {
                if(prevEdge)
                {
                    prevEdge->eNext = e->eNext;
                }
                else {
                    v->aHead = e->eNext;
                }
                delete e;
                break;
            }
            prevEdge = e;
            e = e->eNext;
        }
    }

    // remove the vertex itself
    int index = temp->data - 'A';   // grab the index BEFORE deleting temp
    if(prev)
        prev->vNext = temp->vNext;
    else
        vertices = temp->vNext;

    // free the removed vertex's own edge list so nothing leaks
    while(temp->aHead)
    {
        edge* tempEdge = temp->aHead;
        temp->aHead = temp->aHead->eNext;
        delete tempEdge;
    }
    delete temp;

    // adj matrix
    for(int i = 0; i < maxVertices; i++)
    {
        adjMatrix[i][index] = 0;
        adjMatrix[index][i] = 0;
    }

    numVertices--;
}

void Graph::displayList()
{
    for (vertex* v = vertices; v != nullptr; v = v->vNext)
    {
        cout << v->data << " -> ";
        for (edge* e = v->aHead; e != nullptr; e = e->eNext)
        {
            cout << e->dest->data << " ( " << e->weight << ") -> ";
        }
        cout << "null" << endl;
    }
}

void Graph::displayAdjMatrix()
{
    for (int i = 0; i < maxVertices; i++)
    {
        for (int j = 0; j < maxVertices; j++)
        {
            cout << adjMatrix[i][j] << " ";
        }
        cout << endl;
    }
}

void Graph::bfsL(char start)
{
    // Reset visited status
    for (int i = 0; i < maxVertices; i++) visited[i] = false;

    // Find the start vertex
    vertex* startVertex = vertices;
    while (startVertex && startVertex->data != start)
        startVertex = startVertex->vNext;
    
    if (!startVertex)
    {
        cout << "Start vertex not found!" << endl;
        return;
    }

    // Initialize queue for BFS traversal
    node* queue = nullptr;
    enqueue(queue, start);  // Enqueue the starting vertex
    visited[startVertex->data - 'A'] = true;

    cout << "BFS using Adjacency List: ";
    while (queue)
    {
        // Dequeue the front vertex
        char currentData = queue->data;
        dequeue(queue);
        cout << currentData << " ";

        // Find the vertex corresponding to the dequeued data
        vertex* currentVertex = vertices;
        while (currentVertex && currentVertex->data != currentData)
            currentVertex = currentVertex->vNext;

        // Traverse adjacent vertices
        for (edge* e = currentVertex->aHead; e != nullptr; e = e->eNext)
        {
            if (!visited[e->dest->data - 'A'])
            {
                enqueue(queue, e->dest->data);
                visited[e->dest->data - 'A'] = true;
            }
        }
    }
    cout << endl;
}


// RemoveEdge
void Graph::removeEdge(char src, char dest)
{
    // find both vertices
    vertex* srcVertex = vertices;
    vertex* destVertex = vertices;
    while(srcVertex && srcVertex->data != src)
        srcVertex = srcVertex->vNext;
    while(destVertex && destVertex->data != dest)
        destVertex = destVertex->vNext;

    if(!srcVertex || !destVertex)
    {
        cout << "Invalid vertex/vertices" << endl;
        return;
    }

    bool removed = false;

    // remove dest from src's edge list
    edge* e = srcVertex->aHead;
    edge* prevEdge = nullptr;
    while(e && e->dest != destVertex)
    {
        prevEdge = e;
        e = e->eNext;
    }
    if(e)
    {
        if(prevEdge) prevEdge->eNext = e->eNext;
        else srcVertex->aHead = e->eNext;
        delete e;
        removed = true;
    }

    // remove src from dest's edge list
    e = destVertex->aHead;
    prevEdge = nullptr;
    while(e && e->dest != srcVertex)
    {
        prevEdge = e;
        e = e->eNext;
    }
    if(e)
    {
        if(prevEdge) prevEdge->eNext = e->eNext;
        else destVertex->aHead = e->eNext;
        delete e;
        removed = true;
    }

    if(!removed)
    {
        cout << "Edge " << src << "-" << dest << " does not exist" << endl;
        return;
    }

    // adj matrix
    int srcIndex = src - 'A';
    int destIndex = dest - 'A';
    adjMatrix[srcIndex][destIndex] = 0;
    adjMatrix[destIndex][srcIndex] = 0;
}

// BSFM
void Graph::bfsM(char start)
{
    for (int i = 0; i < maxVertices; i++) visited[i] = false;

    // make sure the start vertex exists
    vertex* startVertex = vertices;
    while (startVertex && startVertex->data != start)
        startVertex = startVertex->vNext;
    if (!startVertex)
    {
        cout << "Start vertex not found!" << endl;
        return;
    }

    node* queue = nullptr;
    enqueue(queue, start);
    visited[start - 'A'] = true;

    cout << "BFS using Adjacency Matrix: ";
    while (queue)
    {
        char current = queue->data;
        dequeue(queue);
        cout << current << " ";

        // scan the whole row, a non-zero entry means an edge exists
        int row = current - 'A';
        for (int col = 0; col < maxVertices; col++)
        {
            if (adjMatrix[row][col] != 0 && !visited[col])
            {
                enqueue(queue, 'A' + col);
                visited[col] = true;
            }
        }
    }
    cout << endl;
}

// DFSL
void Graph::dfsL(char start)
{
    for (int i = 0; i < maxVertices; i++) visited[i] = false;

    vertex* startVertex = vertices;
    while (startVertex && startVertex->data != start)
        startVertex = startVertex->vNext;
    if (!startVertex)
    {
        cout << "Start vertex not found!" << endl;
        return;
    }

    node* stack = nullptr;
    push(stack, start);

    cout << "DFS using Adjacency List: ";
    while (stack)
    {
        char current = stack->data;   // top of the stack
        pop(stack);

        // a vertex may be pushed more than once but only if it is processed the first time
        if (visited[current - 'A'])
            continue;
        visited[current - 'A'] = true;
        cout << current << " ";

        vertex* currentVertex = vertices;
        while (currentVertex && currentVertex->data != current)
            currentVertex = currentVertex->vNext;

        // push unvisited neighbors
        for (edge* e = currentVertex->aHead; e != nullptr; e = e->eNext)
        {
            if (!visited[e->dest->data - 'A'])
                push(stack, e->dest->data);
        }
    }
    cout << endl;
}

// DFSM
void Graph::dfsM(char start)
{
    for (int i = 0; i < maxVertices; i++) visited[i] = false;

    vertex* startVertex = vertices;
    while (startVertex && startVertex->data != start)
        startVertex = startVertex->vNext;
    if (!startVertex)
    {
        cout << "Start vertex not found!" << endl;
        return;
    }

    node* stack = nullptr;
    push(stack, start);

    cout << "DFS using Adjacency Matrix: ";
    while (stack)
    {
        char current = stack->data;
        pop(stack);

        if (visited[current - 'A'])
            continue;
        visited[current - 'A'] = true;
        cout << current << " ";

        // go from the last column to the first so the smallest letter is popped first
        int row = current - 'A';
        for (int col = maxVertices - 1; col >= 0; col--)
        {
            if (adjMatrix[row][col] != 0 && !visited[col])
                push(stack, 'A' + col);
        }
    }
    cout << endl;
}

// Detect Cycle
bool Graph::detectCycle()
{
    DSU dsu(maxVertices);

    for (vertex* v = vertices; v != nullptr; v = v->vNext)
    {
        for (edge* e = v->aHead; e != nullptr; e = e->eNext)
        {
            if (v->data < e->dest->data)   // process each edge only once
            {
                if (!dsu.unite(v->data - 'A', e->dest->data - 'A'))
                {
                    cout << "Cycle detected (closed by edge " << v->data
                         << "-" << e->dest->data << ")" << endl;
                    return true;
                }
            }
        }
    }
    cout << "No cycle detected" << endl;
    return false;
}

// ConnectedComponenets
int Graph::connectedComponents()
{
    DSU dsu(maxVertices);

    // union the endpoints of every edge
    for (vertex* v = vertices; v != nullptr; v = v->vNext)
        for (edge* e = v->aHead; e != nullptr; e = e->eNext)
            dsu.unite(v->data - 'A', e->dest->data - 'A');

    bool* printed = new bool[maxVertices] {false}; 
    int count = 0;

    for (vertex* v = vertices; v != nullptr; v = v->vNext)
    {
        int root = dsu.find(v->data - 'A');
        if (printed[root])
            continue;
        printed[root] = true;
        count++;

        // print in order
        cout << "Component " << count << ": ";
        for (int i = 0; i < maxVertices; i++)
        {
            for (vertex* u = vertices; u != nullptr; u = u->vNext)
            {
                if (u->data - 'A' == i && dsu.find(i) == root)
                    cout << u->data << " ";
            }
        }
        cout << endl;
    }
    delete[] printed;

    cout << "Number of connected components: " << count << endl;
    return count;
}