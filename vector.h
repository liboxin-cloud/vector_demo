#ifndef _VECTOR_H_
#define _VECTOR_H_
#include <cstdlib>
#include <new>
#include <iostream>
#include <stdexcept>

namespace my_std {
    template <typename DataType>
    
    class vector {
    public:
        vector() : _data(nullptr), m_size(0), m_capacity(0) {}
        vector(const vector& other) {
            this->m_size = other.m_size;
            this->m_capacity = other.m_capacity;

            this->_data = new DataType[this->m_capacity];

            for (size_t i = 0;i < other.m_size;i++) {
                this->_data[i] = other._data[i];
            }

        }
        ~vector() { delete[] _data; }

        vector& operator=(const vector& other) {
            if (this == &other) {
                return *this;
            }

            delete[] _data;
            
            this->m_size = other.m_size;
            this->m_capacity = other.m_capacity;
            this->_data = new DataType[this->m_capacity];

            for (size_t i = 0;i < other.m_size;i++) {
                this->_data[i] = other._data[i];
            }
            return *this;
        }



        bool operator==(const vector& other) const {
            if (other.m_size != this->m_size) {
                return false;
            }

            for (size_t  i = 0;i < this->m_size;i++) {
                if (other._data[i] != this->_data[i]) {
                    return false;
                }
            }
            return true;
        }

        DataType& operator[](const size_t index) {
            if (index >= m_size) {
                throw std::out_of_range("array index out of bounds!");
            }
            return this->_data[index];
        }
        const DataType& operator[](const size_t index) const {
            if (index >= m_size) {
                throw std::out_of_range("array index out of bounds!");
            }
            return this->_data[index];
        }
    public:

        using iterator = DataType*;
        using const_iterator = const DataType*;
        size_t size() const;
        bool isEmpty() const;
        void push_back(const DataType m_data);
        void pop_back();
        iterator begin() const;
        iterator end() const;
        iterator find(const DataType m_data);
        const_iterator find(const DataType m_data) const;
        void clear();
        iterator insert(iterator pos, const DataType& m_data);
        iterator erase(iterator pos);

    private:
        bool reallocate();
        
    private:
        DataType* _data;
        size_t m_size;
        size_t m_capacity;
    };
}

template <typename DataType>
typename my_std::vector<DataType>::const_iterator 
my_std::vector<DataType>::find(const DataType m_data) const {
    for (size_t i = 0; i < m_size; ++i) {
        if (m_data == _data[i]) {
            return _data + i;
        }
    }
    return end();
}

template <typename DataType>
typename my_std::vector<DataType>::iterator my_std::vector<DataType>::erase(iterator pos) {
    if (nullptr == pos ||
    pos < begin() || pos >= end()) {
        throw std::runtime_error("erase: invalid iterator position!");
    }

    for (iterator it = pos + 1; it < end();it++) {
        *(it - 1) = *(it);
    }

    m_size--;

    return pos;
}

template <typename DataType>
typename my_std::vector<DataType>::iterator my_std::vector<DataType>::insert(iterator pos, const DataType& m_data) {
    if (nullptr == pos ||
    pos < begin() || pos > end()) {
        throw std::runtime_error("the insert pos is null!");
    }

    size_t insert_idx = pos - _data;

    if (m_size + 1 > m_capacity) {
        reallocate();
        pos = _data + insert_idx;
    }

    for (iterator it = end();it > pos;it--) {
        *it = *(it - 1);
    }

    *pos = m_data;
    m_size++;
    return pos;
}

template <typename DataType>
void my_std::vector<DataType>::clear() {
    if (0 == this->m_size) {
        return;
    }

    m_size = 0;
}

template <typename DataType>
void my_std::vector<DataType>::pop_back() {
    if (0 == m_size) {
        throw std::runtime_error("vector is empty, cannot pop_back!");
        return;
    }

    this->m_size--;
}

template <typename DataType>
DataType* my_std::vector<DataType>::find(const DataType m_data) {
    for (size_t i = 0;i < m_size;i++) {
        if (m_data == _data[i]) {
            return _data + i;
        }
    }

    return end();
}

template <typename DataType>
size_t my_std::vector<DataType>::size() const {
    return this->m_size;
}

template <typename DataType>
bool my_std::vector<DataType>::isEmpty() const {
    return this->m_size == 0;
}

template <typename DataType>
bool my_std::vector<DataType>::reallocate() {
    size_t new_capacity = (0 == m_capacity) ? 1 : m_capacity * 2;


    DataType* temp = new DataType[new_capacity];
    if (nullptr == temp) {
        throw std::bad_alloc();
    } 

    for (size_t i = 0;i < this->m_size;i++) {
        temp[i] = this->_data[i];
    }

    delete[] _data;
    _data = temp;
    this->m_capacity = new_capacity;
    return true;
}

template <typename DataType>
void  my_std::vector<DataType>::push_back(const DataType m_data) {
    if (m_size + 1 > m_capacity) {
        this->reallocate();
    }

    _data[m_size++] = m_data;

}

template <typename DataType> 
DataType* my_std::vector<DataType>::begin() const {
    return _data;
}

template <typename DataType>
DataType* my_std::vector<DataType>::end() const {
    return _data + m_size;
}

#endif