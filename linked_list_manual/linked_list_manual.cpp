#include <iostream>

using namespace std;

template<typename T>
class LinkedList {
private:
    int size_ = 0;
    struct Node {
        T data;
        Node* next = nullptr;
    };

    Node* head_ = nullptr;
public:
    LinkedList() = default;
    ~LinkedList() {
        clear();
    }
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;
    void push_front(const T& val) {
        Node* n = new Node;
        n->data = val;
        n->next = head_;
        head_ = n;
        size_++;
    }

    void push_back(const T& val) {
        if (head_ == nullptr) {
            push_front(val);
        }else {
            Node* n = new Node;
            n->data = val;
            Node* tail = head_;
            while (tail != nullptr) {
                tail = tail->next;
            }
            tail->next = n;
            size_++;
        }
    }

    void pop_front() {
        if (head_ == nullptr) {
            return;
        }else {
            Node* old = head_;
            head_ = head_->next;
            delete old;
            size_--;
        }
    }

    void pop_back() {
        if (head_ == nullptr) {
            return;
        }else {

        }
    }

};
