#pragma once
#include <edd/matrix/sparse.hpp>
#include <lugar.hpp>
#include <gvc.h>
#include <cstddef>
#include <string>

struct PngFile {
    std::size_t img_size{0};
    char* img_data{nullptr};

    PngFile() = default;
    ~PngFile();
    PngFile(const PngFile&) = delete;
    PngFile& operator=(const PngFile&) = delete;
    PngFile(PngFile&& other) noexcept;
    PngFile& operator=(PngFile&& other) noexcept;

    void save(const std::string& filename) const;
    void open(const std::string& filename) const;
};

class Plotter{
private:
    std::size_t nodeCount{0};
    std::string dot_output{""};
public:
    Plotter();
    
    void dot(const edd::matrix::SparseMatrix<lugar>& ciudad);

    PngFile plot();
};