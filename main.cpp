#include <iostream>

using namespace std;


template <typename T>
class MyVector {
    T* data;
    int sz;
    int cap;


    void resize(int newCap) {
        T* newData = new T[newCap];
        for (int i = 0; i < sz; i++)
            newData[i] = data[i];
        delete[] data;
        data = newData;
        cap = newCap;
    }

public:

    MyVector() {
        sz = 0;
        cap = 2;
        data = new T[cap];
    }

    // Copy constructor
    MyVector(const MyVector& other) {
        sz = other.sz;
        cap = other.cap;
        data = new T[cap];
        for (int i = 0; i < sz; i++)
            data[i] = other.data[i];
    }

    // Copy assignment
    MyVector& operator=(const MyVector& other) {
        if (this != &other) {
            delete[] data;
            sz = other.sz;
            cap = other.cap;
            data = new T[cap];
            for (int i = 0; i < sz; i++)
                data[i] = other.data[i];
        }
        return *this;
    }

    ~MyVector() {
        delete[] data;
    }

    // Add at the end, double the capacity when full
    void push_back(const T& value) {
        if (sz == cap)
            resize(cap * 2);
        data[sz] = value;
        sz++;
    }

    // Remove the last element
    void pop_back() {
        if (sz == 0) {
            cout << "Vector is empty, nothing to pop" << endl;
            return;
        }
        sz--;
    }

    // Remove all elements but keep the allocated capacity
    void clear() {
        sz = 0;
    }

    // Read / modify using []
    T& operator[](int index) {
        if (index < 0 || index >= sz)
#include <string>
#include <stdexcept>            throw out_of_range("MyVector: index out of range");
        return data[index];
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= sz)
            throw out_of_range("MyVector: index out of range");
        return data[index];
    }

    int size() const { return sz; }
    int capacity() const { return cap; }
    bool empty() const { return sz == 0; }

    void print() const {
        cout << "[ ";
        for (int i = 0; i < sz; i++)
            cout << data[i] << " ";
        cout << "]  size=" << sz << "  capacity=" << cap << endl;
    }
};

// bonus
class Customer {
    int id;
    string name;
public:
    Customer() : id(0), name("") {}
    Customer(int id, string name) : id(id), name(name) {}

    friend ostream& operator<<(ostream& os, const Customer& c) {
        os << "(" << c.id << ", " << c.name << ")";
        return os;
    }
};

int main() {

    cout << "=== MyVector<int> ===" << endl;
    MyVector<int> v;
    v.print();                                   // size=0 capacity=2
    for (int i = 1; i <= 9; i++) {
        v.push_back(i * 10);
        v.print();                               // capacity: 2 -> 4 -> 8 -> 16
    }

    cout << "v[0] = " << v[0] << endl;
    v[0] = 999;
    cout << "after v[0] = 999 -> v[0] = " << v[0] << endl;

    v.pop_back();
    v.print();                                   // size 8, capacity still 16

    v.clear();
    v.print();                                   // size 0, capacity still 16

    try {
        cout << v[0] << endl;                    // empty -> exception
    } catch (const out_of_range& e) {
        cout << "Error: " << e.what() << endl;
    }
    v.pop_back();                                // pop on empty


    cout << "\n=== MyVector<double> ===" << endl;
    MyVector<double> d;
    d.push_back(1.5);
    d.push_back(2.25);
    d.push_back(3.75);                           // triggers growth 2 -> 4
    d[1] = 9.99;
    d.print();

    // bonus
    cout << "\n=== MyVector<Customer> ===" << endl;
    MyVector<Customer> c;
    c.push_back(Customer(1, "Mina"));
    c.push_back(Customer(2, "Aml"));
    c.push_back(Customer(3, "Mohammed"));            // triggers growth 2 -> 4
    c.print();
    c[1] = Customer(20, "Aml");
    c.pop_back();
    c.print();


    MyVector<int> a;
    a.push_back(1);
    a.push_back(2);
    MyVector<int> b = a;                         // copy constructor
    b.push_back(3);
    cout << "\na: "; a.print();
    cout << "b: "; b.print();

    return 0;
}
