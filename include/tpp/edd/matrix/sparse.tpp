#pragma once

#include <edd/matrix/sparse.hpp>

template<typename T>
bool edd::matrix::SparseMatrix<T>::is_empty() const {
    return _size == 0;
}


template<typename T>
bool edd::matrix::SparseMatrix<T>::is_available(const size_t row, const size_t col) const {
    auto current = root;

    for (size_t i = 0; i <= row; ++i) {
        if (current->down == nullptr)
            return true;
        current = current->down;
    }

    current = current->right;
    while (current != nullptr && current->col < col) {
        current = current->right;
    }

    return current == nullptr || current->col != col;
}

template<typename T>
void edd::matrix::SparseMatrix<T>::insert(const size_t row, const size_t col, const T& value) {
    if (!is_available(row, col))
        return;

    auto row_ref = root;

    for (size_t i = 0; i <= row; ++i) {
        if (row_ref->down == nullptr){
            row_ref->down = new HeaderNode(i);
            row_ref->down->row = i;
            ++_rows;
        }
            row_ref = row_ref->down;
    }
    
    auto col_ref = root;
    for (size_t j = 0; j <= col; ++j) {
        if (col_ref->right == nullptr){
            col_ref->right = new HeaderNode(j);
            col_ref->right->col = j;
            ++_cols;
        }
        col_ref = col_ref->right;
    }
    
    auto new_node = new DataNode(row, col, value);
    
    while (
        row_ref->right != nullptr &&
        new_node-> col > row_ref->right->col){
        row_ref = row_ref->right;
    }

    if (row_ref->right == nullptr){
        new_node->left = row_ref;
        row_ref->right = new_node;
    }else{
        new_node->left = row_ref;
        new_node->right = row_ref->right;
        row_ref->right->left = new_node;
        row_ref->right = new_node;
    }
    
    while (
        col_ref->down != nullptr &&
        new_node->row > col_ref->down->row){
        col_ref = col_ref->down;
    }

    if (col_ref->down == nullptr){
        new_node->up = col_ref;
        col_ref->down = new_node;
    }else{
        new_node->up = col_ref;
        new_node->down = col_ref->down;
        col_ref->down->up = new_node;
        col_ref->down = new_node;
    }
    
    ++_size;
}

template<typename T>
bool edd::matrix::SparseMatrix<T>::remove(const size_t row, const size_t col) {
    if(is_empty())
        return false;

    auto target = root;
    
    for (size_t i = 0; i <= row; ++i) {
        if (target->down == nullptr)
            return false;
        target = target->down;
    }
    
    do {
        target = target->right;
        if (target == nullptr)
            return false;
    } while (target->col != col);
    
    target->left->right = target->right;
    target->up->down = target->down;
    
    if (target->right)
        target->right->left = target->left;
    if (target->down)
        target->down->up = target->up;

    delete target;
    --_size;
    return true;
}

template<typename T>
void edd::matrix::SparseMatrix<T>::clear() {
    auto column_header = root->right;
    while (column_header != nullptr) {
        auto next_column = column_header->right;
        delete column_header;
        column_header = next_column;
    }

    auto row_header = root->down;
    while (row_header != nullptr) {
        auto next_row = row_header->down;
        auto current = row_header->right;

        while (current != nullptr) {
            auto next = current->right;
            delete current;
            current = next;
        }

        delete row_header;
        row_header = next_row;
    }

    root->right = nullptr;
    root->down = nullptr;
    _rows = 0;
    _cols = 0;
    _size = 0;
}

template<typename T>
template<typename Fn>
requires std::invocable<Fn&, size_t, const T&>
void edd::matrix::SparseMatrix<T>::traverse_row(size_t row, Fn&& visit) const {
    auto current = root->down;
    
    while(current && current->row < row){
        current = current->down;
    }
    
    current = current->right;
    while(current){
        visit(current->col, static_cast<DataNode*>(current)->data);
        current = current->right;
    }
}