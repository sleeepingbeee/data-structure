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
            while (tail->next != nullptr) {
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
        }else if(head_->next == nullptr){
            delete head_;
            head_ = nullptr;
        }else {
            Node* prev = head_;
            while (prev->next->next != nullptr) {
                prev = prev->next;
            }
            delete prev->next;
            prev->next = nullptr;
        }
        size_--;
    }

    void insert(int pos, const T& val) {
        if (pos <= 0) {
            push_front(val);
        }else if (pos >= size_) {
            push_back(val);
        }else {
            Node* prev = head_;
            for (int i = 0; i < pos - 1; i++) {
                prev = prev->next;
            }
            Node* n = new Node;
            n->data = val;
            n->next = prev->next;
            prev->next = n;
            size_++;
        }
    }

    void erase(int pos) {
        if (pos < 0 || pos >= size_) {
            return;
        }else if (pos == 0) {
            pop_front();
        }else if (pos == size_ - 1) {
            pop_back();
        }else {
            Node* prev = head_;
            for (int i = 0; i < pos - 1; i++) {
                prev = prev->next;
            }
            Node* victim = prev->next;
            prev->next = victim->next;
            delete victim;
            size_--;
        }
    }

    int find(const T& val) {
        Node* cur = head_;
        for (int i = 0; i < size_; i++) {
            if (cur->data == val) {
                return i;
            }else {
                return -1;
            }
        }
    }

    T& operator[](int i) {
        Node* cur = head_;
        for (int j = 0; j < i; j++) {
            cur = cur->next;
        }
        return cur->data;
    }

    const T& operator[](int i) const {
        Node* cur = head_;
        for (int j = 0; j < i; j++) {
            cur = cur->next;
        }
        return cur->data;
    }

    int size() const {
        return size_;
    }

    bool empty() const {
        return size_ == 0;
    }

    void clear() {
        while (head_ != nullptr) {
            Node* next = head_->next;
            delete head_;
            head_ = next;
        }
        size_ = 0;
    }

    void print() const {
        const Node* cur = head_;
        while (cur != nullptr) {
            cout << cur->data << " -> ";
            cur = cur->next;
        }
        cout << "nullptr\n";
    }
};

int main() {
    LinkedList<int> list;

    list.push_back(10);   // 10
    list.push_back(20);   // 10 -> 20
    list.push_back(30);   // 10 -> 20 -> 30
    list.push_front(5);   // 5 -> 10 -> 20 -> 30

    list.print();                     // 5 -> 10 -> 20 -> 30 -> nullptr
    cout << "size=" << list.size() << '\n';

    list.erase(1);                    // 删掉 10
    list.print();                     // 5 -> 20 -> 30 -> nullptr

    list.insert(1, 15);               // 5 -> 15 -> 20 -> 30
    list.print();

    cout << "find(20) = " << list.find(20) << '\n';   // 2
    cout << "list[2] = "  << list[2] << '\n';         // 20

    list[2] = 99;                     // 通过引用改元素
    list.print();                     // 5 -> 15 -> 99 -> 30

    return 0;   // list 离开作用域，析构自动释放所有节点
}
