#include "GraphMethod.h"
#include <queue>
#include <stack>

using namespace std;

bool BFS(const Graph* graph, char direction, int start, ostream& out)
{
	// aready visited check array
	vector<bool> visit(graph->getSize(), false);
	queue<int> q;
    visit[start] = true;
	q.push(start);

    out << "==========BFS==========" << endl;
    if(direction == 'O') out << "Directed Graph BFS" << endl;
    else out << "Undirected Graph BFS" << endl;
    out << "Start: " << start << endl;

    bool first = true;
    while (!q.empty()) {
        int current = q.front();
        q.pop();

        // print, first is not arrow
        if (!first) out << " -> ";
        out << current;
        first = false;

        // collect the Adjacent
        Adjacent adj = graph->getEdgeView(current, direction);

        for (Adjacent::const_iterator it = adj.begin(); it != adj.end(); ++it) {
            int next = it->first;
            if (!visit[next]) {
                visit[next] = true; // visited check
                q.push(next);
            }
        }
    }
    out << endl;
    out << "=======================" << endl << endl;
    return true;
}

bool DFS(const Graph* graph, char direction, int start, ostream& out)
{
    // aready visited check array
    vector<bool> visit(graph->getSize(), false);
    stack<int> s;

    s.push(start);

    out << "==========DFS==========" << endl;
    if (direction == 'O') out << "Directed Graph DFS" << endl;
    else out << "Undirected Graph DFS" << endl;
    out << "Start: " << start << endl;

    bool first = true;
    while (!s.empty()) {
        int current = s.top();
        s.pop();

        if (visit[current]) continue;
        visit[current] = true;

        // print, first is not arrow
        if (!first) out << " -> ";
        out << current;
        first = false;

        // collect the Adjacent
        Adjacent adj = graph->getEdgeView(current, direction);

        for (Adjacent::const_reverse_iterator it = adj.rbegin(); it != adj.rend(); ++it) {
            if (!visit[it->first]) s.push(it->first);
        }
    }
    out << endl;
    out << "=======================" << endl << endl;
    return true;
}

int findRoot(vector<int>& parent, int x)
{
    while (parent[x] != x) {
        x = parent[x];      // move up to the parent
    }
    return x;
}

bool Kruskal(const Graph* graph, ostream& out)
{
    if (graph == nullptr) throw 500;
    int n = graph->getSize();

    vector<int> union_set(n);

    for (int i = 0; i < n; i++) union_set[i] = i;

    // collect the edges
    vector<MstEdge> edges;
    for (int i = 0; i < n; i++) {
        Adjacent adj;
        graph->getAdjacentEdgesDirect(i, &adj);
        for (Adjacent::const_iterator it = adj.begin(); it != adj.end(); ++it) {
            int v = it->first;
            if (i == v) continue;
            int a = (i < v) ? i : v;
            int b = (i < v) ? v : i;
            edges.push_back(MstEdge(a, b, it->second));
        }
    }

    // edge heap build
    KruskalHeap heap;
    heap.build(edges);


    vector<vector<Weight> > mst(n, vector<Weight>(n, 0));   // 0 is no edge
    Weight cost = 0;
    int count = 0;

    while (!heap.empty() && count < n - 1) {
        MstEdge edge = heap.pop();
        int pa = findRoot(union_set, edge.from);
        int pb = findRoot(union_set, edge.to);
        if (pa == pb) continue;     // cycle

        union_set[pa] = pb;            // two set merge
        mst[edge.from][edge.to] = edge.weight; 
        mst[edge.to][edge.from] = edge.weight;
        cost += edge.weight;
        count++;
    }

    // not connect error
    if (count != n - 1) throw 500;

    // print success
    out << "========KRUSKAL========\n";
    for (int i = 0; i < n; i++) {
        out << "[" << i << "]";
        for (int j = 0; j < n; j++) {
            if (mst[i][j] != 0) out << " " << j << "(" << mst[i][j] << ")";
        }
        out << "\n";
    }
    out << "Cost: " << cost << endl;
    out << "=======================" << endl << endl;
    return 1;
}

static int Choose(const vector<bool>& s, const vector<Weight>& dist, int n, Weight INF)
{
    int u = -1;
    for (int w = 0; w < n; w++) {
        if (s[w] || dist[w] == INF) continue;
        if (u == -1 || dist[w] < dist[u]) u = w;   // keep the smaller index on a tie
    }
    return u;
}

