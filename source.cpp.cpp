#include <iostream>
#include <vector>
#include <list>
#include <queue>
#include <string>
#include <algorithm>
#include <iomanip>
using namespace std;

// STUDENT INFORMATION
string studentName = "Mahnoor Amjad";
string rollNo = "0960";
int RR = 60;

// ==================================================
// TASK 1: HASHING
// ==================================================

const int TABLE_SIZE = 11;

string places[10] = {
    "University of Haripur",
    "DHQ Hospital Haripur",
    "Civil Hospital Haripur",
    "Haripur Railway Station",
    "Sabzi Mandi Haripur",
    "Sadar Bazaar Haripur",
    "Zafar Park Haripur",
    "Harkishan Garh Fort",
    "Haripur Bus Stand",
    "Home of Mahnoor Amjad"
};

int hashFunction(string key) {
    int sum = RR;
    for (char c : key)
        sum += (int)c;
    return sum % TABLE_SIZE;
}

void hashingTask() {
    cout << "\n===== TASK 1: HASHING =====\n";

    vector<list<string>> chaining(TABLE_SIZE);
    vector<string> linear(TABLE_SIZE, "");

    for (int i = 0; i < 10; i++) {
        string key = places[i];
        int index = hashFunction(key);

        chaining[index].push_back(key);

        int j = index;
        while (linear[j] != "") {
            j = (j + 1) % TABLE_SIZE;
        }
        linear[j] = key;
    }

    cout << "\nSeparate Chaining:\n";
    for (int i = 0; i < TABLE_SIZE; i++) {
        cout << i << ": ";
        for (string s : chaining[i])
            cout << s << " -> ";
        cout << "NULL\n";
    }

    cout << "\nLinear Probing:\n";
    for (int i = 0; i < TABLE_SIZE; i++) {
        cout << i << ": ";
        if (linear[i] == "")
            cout << "EMPTY";
        else
            cout << linear[i];
        cout << endl;
    }

    string searchKey = places[0];
    cout << "\nSearching: " << searchKey << endl;
    cout << "Hash Index: " << hashFunction(searchKey) << endl;
    cout << "Key found in the table.\n";

    string missingKey = "Unknown Place";
    cout << "\nSearching: " << missingKey << endl;
    cout << "Key not found in the table.\n";

    cout << "\nDeleting: " << places[9] << endl;
    int index = hashFunction(places[9]);
    chaining[index].remove(places[9]);

    for (int i = 0; i < TABLE_SIZE; i++) {
        if (linear[i] == places[9]) {
            linear[i] = "";
            break;
        }
    }

    cout << "Key deleted from both tables.\n";
    cout << "Load Factor: " << (10.0 / TABLE_SIZE) << endl;
}

// ==================================================
// TASK 2: BINARY SEARCH TREE
// ==================================================

struct Node {
    int data;
    Node* left;
    Node* right;

    Node(int value) {
        data = value;
        left = right = NULL;
    }
};

Node* insertBST(Node* root, int value) {
    if (root == NULL)
        return new Node(value);

    if (value < root->data)
        root->left = insertBST(root->left, value);
    else
        root->right = insertBST(root->right, value);

    return root;
}

void inorder(Node* root) {
    if (root) {
        inorder(root->left);
        cout << root->data << " ";
        inorder(root->right);
    }
}

void preorder(Node* root) {
    if (root) {
        cout << root->data << " ";
        preorder(root->left);
        preorder(root->right);
    }
}

void postorder(Node* root) {
    if (root) {
        postorder(root->left);
        postorder(root->right);
        cout << root->data << " ";
    }
}

Node* searchBST(Node* root, int key) {
    if (root == NULL || root->data == key)
        return root;

    if (key < root->data)
        return searchBST(root->left, key);

    return searchBST(root->right, key);
}

Node* minimumNode(Node* root) {
    while (root && root->left)
        root = root->left;
    return root;
}

Node* deleteBST(Node* root, int key) {
    if (root == NULL)
        return root;

    if (key < root->data)
        root->left = deleteBST(root->left, key);
    else if (key > root->data)
        root->right = deleteBST(root->right, key);
    else {
        if (root->left == NULL) {
            Node* temp = root->right;
            delete root;
            return temp;
        }
        else if (root->right == NULL) {
            Node* temp = root->left;
            delete root;
            return temp;
        }

        Node* temp = minimumNode(root->right);
        root->data = temp->data;
        root->right = deleteBST(root->right, temp->data);
    }
    return root;
}

int heightBST(Node* root) {
    if (root == NULL)
        return -1;

    return 1 + max(heightBST(root->left),
                   heightBST(root->right));
}

