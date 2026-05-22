#include <iostream>
#include <stack>
#include <cctype>
using namespace std;

// ================= ARRAY STACK =================

class StackArray {
private:
    int arr[10];
    int top;

public:
    StackArray() {
        top = -1;
    }

    bool isEmpty() {
        return top == -1;
    }

    bool isFull() {
        return top == 9;
    }

    void push(int val) {
        if (isFull()) {
            cout << "Stack Overflow!" << endl;
            return;
        }

        arr[++top] = val;
    }

    int pop() {
        if (isEmpty()) {
            cout << "Stack Underflow!" << endl;
            return -1;
        }

        return arr[top--];
    }

    int peek() {
        if (isEmpty()) {
            cout << "Stack Empty" << endl;
            return -1;
        }

        return arr[top];
    }

    void display() {
        if (isEmpty()) {
            cout << "Stack Empty" << endl;
            return;
        }

        cout << "Stack: ";

        for (int i = top; i >= 0; i--) {
            cout << arr[i] << " ";
        }

        cout << endl;
    }
};

// ================= LINKED LIST STACK =================

struct Node {
    int data;
    Node* next;

    Node(int val) {
        data = val;
        next = nullptr;
    }
};

class StackLL {
private:
    Node* top;

public:
    StackLL() {
        top = nullptr;
    }

    bool isEmpty() {
        return top == nullptr;
    }

    void push(int val) {
        Node* newNode = new Node(val);

        newNode->next = top;
        top = newNode;
    }

    int pop() {
        if (isEmpty()) {
            cout << "Stack Underflow!" << endl;
            return -1;
        }

        int val = top->data;

        Node* temp = top;
        top = top->next;

        delete temp;

        return val;
    }

    int peek() {
        if (isEmpty()) {
            cout << "Stack Empty" << endl;
            return -1;
        }

        return top->data;
    }

    void display() {
        if (isEmpty()) {
            cout << "Stack Empty" << endl;
            return;
        }

        cout << "Stack: ";

        Node* curr = top;

        while (curr != nullptr) {
            cout << curr->data << " ";
            curr = curr->next;
        }

        cout << endl;
    }

    ~StackLL() {
        while (!isEmpty()) {
            pop();
        }
    }
};

// ================= BALANCED BRACKETS =================

bool isBalanced(string expr) {

    stack<char> s;

    for (char ch : expr) {

        if (ch == '(' || ch == '[' || ch == '{') {
            s.push(ch);
        }

        else if (ch == ')' || ch == ']' || ch == '}') {

            if (s.empty()) {
                return false;
            }

            char top = s.top();

            if ((ch == ')' && top != '(') ||
                (ch == ']' && top != '[') ||
                (ch == '}' && top != '{')) {

                return false;
            }

            s.pop();
        }
    }

    return s.empty();
}

// ================= LINKED LIST QUEUE =================

struct QNode {
    int data;
    QNode* next;

    QNode(int val) {
        data = val;
        next = nullptr;
    }
};

class QueueLL {
private:
    QNode* front;
    QNode* rear;

public:
    QueueLL() {
        front = rear = nullptr;
    }

    bool isEmpty() {
        return front == nullptr;
    }

    void enqueue(int val) {

        QNode* newNode = new QNode(val);

        if (isEmpty()) {
            front = rear = newNode;
        }

        else {
            rear->next = newNode;
            rear = newNode;
        }
    }

    int dequeue() {

        if (isEmpty()) {
            cout << "Queue Underflow!" << endl;
            return -1;
        }

        int val = front->data;

        QNode* temp = front;

        front = front->next;

        if (front == nullptr) {
            rear = nullptr;
        }

        delete temp;

        return val;
    }

    int frontVal() {

        if (isEmpty()) {
            cout << "Queue Empty" << endl;
            return -1;
        }

        return front->data;
    }

    void display() {

        if (isEmpty()) {
            cout << "Queue Empty" << endl;
            return;
        }

        cout << "Queue: ";

        QNode* curr = front;

        while (curr != nullptr) {
            cout << curr->data << " ";
            curr = curr->next;
        }

        cout << endl;
    }

    ~QueueLL() {
        while (!isEmpty()) {
            dequeue();
        }
    }
};

// ================= CIRCULAR QUEUE =================

