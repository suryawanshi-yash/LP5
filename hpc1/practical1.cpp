#include <iostream>
#include <queue>
#include <stack>
#include <omp.h>
#include <vector>

using namespace std;

class Graph{

    int v;
    vector<vector<int>> adj;

    public:
    Graph(int v){
        this->v = v;
        adj.resize(v);
    }

    void addEdge(int a, int b){
        adj[a].push_back(b);
        adj[b].push_back(a);
    }

    void parallelBfs(int start){
        queue<int> q;
        vector<bool> visited(v,false);

        visited[start] = true;
        q.push(start);

        cout<< "parallel Bfs using openmp"<<endl;

        while(!q.empty()){
            int node = q.front();
            q.pop();
            cout << node <<"->";

            #pragma omp parallel for
            for(int i=0;i<adj[node].size();i++){
                int neighbours = adj[node][i];

                if(!visited[neighbours]){
                    #pragma omp critical
                    if(!visited[neighbours]){
                        visited[neighbours] = true;
                        q.push(neighbours);
                    }
                }
            }
        }
        cout <<endl;
    }

    void parallelDfs(int start){
        vector<bool> visited(v,false);
        stack<int> st;

        visited[start] = true;
        st.push(start);

        cout<< "parallel dfs using openmp"<<endl;

        while(!st.empty()){
            int node = st.top();
            st.pop();
            cout<<node<<"->";

            #pragma omp parallel for
            for(int i=0;i<adj[node].size();i++){
                int neighbour = adj[node][i];

                if(!visited[neighbour]){
                    #pragma omp critical
                    if(!visited[neighbour]){
                        visited[neighbour] = true;
                        st.push(neighbour);
                    }
                }
            }
        }
    }

};

int main(){
    Graph g(6);

    g.addEdge(0,1);
    g.addEdge(0,2);
    g.addEdge(1,3);
    g.addEdge(2,4);
    g.addEdge(3,5);
    g.addEdge(4,5);

    g.parallelBfs(0);

    g.parallelDfs(0);
}


/*This program implements parallel Breadth First Search (BFS) and Depth First Search (DFS) traversal on an undirected graph using OpenMP. The main objective of the program is to demonstrate how graph traversal algorithms can be parallelized using multithreading in High Performance Computing (HPC). The graph is represented using an adjacency list, which is memory efficient and suitable for sparse graphs. In the program, a Graph class is created that stores the number of vertices and the adjacency list representation of the graph. The adjacency list is implemented using a vector of vectors where each index represents a node and stores all its neighboring nodes.
The constructor initializes the graph with a given number of vertices and resizes the adjacency list accordingly. The addEdge() function is used to create connections between vertices. Since the graph is undirected, edges are added in both directions, meaning if node a is connected to node b, then node b is also connected to node a.
The parallelBfs() function performs Breadth First Search traversal using OpenMP. BFS is a graph traversal algorithm that visits nodes level by level. It uses a queue data structure that follows FIFO (First In First Out) order. Initially, a visited array is created to keep track of visited nodes and avoid revisiting the same node multiple times. The starting node is marked as visited and inserted into the queue. The traversal continues until the queue becomes empty. In every iteration, the front node is removed from the queue and printed.
The important concept in this BFS implementation is parallelization using OpenMP. The neighbors of the current node are processed using the OpenMP directive:
#pragma omp parallel for
This directive divides loop iterations among multiple threads so that different neighboring nodes can be processed simultaneously. This improves execution speed on multicore processors. However, since multiple threads access shared resources like the queue and visited array, race conditions may occur. A race condition happens when multiple threads try to modify shared data simultaneously, causing inconsistent results. To avoid this problem, a critical section is used:
#pragma omp critical
The critical section ensures that only one thread can update the queue and visited array at a time. Inside the critical block, the node is marked as visited and inserted into the queue safely.
The parallelDfs() function performs Depth First Search traversal using OpenMP. DFS explores nodes deeply before backtracking. Unlike BFS, DFS uses a stack data structure that follows LIFO (Last In First Out) order. The starting node is pushed into the stack and marked as visited. The algorithm repeatedly removes the top node from the stack and explores its neighbors. Similar to BFS, neighbor traversal is parallelized using #pragma omp parallel for. Multiple threads process neighboring nodes concurrently. Since the stack and visited array are shared among threads, critical sections are again used to ensure synchronization and avoid race conditions.
The graph used in the program contains six vertices connected using edges. The BFS and DFS traversal start from node 0. BFS visits nodes level by level, while DFS explores one path completely before moving to another path. Both BFS and DFS have a time complexity of:
O(V+E)
where:
V represents the number of vertices
E represents the number of edges
The program demonstrates important HPC concepts such as parallelism, multithreading, synchronization, shared memory, and race condition handling. OpenMP provides an easy method for implementing parallelism in C++ using compiler directives. This program also highlights that although parallelism improves performance, excessive synchronization using critical sections may reduce efficiency because threads may need to wait for one another.
Key Points for Viva
Basic Concepts
HPC stands for High Performance Computing
OpenMP is used for parallel programming
OpenMP works on shared memory architecture
Threads execute tasks simultaneously
Graph Concepts
Graph represented using adjacency list
Adjacency list is memory efficient
Graph is undirected
BFS Concepts
BFS means Breadth First Search
Traverses graph level by level
Uses Queue (FIFO)
DFS Concepts
DFS means Depth First Search
Traverses deeply before backtracking
Uses Stack (LIFO)
OpenMP Concepts
#pragma omp parallel for parallelizes loops
Multiple threads execute loop iterations simultaneously
Improves performance on multicore systems
Synchronization Concepts
Queue and stack are shared resources
Multiple threads accessing shared data causes race condition
#pragma omp critical prevents race conditions
Important Viva Points
Parallelism occurs during neighbor traversal
BFS and DFS are not fully parallel
Only neighbor processing is parallelized
Critical section ensures thread safety
Time Complexity
For both BFS and DFS:
O(V+E)

Advantages
Faster execution
Efficient utilization of CPU cores
Demonstrates parallel graph traversal
Limitations
Critical sections may reduce performance
Synchronization overhead exists
Parallel BFS/DFS is more complex than sequential traversal*/
