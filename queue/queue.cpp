#include <iostream>
#include <stdexcept>

using namespace std;


// ============================================================
// 用栈手动实现队列（Queue）
//
// 队列是什么：只允许在队尾插入、在队头删除的线性表。
//   push ：把元素放到队尾
//   pop  ：把队头元素拿掉
//   front：看一眼队头元素（不拿掉）
// 先进先出（FIFO）：先放进去的，先出来。
//
// 栈和队列的方向正好相反：
//   栈是后进先出（最后放的最先出）
//   队列是先进先出（最先放的最先出）
//
// 怎么用两个栈拼出队列：
//   准备两个栈——
//     in_ ：只负责入队，元素往这里压
//     out_：只负责出队，元素从这里弹
//   入队：直接 in_.push(val)。
//   出队/看队头：如果 out_ 是空的，就把 in_ 里的元素全部倒进 out_。
//     倒的过程：反复把 in_ 的栈顶弹出、压进 out_。
//     两次“颠倒”正好抵消：in_ 里最后进来的（队尾），倒完后在 out_ 的最底下；
//     in_ 里最先进来的（队头），倒完后在 out_ 的栈顶，正好先被弹出。
//   每个元素一辈子最多被倒一次，所以平均下来 push/pop 都是 O(1)。
// ============================================================


// ------------------------------------------------------------
// 栈：队列的零件，逻辑和 stack/stack.cpp 里的 Stack 一样
// ------------------------------------------------------------
template <typename T>
class Stack {
private:
    T* data_ = nullptr;
    int size_ = 0;
    int cap_ = 0;

    void grow() {
        int newCap = (cap_ == 0) ? 1 : cap_ * 2;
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

    void push(const T& val) {
        if (size_ == cap_) {
            grow();
        }
        data_[size_++] = val;
    }

    void pop() {
        if (size_ == 0) {
            return;
        }
        size_--;
    }

    T& top() {
        if (size_ == 0) {
            throw out_of_range("top on empty stack");
        }
        return data_[size_ - 1];
    }

    const T& top() const {
        if (size_ == 0) {
            throw out_of_range("top on empty stack");
        }
        return data_[size_ - 1];
    }

    // 按位置访问：0 是栈底，size()-1 是栈顶
    // 队列打印内容时要用到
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
};


// ------------------------------------------------------------
// 队列：用上面两个栈拼出来
// ------------------------------------------------------------
template <typename T>
class Queue {
private:
    Stack<T> in_;    // 入队栈：新元素都压这里
    Stack<T> out_;   // 出队栈：队头在这里的栈顶

    // 把 in_ 全部倒进 out_（只在 out_ 空的时候调用）
    void transfer() {
        while (!in_.empty()) {
            out_.push(in_.top());   // in_ 栈顶 → out_ 栈顶
            in_.pop();
        }
    }

public:
    Queue() = default;

    ~Queue() = default;

    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    // 入队：放到队尾
    void push(const T& val) {
        in_.push(val);
    }

    // 出队：拿掉队头
    void pop() {
        if (out_.empty()) {
            transfer();          // 队头在 in_ 里，倒过来
        }
        if (out_.empty()) {
            return;              // 队列是空的，什么都不做
        }
        out_.pop();              // 弹掉 f队头
    }

    // 看队头元素（可修改）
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
        // 这里不能调用 transfer()，因为 const 函数不能修改成员；
        // 但 out_ 空不代表队列空：元素可能全在 in_ 里，还没倒过来。
        // 这时队头就是 in_ 的栈底元素，直接取 at(0) 即可，不用倒。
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

    // 打印：从队头到队尾
    // out_ 里队头在栈顶，所以从 size()-1 倒着打；
    // in_ 里队尾在栈顶，队头在栈底，所以从 0 正着打。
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