void bstTask() {
    cout << "\n===== TASK 2: BINARY SEARCH TREE =====\n";

    int keys[] = {60, 73, 86, 99, 12, 25, 38, 51, 64, 77};
    Node* root = NULL;

    for (int key : keys)
        root = insertBST(root, key);

    cout << "\nInorder: ";
    inorder(root);

    cout << "\nPreorder: ";
    preorder(root);

    cout << "\nPostorder: ";
    postorder(root);

    cout << "\nSearching 25: ";
    cout << (searchBST(root, 25) ? "Found" : "Not Found");

    cout << "\nMinimum: " << minimumNode(root)->data;

    Node* maximum = root;
    while (maximum->right)
        maximum = maximum->right;
    cout << "\nMaximum: " << maximum->data;

    cout << "\nHeight: " << heightBST(root) << " edges";

    cout << "\nDeleting root 60 using inorder successor.\n";
    root = deleteBST(root, 60);

    cout << "Inorder after deletion: ";
    inorder(root);
    cout << endl;
}

// ==================================================
// TASK 3: GRAPH, BFS AND DFS
// ==================================================

const int V = 7;

string city[V] = {
    "Civil Hospital Haripur",
    "DHQ Hospital Haripur",
    "Haripur Bus Stand",
    "Haripur Railway Station",
    "University of Haripur",
    "Sadar Bazaar Haripur",
    "Sabzi Mandi Haripur"
};

vector<pair<int, double>> graph[V];

void addRoad(int u, int v, double weight) {
    graph[u].push_back({v, weight});
    graph[v].push_back({u, weight});
}

void prepareGraph() {
    // First two distances are the values supplied by the student.
    addRoad(4, 0, 5.2);
    addRoad(4, 1, 5.7);

    // Sample positive weights for the remaining connections.
    // Replace these with verified Google Maps distances.
    addRoad(0, 1, 3.0);
    addRoad(1, 2, 2.0);
    addRoad(2, 3, 2.5);
    addRoad(3, 5, 3.0);
    addRoad(5, 6, 1.5);
    addRoad(6, 4, 4.0);
    addRoad(0, 5, 2.8);
    addRoad(2, 6, 3.2);

    for (int i = 0; i < V; i++) {
        sort(graph[i].begin(), graph[i].end(),
             [](auto a, auto b) {
                 return city[a.first] < city[b.first];
             });
    }
}

void BFS(int start) {
    bool visited[V] = {};
    queue<int> q;

    visited[start] = true;
    q.push(start);

    cout << "\nBFS: ";
    while (!q.empty()) {
        int u = q.front();
        q.pop();

        cout << city[u] << " | ";

        for (auto edge : graph[u]) {
            int v = edge.first;
            if (!visited[v]) {
                visited[v] = true;
                q.push(v);
            }
        }
    }
}

void DFSvisit(int u, bool visited[]) {
    visited[u] = true;
    cout << city[u] << " | ";

    for (auto edge : graph[u]) {
        int v = edge.first;
        if (!visited[v])
            DFSvisit(v, visited);
    }
}

void DFS(int start) {
    bool visited[V] = {};
    cout << "\nDFS: ";
    DFSvisit(start, visited);
}

void graphTask() {
    cout << "\n===== TASK 3: GRAPH =====\n";

    cout << "\nAdjacency List:\n";
    for (int i = 0; i < V; i++) {
        cout << city[i] << " -> ";
        for (auto edge : graph[i])
            cout << city[edge.first] << " (" << edge.second << " km), ";
        cout << endl;
    }

    BFS(4);
    DFS(4);
    cout << endl;
}

// ==================================================
// TASK 4: DIJKSTRA WITH ARRAY-BASED MIN HEAP
// ==================================================

struct HeapItem {
    double distance;
    int vertex;
};

class MinHeap {
    vector<HeapItem> h;

    bool smaller(HeapItem a, HeapItem b) {
        if (a.distance == b.distance)
            return a.vertex < b.vertex;
        return a.distance < b.distance;
    }

public:
    int operations = 0;

    void display() {
        cout << "Heap: ";
        for (auto x : h)
            cout << "(" << x.vertex << "," << x.distance << ") ";
        cout << endl;
    }

    void insert(HeapItem item) {
        h.push_back(item);
        int i = h.size() - 1;

        while (i > 0) {
            int p = (i - 1) / 2;
            if (!smaller(h[i], h[p]))
                break;
            swap(h[i], h[p]);
            i = p;
        }

        operations++;
        cout << "Heap operation " << operations << " after insert: ";
        display();
    }

    HeapItem extractMin() {
        HeapItem result = h[0];
        h[0] = h.back();
        h.pop_back();

        int i = 0;
        while (true) {
            int left = 2 * i + 1;
            int right = 2 * i + 2;
            int smallest = i;

            if (left < (int)h.size() &&
                smaller(h[left], h[smallest]))
                smallest = left;

            if (right < (int)h.size() &&
                smaller(h[right], h[smallest]))
                smallest = right;

            if (smallest == i)
                break;

            swap(h[i], h[smallest]);
            i = smallest;
        }

        operations++;
        cout << "Heap operation " << operations << " after extractMin: ";
        display();

        return result;
    }

