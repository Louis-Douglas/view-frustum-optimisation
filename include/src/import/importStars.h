//
// Created by Louis Douglas on 05/05/2024.
//

#ifndef SRC_IMPORT_IMPORTSTARS_H
#define SRC_IMPORT_IMPORTSTARS_H

#include "src/stars/main.hpp"
#include <iostream>
#include <fstream>
#include <sstream>
#include <random>

class ImportStars {

public:
    // Define a struct to represent a celestial object
    struct CelestialObject {
        std::string name;
        double ra{}; // Right ascension (RA) / Longitude
        double dec{}; // Declination (DEC) / Latitude
        double parallax{}; // Used to get distance to star
    };
};

static void sphericalToCartesian(double ra, double dec, double parallax, double& x, double& y, double& z);
void parseCSV(const std::string& filename, std::vector<ImportStars::CelestialObject>& celestialObjects);
static void convertCelestialToCartesian(
        const std::vector<ImportStars::CelestialObject>& celestialObjects,
        std::vector<CartesianObject>& cartesianObjects);


#endif //SRC_IMPORT_IMPORTSTARS_H
