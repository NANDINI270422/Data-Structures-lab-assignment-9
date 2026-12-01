
#include <iostream>
#include <queue>
#include <algorithm>
#include <climits>
using namespace std;

int adj[100][100];
int visited[100];
int V;

// 1. BFS
void BFS(int start) {
    for(int i=0; i<V; i++)
        visited[i] = 0;

    queue<int> q;
    q.push(start);
    visited[start] = 1;

    cout << "BFS: ";

    while(!q.empty()) {
        int u = q.front();
        q.pop();

        cout << u << " ";

        for(int i=0; i<V; i++) {
            if(adj[u][i] != 0 && !visited[i]) {
                visited[i] = 1;
                q.push(i);
            }
        }
    }
}

// 2. DFS
void DFS(int u) {
    visited[u] = 1;
    cout << u << " ";

    for(int i=0; i<V; i++) {
        if(adj[u][i] != 0 && !visited[i])
            DFS(i);
    }
}

// 3. Kruskal
struct Edge {
    int u, v, w;
};

Edge edges[5000];

bool compare(Edge a, Edge b) {
    return a.w < b.w;
}

int parent[100];

int findParent(int x) {
    if(parent[x] == x)
        return x;

    return parent[x] = findParent(parent[x]);
}

void Kruskal() {
    int E = 0;

    for(int i=0; i<V; i++) {
        for(int j=i+1; j<V; j++) {
            if(adj[i][j] != 0) {
                edges[E++] = {i, j, adj[i][j]};
            }
        }
    }

    sort(edges, edges+E, compare);

    for(int i=0; i<V; i++)
        parent[i] = i;

    int count = 0, cost = 0;

    cout << "Kruskal MST:\n";

    for(int i=0; i<E; i++) {
        int u = findParent(edges[i].u);
        int v = findParent(edges[i].v);

        if(u != v) {
            cout << edges[i].u << " - "
                 << edges[i].v << " : "
                 << edges[i].w << endl;

            parent[u] = v;
            cost += edges[i].w;
            count++;
        }
    }

    if(count != V-1)
        cout << "MST not possible (Disconnected graph)\n";
    else
        cout << "Total Cost: " << cost << endl;
}

// 4. Prim
void Prim() {
    int key[100], mst[100] = {0};
    int par[100];

    for(int i=0; i<V; i++) {
        key[i] = INT_MAX;
        par[i] = -1;
    }

    key[0] = 0;

    int cost = 0;

    for(int count=0; count<V; count++) {
        int u = -1;

        for(int i=0; i<V; i++) {
            if(!mst[i] && (u == -1 || key[i] < key[u]))
                u = i;
        }

        if(u == -1 || key[u] == INT_MAX) {
            cout << "MST not possible (Disconnected graph)";
            return;
        }

        mst[u] = 1;

        if(par[u] != -1) {
            cout << par[u] << " - " << u
                 << " : " << key[u] << endl;
            cost += key[u];
        }

        for(int v=0; v<V; v++) {
            if(adj[u][v] != 0 && !mst[v] &&
               adj[u][v] < key[v]) {
                key[v] = adj[u][v];
                par[v] = u;
            }
        }
    }

    cout << "Total Cost: " << cost << endl;
}

// 5. Dijkstra
void Dijkstra(int start) {
    int dist[100], used[100] = {0};

    for(int i=0; i<V; i++)
        dist[i] = INT_MAX;

    dist[start] = 0;

    for(int count=0; count<V; count++) {
        int u = -1;

        for(int i=0; i<V; i++) {
            if(!used[i] &&
               (u == -1 || dist[i] < dist[u]))
                u = i;
        }

        if(u == -1 || dist[u] == INT_MAX)
            break;

        used[u] = 1;

        for(int v=0; v<V; v++) {
            if(adj[u][v] > 0 && !used[v] &&
               dist[u] + adj[u][v] < dist[v]) {
                dist[v] = dist[u] + adj[u][v];
            }
        }
    }

    cout << "Shortest Distances:\n";

    for(int i=0; i<V; i++) {
        cout << start << " to " << i << " = ";

        if(dist[i] == INT_MAX)
            cout << "Not reachable\n";
        else
            cout << dist[i] << endl;
    }
}

// Main Function
int main() {
    int ch, start;

    cout << "Enter number of vertices: ";
    cin >> V;

    if(V < 1 || V > 100) {
        cout << "Invalid number of vertices";
        return 0;
    }

    cout << "Enter adjacency matrix (0 = no edge):\n";

    for(int i=0; i<V; i++) {
        for(int j=0; j<V; j++)
            cin >> adj[i][j];
    }

    do {
        cout << "\n\n1. BFS";
        cout << "\n2. DFS";
        cout << "\n3. Kruskal";
        cout << "\n4. Prim";
        cout << "\n5. Dijkstra";
        cout << "\n6. Exit";

        cout << "\nEnter choice: ";
        cin >> ch;

        switch(ch) {
            case 1:
                cout << "Enter starting vertex: ";
                cin >> start;

                if(start < 0 || start >= V) {
                    cout << "Invalid vertex";
                    break;
                }

                BFS(start);
                break;

            case 2:
                cout << "Enter starting vertex: ";
                cin >> start;

                if(start < 0 || start >= V) {
                    cout << "Invalid vertex";
                    break;
                }

                for(int i=0; i<V; i++)
                    visited[i] = 0;

                cout << "DFS: ";
                DFS(start);
                break;

            case 3:
                Kruskal();
                break;

            case 4:
                Prim();
                break;

            case 5:
                cout << "Enter starting vertex: ";
                cin >> start;

                if(start < 0 || start >= V) {
                    cout << "Invalid vertex";
                    break;
                }

                Dijkstra(start);
                break;

            case 6:
                cout << "Exiting...";
                break;

            default:
                cout << "Invalid choice";
        }

    } while(ch != 6);

    return 0;
}
