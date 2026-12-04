#include <iostream>

using namespace std;

template<typename T>
class Stack {
private:
    int cap_ = 0;
    int size_ = 0;
    T* data_ = nullptr;
    void grow() {
        int newCap = cap_ == 0 ? 1 : cap_ * 2;
        T* newData = new T[newCap];
        for (int i = 0; i < size_; i++) {
            newData[i] = data_[i];
        }
        delete[] data_;
        data_ = newData;
        cap_ = newCap;
    }

public:
    Stack() = default;
    ~Stack() {
        delete[] data_;
    }

    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    void push(const T &val) {
        if (size_ == cap_) {
            grow();
        }
        data_[size_++] = val;
    }

    void pop() {
        if (size_ != 0) {
            size_--;
        }
    }

    T& top() {
        if (size_ == 0) {
            throw out_of_range("top on empty stack");
        }
        return data_[size_ - 1];
    }

    const T& top()const {
        if (size_ == 0) {
            throw out_of_range("top on empty stack");
        }
        return data_[size_ - 1];
    }

    bool empty()const {
        return size_ == 0;
    }

    int size() const {
        return size_;
    }

    int cap() const {
        return  cap_;
    }

    void clear() {
        size_ = 0;
    }

    void print() const {
        cout << "bottom [";
        for (int i = 0; i < size_; i++) {
            cout << data_[i];
            if (i != size_ - 1) {
                cout << ", ";
            }
        }
        cout << "] top" << endl;
    }
};

int main() {
    Stack<int> s;

    s.push(1);
    s.push(2);
    s.push(3);
    s.print();                              // bottom [1, 2, 3] top
    cout << "top = " << s.top() << endl;    // 3
    cout << "size = " << s.size() << endl;  // 3

    s.pop();                                // 删掉 3
    s.print();                              // bottom [1, 2] top
    cout << "top = " << s.top() << endl;    // 2

    s.pop();
    s.pop();
    cout << "empty = " << s.empty() << endl;  // 1

    s.pop();                                // 空栈 pop，什么都不做
    cout << "empty = " << s.empty() << endl;  // 1

    for (int i = 1; i <= 5; i++) {
        s.push(i * 10);                     // 10 20 30 40 50
    }
    s.print();                              // bottom [10, 20, 30, 40, 50] top
    cout << "top = " << s.top() << endl;    // 50

    return 0;   // s 离开作用域，析构自动释放数组
}