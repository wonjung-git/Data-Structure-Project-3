#include "MatrixGraph.h"
using namespace std;

MatrixGraph::MatrixGraph(bool type, int size) : Graph(type, size), m_Mat(size, vector<Weight>(size, 0))
{

}

void MatrixGraph::getAdjacentEdges(int vertex, Adjacent* result) const
{
	getAdjacentEdgesDirect(vertex, result);

	for (int i = 0; i < m_Size; i++) {
		if (i == vertex) continue;
		if (m_Mat[i][vertex] == 0) continue;

		Adjacent::iterator found = result->find(i);

		if (found == result->end()) {
			pair<int, Weight> p(i, m_Mat[i][vertex]);
			result->insert(p);
		}
		else if (m_Mat[i][vertex] < found->second) found->second = m_Mat[i][vertex];
		
	}
}

void MatrixGraph::getAdjacentEdgesDirect(int vertex, Adjacent* result) const
{
	int len = m_Mat[vertex].size();

	for (int i = 0; i < len; i++) {
		if (m_Mat[vertex][i] != 0) {
			pair<int, Weight> p(i, m_Mat[vertex][i]);
			result->insert(p);
		}
	}
}

Weight MatrixGraph::getEdgeWeight(int from, int to) const
{
	return m_Mat[from][to];
}

bool MatrixGraph::insertEdge(int from, int to, Weight weight)
{
	m_Mat[from][to] = weight;
	return 1;
}

bool MatrixGraph::printGraph(ostream* output) const
{

	printWeightMatrix(m_Mat, *output);

	return 1;
}

