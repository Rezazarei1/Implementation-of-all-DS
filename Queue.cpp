#include <iostream>
using namespace std;

template <typename T>
class Container {
public:
    virtual void push(const T& value) = 0;
    virtual void pop() = 0;
    virtual T front() const = 0;
    virtual bool isEmpty() const = 0;
    virtual bool isFull() const = 0;
    virtual void print() const = 0;
    virtual ~Container() {}
};


template <typename T>
class Queue : public Container<T> {
private:
    T* data;
    int frontIndex;
    int rearIndex;
    int capacity;
    int count;

public:

    Queue(int size) {
        capacity = size;
        data = new T[capacity];
        frontIndex = 0;
        rearIndex = -1;
        count = 0;
    }


    ~Queue() {
        delete[] data;
    }


    void push(const T& value) override {
        if (!isFull()) {
            rearIndex = (rearIndex + 1) % capacity;
            data[rearIndex] = value;
            count++;
        } else {
            cout << "Queue is full!" << endl;
        }
    }


    void pop() override {
        if (!isEmpty()) {
            frontIndex = (frontIndex + 1) % capacity;
            count--;
        } else {
            cout << "Queue is empty!" << endl;
        }
    }


    T front() const override {
        if (!isEmpty()) {
            return data[frontIndex];
        } else {
            cout << "Queue is empty!" << endl;
            return T();
        }
    }


    bool isEmpty() const override {
        return count == 0;
    }


    bool isFull() const override {
        return count == capacity;
    }


    void print() const override {
        if (isEmpty()) {
            cout << "Queue is empty!" << endl;
            return;
        }
        cout << "Queue elements: ";
        for (int i = 0; i < count; i++) {
            int index = (frontIndex + i) % capacity;
            cout << data[index] << " ";
        }
        cout << endl;
    }
};


int main() { 
    Queue<int> q(5);

    q.push(10);
    q.push(20);
    q.push(30);

    q.print(); 

    cout << "Front element: " << q.front() << endl;

    q.pop();
    q.print();

    return 0;
}
