
#include <iostream>
#include <vector>
#include <string>
#include <deque>
#include <limits>
using namespace std;

bool checkInput() {
    if (cin.fail()) {
        cout << "Invalid input." << endl;
        cin.clear();
        cin.ignore(1000, '\n');
        return false;
    }
    return true;
}
// Array / vector  
class ArrayVisualizer {
private:
    vector<int> arr;
    void display() const {

        if (arr.empty()) {
            cout << "(empty array)" << endl;
            cout << "size = 0, capacity = " << arr.capacity() << endl;
            return;
        }

        cout << "\nIndex: ";
        for (int i = 0; i < static_cast<int>(arr.size()); i++)
            cout << i << "   ";

        cout << "\nValue: ";
        for (int i = 0; i < static_cast<int>(arr.size()); i++)
            cout << "[" << arr[i] << "]" << " ";

        cout << "\nsize = " << arr.size()
            << ", capacity = " << arr.capacity() << endl;
    }

    void search() {
        if (arr.empty()) {
            cout << "The array is empty." << endl;
            return;
        }
        int target;
        bool found = false;

        cout << "\nEnter the number you want to search: ";
        cin >> target;

        if (!checkInput()) return;

        for (int i = 0; i < static_cast<int>(arr.size()); i++) {
            if (arr[i] == target) {
                cout << "Number found at index: " << i << endl;
                found = true;
            }
        }
        if (!found) cout << "Number not found." << endl;
    }

    bool insertAt() {
        int index, value;
        cout << "\nInsert Element" << endl;
        cout << "Enter the index where you want to insert: ";
        cin >> index;
        if (!checkInput()) return false;
        if (index < 0 || index > static_cast<int>(arr.size())) {
            cout << "Invalid index." << endl;
            return false;
        }

        cout << "Enter the value you want to insert: ";
        cin >> value;
        if (!checkInput()) return false;
        cout << "\nBefore insertion";
        display();

        arr.push_back(0);
        for (int i = static_cast<int>(arr.size()) - 1; i > index; i--)
            arr[i] = arr[i - 1];

        arr[index] = value;
        cout << "\nAfter insertion";
        display();
        return true;
    }


    bool removeAt() {
        int index;
        cout << "\nRemove Element" << endl;
        cout << "Enter the index where you want to remove: ";
        cin >> index;
        if (!checkInput()) return false;
        if (index < 0 || index >= static_cast<int>(arr.size())) {
            cout << "Invalid index." << endl;
            return false;
        }
        cout << "\nBefore removal";
        display();
        for (int i = index; i < static_cast<int>(arr.size()) - 1; i++)
            arr[i] = arr[i + 1];

        arr.pop_back();
        cout << "\nAfter removal";
        display();
        return true;
    }

public:
    void menu() {
        int choice;
        while (true) {
            cout << "\n===== Array / Vector =====" << endl;
            cout << "1. Display" << endl;
            cout << "2. Search" << endl;
            cout << "3. Insert at index" << endl;
            cout << "4. Remove at index" << endl;
            cout << "0. Back to main menu" << endl << endl;
            cout << "Enter your choice: ";
            cin >> choice;
            if (!checkInput()) continue;

            if (choice == 1) display();
            else if (choice == 2) {
                search();
                cout << "Time: O(n),  space: O(1)" << endl;
            }
            else if (choice == 3) {
                if (insertAt()) { 
                    cout << "Time: O(n),  space: O(1) " << endl;
                }
            }
            else if (choice == 4) {
                if (removeAt()) {
                    cout << "Time: O(n),  space: O(1) " << endl;
                }
            }
            else if (choice == 0) break;
            else {
                cout << "Invalid choice." << endl;
            }
        }
    }
};
//  Singly Linked List 
class LinkedList {
private:
    struct Node {
        int val;
        Node* next;
        Node(int x, Node* n = nullptr) : val(x), next(n) {}
    };

    Node* head;
    void display() const {
        cout << "head -> ";
        Node* current = head;

        while (current != nullptr)
        {
            cout << "[" << current->val << " | next] -> ";
            current = current->next;
        }

        cout << "nullptr" << endl;
    }
    void search() {
        int target;
        cout << "Enter the number you want to search: ";
        cin >> target;
        if (!checkInput()) return;
        int index = 0;
        bool found = false;
        Node* current = head;
        while (current != nullptr) {
            if (current->val == target) {
                cout << "Number found at index: " << index << endl;
                found = true;
            }
            current = current->next;
            index++;
        }
        if (!found) cout << "Number not found." << endl;
    }

