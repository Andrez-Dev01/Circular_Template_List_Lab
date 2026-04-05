//
// Created by Christopher Vaughn on 10/24/25.
//

#ifndef CIRCULARTEMPLATEDLIST_LINKEDLIST_H
#define CIRCULARTEMPLATEDLIST_LINKEDLIST_H

#include "Media.h"
#include <iostream>

template<typename T>
struct Node {
    // Data is now hard-coded to the BASE CLASS pointer: Media*
    T* data;
    Node<T>* next;

    // Constructor initializes data and pointer
    explicit Node(T* media) : data(media), next(nullptr) {}
};

// === 5. Hard-coded LinkedList Class (Singly, Non-Circular) ===
// This list is only capable of managing Media* objects (Song*, Podcast*, etc.) and is forward-only.
template<typename T>
class LinkedList{
private:
    Node<T>* head;
    Node<T>* tail;
    Node<T>* current;

public:
    // Constructor: Initializes an empty list
    LinkedList() : head(nullptr), tail(nullptr), current(nullptr){}

    // Destructor: Cleans up all nodes and the Media objects they point to.
    ~LinkedList() {
        if (head == nullptr) return;

        Node<T>* curr = head->next;
        while (curr != head) {
            Node<T>* temp = curr;
            curr = curr->next;
            delete temp->data;
            delete temp;
        }
        delete head->data;
        delete head;
        head = tail = current = nullptr; // Ensure head is reset
        std::cout << "\n[Playlist cleanup complete. All memory deallocated.]" << std::endl;
    }

    // Insertion: Adds a new Media pointer to the end of the list.
    void insert(T* newMedia) {
        Node<T>* newNode = new Node<T>(newMedia);

        if (head == nullptr) {
            // Case 1: List is empty. New node becomes the head.
            head = tail = newNode;
            newNode->next = head;
        } else {
            // Case 2: Traverse to the end and link the new node.
            newNode->next = head;
            tail->next = newNode;
            tail = newNode;
        }
    }

    // Traversal: Displays all media items in the list.
    void displayList() const {
        if (head == nullptr) {
            std::cout << "\n[Playlist is empty.]" << std::endl;
            return;
        }

        std::cout << "\n--- Current Playlist ---" << std::endl;
        Node<T>* node = head;
        int index = 1;
        do {
            // Polymorphism in action: calls the specific toString() method for Song or Podcast
            std::cout << index++ << ". " << node->data->toString() << std::endl;
            node = node->next;
        } while (node != head);
        std::cout << "------------------------" << std::endl;
    }

    // Simple play method for demonstration (students will expand this later)
    void playCurrent() const {
        if (head != nullptr) {
            head->data->play(); // Calls the virtual play() method
        } else {
            std::cout << "[Playlist is empty. Nothing to play.]" << std::endl;
        }
    }

    void playNext() {
        if (head == nullptr) {
            std::cout << "[Playlist is empty. Nothing to play next.]" << std::endl;
            return;
        }
        if (current == nullptr) {
            current = head;
        } else {
            current = current->next;
        }
        current->data->play();
    }
};

#endif //CIRCULARTEMPLATEDLIST_LINKEDLIST_H