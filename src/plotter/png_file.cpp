#include <plotter/plotter.hpp>

#include <cstdlib>
#include <fstream>
#include <stdexcept>
#include <utility>

PngFile::~PngFile() {
    if (img_data) {
        gvFreeRenderData(img_data);
        img_data = nullptr;
        img_size = 0;
    }
}

PngFile::PngFile(PngFile&& other) noexcept
    : img_size(other.img_size), img_data(other.img_data) {
    other.img_size = 0;
    other.img_data = nullptr;
}

PngFile& PngFile::operator=(PngFile&& other) noexcept {
    if (this != &other) {
        if (img_data) {
            gvFreeRenderData(img_data);
        }
        img_size = other.img_size;
        img_data = other.img_data;
        other.img_size = 0;
        other.img_data = nullptr;
    }
    return *this;
}

void PngFile::save(const std::string& filename) const {
    if (!img_data || img_size == 0) {
        throw std::runtime_error("No hay imagen PNG para guardar.");
    }

    std::ofstream out(filename, std::ios::binary);
    if (!out) {
        throw std::runtime_error("No se pudo abrir el archivo para escribir: " + filename);
    }

    out.write(img_data, static_cast<std::streamsize>(img_size));
    if (!out) {
        throw std::runtime_error("No se pudo escribir el archivo PNG: " + filename);
    }
}

void PngFile::open(const std::string& filename) const {
    // Abre el archivo con el visor por defecto del sistema.
    // No hay una API estandar de C++ para esto; se selecciona el comando segun el SO.
#if defined(_WIN32)
    const std::string cmd = "cmd /c start \"\" \"" + filename + "\"";
#elif defined(__APPLE__)
    const std::string cmd = "open \"" + filename + "\"";
#else
    const std::string cmd = "xdg-open \"" + filename + "\"";
#endif

    const int result = std::system(cmd.c_str());
    if (result != 0) {
        throw std::runtime_error("No se pudo abrir el visualizador de imagenes para: " + filename);
    }
}
