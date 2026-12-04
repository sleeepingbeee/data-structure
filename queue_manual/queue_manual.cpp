#include <iostream>

using namespace std;

template <typename T>
class Stack {
private:
    int size_ = 0;
    int cap_ = 0;
    T* data_ = nullptr;

    void grow() {
        int newCap = cap_ == 0 ? 1 : cap_ * 2;
        T* newData = new T[newCap];
        for (int i = 0; i < size_; i++) {
            newData[i] = data_[i];
        }
        delete[] data_;
        cap_ = newCap;
        data_ = newData;
    }


public:
    Stack() = default;
    ~Stack() {
        delete[] data_;
    };

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const T& val) {
        if (size_ == cap_) {
            grow();
        }
        data_[size_++] = val;
    }

    void pop() {
        size_--;
    }

    T& top() {
        return data_[size_];
    }

    const T& top() const {
        return data_[size_];
    }

    T& at(int i) {
        if (i < 0 || i >= size_) {
            throw out_of_range("stack index out of range");
        }
        return data_[i];
    }

    const T& at(int i) const {
        if (i < 0 || i >= size_) {
            throw out_of_range("stack index out of range");
        }
        return data_[i];
    }

    bool empty() const {
        return size_ == 0;
    }

    int size() const {
        return size_;
    }

    int cap() const {
        return cap_;
    }

    void clear() {
        size_ = 0;
    }
};


template<typename T>
class Queue {
private:
    Stack<T> in_;
    Stack<T> out_;

    void transfer() {
        while (in_.size() > 0) {
            out_.push(in_.top());
            in_.pop();
        }
    }


public:
    Queue() = default;
    ~Queue() = default;

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void push(const T& val) {
        in_.push(val);
    }

    void pop() {
        if (out_.empty()) {
            transfer();
        }
        if (out_.empty()) {
            return;
        }
        out_.pop();
    }

    T& front() {
        if (out_.empty()) {
            transfer();
        }
        if (out_.empty()) {
            throw out_of_range("front on empty queue");
        }
        return out_.top();
    }

    const T& front() const {
        if (!out_.empty()) {
            return out_.top();
        }
        if (!in_.empty()) {
            return in_.at(0);
        }
        throw out_of_range("front on empty queue");
    }

    bool empty() const {
        return in_.empty() && out_.empty();
    }

    int size() const {
        return in_.size() + out_.size();
    }

    void print() const {
        cout << "front [";
        bool first = true;
        for (int i = out_.size() - 1; i >= 0; i--) {
            if (!first) {
                cout << ", ";
            }
            cout << out_.at(i);
            first = false;
        }
        for (int i = 0; i < in_.size(); i++) {
            if (!first) {
                cout << ", ";
            }
            cout << in_.at(i);
            first = false;
        }
        cout << "] back" << endl;
    }
};

int main() {
    Queue<int> q;

    q.push(1);
    q.push(2);
    q.push(3);
    q.print();                               // front [1, 2, 3] back
    cout << "front = " << q.front() << endl; // 1
    cout << "size = " << q.size() << endl;   // 3

    q.pop();                                 // 拿掉 1
    q.print();                               // front [2, 3] back
    cout << "front = " << q.front() << endl; // 2

    q.push(4);                               // 4 进 in_，还没倒过去
    q.print();                               // front [2, 3, 4] back
    cout << "front = " << q.front() << endl; // 2

    q.pop();                                 // 拿掉 2
    q.pop();                                 // 拿掉 3
    q.print();                               // front [4] back
    cout << "front = " << q.front() << endl; // 4

    q.pop();
    cout << "empty = " << q.empty() << endl; // 1

    q.pop();                                 // 空队列 pop，什么都不做
    cout << "empty = " << q.empty() << endl; // 1

    return 0;   // q 析构，两个栈各自释放自己的数组
}