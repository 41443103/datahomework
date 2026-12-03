#include <iostream>
#include <stdexcept>
using namespace std;

template <class T>
class QueueNode {
public:
    QueueNode(T element = T(), QueueNode<T>* next = nullptr)
        : data(element), link(next) {}

    T data;
    QueueNode<T>* link;
};

template <class T>
class Queue {
public:
    Queue() : frontNode(nullptr), rearNode(nullptr) {}
    ~Queue();

    bool IsEmpty() const;
    T& Front();
    const T& Front() const;
    T& Rear();
    const T& Rear() const;
    void Push(const T& item);
    void Pop();
    void Display() const;

private:
    QueueNode<T>* frontNode;
    QueueNode<T>* rearNode;
};

template <class T>
Queue<T>::~Queue() {
    while (frontNode != nullptr) {
        QueueNode<T>* next = frontNode->link;
        delete frontNode;
        frontNode = next;
    }
    rearNode = nullptr;
}

template <class T>
bool Queue<T>::IsEmpty() const {
    return frontNode == nullptr;
}

template <class T>
T& Queue<T>::Front() {
    if (IsEmpty()) {
        throw out_of_range("Queue is empty!");
    }
    return frontNode->data;
}

template <class T>
const T& Queue<T>::Front() const {
    if (IsEmpty()) {
        throw out_of_range("Queue is empty!");
    }
    return frontNode->data;
}

template <class T>
T& Queue<T>::Rear() {
    if (IsEmpty()) {
        throw out_of_range("Queue is empty!");
    }
    return rearNode->data;
}

template <class T>
const T& Queue<T>::Rear() const {
    if (IsEmpty()) {
        throw out_of_range("Queue is empty!");
    }
    return rearNode->data;
}

template <class T>
void Queue<T>::Push(const T& item) {
    QueueNode<T>* newNode = new QueueNode<T>(item, nullptr);
    if (IsEmpty()) {
        frontNode = rearNode = newNode;
    } else {
        rearNode->link = newNode;
        rearNode = newNode;
    }
}

template <class T>
void Queue<T>::Pop() {
    if (IsEmpty()) {
        cout << "Queue 為空，無法 Pop!" << endl;
        return;
    }
    QueueNode<T>* temp = frontNode;
    frontNode = frontNode->link;
    if (frontNode == nullptr) {
        rearNode = nullptr;
    }
    delete temp;
}

template <class T>
void Queue<T>::Display() const {
    if (IsEmpty()) {
        cout << "Queue 為空!" << endl;
        return;
    }
    cout << "Queue (Front -> Rear): ";
    QueueNode<T>* curr = frontNode;
    while (curr != nullptr) {
        cout << curr->data;
        if (curr->link != nullptr) cout << " -> ";
        curr = curr->link;
    }
    cout << endl;
}

template <class T>
void RunQueueMenu(Queue<T>& q) {
    int choice;
    do {
        cout << "\n=== Queue Menu ===" << endl;
        cout << "1. Push" << endl;
        cout << "2. Pop" << endl;
        cout << "3. Front" << endl;
        cout << "4. Rear" << endl;
        cout << "5. IsEmpty" << endl;
        cout << "6. Display" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                T val;
                cout << "Enter value: ";
                cin >> val;
                q.Push(val);
                break;
            }
            case 2:
                q.Pop();
                break;
            case 3:
                try {
                    cout << "Front: " << q.Front() << endl;
                } catch (const out_of_range& e) {
                    cout << e.what() << endl;
                }
                break;
            case 4:
                try {
                    cout << "Rear: " << q.Rear() << endl;
                } catch (const out_of_range& e) {
                    cout << e.what() << endl;
                }
                break;
            case 5:
                cout << (q.IsEmpty() ? "Queue is empty." : "Queue is not empty.") << endl;
                break;
            case 6:
                q.Display();
                break;
            case 0:
                cout << "Exiting Queue Menu..." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
                break;
        }
    } while (choice != 0);
}

int main() {
    Queue<int> q;
    RunQueueMenu(q);
    return 0;
}
