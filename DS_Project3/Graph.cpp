#include "Graph.h"

using namespace std;

Graph::Graph(bool type, int size) : m_Type(type), m_Size(size)
{

}

Graph::~Graph()
{

}

bool Graph::getType() const
{
    return m_Type;
}

int Graph::getSize() const
{
    return m_Size;
}

bool Graph::validVertex(int vertex) const
{
    return 0 <= vertex && vertex < m_Size;
}

Adjacent Graph::getOutgoingEdges(int vertex) const
{
    Adjacent result;
    getAdjacentEdgesDirect(vertex, &result);
    return result;
}

Adjacent Graph::getEdgeView(int vertex, char direction) const
{
    // direction O
    if (direction == 'O') {
        return getOutgoingEdges(vertex);
    }
    // direction X
    else if(direction == 'X') {
        Adjacent result;
        collectUndirected(vertex, &result);
        return result;
    }
    else throw "not direction";
}

void Graph::collectUndirected(int vertex, Adjacent* result) const
{
    result->clear();

    // get Undirected
    getAdjacentEdges(vertex, result);
}

bool Graph::hasNegativeEdge() const
{
    for (int i = 0; i < m_Size; i++) {
        for (int j = 0; j < m_Size; j++) {
            if (i == j) continue;

            // found the negative weight
            if (getEdgeWeight(i, j) < 0) return 1;
        }
    }
    //not found the negative weight
    return 0;
}

void printWeightMatrix(const vector<vector<Weight> >& values,
                       ostream& out, bool markInfinity, Weight infinity)
{
    // size
    int n = values.size();

    // first row print
    out << "     ";
    for (int i = 0; i < n; i++) out << " [" << i << "]";
    out << endl;

    for (int i = 0; i < n; i++) {
        out << "[" << i << "]";
        for (int j = 0; j < n; j++) {
            out << "   ";
            if (markInfinity && values[i][j] == infinity) out << "x";
            else out << values[i][j];
        }
        out << endl;
    }
}