    void insertFront() {
        int value;
        cout << "Enter the value to insert at front: ";
        cin >> value;
        if (!checkInput()) return;
        Node* newNode = new Node(value);
        newNode->next = head;
        head = newNode;
        cout << "\n[After insertion]" << endl;
        display();
        cout << "Time: O(1),  space: O(1)" << endl;
    }

    void insertEnd() {
        int value;
        cout << "Enter the value to insert at end: ";
        cin >> value;
        if (!checkInput()) return;
        Node* newNode = new Node(value);
        if (head == nullptr) {
            head = newNode;
        }
        else {
            Node* current = head;
            while (current->next != nullptr) {
                current = current->next;
            }
            current->next = newNode;
        }
        cout << "\n[After insertion]" << endl;
        display();
        cout << "Time: O(n) to traverse to the end, space: O(1)" << endl;
    }

    void insertAfterLocation() {
        int index, value;
        cout << "Enter the index to insert after (0-based): ";
        cin >> index;
        if (!checkInput()) return;
        if (index < 0) {
            cout << "Invalid index." << endl;
            return;
        }
        cout << "Enter the value to insert: ";
        cin >> value;
        if (!checkInput()) return;
        Node* current = head;
        int count = 0;
        while (current != nullptr && count < index) {
            current = current->next;
            count++;
        }
        if (current == nullptr) {
            cout << "Invalid index." << endl;
            return;
        }
        Node* newNode = new Node(value);
        newNode->next = current->next;
        current->next = newNode;

        cout << "\n[After insertion]" << endl;
        display();
        cout << "Time: O(n) , space: O(1)" << endl;
    }

    void deleteFront() {
        if (head == nullptr) {
            cout << "Error: List is empty." << endl;
            return;
        }

        Node* temp = head;
        head = head->next;
        delete temp;
        cout << "\n[After deletion]" << endl;
        display();
        cout << "Time: O(1), space: O(1)" << endl;
    }

    void deleteSelectedNode() {
        int index;
        cout << "Enter the index to delete (0-based): ";
        cin >> index;
        if (!checkInput()) return;
        if (index < 0) {
            cout << "Invalid index." << endl;
            return;
        }

        if (head == nullptr) {
            cout << "Error: List is empty." << endl;
            return;
        }

        if (index == 0) {
            Node* temp = head;
            head = head->next;
            delete temp;

            cout << "\n[After deletion]" << endl;
            display();
            cout << "Time: O(1), space: O(1)" << endl;
            return;
        }

        Node* current = head;
        int count = 0;
        while (current != nullptr && count < index - 1) {
            current = current->next;
            count++;
        }

        if (current == nullptr || current->next == nullptr) {
            cout << "Invalid index." << endl;
            return;
        }

        Node* temp = current->next;
        current->next = temp->next;
        delete temp;
        cout << "\n[After deletion]" << endl;
        display();
        cout << "Time: O(n), space: O(1)" << endl;
    }

    void clearSilent() {
        Node* current = head;
        while (current != nullptr)
        {
            Node* next = current->next;
            delete current;
            current = next;
        }

        head = nullptr;
    }

    void clearList() {
        clearSilent();
        cout << "\n[After clear]" << endl;
        display();
        cout << "Time: O(n), space: O(1)" << endl;
    }

public:
    LinkedList() : head(nullptr) {}

    ~LinkedList() {
        clearSilent();
    }

    void menu() {
        int choice;
        while (true) {
            cout << "\n===== Singly Linked List =====" << endl;
            cout << "1. Display" << endl;
            cout << "2. Search" << endl;
            cout << "3. Insert at front" << endl;
            cout << "4. Insert at end" << endl;
            cout << "5. Insert after a location" << endl;
            cout << "6. Delete front" << endl;
            cout << "7. Delete selected node" << endl;
            cout << "8. Clear" << endl;
            cout << "0. Back to main menu" << endl << endl;
            cout << "Enter your choice: ";
            cin >> choice;

            if (!checkInput()) continue;
            if (choice == 0) {
                clearSilent();
                break;
            }

            cout << "\n[Before]" << endl;
            display();

            if (choice == 1) continue;
            else if (choice == 2) search();
            else if (choice == 3) insertFront();
            else if (choice == 4) insertEnd();
            else if (choice == 5) insertAfterLocation();
            else if (choice == 6) deleteFront();
            else if (choice == 7) deleteSelectedNode();
            else if (choice == 8) clearList();
            else {
                cout << "Invalid choice." << endl;
            }

        }
    }
};

