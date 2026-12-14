#include "plotter/plotter.hpp"
#include <lugar.hpp>
#include <edd/matrix/sparse.hpp>
#include <cmath>
#include <iostream>
#include <string>

auto lat_min{14.573};
auto lat_max{14.646};

auto lon_max{-90.475};
auto lon_min{-90.553};

auto KM_PER_CELL{1};
auto MARGIN_KM {1};

auto lat_average {(lat_max - lat_min) / 2};

auto km_per_grads_lat {111.32};
auto km_per_grads_lon {111.32 * std::cos(lat_average)};

auto grads_per_cell_lat {KM_PER_CELL / km_per_grads_lat};
auto grads_per_cell_lon {KM_PER_CELL / km_per_grads_lon};

auto margin_lat {MARGIN_KM / km_per_grads_lat};
auto margin_lon {MARGIN_KM / km_per_grads_lon};
    

edd::matrix::SparseMatrix<lugar> ciudadGuatemala;

size_t calculateRow(const lugar& lugar){
    return (size_t)((lat_max + margin_lat - lugar.latitud) / grads_per_cell_lat );
}

size_t calculateCol(const lugar& lugar){
    return (size_t)((lugar.longitud - (lon_min - margin_lon)) / grads_per_cell_lon );
}

void insertLugar(const lugar& lugar){
    size_t row = calculateRow(lugar);
    size_t col = calculateCol(lugar);
    ciudadGuatemala.insert(row, col, lugar);
}

int main(int argc, char** argv) {
    insertLugar({"Iglesia La Merced",               14.646, -90.515});
    insertLugar({"Plaza Mayor",                     14.643, -90.512});
    insertLugar({"Torre del Reformador",            14.613, -90.517});
    insertLugar({"Zona Viva",                       14.599, -90.508});
    insertLugar({"Museo Miraflores",                14.573, -90.558});
    insertLugar({"Ciudad Cayalá",                   14.615, -90.475});
    insertLugar({"Museo Miraflores",                14.573, -90.558 });
    insertLugar({"Iglesia La Merced",               14.646, -90.515 });
    insertLugar({"Universidad de San Carlos",       14.589, -90.553 });
    insertLugar({"Zoológico La Aurora",             14.600, -90.5266572});
    insertLugar({"Mapa en Relieve",                 14.661, -90.50863});
    insertLugar({"Parque Erick Barrondo",           14.638, -90.54229});
    insertLugar({"Plaza Berlín",                    14.570, -90.52565});
    
    // Para eliminar elementos utilizar:
    //remove(const size_t row, const size_t col)

    // Para graficar la matriz:
    Plotter plotter;
    plotter.dot(ciudadGuatemala);
    PngFile png = plotter.plot();

    const std::string filename = "ciudad.png";
    png.save(filename);
    png.open(filename);

    std::cout << "Imagen generada y abierta: " << filename << std::endl;
    return 0;
}