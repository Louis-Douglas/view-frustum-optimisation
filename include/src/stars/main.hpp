//
// Created by Louis Douglas on 09/04/2024.
//

#ifndef SRC_STARS_MAIN_HPP
#define SRC_STARS_MAIN_HPP

#include "octree.h"
#include<string>

// Define a struct to represent a cartesian celestial object
struct CartesianObject {
    std::string name;
    double x{};
    double y{};
    double z{};

    CartesianObject() : x(0.0), y(0.0), z(0.0) {}

    void setX(double _x) {
        x = _x;
    }

    void setY(double _y) {
        y = _y;
    }

    void setZ(double _z) {
        z = _z;
    }

    CartesianObject(const std::string& n, double _x, double _y, double _z)
            : name(n), x(_x), y(_y), z(_z) {}

    glm::vec3 toVec() const {
        return glm::vec3(x, y, z);
    }
};


// Define a struct to represent a camera
struct Camera {
    glm::vec3 pos;
    glm::vec3 target;
    glm::vec3 up;
};

bool isBoundingBoxInFrustum(const Octree::AABB& boundingBox, const std::vector<glm::vec4>& frustum);
void getVisibleObjects(const std::vector<CartesianObject>& cartesianObjects,
                       const std::vector<glm::vec4>& frustum,
                       std::map<std::string, glm::vec3>& visibleObjects);

std::vector<CartesianObject> parseProcessedCSV(const std::string& filename);
std::vector<glm::vec4> getPlanes(Camera& camera);
void getVisibleObjectsMultithreaded(const std::vector<CartesianObject>& cartesianObjects,
                                    std::vector<std::vector<glm::vec4>> frustums,
                                    std::map<std::string, glm::vec3>& visibleObjects);

#endif //SRC_STARS_MAIN_HPP
