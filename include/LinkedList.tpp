#pragma once

template <typename T>
LinkedList<T>::ListElem::ListElem(const T& val) : value(val) {}

template <typename T>
LinkedList<T>::ListElem::ListElem(T&& val) : value(std::move(val)) {}

template <typename T>
LinkedList<T>::Iterator::Iterator(std::shared_ptr<ListElem> ptr) : current(std::move(ptr)) {}

template <typename T>
T& LinkedList<T>::Iterator::operator*() const {
    return current->value;
}

template <typename T>
typename LinkedList<T>::Iterator& LinkedList<T>::Iterator::operator++() {
    if (current) current = current->next;
    return *this;
}

template <typename T>
bool LinkedList<T>::Iterator::operator!=(const Iterator& other) const {
    return current != other.current;
}

template <typename T>
bool LinkedList<T>::Iterator::operator==(const Iterator& other) const {
    return current == other.current;
}

template <typename T>
LinkedList<T>::LinkedList(T* items, size_t count) {
    if (count == 0) return;
    if (!items) throw InvalidArgumentException("Items pointer cannot be null");
    for (size_t i = 0; i < count; ++i) {
        Append(items[i]);
    }
}

template <typename T>
LinkedList<T>::LinkedList(const LinkedList<T>& list) {
    auto current = list.head;
    while (current) {
        Append(current->value);
        current = current->next;
    }
}

template <typename T>
LinkedList<T>::~LinkedList() {
    Clear();
}

template <typename T>
void LinkedList<T>::Clear() {
    while (head) {
        head->prev.reset();
        head = head->next;
    }
    tail.reset();
}

template <typename T>
LinkedList<T>& LinkedList<T>::operator=(const LinkedList<T>& other) {
    if (this != &other) {
        LinkedList<T> temp(other);
        std::swap(head, temp.head);
        std::swap(tail, temp.tail);
    }
    return *this;
}

template <typename T>
T LinkedList<T>::GetFirst() const {
    if (!head) throw OutOfRangeException("List is empty");
    return head->value;
}

template <typename T>
T LinkedList<T>::GetLast() const {
    if (!tail) throw OutOfRangeException("List is empty");
    return tail->value;
}

template <typename T>
T LinkedList<T>::Get(size_t index) const {
    auto current = head;
    size_t i = 0;
    while (current && i < index) {
        current = current->next;
        ++i;
    }
    if (!current) throw OutOfRangeException("Index out of range");
    return current->value;
}

template <typename T>
size_t LinkedList<T>::GetLength() const {
    size_t length = 0;
    auto current = head;
    while (current) {
        ++length;
        current = current->next;
    }
    return length;
}

template <typename T>
void LinkedList<T>::Append(T item) {
    auto newElem = std::make_shared<elem>(std::move(item));
    if (tail) {
        newElem->prev = tail;
        tail->next = newElem;
    } else {
        head = newElem;
    }
    tail = newElem;
}

template <typename T>
void LinkedList<T>::Prepend(T item) {
    auto newElem = std::make_shared<elem>(std::move(item));
    if (head) {
        newElem->next = head;
        head->prev = newElem;
    } else {
        tail = newElem;
    }
    head = newElem;
}

template <typename T>
void LinkedList<T>::InsertAt(T item, size_t index) {
    if (index == 0) {
        Prepend(std::move(item));
        return;
    }
    
    auto current = head;
    size_t i = 0;
    while (current && i < index) {
        current = current->next;
        ++i;
    }
    
    if (i == index && !current) {
        Append(std::move(item));
        return;
    }
    
    if (!current) {
        throw OutOfRangeException("Index out of range");
    }
    
    auto newElem = std::make_shared<elem>(std::move(item));
    newElem->next = current;
    newElem->prev = current->prev;
    
    if (auto p = current->prev.lock()) {
        p->next = newElem;
    }
    current->prev = newElem;
}

template <typename T>
LinkedList<T> LinkedList<T>::GetSubList(size_t startIndex, size_t endIndex) const {
    size_t len = GetLength();
    if (len == 0) {
        if (startIndex == 0 && endIndex == 0)
            return LinkedList<T>();
        else
            throw OutOfRangeException("Invalid sublist indices");
    }
    if (startIndex > endIndex || endIndex >= len)
        throw OutOfRangeException("Invalid sublist indices");
        
    LinkedList<T> result;
    auto current = head;
    size_t i = 0;
    while (current && i < startIndex) {
        current = current->next;
        ++i;
    }
    while (current && i <= endIndex) {
        result.Append(current->value);
        current = current->next;
        ++i;
    }
    return result;
}

template <typename T>
LinkedList<T> LinkedList<T>::Concat(const LinkedList<T>* list) const {
    LinkedList<T> result;
    auto current = head;
    while (current) {
        result.Append(current->value);
        current = current->next;
    }
    if (list) {
        current = list->head;
        while (current) {
            result.Append(current->value);
            current = current->next;
        }
    }
    return result;
}

template <typename T>
typename LinkedList<T>::Iterator LinkedList<T>::begin() const {
    return Iterator(head);
}

template <typename T>
typename LinkedList<T>::Iterator LinkedList<T>::end() const {
    return Iterator(nullptr);
}
