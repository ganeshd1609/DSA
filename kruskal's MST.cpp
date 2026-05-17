#include<iostream>
#include<algorithm>
using namespace std;

class Edge {
public:
    int src, dest, weight;
};

bool compare(Edge a, Edge b) {
    return a.weight < b.weight;
}

int parent[100];

int find(int i) {

    if(parent[i] == i)
        return i;

    return find(parent[i]);
}

void unionSet(int a, int b) {

    int rootA = find(a);
    int rootB = find(b);

    parent[rootA] = rootB;
}

int main() {

    int V, E;

    cout << "Enter number of villages: ";
    cin >> V;

    cout << "Enter number of pipes: ";
    cin >> E;

    Edge edges[100];

    for(int i = 0; i < E; i++) {

        cout << "\nEnter source village: ";
        cin >> edges[i].src;

        cout << "Enter destination village: ";
        cin >> edges[i].dest;

        cout << "Enter pipe cost: ";
        cin >> edges[i].weight;
    }

    sort(edges, edges + E, compare);

    for(int i = 0; i < V; i++) {
        parent[i] = i;
    }

    int totalCost = 0;
    int count = 0;

    cout << "\nMinimum Spanning Tree:\n";

    for(int i = 0; i < E; i++) {

        int a = find(edges[i].src);
        int b = find(edges[i].dest);

        if(a != b) {

            cout << edges[i].src << " - "
                 << edges[i].dest
                 << " : "
                 << edges[i].weight << endl;

            totalCost += edges[i].weight;

            unionSet(a, b);

            count++;
        }

        if(count == V - 1)
            break;
    }

    cout << "\nMinimum Cost = " << totalCost;

    return 0;
}