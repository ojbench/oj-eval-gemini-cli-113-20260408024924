#ifndef SRC_HPP
#define SRC_HPP

#include <iostream>
#include <cstdio>

template <typename T>
struct Node {
    T data;
    Node* next;
    Node* prev;
    Node() : data(), next(nullptr), prev(nullptr) {}
    Node(const T& val) : data(val), next(nullptr), prev(nullptr) {}
};

template <typename T>
class LinkedList {
protected:
    Node<T>* head;
    Node<T>* tail;
    int sz;

public:
    LinkedList() : head(nullptr), tail(nullptr), sz(0) {}

    LinkedList(const LinkedList<T>& other) : head(nullptr), tail(nullptr), sz(0) {
        Node<T>* curr = other.head;
        while (curr) {
            pushBack(curr->data);
            curr = curr->next;
        }
    }

    LinkedList<T>& operator=(const LinkedList<T>& other) {
        if (this == &other) return *this;
        while (sz > 0) popFront();
        Node<T>* curr = other.head;
        while (curr) {
            pushBack(curr->data);
            curr = curr->next;
        }
        return *this;
    }

    virtual ~LinkedList() {
        while (sz > 0) {
            popFront();
        }
    }

    void pushFront(T val) {
        Node<T>* node = new Node<T>(val);
        if (!head) {
            head = tail = node;
        } else {
            node->next = head;
            head->prev = node;
            head = node;
        }
        sz++;
    }

    void pushBack(T val) {
        Node<T>* node = new Node<T>(val);
        if (!tail) {
            head = tail = node;
        } else {
            node->prev = tail;
            tail->next = node;
            tail = node;
        }
        sz++;
    }

    T popFront() {
        if (!head) return T();
        Node<T>* node = head;
        T val = node->data;
        head = head->next;
        if (head) {
            head->prev = nullptr;
        } else {
            tail = nullptr;
        }
        delete node;
        sz--;
        return val;
    }

    T popBack() {
        if (!tail) return T();
        Node<T>* node = tail;
        T val = node->data;
        tail = tail->prev;
        if (tail) {
            tail->next = nullptr;
        } else {
            head = nullptr;
        }
        delete node;
        sz--;
        return val;
    }

    int size() const {
        return sz;
    }

    void print() const {
        Node<T>* curr = head;
        while (curr) {
            std::cout << curr->data << " ";
            curr = curr->next;
        }
        std::cout << std::endl;
    }

    virtual const char* name() {
        return "LinkedList";
    }

    virtual T peak() {
        return T();
    }

    virtual T pop() {
        return T();
    }

    virtual void push(T val) {
    }
};

template <typename T>
class Stack : public LinkedList<T> {
public:
    const char* name() override {
        return "Stack";
    }

    T peak() override {
        if (this->head) {
            return this->head->data;
        }
        return T();
    }

    T pop() override {
        return this->popFront();
    }

    void push(T val) override {
        this->pushFront(val);
    }
};

template <typename T>
class Queue : public LinkedList<T> {
public:
    const char* name() override {
        return "Queue";
    }

    T peak() override {
        if (this->head) {
            return this->head->data;
        }
        return T();
    }

    T pop() override {
        return this->popFront();
    }

    void push(T val) override {
        this->pushBack(val);
    }
};

#endif