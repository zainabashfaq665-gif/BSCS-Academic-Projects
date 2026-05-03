#ifndef BFS_H
#define BFS_H

#include <iostream>
#include <string>
#include <fstream>
#include<cstdlib>
#include <sstream>

using namespace std;

#define MAX_AIRPORTS 100

struct Airport {
    int id;
    string code;
    string name;
    string city;
    string country;
    int emergency;
    Airport() { id = -1; code = ""; name = ""; city = ""; country = ""; emergency = 0; }
};

class Graph {
private:
    int V;
    int adj[MAX_AIRPORTS][MAX_AIRPORTS];
    Airport airports[MAX_AIRPORTS];

    void clearAdj() {
        for (int i = 0; i < MAX_AIRPORTS; i++)
            for (int j = 0; j < MAX_AIRPORTS; j++)
                adj[i][j] = 0;
    }

public:
    Graph() { V = 0; clearAdj(); }

    bool LoadAirports(const string& filename) {
        ifstream fin(filename.c_str());
        if (!fin) return false;
        string line;
        V = 0;
        while (getline(fin, line)) {
            if (line.size() == 0) continue;
            string parts[6];
            int i = 0;
            string token;
            stringstream ss(line);
            while (i < 6 && getline(ss, token, ',')) {
                parts[i++] = token;
            }
            if (i < 6) continue;
            Airport a;
            a.id = atoi(parts[0].c_str());
            a.code = parts[1];
            a.name = parts[2];
            a.city = parts[3];
            a.country = parts[4];
            a.emergency = atoi(parts[5].c_str());
            if (a.id >= 0 && a.id < MAX_AIRPORTS) {
                airports[a.id] = a;
                if (a.id >= V) V = a.id + 1;
            }
        }
        fin.close();
        return true;
    }

    bool LoadRoutes(const string& filename) {
        ifstream fin(filename.c_str());
        if (!fin) return false;
        string line;
        while (getline(fin, line)) {
            if (line.size() == 0) continue;
            string parts[2];
            int i = 0;
            string token;
            stringstream ss(line);
            while (i < 2 && getline(ss, token, ',')) {
                parts[i++] = token;
            }
            if (i < 2) continue;
            int u = atoi(parts[0].c_str());
            int v = atoi(parts[1].c_str());
            if (u >= 0 && u < MAX_AIRPORTS && v >= 0 && v < MAX_AIRPORTS) {
                adj[u][v] = 1;
                // if undirected: adj[v][u] = 1;
            }
        }
        fin.close();
        return true;
    }

    void BFS(int src, int dest) {
        if (src < 0 || src >= V || dest < 0 || dest >= V) {
            cout << "Invalid airport indices.\n";
            return;
        }
        const int INF = 1000000;
        int dist[MAX_AIRPORTS];
        int parent[MAX_AIRPORTS];
        int color[MAX_AIRPORTS];
        for (int i = 0; i < V; i++) {
            dist[i] = INF;
            parent[i] = -1;
            color[i] = 0;
        }
        int queueArr[MAX_AIRPORTS];
        int qhead = 0, qtail = 0;
        queueArr[qtail++] = src;
        color[src] = 1;
        dist[src] = 0;
        parent[src] = -1;
        while (qhead < qtail) {
            int u = queueArr[qhead++];
            for (int v = 0; v < V; v++) {
                if (adj[u][v] && color[v] == 0) {
                    color[v] = 1;
                    dist[v] = dist[u] + 1;
                    parent[v] = u;
                    queueArr[qtail++] = v;
                }
            }
            color[u] = 2;
        }

        cout << "Airport\tDistance\tParent\n";
        for (int i = 0; i < V; i++) {
            string name = airports[i].name;
            if (name.size() == 0) name = airports[i].city;
            cout << i << "(" << airports[i].code << ")\t";
            if (dist[i] == INF) cout << "INF\t\t";
            else cout << dist[i] << "\t\t";
            if (parent[i] == -1) cout << "None\n"; else cout << parent[i] << "\n";
        }

        if (dist[dest] == INF) {
            cout << "No route from " << src << " to " << dest << ".\n";
            return;
        }

        cout << "Minimum stops from " << airports[src].city << " to " << airports[dest].city << ": " << dist[dest] << "\n";
        int path[MAX_AIRPORTS];
        int idx = 0;
        int cur = dest;
        while (cur != -1) {
            path[idx++] = cur;
            cur = parent[cur];
        }
        cout << "Route: ";
        for (int i = idx - 1; i >= 0; i--) {
            cout << airports[path[i]].city;
            if (i > 0) cout << " -> ";
        }
        cout << "\n";
    }

    int VertexCount() { return V; }
    Airport GetAirport(int id) { return airports[id]; }
};

#endif
