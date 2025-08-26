#include <iostream>
#include <cstddef>
#include <vector>

template<typename T>
struct Node {
    T data;
    Node* prev;
    Node* next;
    Node(const T& value) : data(value), prev(nullptr), next(nullptr) {}
};

template<typename T>
class MyList {
private:
    Node<T>* head;
    Node<T>* tail;
    size_t size;
public:
    MyList() : head(nullptr), tail(nullptr), size(0) {}
    ~MyList() {}

    void push_back(const T& value) {
        Node<T>* newNode = new Node<T>(value);
        if (tail == nullptr) {
            tail = newNode;
            head = newNode;
        } else {
            tail->next = newNode;
            newNode->prev = tail;
            tail = newNode;
        }
        size++;
    }

    void push_front(const T& value) {
        Node<T>* newNode = new Node<T>(value);
        if (head == nullptr) {
            head = newNode;
            tail = newNode;
        } else {
            head->prev = newNode;
            newNode->next = head;
            head = newNode;
        }
        size++;
    }

    void pop_back() {
        if (head == nullptr) return;
        if (head == tail) {
            delete head;
            head = nullptr;
            tail = nullptr;
            size--;
        } else {
            tail = tail->prev;
            delete tail->next;
            tail->next = nullptr;
            size--;
        }
    }

    void pop_front() {
        if (head == nullptr) return;
        if (head == tail) {
            delete head;
            head = nullptr;
            tail = nullptr;
            size--;
        } else {
            head = head->next;
            delete head->prev;
            head->prev = nullptr;
            size--;
        }
    }

    bool empty() const {
        return head == nullptr;
    }

    size_t get_size() const {
        return size;
    }

    T& front() {
        return head->data;
    }

    T& back() {
        return tail->data;
    }

    void clear() {
        while (!empty()) {
            pop_back();
        }
    }

    class Iterator {
    private:
        Node<T>* ptr;
    public:
        Iterator(Node<T>* p = nullptr) : ptr(p) {}
        T& operator*() {
            return ptr->data;
        }
        T* operator->() {
            return &(ptr->data);
        }
        Iterator& operator++() {
            if (ptr) ptr = ptr->next;
            return *this;
        }
        Iterator& operator--() {
            if (ptr) ptr = ptr->prev;
            return *this;
        }
        bool operator==(const Iterator& other) const {
            return ptr == other.ptr;
        }
        bool operator!=(const Iterator& other) const {
            return ptr != other.ptr;
        }
        bool operator<(const Iterator& other) const;
        bool operator>(const Iterator& other) const;
    };

    Iterator begin() {
        return Iterator(head);
    }

    Iterator end() {
        return Iterator(tail);
    }
};

int main() {
    MyList<int> mylist;
    mylist.push_front(5);
    mylist.push_front(8);
    MyList<int>::Iterator it = mylist.begin();
    std::cout << *it;
    return 0;
}

