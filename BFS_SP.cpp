#include<iostream>
#include<omp.h>
#include<chrono>
#include<vector>
#include<queue>

using namespace std;
using namespace chrono;

class Graph{
public:
    int vertices;
    vector<vector<int>> graph;
    vector<bool> visited;

    Graph(int v){
        vertices = v;
        graph.resize(v);
        visited.resize(v, false);
    }

    void reset_visited(){
        for(int i=0;i<vertices;i++)
            visited[i] = false;
    }

    void add_edge(int a, int b){
        graph[a].push_back(b);
        graph[b].push_back(a);
    }

    // Sequential BFS
    void sequential_bfs(int start){
        reset_visited();
        queue<int> q;

        q.push(start);
        visited[start] = true;

        while(!q.empty()){
            int current = q.front();
            q.pop();

            cout << current << " ";

            for(int i=0;i<graph[current].size();i++){
                int n = graph[current][i];
                if(!visited[n]){
                    visited[n] = true;
                    q.push(n);
                }
            }
        }
        cout << endl;
    }

    // Parallel BFS
    void parallel_bfs(int start){
        reset_visited();
        #pragma omp parallel
        {
            #pragma omp single
            bfs_task(start);
        }
    }

    void bfs_task(int start){
        queue<int> q;
        q.push(start);
        visited[start] = true;

        while(!q.empty()){
            int current = q.front();
            q.pop();

            cout << current << " ";

            #pragma omp parallel for
            for(int i=0;i<graph[current].size();i++){
                int n = graph[current][i];

                if(!visited[n]){
                    #pragma omp critical
                    {
                        if(!visited[n]){
                            visited[n] = true;
                            q.push(n);
                        }
                    }
                }
            }
        }
        cout << endl;
    }
};

int main(){
    int V = 10, E = 100;
    Graph g(V);

    for(int i=0;i<E;i++){
        int a = rand()%V;
        int b = rand()%V;
        if(a!=b) g.add_edge(a,b);
    }

    auto start = high_resolution_clock::now();
    g.sequential_bfs(0);
    auto end = high_resolution_clock::now();
    double t1 = duration<double>(end-start).count();
    cout << "Sequential BFS Time: " << t1 << endl;

    start = high_resolution_clock::now();
    g.parallel_bfs(0);
    end = high_resolution_clock::now();
    double t2 = duration<double>(end-start).count();
    cout << "Parallel BFS Time: " << t2 << endl;

    cout << "SpeedUp: " << t1/t2 << endl;

    return 0;
}


