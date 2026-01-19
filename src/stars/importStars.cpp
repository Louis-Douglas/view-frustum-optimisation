//
// Created by Louis Douglas on 05/05/2024.
//

#include "src/import/importStars.h"

// Parse CSV lines and create CelestialObject objects
void parseCSV(const std::string& filename, std::vector<ImportStars::CelestialObject>& celestialObjects) {
    std::ifstream file(filename);
    std::string line;
    bool firstLine = true;

    while (std::getline(file, line)) {
        if (firstLine) {
            // Skip processing the first line (column titles)
            firstLine = false;
            continue;
        }
        std::istringstream iss(line);
        std::string token;

        ImportStars::CelestialObject obj;

        // Read each token separated by commas
        std::getline(iss, obj.name, ',');
        std::getline(iss, token, ',');
        obj.ra = std::stod(token);
        std::getline(iss, token, ',');
        obj.dec = std::stod(token);

        // Ignore redundant lines
        std::getline(iss, token, ',');
        std::getline(iss, token, ',');
        std::getline(iss, token, ',');
        std::getline(iss, token, ',');
        std::getline(iss, token, ',');
        obj.parallax = std::stod(token);

        celestialObjects.push_back(obj);
    }
}

static void convertCelestialToCartesian(const std::vector<ImportStars::CelestialObject>& celestialObjects, std::vector<CartesianObject>& cartesianObjects) {
    for (const auto &star: celestialObjects) {
        double x, y, z;
        sphericalToCartesian(star.ra, star.dec, star.parallax, x, y, z);

        double starX = x;
        double starY = y;
        double starZ = z;
        CartesianObject obj;
        obj.name = star.name;
        obj.x = starX;
        obj.y = starY;
        obj.z = starZ;
        cartesianObjects.push_back(obj);

        std::cout << "Name: " << star.name << ", RA: " << star.ra << ", Dec: " << star.dec << ", Parallax: " << star.parallax << std::endl;
        std::cout << "X: " << starX << ", Y: " << starY << ", Z: " << starZ << std::endl;
    }
}

// Convert spherical coordinates (RA, Dec) and distance (Parallax) to Cartesian coordinates (x, y, z)
static void sphericalToCartesian(double ra, double dec, double parallax, double& x, double& y, double& z) {
    // Convert RA, Dec to Cartesian coordinates
    x = cos(ra) * cos(dec);
    y = sin(ra) * cos(dec);
    z = sin(dec);

    // Get distance from parallax
    double distance = 1.0 / (parallax * M_PI / (180.0 * 3600.0)); // Parallax in radians
    x *= distance;
    y *= distance;
    z *= distance;
}

void writeCSV(const std::vector<CartesianObject>& objects) {
    std::ofstream outputFile;
    outputFile.open ("processed_objects.csv");
    for (const auto& obj : objects) {
        outputFile << obj.name << ","  << obj.x << ","  << obj.y << ","  << obj.z << "\n";
    }
    outputFile.close();
}

int main() {
    std::string filename = "gaia-dr2-rave-35.csv";
    std::vector<ImportStars::CelestialObject> celestialObjects;
    parseCSV(filename, celestialObjects);

    std::vector<CartesianObject> cartesianObjects;
    convertCelestialToCartesian(celestialObjects, cartesianObjects);

//    writeCSV(cartesianObjects);
}