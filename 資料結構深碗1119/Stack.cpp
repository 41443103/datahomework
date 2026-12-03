#include <iostream>
#include <stdexcept>
using namespace std;

template <class T>
class StackNode {
public:
    StackNode(T element = T(), StackNode<T>* next = nullptr)
        : data(element), link(next) {}

    T data;
    StackNode<T>* link;
};

template <class T>
class Stack {
public:
    Stack() : topNode(nullptr) {}
    ~Stack();

    bool IsEmpty() const;
    T& Top();
    const T& Top() const;
    void Push(const T& item);
    void Pop();
    void Display() const;

private:
    StackNode<T>* topNode;
};

template <class T>
Stack<T>::~Stack() {
    while (topNode != nullptr) {
        StackNode<T>* next = topNode->link;
        delete topNode;
        topNode = next;
    }
}

template <class T>
bool Stack<T>::IsEmpty() const {
    return topNode == nullptr;
}

template <class T>
T& Stack<T>::Top() {
    if (IsEmpty()) {
        throw out_of_range("Stack is empty!");
    }
    return topNode->data;
}

template <class T>
const T& Stack<T>::Top() const {
    if (IsEmpty()) {
        throw out_of_range("Stack is empty!");
    }
    return topNode->data;
}

template <class T>
void Stack<T>::Push(const T& item) {
    topNode = new StackNode<T>(item, topNode);
}

template <class T>
void Stack<T>::Pop() {
    if (IsEmpty()) {
        cout << "Stack 為空，無法 Pop!" << endl;
        return;
    }
    StackNode<T>* temp = topNode;
    topNode = topNode->link;
    delete temp;
}

template <class T>
void Stack<T>::Display() const {
    if (IsEmpty()) {
        cout << "Stack 為空!" << endl;
        return;
    }
    cout << "Stack (Top -> Bottom): ";
    StackNode<T>* curr = topNode;
    while (curr != nullptr) {
        cout << curr->data;
        if (curr->link != nullptr) cout << " -> ";
        curr = curr->link;
    }
    cout << endl;
}

template <class T>
void RunStackMenu(Stack<T>& s) {
    int choice;
    do {
        cout << "\n=== Stack Menu ===" << endl;
        cout << "1. Push" << endl;
        cout << "2. Pop" << endl;
        cout << "3. Top" << endl;
        cout << "4. IsEmpty" << endl;
        cout << "5. Display" << endl;
        cout << "0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;

        switch (choice) {
            case 1: {
                T val;
                cout << "Enter value: ";
                cin >> val;
                s.Push(val);
                break;
            }
            case 2:
                s.Pop();
                break;
            case 3:
                try {
                    cout << "Top: " << s.Top() << endl;
                } catch (const out_of_range& e) {
                    cout << e.what() << endl;
                }
                break;
            case 4:
                cout << (s.IsEmpty() ? "Stack is empty." : "Stack is not empty.") << endl;
                break;
            case 5:
                s.Display();
                break;
            case 0:
                cout << "Exiting Stack Menu..." << endl;
                break;
            default:
                cout << "Invalid choice!" << endl;
                break;
        }
    } while (choice != 0);
}

int main() {
    Stack<int> s;
    RunStackMenu(s);
    return 0;
}
