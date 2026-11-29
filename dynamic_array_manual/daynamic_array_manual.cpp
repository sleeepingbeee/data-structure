#include <iostream>
#include <stdexcept>
using namespace std;


template<typename T>
class DynamicArr {

private:
    T* data_ = nullptr;
    int cap_ = 0;
    int size_ = 0;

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
    DynamicArr() = default;
    ~DynamicArr() {
        delete[] data_;
    }
    DynamicArr(const DynamicArr&) = delete;
    DynamicArr& operator=(const DynamicArr&) = delete;

    void push_back(const T& val){
        if (cap_ == size_) {
            grow();
        }
        data_[size_++] = val;
    }

    T pop_back() {
        if (size_ == 0) throw out_of_range("pop_back on empty");
        return data_[--size_];
    }

    T& operator[](int i) {
        return data_[i];
    }

    const T& operator[](int i) const {
        return data_[i];
    }

    int size() const {
        return size_;
    }

    int cap() const {
        return cap_;
    }

    int empty() const {
        return size_ == 0;
    }

    void clear() {
        size_ = 0;
    }
};

int main(){
    DynamicArr<int> arr;
    for (int i = 0; i < 10; i++) {
        cout << arr.cap() << ' ' << arr.size() << ' ' ;
        arr.push_back(i);
        cout << arr[i] << endl;
    }
    arr[9] = 0;
    cout << arr[9] << endl;
    int temp = arr.pop_back();
    cout << temp << endl;
    cout << arr.empty() << endl;
    arr.clear();
    cout << arr.empty() << endl;
};