//stack
class StackVisualizer {
private:
    struct Node {
        int val;
        Node* next;

        Node(int x, Node* n = nullptr)
            : val(x), next(n) {
        }
    };

    Node* top;
    int count;
    void display() const {
        cout << endl;
        if (top == nullptr) {
            cout << "top -> nullptr (empty)" << endl;
            cout << "Size: 0" << endl;
            return;
        }

        Node* current = top;
        cout << "top -> ";
        while (current != nullptr) {
            cout << "[" << current->val << "]";

            if (current->next != nullptr) {
                cout << " -> ";
            }

            current = current->next;
        }
        cout << " -> nullptr" << endl;
        cout << "Size: " << count << endl;
    }

    void push(int value) {
        Node* newNode = new Node(value);
        newNode->next = top;
        top = newNode;
        count++;
        cout << "Pushed " << value
            << " onto the stack." << endl;
        cout << "Time Complexity: O(1), "
            << "auxiliary space: O(1)" << endl;
    }

    void pop() {
        if (top == nullptr) {
            cout << "Error: underflow (stack is empty)" << endl;
            return;
        }

        Node* temp = top;
        cout << "Popped: " << top->val << endl;
        top = top->next;
        delete temp;
        count--;

        cout << "Time Complexity: O(1), "
            << "auxiliary space: O(1)" << endl;
    }

    void Top() const {
        if (top == nullptr) {
            cout << "Error: underflow (stack is empty)" << endl;
            return;
        }

        cout << "Top element: " << top->val << endl;

        cout << "Time Complexity: O(1), "
            << "auxiliary space: O(1)" << endl;
    }

    bool empty() const {
        return top == nullptr;
    }

    size_t size() const {
        return count;
    }

    void clear() {
        while (top != nullptr) {
            Node* temp = top;
            top = top->next;
            delete temp;
        }

        count = 0;
    }


    static bool balanced(const string& text) {
        vector<char> openings;

        for (char c : text) {
            if (c == '(' || c == '[' || c == '{') {
                openings.push_back(c);
            }
            else if (c == ')' || c == ']' || c == '}') {
                if (openings.empty()) return false;

                char topChar = openings.back();

                if ((c == ')' && topChar != '(') ||
                    (c == ']' && topChar != '[') ||
                    (c == '}' && topChar != '{')) {
                    return false;
                }

                openings.pop_back();
            }
        }

        return openings.empty();
    }

public:
    StackVisualizer() : top(nullptr), count(0) {}
    ~StackVisualizer() {
        clear();
    }
    void menu() {
        int choice, value;

        while (true) {
            cout << "\n===== Stack Menu =====" << endl;
            cout << "1. Display Stack" << endl;
            cout << "2. Push" << endl;
            cout << "3. Pop" << endl;
            cout << "4. Show Top" << endl;
            cout << "5. Check if Empty" << endl;
            cout << "6. Display Size" << endl;
            cout << "7. Balanced Delimiters" << endl;
            cout << "0. Back to Main Menu" << endl << endl;
            cout << "Enter your choice: ";
            cin >> choice;

            if (!checkInput()) continue;
            if (choice == 0) break;

            switch (choice) {
            case 1:
                display();
                break;

            case 2:
                cout << "Enter a value: ";
                cin >> value;
                if (!checkInput()) break;
                cout << "\n[Before]";
                display();
                push(value);

                cout << "\n[After]";
                display();
                break;

            case 3:
                cout << "\n[Before]";
                display();
                pop();

                cout << "\n[After]";
                display();
                break;

            case 4:
                Top();
                break;

            case 5:
                if (empty()) {
                    cout << "Stack is empty. (size = 0)" << endl;
                }
                else {
                    cout << "Stack is not empty. (size = "
                        << size() << ")" << endl;
                }
                break;

            case 6:
                cout << "Stack size: " << size() << endl;
                break;

            case 7: {
                string text;
                cout << "Enter a string with delimiters " << "(e.g. {[()]}): ";

                cin >> text;
                if (!checkInput()) break;
                if (balanced(text)) {
                    cout << "Result: Balanced" << endl;
                }
                else {
                    cout << "Result: Not balanced" << endl;
                }

                cout << "Time Complexity: O(n), "
                    << "Auxiliary Space: O(n)" << endl;

                break;
            }
            default:
                cout << "Invalid choice. Please try again." << endl;
            }
        }
    }
};

