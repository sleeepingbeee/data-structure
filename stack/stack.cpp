#include <iostream>
#include <stdexcept>

using namespace std;


// ============================================================
// 手动实现栈（Stack），底层是动态数组
//
// 栈是什么：只允许在一端（栈顶）插入和删除的线性表。
//   push：把元素放到栈顶
//   pop ：把栈顶元素拿掉
//   top ：看一眼栈顶元素（不拿掉）
// 后进先出（LIFO）：最后放进去的，最先出来。
//
// 和动态数组的关系：
//   栈的操作全发生在一端，所以底层直接用动态数组就行：
//     - push 相当于在数组末尾追加元素 push_back
//     - pop  相当于把数组末尾元素删掉
//     - top  相当于看数组最后一个元素
//   数组满了要扩容（grow 里 new 一块更大的，复制过去），
//   所以 push 是「均摊 O(1)」：偶尔扩容一次要 O(n)，多数时候 O(1)。
// ============================================================

template <typename T>
class Stack {
private:
    T* data_ = nullptr;   // 底层数组：元素从下标 0 开始连续存放
    int size_ = 0;        // 当前元素个数，也是下一个空位的下标
    int cap_ = 0;         // 数组容量：data_ 最多能装多少个

    // 扩容：容量翻倍（空的时候从 1 开始）
    void grow() {
        int newCap = (cap_ == 0) ? 1 : cap_ * 2;   // 先算出新容量
        T* newData = new T[newCap];                // 申请新数组（可能抛 bad_alloc）

        // 把旧元素逐个复制到新数组
        for (int i = 0; i < size_; i++) {
            newData[i] = data_[i];
        }

        delete[] data_;    // 释放旧数组
        data_ = newData;   // 指针指向新数组
        cap_ = newCap;     // 容量更新
    }

public:
    Stack() = default;     // 默认构造：空栈

    ~Stack() {
        delete[] data_;    // 析构时释放底层数组
    }

    // 禁止拷贝：指针成员直接复制会导致两个对象指向同一块内存，
    // 析构时 double free。想拷贝需要自己写深拷贝。
    Stack(const Stack&) = delete;
    Stack& operator=(const Stack&) = delete;

    // 入栈：把 val 放到栈顶
    void push(const T& val) {
        if (size_ == cap_) {
            grow();        // 满了先扩容
        }
        data_[size_++] = val;   // 放到末尾，size_ 加一
    }

    // 出栈：删掉栈顶元素
    // 注意：这里只是把 size_ 减一，元素数据还留在数组里，
    // 下次 push 会把它覆盖掉。逻辑上已经“不存在”了。
    void pop() {
        if (size_ == 0) {
            return;        // 空栈，什么都不做（也可以选择抛异常）
        }
        size_--;
    }

    // 看栈顶元素（可修改）
    // 空栈时没有栈顶，返回引用必须抛异常，不能返回垃圾值。
    T& top() {
        if (size_ == 0) {
            throw out_of_range("top on empty stack");
        }
        return data_[size_ - 1];
    }

    // const 版本：const 对象调用，只读
    const T& top() const {
        if (size_ == 0) {
            throw out_of_range("top on empty stack");
        }
        return data_[size_ - 1];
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

    // 清空：逻辑上删除全部元素，内存不释放
    void clear() {
        size_ = 0;
    }

    // 打印：从栈底到栈顶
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