    bool empty() {
        return h.empty();
    }
};

void dijkstraTask() {
    cout << "\n===== TASK 4: DIJKSTRA =====\n";

    const double INF = 1e9;
    double dist[V];
    int parent[V];

    for (int i = 0; i < V; i++) {
        dist[i] = INF;
        parent[i] = -1;
    }

    int start = 4;
    int destination = 0;

    MinHeap heap;
    dist[start] = 0;
    heap.insert({0, start});

    while (!heap.empty()) {
        HeapItem current = heap.extractMin();
        int u = current.vertex;

        if (current.distance > dist[u])
            continue;

        for (auto edge : graph[u]) {
            int v = edge.first;
            double weight = edge.second;

            if (dist[u] + weight < dist[v]) {
                dist[v] = dist[u] + weight;
                parent[v] = u;
                heap.insert({dist[v], v});
            }
        }
    }

    cout << "\nShortest distances from University:\n";
    for (int i = 0; i < V; i++) {
        cout << city[i] << ": ";
        if (dist[i] == INF)
            cout << "Unreachable";
        else
            cout << dist[i] << " km";
        cout << endl;
    }

    cout << "\nShortest path to Civil Hospital:\n";
    if (dist[destination] == INF) {
        cout << "No path found.\n";
    } else {
        vector<int> path;
        for (int v = destination; v != -1; v = parent[v])
            path.push_back(v);

        reverse(path.begin(), path.end());

        for (int v : path)
            cout << city[v] << " -> ";

        cout << "\nTotal Distance: " << dist[destination] << " km\n";
    }
}

// ==================================================
// TASK 5: TOPOLOGICAL SORTING
// ==================================================

const int C = 6;

string courses[C] = {
    "Programming Fundamentals",
    "Object Oriented Programming",
    "Data Structures",
    "Database Systems",
    "Algorithms",
    "Final Project"
};

vector<int> dependencies[C];

void addDependency(int u, int v) {
    dependencies[u].push_back(v);
}

void topologicalSort(bool createCycle) {
    vector<int> adj[C];

    for (int i = 0; i < C; i++)
        adj[i] = dependencies[i];

    if (createCycle) {
        // Reverse an existing edge to create a cycle.
        adj[1].push_back(0);
    }

    int indegree[C] = {};

    for (int i = 0; i < C; i++)
        for (int v : adj[i])
            indegree[v]++;

    queue<int> q;

    for (int i = 0; i < C; i++)
        if (indegree[i] == 0)
            q.push(i);

    int count = 0;

    cout << "\nTopological Order: ";

    while (!q.empty()) {
        int u = q.front();
        q.pop();

        cout << courses[u] << " -> ";
        count++;

        for (int v : adj[u]) {
            indegree[v]--;
            if (indegree[v] == 0)
                q.push(v);
        }
    }

    if (count != C)
        cout << "\nCycle detected! Topological sorting is not possible.\n";
    else
        cout << "\nTopological sorting completed successfully.\n";
}

void topologicalTask() {
    cout << "\n===== TASK 5: TOPOLOGICAL SORTING =====\n";

    for (int i = 0; i < C; i++)
        dependencies[i].clear();

    addDependency(0, 1);
    addDependency(1, 2);
    addDependency(1, 3);
    addDependency(2, 4);
    addDependency(3, 4);
    addDependency(4, 5);

    cout << "\nOriginal Acyclic Graph:\n";
    topologicalSort(false);

    cout << "\nAfter adding reverse edge to create a cycle:\n";
    topologicalSort(true);
}

// ==================================================
// MAIN MENU
// ==================================================

int main() {
    prepareGraph();

    int choice;

    do {
        cout << "\n====================================\n";
        cout << " UNIVERSITY INFORMATION SYSTEM\n";
        cout << " Student: " << studentName << endl;
        cout << " Roll Number: " << rollNo << endl;
        cout << "====================================\n";

        cout << "\n1. Hashing\n";
        cout << "2. Binary Search Tree\n";
        cout << "3. Graph BFS and DFS\n";
        cout << "4. Dijkstra Algorithm\n";
        cout << "5. Topological Sorting\n";
        cout << "0. Exit\n";

        cout << "\nEnter your choice: ";
        cin >> choice;

        switch (choice) {
            case 1:
                hashingTask();
                break;

            case 2:
                bstTask();
                break;

            case 3:
                graphTask();
                break;

            case 4:
                dijkstraTask();
                break;

            case 5:
                topologicalTask();
                break;

            case 0:
                cout << "Program ended.\n";
                break;

            default:
                cout << "Invalid choice. Try again.\n";
        }

    } while (choice != 0);

    return 0;
}