//  Queue 
class QueueVisualizer {
private:
    deque<int> q;

    void display() const {
        cout << endl;

        if (q.empty()) {
            cout << "front -> nullptr <- rear" << endl;
            cout << "size = 0" << endl;
            return;
        }

        cout << "front -> ";
        for (int i = 0; i < (int)q.size(); i++)
            cout << "[" << q[i] << "] ";
        cout << "<- rear" << endl;
        cout << "size = " << q.size() << endl;
    }

    void enqueue() {
        int value;
        cout << endl;
        cout << "Enter value to enqueue: ";
        cin >> value;
        if (!checkInput()) return;

        q.push_back(value);
        cout << endl;
        cout << "[After enqueue] Added to rear.";
        display();
        cout << "Time Complexity: O(1) amortized, auxiliary space: O(1)" << endl;
    }

    void dequeue() {
        if (q.empty()) {
            cout << "Error: underflow (queue is empty)" << endl;
            return;
        }

        int removed = q.front();
        q.pop_front();
        cout << endl;
        cout << "[After dequeue] Removed from front: " << removed;
        display();
        cout << "Time Complexity: O(1), auxiliary space: O(1)" << endl;
    }

    void frontElement() const {
        if (q.empty()) cout << "Error: underflow (queue is empty)" << endl;
        else cout << "front = " << q.front() << endl;
    }

    void backElement() const {
        if (q.empty()) cout << "Error: underflow (queue is empty)" << endl;
        else cout << "back = " << q.back() << endl;
    }

    bool empty() const { return q.empty(); }
    size_t size() const { return q.size(); }

public:
    void menu() {
        int choice;
        while (true) {
            cout << "\n===== Queue Menu =====" << endl;
            cout << "1. Display" << endl;
            cout << "2. Enqueue" << endl;
            cout << "3. Dequeue" << endl;
            cout << "4. Front" << endl;
            cout << "5. Back" << endl;
            cout << "6. Check Empty / Size" << endl;
            cout << "0. Back to main menu" << endl << endl;
            cout << "Enter your choice: ";
            cin >> choice;

            if (!checkInput()) continue;
            if (choice == 0) break;
            if (choice == 1) {
                display();
            }
            else if (choice == 2) {
                cout << "\n[Before]";
                display();
                enqueue();
            }
            else if (choice == 3) {
                cout << "\n[Before]";
                display();
                dequeue();
            }
            else if (choice == 4) {
                frontElement();
            }
            else if (choice == 5) {
                backElement();
            }
            else if (choice == 6) {
                if (empty()) {
                    cout << "Queue is empty." << endl;
                }
                else {
                    cout << "Queue is not empty." << endl;
                }
                cout << "size = " << size() << endl;
            }
            else {
                cout << "Invalid choice. " << endl;
            }
        }
    }
};

int main() {
    int choice;
    ArrayVisualizer arr;
    LinkedList list;
    StackVisualizer stack;
    QueueVisualizer queue;

    while (true) {
        cout << endl;
        cout << " Data Structure Visualizer " << endl;
        cout << "1. Array / Vector" << endl;
        cout << "2. Singly Linked List" << endl;
        cout << "3. Stack" << endl;
        cout << "4. Queue" << endl;
        cout << "0. Exit" << endl << endl;
        cout << "Enter your choice: ";
        cin >> choice;

        if (!checkInput()) continue;

        if (choice == 0) {
            cout << "Goodbye!" << endl;
            break;
        }

        switch (choice) {
        case 1: arr.menu(); break;
        case 2: list.menu(); break;
        case 3: stack.menu(); break;
        case 4: queue.menu(); break;
        default: {
            cout << "Invalid choice. Please try again." << endl;
        }
        }
    }

    return 0;
}

