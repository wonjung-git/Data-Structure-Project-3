#include "ListGraph.h"

using namespace std;

ListGraph::ListGraph(bool type, int size) : Graph(type, size), m_List(size)
{

}

void ListGraph::getAdjacentEdges(int vertex, Adjacent* result) const
{
    getAdjacentEdgesDirect(vertex, result);

    for (int i = 0; i < m_Size; i++) {
        if (i == vertex) continue;

        Adjacent::const_iterator it = m_List[i].find(vertex);
        if (it != m_List[i].end()) {
            Adjacent::iterator found = result->find(i);

            if (found == result->end()) {
                pair<int, Weight> p(i, it->second);
                result->insert(p);
            }
            else if (it->second < found->second) found->second = it->second;
        }
    }
}

void ListGraph::getAdjacentEdgesDirect(int vertex, Adjacent* result) const
{
    result->insert(m_List[vertex].begin(), m_List[vertex].end());
}

Weight ListGraph::getEdgeWeight(int from, int to) const
{
    Adjacent::const_iterator it = m_List[from].find(to);

    // not exist weight
    if (it == m_List[from].end()) return 0;

    return it->second;
}

bool ListGraph::insertEdge(int from, int to, Weight weight)
{
	m_List[from][to] = weight;

    return 1;
}

bool ListGraph::printGraph(ostream* output) const
{
    for (int i = 0; i < m_Size; i++) {
        *output << "[" << i << "]";

        // adjacent node empty
        if (m_List[i].empty()) {
            *output << " ->";
        }
        else {
            Adjacent::const_iterator it;
            for (it = m_List[i].begin(); it != m_List[i].end(); it++) {
                int to = it->first;    // to node
                int w = it->second;   // weight

                //print
                *output << " -> (" << to << "," << w << ")";
            }
        }
        *output << endl;
    }
    return 1;
}

