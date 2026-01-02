#include <iostream>
using namespace std;
class MaxHeap{
    private :
    int capacity;
    int size;
    int *heap;
void swap(int& a, int &b){
    int temp;
    temp = a;
    a = b;
    b = temp;
}
   int parent(int i) {
         return i/2;
         }
   int left(int i) {
             return 2 * i; 
        }
   int right(int i) {  
            return 2 * i + 1;
        }
    void maxHeapify(int i) {
        int largest;
        int l = left(i);
        int r = right(i);
        if (l < size && heap[l] > heap[largest])
            largest = l;
            else largest = i;
        if (r < size && heap[r] > heap[largest])
            largest = r;

        if (largest != i) {
            swap(heap[i], heap[largest]);
            maxHeapify(largest);
        }
    }
    public :
     MaxHeap(int cap) {
        capacity = cap;
        size = 0;
        heap = new int[cap];
    }
    void insert(int value) {
        if (size == capacity) {
            cout << "Heap is full\n";
            return;
        }
        int i = size;
        heap[i] = value;
        size++;
        while (i != 0 && heap[parent(i)] < heap[i]) {
            swap(heap[i], heap[parent(i)]);
            i = parent(i);
        }
    }
    int DelMax() {
        if (size <= 0)
            return -1;

        if (size == 1) {
            size--;
            return heap[0];
        }

        int root = heap[0];
        heap[0] = heap[size - 1];
        size--;
                maxHeapify(0);
        return root;
    }
    void printHeap() {
        for (int i = 0; i < size; i++)
            cout << heap[i] << " ";
        cout << endl;
    }
    ~MaxHeap() {
        delete[] heap;
    }
};
int main() {  //test pishnahadi
    MaxHeap h(10);

    h.insert(8);
    h.insert(10);
    h.insert(5);
    cout << "Heap: ";
    h.printHeap();

    cout << "Delete Max: " << h.DelMax() << endl;

    cout << "Heap after Delete: ";
    h.printHeap();

    return 0;
}