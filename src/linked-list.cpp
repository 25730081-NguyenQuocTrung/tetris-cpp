#include <iostream>

// Define the Node structure
struct Node {
    int data; // Data stored in the node
    Node* next; // Pointer to the next node in the list

    // Constructor to initialize a new node
    Node(int val) : data(val), next(nullptr) {}
};

// Function to insert a new node at the beginning of the linked list
void insertAtBeginning(Node*& head, int val) {
    Node* newNode = new Node(val); // Create a new node
    newNode->next = head;          // Point new node's next to current head
    head = newNode;                // Update head to the new node
    std::cout << "Inserted " << val << " at the beginning." << std::endl;
}

// Function to display the linked list
void displayList(Node* head) {
    if (head == nullptr) {
        std::cout << "Linked List is empty." << std::endl;
        return;
    }

    Node* current = head;
    std::cout << "Linked List: ";
    while (current != nullptr) {
        std::cout << current->data << " -> ";
        current = current->next;
    }
    std::cout << "nullptr" << std::endl;
}

// Function to clean up memory (delete all nodes)
void cleanupList(Node*& head) {
    Node* current = head;
    Node* nextNode;
    while (current != nullptr) {
        nextNode = current->next;
        delete current;
        current = nextNode;
    }
    head = nullptr; // Set head to nullptr after deleting all nodes
    std::cout << "Cleaned up linked list memory." << std::endl;
}

int main() {
    Node* head = nullptr; // Initialize an empty linked list

    displayList(head); // Display empty list

    insertAtBeginning(head, 10);
    insertAtBeginning(head, 20);
    insertAtBeginning(head, 30);

    displayList(head); // Display list after insertions

    // You can add more operations here, e.g., insert at end, delete node, etc.

    cleanupList(head); // Clean up memory to prevent leaks
    displayList(head); // Display list after cleanup

    return 0;
}
