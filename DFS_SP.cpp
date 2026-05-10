#include<iostream>
#include<omp.h>
#include<chrono>
#include<vector>
#include<stack>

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

    // Sequential DFS
    void sequential_dfs(int start){
        reset_visited();
        stack<int> s;

        s.push(start);
        visited[start] = true;

        while(!s.empty()){
            int current = s.top();
            s.pop();

            cout << current << " ";

            for(int i=0;i<graph[current].size();i++){
                int n = graph[current][i];
                if(!visited[n]){
                    visited[n] = true;
                    s.push(n);
                }
            }
        }
        cout << endl;
    }

    // Parallel DFS
    void parallel_dfs(int start){
        reset_visited();
        #pragma omp parallel
        {
            #pragma omp single
            dfs_task(start);
        }
    }

    void dfs_task(int start){
        stack<int> s;
        s.push(start);
        visited[start] = true;

        while(!s.empty()){
            int current = s.top();
            s.pop();

            cout << current << " ";

            #pragma omp parallel for
            for(int i=0;i<graph[current].size();i++){
                int n = graph[current][i];

                if(!visited[n]){
                    #pragma omp critical
                    {
                        if(!visited[n]){
                            visited[n] = true;
                            s.push(n);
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
    g.sequential_dfs(0);
    auto end = high_resolution_clock::now();
    double t1 = duration<double>(end-start).count();
    cout << "Sequential DFS Time: " << t1 << endl;

    start = high_resolution_clock::now();
    g.parallel_dfs(0);
    end = high_resolution_clock::now();
    double t2 = duration<double>(end-start).count();
    cout << "Parallel DFS Time: " << t2 << endl;

    cout << "SpeedUp: " << t1/t2 << endl;

    return 0;
}