bool Dijkstra(const Graph* graph, char direction, int start, ostream& out)
{
    // error
    if (graph == nullptr || !graph->validVertex(start)) throw 600;
    if (direction != 'O' && direction != 'X') throw 600;     // direction error
    if (graph->hasNegativeEdge()) throw 600;      // negative weight -> error

    int n = graph->getSize();
    const Weight INF = (Weight)1 << 60;             // infinit

    vector<bool> s(n, 0);       // shortest path fixed check array
    vector<Weight> dist(n, INF);    // dist[i] -> current shortest path(start to i)
    vector<int> prev(n, -1);        // prev[i] -> previous vertex of i on the shortest path

    // initialize with the edges leaving the start vertex
    Adjacent startEdges = graph->getEdgeView(start, direction);
    for (Adjacent::const_iterator it = startEdges.begin(); it != startEdges.end(); ++it) {
        dist[it->first] = it->second;
        prev[it->first] = start;
    }
    s[start] = 1;
    dist[start] = 0;

    // determine n-1 paths from the start vertex
    for (int i = 0; i < n - 2; i++) {
        // smallest choice and check
        int u = Choose(s, dist, n, INF);
        if (u == -1) break;
        s[u] = 1;

        // current path to w VS path to u + (u -> w)
        Adjacent adj = graph->getEdgeView(u, direction);
        for (Adjacent::const_iterator it = adj.begin(); it != adj.end(); ++it) {
            int w = it->first;
            if (s[w] == false && dist[u] + it->second < dist[w]) {
                dist[w] = dist[u] + it->second;
                prev[w] = u;
            }
        }
    }

    // print the path and cost
    out << "========DIJKSTRA========" << endl;
    if(direction == 'O') out << "Directed Graph Dijkstra" << endl;
    else out << "Undirected Graph Dijkstra" << endl;

    out << "Start: " << start << endl;

    for (int i = 0; i < n; i++) {
        out << "[" << i << "] ";
        if (dist[i] == INF) {       // unreachable vertex
            out << "x" << endl;
            continue;
        }

        // follow prev from i back to start, then print reverse order
        stack<int> path;
        for (int cur = i; cur != -1; cur = prev[cur]) path.push(cur);

        bool first = true;
        while (!path.empty()) {
            if (!first) out << " -> ";
            out << path.top();
            path.pop();
            first = false;
        }
        out << " (" << dist[i] << ")" << endl;
    }
    out << "=======================" << endl << endl;
    return 1;
}

bool Bellmanford(const Graph* graph, char direction, int start, int end, ostream& out)
{
    // error
    if (graph == nullptr || !graph->validVertex(start) || !graph->validVertex(end)) throw 700;
    if (direction != 'O' && direction != 'X') throw 700;     // direction error

    int n = graph->getSize();
    const Weight INF = (Weight)1 << 60;             // infinit number define

    vector<Weight> dist(n, INF);    // dist[i] -> current shortest path(start to i)
    vector<int> prev(n, -1);        // prev[i] -> previous vertex of i on the shortest path

    dist[start] = 0;

    // repeat n-1
    for (int i = 0; i < n - 1; i++) {
        for (int u = 0; u < n; u++) {
            // collect edges
            Adjacent edges = graph->getEdgeView(u, direction);

            // all edge calculate
            for (Adjacent::const_iterator it = edges.begin(); it != edges.end(); it++) {
                if (dist[u] != INF && dist[u] + it->second < dist[it->first]) {
                    dist[it->first] = dist[u] + it->second;
                    prev[it->first] = u;
                }

            }
        }
    }

    // check negative cycle
    for (int u = 0; u < n; u++) {
        Adjacent edges = graph->getEdgeView(u, direction);
        for (Adjacent::const_iterator it = edges.begin(); it != edges.end(); it++) {
            if (dist[u] != INF && dist[u] + it->second < dist[it->first])
                throw 700;
        }
    }

    // print the path and cost
    out << "========BELLMANFORD========" << endl;
    if (direction == 'O') out << "Directed Graph Bellman-Ford" << endl;
    else out << "Undirected Graph Bellman-Ford" << endl;

    // not exist way to end
    if (dist[end] == INF) {
        out << "x" << endl;
        out << "=======================" << endl << endl;
        return 1;
    }

    stack<int> s;
    s.push(end);

    int num_temp = end;
    while (num_temp != start) {
        s.push(prev[num_temp]);
        num_temp = prev[num_temp];
    }

    // path print
    bool first = 1;
    while (!s.empty()) {
        if (!first) out << " -> ";
        out << s.top();
        s.pop();
        first = 0;
    }
    out << endl;

    // cost print
    out << "Cost: " << dist[end] << endl;

    out << "=======================" << endl << endl;
    return 1;
}

bool FLOYD(const Graph* graph, char direction, ostream& out)
{
    int n = graph->getSize();
    const Weight INF = (Weight)1 << 60;   // infinit number define

    // initialize
    vector<vector<Weight>> dist(n, vector<Weight>(n, INF));

    for (int i = 0; i < n; i++) {
        // own weight is 0
        dist[i][i] = 0;

        // i to other -> weight check
        Adjacent i_temp = graph->getEdgeView(i, direction);
        for (Adjacent::const_iterator it = i_temp.begin(); it != i_temp.end(); it++) {
            dist[i][it->first] = it->second;
        }
    }

    // all shortest path calculate
    for (int k = 0; k < n; k++) {
        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++) {
                if (dist[i][k] == INF || dist[k][j] == INF) continue;

                if (dist[i][j] > dist[i][k] + dist[k][j])
                    dist[i][j] = dist[i][k] + dist[k][j];
            }
        // negative cycle error
        for (int i = 0; i < n; i++)
            if (dist[i][i] < 0) throw 800;
    }

    //print
    out << "============FLOYD============" << endl;
    if (direction == 'O') out << "Directed ";
    else out << "Undirected ";
    out << "Graph Floyd" << endl;

    printWeightMatrix(dist, out, true, INF);

    out << "============================" << endl << endl;

    return 1;
}

bool SORT(const Graph* graph, char direction, int vertex, char order, char method, ostream& out)
{
    SortResult result;
    computeSort(graph, direction, vertex, order, method, result);
    printSortResult(result, out);

    return 1;
}

