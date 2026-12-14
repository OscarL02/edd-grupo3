#pragma once

#include <cstddef>
#include <utility>
namespace edd {
    namespace matrix {


    template<typename T>
    class SparseMatrix {
    private:
        class Node {
        public:
            size_t row{0};
            size_t col{0};
            Node* up{nullptr};
            Node* down{nullptr};
            Node* left{nullptr};
            Node* right{nullptr};
        };
        
        class HeaderNode : public Node {
        public:
            size_t index;
            HeaderNode(size_t idx) : index(idx) {}
        };
        
        class DataNode : public Node {
        public:
            T data;
            DataNode(size_t r, size_t c, const T& val) : data(val) {
                Node::row = r;
                Node::col = c;
            } 
        };
        size_t _rows;
        size_t _cols;
        size_t _size;
        Node* root;

        
    public:
        SparseMatrix() : _rows(0), _cols(0), _size(0), root(new Node()){}
        ~SparseMatrix() { clear(); delete root; }
        SparseMatrix(const SparseMatrix&) = delete;
        SparseMatrix& operator=(const SparseMatrix&) = delete;
        SparseMatrix(SparseMatrix&& other) : SparseMatrix() {
            std::swap(_rows, other._rows);
            std::swap(_cols, other._cols);
            std::swap(_size, other._size);
            std::swap(root, other.root);
        }
        SparseMatrix& operator=(SparseMatrix&& other) noexcept {
            if (this != &other) {
                clear();
                std::swap(_rows, other._rows);
                std::swap(_cols, other._cols);
                std::swap(_size, other._size);
                std::swap(root, other.root);
            }
            return *this;
        }

        size_t rows() const {return _rows;};
        size_t cols() const {return _cols;};
        size_t size() const {return _size;};

        bool is_empty() const;
        bool is_available(const size_t row, const size_t col) const;
        void insert(const size_t row, const size_t col, const T& value);
        bool remove(const size_t row, const size_t col);
        void clear();
        
        /*
        template<typename Fn>
        requires std::invocable<Fn&, size_t, size_t, const T&>
        void traverse(Fn&& visit);
        */
        
        template<typename Fn>
        requires std::invocable<Fn&, size_t, const T&>
        void traverse_row(size_t row, Fn&& visit) const;
    };

    }
}

#include <tpp/edd/matrix/sparse.tpp> // IWYU pragma: keep
