#include <iostream>
#include <string>

using namespace std;

template <typename T>
class PriorityQueue
{
private:
    struct Node
    {
        T data;
        int priority;
        Node* next;

        Node(T d, int p) : data(d), priority(p), next(nullptr) {}
    };

    Node* head;

public:
    PriorityQueue() : head(nullptr) {}

    bool IsEmpty() const
    {
        return head == nullptr;
    }

    void Enqueue(T data, int priority)
    {
        Node* newNode = new Node(data, priority);

        if (IsEmpty() || priority > head->priority)
        {
            newNode->next = head;
            head = newNode;
        }
        else
        {
            Node* temp = head;
            while (temp->next != nullptr && temp->next->priority >= priority)
                temp = temp->next;

            newNode->next = temp->next;
            temp->next = newNode;
        }
    }

    T Dequeue()
    {
        if (IsEmpty())
            return T();

        Node* temp = head;
        T value = head->data;
        head = head->next;
        delete temp;
        return value;
    }

    T Peek() const
    {
        if (IsEmpty())
            return T();

        return head->data;
    }

    void Print() const
    {
        Node* temp = head;
        while (temp != nullptr)
        {
            cout << temp->data << " (priority: " << temp->priority << ")" << endl;
            temp = temp->next;
        }
    }

    ~PriorityQueue()
    {
        while (!IsEmpty())
            Dequeue();
    }
};


int GetPriorityByRole(int roleChoice)
{
    switch (roleChoice)
    {
    case 1: return 1;
    case 2: return 2;
    case 3: return 3;
    case 4: return 4;
    default: return 1;
    }
}


int main()
{
    PriorityQueue<string> printerQueue;

    int choice;

    do
    {
        cout << "\n=== Printer Queue Menu ===\n";
        cout << "1. Add document\n";
        cout << "2. Print document\n";
        cout << "3. Show queue\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        if (choice == 1)
        {
            string filename;
            int role;

            cout << "Enter file name: ";
            cin >> filename;

            cout << "Select role:\n";
            cout << "1 - Guest\n";
            cout << "2 - Administrator\n";
            cout << "3 - Manager\n";
            cout << "4 - Director\n";
            cout << "Choice: ";
            cin >> role;

            int priority = GetPriorityByRole(role);

            printerQueue.Enqueue(filename, priority);

            cout << "Document added with priority " << priority << endl;
        }
        else if (choice == 2)
        {
            if (!printerQueue.IsEmpty())
            {
                cout << "Printing: " << printerQueue.Dequeue() << endl;
            }
            else
            {
                cout << "Queue is empty\n";
            }
        }
        else if (choice == 3)
        {
            if (!printerQueue.IsEmpty())
                printerQueue.Print();
            else
                cout << "Queue is empty\n";
        }

    } while (choice != 0);

    return 0;
}