#include "edd/matrix/sparse.hpp"
#include <plotter/plotter.hpp>
#include <lugar.hpp>
#include <cstddef>
#include <format>

std::string headerNode(std::string label, size_t col, size_t row, std::string content) {
    return std::format(
        "{}["
        "pos=\"{},{}!\""
        "label=<"
        "<table border=\"0\" cellborder=\"1\" cellspacing=\"0\">"
        "<tr>"
        "<td bgcolor=\"lightgrey\" colspan=\"1\">{}</td>"
        "</tr>"
        "</table>"
        ">];\n",
        label, col, row, content
    );
}

std::string placeNode(
    std::string label, size_t col, size_t row, const lugar& lugar) {
    return std::format(
        "{}["
        "pos=\"{},{}!\""
        "label=<"
        "<table border=\"0\" cellborder=\"1\" cellspacing=\"0\">"
            "<tr>"
                "<td>{}</td>"
            "</tr>"
            "<tr>"
                "<td>{},{}</td>"
            "</tr>"
        "</table>"
        ">];\n",
        label, col, row, lugar.nombre, lugar.latitud, lugar.longitud
    );
}

void addEmptyPixels(
    std::string& source, size_t& nodeCount, size_t col, size_t row, size_t needed) {
    for (size_t i{0}; i < needed; ++i){
        source += std::format(
        "{}["
        "pos=\"{},{}!\""
        "label=<"
        "<table border=\"0\" cellborder=\"1\" cellspacing=\"0\">"
            "<tr>"
                "<td width=\"20\" height=\"20\"></td>"
            "</tr>"
        "</table>"
        ">];\n",
            std::format("node{}", nodeCount++),
        col+i, row);

            
    }
}

std::string edge(std::string from, std::string to) {
    return std::format("{} -> {};\n", from, to);
}

void Plotter::dot(const edd::matrix::SparseMatrix<lugar>& ciudad){
    dot_output += 
    "digraph \"G\" {\n"
    "   layout=neato;\n"
    "   node [pin=true color=black shape=none];\n"
    //"   graph [sep=\"+0.5\" overlap=false esep=\"+0.3\" splines=true];\n";
    ;

    size_t root_index = nodeCount;
    size_t row_count = ciudad.rows();
    size_t col_count = ciudad.cols();
    
    dot_output += headerNode(
        std::format("node{}", nodeCount++),
        0, row_count,
        "root");
    
    // column headers
    for (size_t col{0}; col < col_count; ++col) {
        dot_output += headerNode(
            std::format("node{}", nodeCount++),
            (col+1), row_count,
            std::format("{}", col));
    }

    for (size_t row{0}; row < row_count; ++row){
        dot_output += headerNode(
            std::format("node{}", nodeCount++),
            0, row_count - (row+1),
            std::format("{}", row));
            
        size_t filled_cells{0};
            
        ciudad.traverse_row(row, [&](size_t col, const lugar& lugar){
            addEmptyPixels(
                dot_output,
                nodeCount,
                filled_cells+1, row_count - (row+1),
                col - filled_cells);

            filled_cells = col + 1;
            dot_output += placeNode(
                std::format("node{}", nodeCount++),
                col+1, row_count - (row+1),
                lugar);
        });
        
        addEmptyPixels(
            dot_output,
            nodeCount,
            filled_cells+1, row_count - (row+1),
            col_count - filled_cells);
    } 

    // edges
    // this includes the root node, column headers, row headers, and pixel nodes
    // we need to increase row_count and col_count by 1 to account for the headers
    for (size_t row{0}; row < row_count+1; ++row){
        for (size_t col{0}; col < col_count+1; ++col){
            auto current_index = root_index + col + row * (col_count + 1);
            if (row != 0){  // there is an upper node to connect to
                dot_output += edge(
                    std::format("node{}", current_index),
                    std::format("node{}", root_index + col + (row - 1) * (col_count + 1))
                );
            }
            if (col != 0){  // there is a left node to connect to
                dot_output += edge(
                    std::format("node{}", current_index),
                    std::format("node{}", root_index + (col - 1) + row * (col_count + 1))
                );
            }
            if (row != row_count){  // there is a lower node to connect to
                dot_output += edge(
                    std::format("node{}", current_index),
                    std::format("node{}", root_index + col + (row + 1) * (col_count + 1))
                );
            }
            if (col != col_count){  // there is a right node to connect to
                dot_output += edge(
                    std::format("node{}", current_index),
                    std::format("node{}", root_index + (col + 1) + row * (col_count + 1))
                );
            }
        }
    }
}