class CircularQueue {
private:
    int arr[6];
    int front;
    int rear;

public:
    CircularQueue() {
        front = rear = -1;
    }

    bool isEmpty() {
        return front == -1;
    }

    bool isFull() {
        return (rear + 1) % 6 == front;
    }

    void enqueue(int val) {

        if (isFull()) {
            cout << "Circular Queue Overflow!" << endl;
            return;
        }

        if (isEmpty()) {
            front = rear = 0;
        }

        else {
            rear = (rear + 1) % 6;
        }

        arr[rear] = val;
    }

    int dequeue() {

        if (isEmpty()) {
            cout << "Circular Queue Underflow!" << endl;
            return -1;
        }

        int val = arr[front];

        if (front == rear) {
            front = rear = -1;
        }

        else {
            front = (front + 1) % 6;
        }

        return val;
    }

    void display() {

        if (isEmpty()) {
            cout << "Queue Empty" << endl;
            return;
        }

        cout << "Circular Queue: ";

        int i = front;

        while (true) {

            cout << arr[i] << " ";

            if (i == rear) {
                break;
            }

            i = (i + 1) % 6;
        }

        cout << endl;
    }
};

// ================= POSTFIX EVALUATION =================

int evaluatePostfix(string expr) {

    stack<int> s;

    for (char ch : expr) {

        if (isdigit(ch)) {
            s.push(ch - '0');
        }

        else {

            int b = s.top();
            s.pop();

            int a = s.top();
            s.pop();

            int res;

            switch (ch) {

                case '+':
                    res = a + b;
                    break;

                case '-':
                    res = a - b;
                    break;

                case '*':
                    res = a * b;
                    break;

                case '/':

                    if (b == 0) {
                        cout << "Division by Zero!" << endl;
                        return -1;
                    }

                    res = a / b;
                    break;

                default:
                    return -1;
            }

            s.push(res);
        }
    }

    return s.top();
}

// ================= MAIN FUNCTION =================

int main() {

    // ===== ARRAY STACK =====

    cout << "===== ARRAY STACK =====" << endl;

    StackArray sa;

    sa.push(10);
    sa.push(20);
    sa.push(30);
    sa.push(40);
    sa.push(50);

    sa.display();

    cout << "Pop: " << sa.pop() << endl;
    cout << "Peek: " << sa.peek() << endl;

    cout << endl;

    // ===== LINKED LIST STACK =====

    cout << "===== LINKED LIST STACK =====" << endl;

    StackLL sl;

    sl.push(100);
    sl.push(200);
    sl.push(300);

    sl.display();

    cout << "Pop: " << sl.pop() << endl;
    cout << "Peek: " << sl.peek() << endl;

    cout << endl;

    // ===== BALANCED BRACKETS =====

    cout << "===== BALANCED BRACKETS =====" << endl;

    string expr1 = "(a+[b*c])";
    string expr2 = "{a+(b-c]";

    cout << expr1 << " -> ";

    if (isBalanced(expr1))
        cout << "Balanced" << endl;
    else
        cout << "Not Balanced" << endl;

    cout << expr2 << " -> ";

    if (isBalanced(expr2))
        cout << "Balanced" << endl;
    else
        cout << "Not Balanced" << endl;

    cout << endl;

    // ===== LINKED LIST QUEUE =====

    cout << "===== LINKED LIST QUEUE =====" << endl;

    QueueLL q;

    q.enqueue(1);
    q.enqueue(2);
    q.enqueue(3);

    q.display();

    cout << "Dequeue: " << q.dequeue() << endl;
    cout << "Front: " << q.frontVal() << endl;

    cout << endl;

    // ===== CIRCULAR QUEUE =====

    cout << "===== CIRCULAR QUEUE =====" << endl;

    CircularQueue cq;

    cq.enqueue(10);
    cq.enqueue(20);
    cq.enqueue(30);
    cq.enqueue(40);

    cq.display();

    cout << "Dequeue: " << cq.dequeue() << endl;

    cq.display();

    cout << endl;

    // ===== POSTFIX EVALUATION =====

    cout << "===== POSTFIX EVALUATION =====" << endl;

    cout << "23+ = " << evaluatePostfix("23+") << endl;
    cout << "53*2+ = " << evaluatePostfix("53*2+") << endl;

    return 0;
}