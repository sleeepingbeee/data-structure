// ============================================================
// 这是"链表"的伪代码实现，结构参考 dynamic_array/dynamic_array.cpp。
//
// 链表：每个元素叫一个"节点"，节点之间用指针串起来，像火车车厢。
// 数组要求内存连续，链表不要求：每节车厢可以散落在内存任何地方，
// 只要前一节记住后一节的地址就行。
//
// 本文件是伪代码：逻辑完整，但省略了异常处理等工程细节，
// 重点是看懂"指针怎么把节点串起来"。
// ============================================================

#include <iostream>
using namespace std;

template <typename T>
class LinkedList {
private:
    // 节点：链表的一节车厢。
    struct Node {
        T     data;           // 装的数据
        Node* next = nullptr; // 指向下一个节点；最后一个节点指向 nullptr
    };

    Node* head_ = nullptr;    // 指向第一个节点（火车头）
    int   size_ = 0;          // 一共有几个节点

public:
    LinkedList() = default;

    // 析构：链表不用 delete[] 一次还一整块，
    // 而是从 head_ 开始，逐个 delete 每个节点。
    ~LinkedList() {
        clear();
    }

    // 禁止拷贝：默认浅拷贝会让两个链表共用同一串节点，
    // 析构时同一批节点被 delete 两次，程序崩溃（double free）。
    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    // 在头部插入：新节点变成火车头。
    void push_front(const T& val) {
        Node* n = new Node;   // 申请一个新节点
        n->data = val;        // 装数据
        n->next = head_;      // 新节点指向原来的火车头
        head_ = n;            // 新节点成为新的火车头
        ++size_;
    }

    // 在尾部插入：先走到最后一个节点，再把它挂上去。
    // 没有保存尾指针，所以要从头走一遍，时间复杂度 O(n)。
    void push_back(const T& val) {
        Node* n = new Node;
        n->data = val;

        if (head_ == nullptr) {
            head_ = n;        // 空链表：新节点就是火车头
        } else {
            Node* tail = head_;
            while (tail->next != nullptr) {
                tail = tail->next;   // 一直走到最后一个节点
            }
            tail->next = n;   // 最后一个节点指向新节点
        }
        ++size_;
    }

    // 删除头部节点。
    void pop_front() {
        if (head_ == nullptr) return;   // 空链表，什么都不做
        Node* old = head_;              // 先记住旧的火车头
        head_ = head_->next;            // 火车头后移一位
        delete old;                     // 释放旧节点
        --size_;
    }

    // 删除尾部节点：先找到倒数第二个节点，把它的 next 置空。
    void pop_back() {
        if (head_ == nullptr) return;

        if (head_->next == nullptr) {   // 只有一个节点
            delete head_;
            head_ = nullptr;
        } else {
            Node* prev = head_;
            while (prev->next->next != nullptr) {
                prev = prev->next;      // 走到倒数第二个节点
            }
            delete prev->next;          // 删掉最后一个
            prev->next = nullptr;       // 倒数第二个成为新的最后一个
        }
        --size_;
    }

    // 在下标 pos 处插入，原来的元素和后面的元素整体后移。
    // 链表没有真正的下标，pos 表示"从头数第 pos 个位置"。
    void insert(int pos, const T& val) {
        if (pos <= 0) { push_front(val); return; }
        if (pos >= size_) { push_back(val); return; }

        Node* prev = head_;
        for (int i = 0; i < pos - 1; ++i) {
            prev = prev->next;      // 走到 pos 的前一个节点
        }
        Node* n = new Node;
        n->data = val;
        n->next = prev->next;       // 新节点接上原来的下一个
        prev->next = n;             // 前一个节点接上新节点
        ++size_;
    }

    // 删除下标 pos 处的节点。
    void erase(int pos) {
        if (pos < 0 || pos >= size_) return;   // 越界，什么都不做

        if (pos == 0) { pop_front(); return; }

        Node* prev = head_;
        for (int i = 0; i < pos - 1; ++i) {
            prev = prev->next;
        }
        Node* victim = prev->next;      // 要删的节点
        prev->next = victim->next;      // 前一个节点跳过它
        delete victim;
        --size_;
    }

    // 查找：找到返回下标，找不到返回 -1。
    int find(const T& val) const {
        Node* cur = head_;
        int   i   = 0;
        while (cur != nullptr) {
            if (cur->data == val) return i;
            cur = cur->next;
            ++i;
        }
        return -1;
    }

    // 下标访问：从头走到第 i 个节点。
    // 和数组不同，这是 O(n)，不是 O(1)。
    T& operator[](int i) {
        Node* cur = head_;
        for (int k = 0; k < i; ++k) cur = cur->next;
        return cur->data;
    }

    const T& operator[](int i) const {
        const Node* cur = head_;
        for (int k = 0; k < i; ++k) cur = cur->next;
        return cur->data;
    }

    int  size()  const { return size_; }
    bool empty() const { return size_ == 0; }

    // 清空：从头开始把每个节点都 delete 掉。
    void clear() {
        while (head_ != nullptr) {
            Node* next = head_->next;   // 先记住下一个，否则删完就找不到了
            delete head_;               // 删掉当前节点
            head_ = next;               // 前进到下一个
        }
        size_ = 0;
    }

    // 打印整条链表，方便看结果。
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
