#include <iostream>
#include <plotter/plotter.hpp>
#include <gvc.h>
#include <stdexcept>

Plotter::Plotter() : dot_output("") {}

PngFile Plotter::plot() {
    dot_output += "}\n";
    
    std::cout << "DOT Output:\n" << dot_output << std::endl; // Debugging output
    
    auto context = gvContext();

    // agmemread() reads a graph from a string in memory and returns a pointer to the graph.
    auto memRead = agmemread(dot_output.c_str());
    
    // this layout's purpose is to compute the positions of the nodes and edges in the graph. The "dot" layout engine is used for directed graphs.
    gvLayout(context, memRead, "dot");
    
    PngFile png_file;
    
    auto renderData = gvRenderData(
        context,
        memRead,
        "png",
        &png_file.img_data,
        &png_file.img_size);
        
    if (renderData != 0) {
        throw std::runtime_error("Failed to render graph to PNG.");
    }
    
    gvFreeLayout(context, memRead);
    agclose(memRead);
    gvFreeContext(context);
        
    return png_file;
}