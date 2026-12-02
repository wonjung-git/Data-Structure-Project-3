#include "SortEngine.h"

using namespace std;

vector<HeapEdge> merge(vector<HeapEdge> left, vector<HeapEdge> right, char order, uint64_t *counter) {
    vector<HeapEdge> result;

    while (!left.empty() && !right.empty()) {
        // front value compare
        if (compareEdges(left[0], right[0], order, counter)) {
            // merge
            result.push_back(left.front());
            left.erase(left.begin());
        }
        else {
            // merge
            result.push_back(right.front());
            right.erase(right.begin());
        }
    }
    
    // merge complete
    if (left.empty() && right.empty()) {
        return result;
    }
    // left empty -> right's rest insert
    else if (left.empty()) {
        result.insert(result.end(), right.begin(), right.end());
        return result;
    }
    // right empty -> left's rest insert
    else {
        result.insert(result.end(), left.begin(), left.end());
        return result;
    }

}

void mergeSort(const vector<HeapEdge>& input, char order,
               vector<HeapEdge>& result, uint64_t& comparisons,
               vector<MergePass>& passes)
{
    vector<HeapEdge> current = input;
    comparisons = 0;
    size_t width = 1;
    int n = current.size();
    
    while (width < n) {
        
        for (int left_n = 0; left_n < n; left_n += 2* width) {
            int mid_n = left_n + width < n ? left_n + width : n;
            int right_n = mid_n + width < n ? mid_n + width : n;
            if (mid_n >= right_n) continue;  // skip

            // left, right edge set
            vector<HeapEdge> left(current.begin() + left_n, current.begin() + mid_n);
            vector<HeapEdge> right(current.begin() + mid_n, current.begin() + right_n);

            // left, right merge
            vector<HeapEdge> temp = merge(left, right, order, &comparisons);

            // insert to current
            for (int i = left_n, j = 0; i < right_n; i++, j++) {
                current[i] = temp[j];
            }
        }

        // passes record
        MergePass pass;
        pass.width = width;
        pass.comparisons = comparisons;
        pass.data = current;
        passes.push_back(pass);

        // width increase
        width *= 2;
    }

    result = current;
}

bool computeSort(const Graph* graph, char direction, int vertex, char order, char method, SortResult& result)
{
    Adjacent edges = graph->getEdgeView(vertex, direction);

    // collect the edges
    vector<HeapEdge> edges_temp;
    for (Adjacent::const_iterator it = edges.begin(); it != edges.end(); it++) {
        edges_temp.push_back(HeapEdge(it->first, it->second));
    }
    if (edges_temp.empty()) throw 900;

    // result initialize
    result.direction = direction;
    result.vertex = vertex;
    result.order = order;
    result.method = method;
    result.input = edges_temp;
    
    //heap sort
    if (method == 'H') {
        EdgeHeap heap(order);

        // heap build
        heap.build(edges_temp);
        result.heapBuild = heap.data();
        result.heapBuildComparisons = heap.comparisons();

        // first pop
        result.heapSorted.push_back(heap.pop());
        result.heapAfterFirstPop = heap.data();
        result.heapFirstPopComparisons = heap.comparisons();

        // rest edges pop then heap sort
        while(!heap.empty()) result.heapSorted.push_back(heap.pop());
        result.heapComparisons = heap.comparisons();
    }
    // Merge sort
    else {
        uint64_t comparisons;
        vector<MergePass> passes;
        vector<HeapEdge> sorted;
        mergeSort(edges_temp, order, sorted, comparisons, passes);

        result.mergePasses = passes;
        result.mergeComparisons = comparisons;
        result.mergeSorted = sorted;
    }

    return 1;
}

void printSortResult(const SortResult& result, ostream& out)
{
    out << "========SORT========" << endl;
    if (result.direction == 'O') out << "Directed Graph SORT" << endl;
    else out << "Undirected Graph SORT" << endl;

    out << "Start: " << result.vertex << endl;
    out << "Order: " << result.order << endl;
    out << "Method: " << result.method << endl;

    out << "Input: ";
    bool first = 1;
    for (vector<HeapEdge>::const_iterator it = result.input.begin(); it != result.input.end(); it++) {
        if (!first) out << " -> ";
        out << "(" << it->to << "," << it->weight << ")";
        first = 0;
    }
    out << endl;

    printSortTrace(result, out);
    out << "=======================" << endl << endl;
}

void printSortTrace(const SortResult& result, ostream& out)
{
    // heap sort print
    if (result.method == 'H') {

        // HeapBuild print
        out << "HeapBuild: ";
        bool first = 1;
        for (vector<HeapEdge>::const_iterator it = result.heapBuild.begin(); it != result.heapBuild.end(); it++) {
            if (!first) out << " -> ";
            out << "(" << it->to << "," << it->weight << ")";
            first = 0;
        }
        out << endl;

        // HeapBuildComparisons print
        out << "HeapBuildComparisons: " << result.heapBuildComparisons << endl;

        // HeapFirstPop print
        out << "HeapFirstPop: (" << result.heapBuild.begin()->to << "," << result.heapBuild.begin()->weight << ")" << endl;

        // HeapAfterFirstPop print
        out << "HeapAfterFirstPop: ";
        first = 1;
        for (vector<HeapEdge>::const_iterator it = result.heapAfterFirstPop.begin(); it != result.heapAfterFirstPop.end(); it++) {
            if (!first) out << " -> ";
            out << "(" << it->to << "," << it->weight << ")";
            first = 0;
        }
        out << endl;

        // HeapFirstPopComparisons print
        out << "HeapFirstPopComparisons: " << result.heapFirstPopComparisons << endl;

        // heap print
        out << "Heap: ";
        first = 1;
        for (vector<HeapEdge>::const_iterator it = result.heapSorted.begin(); it != result.heapSorted.end(); it++) {
            if (!first) out << " -> ";
            out << "(" << it->to << "," << it->weight << ")";
            first = 0;
        }
        out << endl;

        // HeapComparisons print
        out << "HeapComparisons: " << result.heapComparisons << endl;

    }
    // Merge sort print
    else {
        // MergePasses print
        out << "MergePasses: " << result.mergePasses.size() << endl;

        for (int i = 0; i < result.mergePasses.size(); i++) {
            out << "MergeWidth: " << result.mergePasses[i].width;
            out << " Comparisons: " << result.mergePasses[i].comparisons << endl;
            out << "MergeData: ";

            int first = 1;
            for (vector<HeapEdge>::const_iterator it = result.mergePasses[i].data.begin(); it != result.mergePasses[i].data.end(); it++) {
                if (!first) out << " -> ";
                out << "(" << it->to << "," << it->weight << ")";
                first = 0;
            }
            out << endl;
        }

        out << "Merge: ";
        int first = 1;
        for (vector<HeapEdge>::const_iterator it = result.mergeSorted.begin(); it != result.mergeSorted.end(); it++) {
            if (!first) out << " -> ";
            out << "(" << it->to << "," << it->weight << ")";
            first = 0;
        }
        out << endl;

        out << "MergeComparisons: " << result.mergeComparisons << endl;
    }
}

