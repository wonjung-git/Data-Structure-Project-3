#include "EdgeHeap.h"

using namespace std;

int compareEdges(const HeapEdge& a, const HeapEdge& b, char order, uint64_t* counter)
{
    if(counter != nullptr) (*counter)++;

    if (order == 'A') {
        if (a.weight != b.weight) return a.weight < b.weight;
        return a.to < b.to;
    }
    else {
        if (a.weight != b.weight) return a.weight > b.weight;
        return a.to < b.to;
    }
    
}

EdgeHeap::EdgeHeap(char order) : ascending(order == 'A'), comparisonCount(0)
{

}

bool EdgeHeap::empty() const
{
    return heap.empty();
}

size_t EdgeHeap::size() const
{
    return heap.size();
}

uint64_t EdgeHeap::comparisons() const
{
    return comparisonCount;
}

const vector<HeapEdge>& EdgeHeap::data() const
{
    return heap;
}

bool EdgeHeap::precedes(const HeapEdge& a, const HeapEdge& b)
{
    if (ascending) return compareEdges(a, b, 'A', &comparisonCount);
    else return compareEdges(a, b, 'D', &comparisonCount);
}

void EdgeHeap::build(const vector<HeapEdge>& input)
{
    heap = input;
    for (int i = heap.size() / 2 - 1; i >= 0; i--) {
        siftDown((size_t)i);
    }
}

void EdgeHeap::siftUp(size_t index)
{
    if (index == 0) return;


    if (precedes(heap[index], heap[(index - 1) / 2])) {
        // swap parent and higher-priority child
        HeapEdge temp = heap[index];
        heap[index] = heap[(index - 1) / 2];
        heap[(index - 1) / 2] = temp;

        siftUp((index - 1) / 2);
    }
}

void EdgeHeap::siftDown(size_t index)
{
    size_t n = heap.size();

    while (true) {
        size_t left = 2 * index + 1;
        size_t right = left + 1;
        size_t best = index;

        if (left >= n) break;

        best = left;

        if (right < n && precedes(heap[right], heap[left]))
            best = right;

        if (!precedes(heap[best], heap[index]))
            break;

        // swap parent and higher-priority child
        HeapEdge temp = heap[index];
        heap[index] = heap[best];
        heap[best] = temp;
        index = best;
    }
}

void EdgeHeap::push(const HeapEdge& edge)
{
    heap.push_back(edge);
    siftUp(heap.size() - 1);
}

HeapEdge EdgeHeap::pop()
{
    // heap size check
    if (heap.size() == 0) throw 900;

    HeapEdge temp = heap[0];
    heap[0] = heap.back();
    heap.pop_back();

    if (!heap.empty()) siftDown(0);

    return temp;
}

// return 1 -> a is higher priority
// return 0 -> b is higher priority
bool KruskalHeap::precedes(const MstEdge& a, const MstEdge& b) const
{
    if (a.weight != b.weight) return a.weight < b.weight;
    if (a.from != b.from) return a.from < b.from;
    return a.to < b.to;
}

void KruskalHeap::siftDown(size_t index)
{
    size_t n = heap.size();

    while (true) {
        size_t left = 2 * index + 1;
        size_t right = left + 1;
        size_t best = index;

        if (left >= n) break;

        best = left;

        if (right < n && precedes(heap[right], heap[left]))
            best = right;

        if (!precedes(heap[best], heap[index]))
            break;

        // swap parent and higher-priority child
        MstEdge temp = heap[index];
        heap[index] = heap[best];
        heap[best] = temp;
        index = best;
    }
}

void KruskalHeap::build(const vector<MstEdge>& input)
{
    heap = input;
    for (int i = heap.size() / 2 - 1; i >= 0; i--) {
        siftDown((size_t)i);
    }
}

bool KruskalHeap::empty() const
{
    return heap.empty();
}

MstEdge KruskalHeap::pop()
{
    MstEdge temp = heap[0];
    heap[0] = heap.back();
    heap.pop_back();
    
    if (!heap.empty()) siftDown(0);

    return temp;
}

