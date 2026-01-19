//
// Created by Louis Douglas on 09/04/2024.
//

#include "src/stars/main.hpp"

#include <fstream>
#include <sstream>
#include <thread>
#include <algorithm>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <glm/gtc/matrix_access.hpp>

// Get the planes for a set camera position/angle
std::vector<glm::vec4> getPlanes(Camera& camera) {

    // Properties of the camera and frustum
    float fov = glm::radians(0.0174533f); // Field of view (in radians), 0.0174533 = 1 Degree
    float aspectRatio = 800.0f / 600.0f; // Aspect ratio of the window
    float nearPlane = 0.1f; // Near clipping plane
    float farPlane = 1000000.0f; // Far clipping plane

    glm::mat4 projectionMatrix = glm::perspective(fov, aspectRatio, nearPlane, farPlane);
    glm::mat4 viewMatrix = glm::lookAt(camera.pos, camera.target, camera.up);

    // Transform from view space to clip space
    glm::mat4 viewProjectionMatrix = projectionMatrix * viewMatrix;
    glm::vec4 plane[6];  // The frustum planes

    plane[0] = glm::row(viewProjectionMatrix, 3) + glm::row(viewProjectionMatrix, 0); // Left clipping plane
    plane[1] = glm::row(viewProjectionMatrix, 3) - glm::row(viewProjectionMatrix, 0); // Right clipping plane
    plane[2] = glm::row(viewProjectionMatrix, 3) - glm::row(viewProjectionMatrix, 1); // Top clipping plane
    plane[3] = glm::row(viewProjectionMatrix, 3) + glm::row(viewProjectionMatrix, 1); // Bottom clipping plane
    plane[4] = glm::row(viewProjectionMatrix, 3) + glm::row(viewProjectionMatrix, 2); // Near clipping plane
    plane[5] = glm::row(viewProjectionMatrix, 3) - glm::row(viewProjectionMatrix, 2); // Far clipping plane

    std::vector<glm::vec4> planes;
    planes.reserve(6);

    // Normalise the plane equations
    for (int i = 0; i < 6; i++) {
        planes.push_back(glm::normalize(plane[i]));
    }

    return planes;
}

// Check if a point is on the positive side of a plane
bool isObjectInHalfSpace(const CartesianObject& obj, const glm::vec4& plane) {
    double value = plane.x * obj.x + plane.y * obj.y + plane.z * obj.z + plane.w;
    return value >= 0;
}

// Check if a point is completely inside a frustum
bool isObjectInFrustum(const CartesianObject& obj, const std::vector<glm::vec4>& frustum) {
    for (const auto& plane : frustum) {
        if (!isObjectInHalfSpace(obj, plane)) {
            return false;
        }
    }
    return true;
}

// Check if any vertices of a bounding box are on the positive side of a plane
bool isBoundingBoxInHalfSpace(const glm::vec4& plane, const Octree::AABB& boundingBox) {
    const glm::vec3& min = boundingBox.min;
    const glm::vec3& max = boundingBox.max;

    // Check all eight vertices of the bounding box
    if (plane.x * min.x + plane.y * min.y + plane.z * min.z + plane.w >= 0) return true; // min vertex
    if (plane.x * max.x + plane.y * min.y + plane.z * min.z + plane.w >= 0) return true; // (max.x, min.y, min.z)
    if (plane.x * min.x + plane.y * max.y + plane.z * min.z + plane.w >= 0) return true; // (min.x, max.y, min.z)
    if (plane.x * max.x + plane.y * max.y + plane.z * min.z + plane.w >= 0) return true; // (max.x, max.y, min.z)
    if (plane.x * min.x + plane.y * min.y + plane.z * max.z + plane.w >= 0) return true; // (min.x, min.y, max.z)
    if (plane.x * max.x + plane.y * min.y + plane.z * max.z + plane.w >= 0) return true; // (max.x, min.y, max.z)
    if (plane.x * min.x + plane.y * max.y + plane.z * max.z + plane.w >= 0) return true; // (min.x, max.y, max.z)
    if (plane.x * max.x + plane.y * max.y + plane.z * max.z + plane.w >= 0) return true; // max vertex

    // If none of the vertices are on the positive side of the plane, the bounding box is outside
    return false;
}

// Check if a bounding box is fully inside a frustum
bool isBoundingBoxInFrustum(const Octree::AABB& boundingBox, const std::vector<glm::vec4>& frustum) {
    for (const auto& plane : frustum) {
        // If any plane separates the bounding box, it's outside the frustum
        if (!isBoundingBoxInHalfSpace(plane, boundingBox)) {
            return false;
        }
    }
    // If the bounding box is within all frustum planes, return true
    return true;
}

// Print names of all stars from a list of cartesian objects that are within a view frustum
void getVisibleObjects(
        const std::vector<CartesianObject>& cartesianObjects,
        const std::vector<glm::vec4>& frustum,
        std::map<std::string, glm::vec3>& visibleObjects) {
    for (const CartesianObject& obj : cartesianObjects) {
        if (isObjectInFrustum(obj, frustum)) {
            visibleObjects.insert({obj.name, obj.toVec()});
        }
    }
}


// Parse CSV lines and create CartesianObject objects
std::vector<CartesianObject> parseProcessedCSV(const std::string& filename) {
    std::ifstream file(filename);
    std::vector<CartesianObject> objects;
    std::string line;

    while (std::getline(file, line)) {
        std::istringstream iss(line);
        std::string token;

        CartesianObject obj;

        // Read each token separated by commas
        std::getline(iss, obj.name, ',');
        std::getline(iss, token, ',');
        obj.setX(std::stod(token));
        std::getline(iss, token, ',');
        obj.setY(std::stod(token));
        std::getline(iss, token, ',');
        obj.setZ(std::stod(token));

        // Move transfers ownership from the object to the vector to avoid copies
        objects.push_back(std::move(obj));
    }
    return objects;
}

// Enable multithreading to get the visible objects
void getVisibleObjectsMultithreaded(
        const std::vector<CartesianObject>& cartesianObjects,
        std::vector<std::vector<glm::vec4>> frustums,
        std::map<std::string, glm::vec3>& visibleObjects) {

    std::mutex mutex; // Mutex for synchronization

    int start = 0;
    unsigned int cpuThreads = std::min<unsigned int>(std::thread::hardware_concurrency(), 4);
    int incrementAmount = floor(frustums.size()/cpuThreads);
    int end = incrementAmount;
    int remainder = frustums.size() % cpuThreads;
    std::vector<std::thread> threadsToRun;

    // Iterate over number of threads
    for(size_t i = 0; i < cpuThreads; i++) {
        std::vector<std::vector<glm::vec4>> frustumsToCheck;
        for (int j = start; j < end; j++)
        {
            frustumsToCheck.push_back(frustums.at(j));
        }

        start = end;
        end += incrementAmount;
        if (i > cpuThreads-1)
        {
            end += remainder;
        }

        threadsToRun.emplace_back(([cartesianObjects, frustumsToCheck, &visibleObjects, &mutex]() {
            for (const auto& planes : frustumsToCheck) {
                std::map<std::string, glm::vec3> localVisibleObjects;
                getVisibleObjects(cartesianObjects, planes, localVisibleObjects);

                // Acquire lock to update shared result vector
                std::lock_guard<std::mutex> lock(mutex);
                for (const auto& localObj : localVisibleObjects) {
                    visibleObjects.insert({localObj.first, localObj.second});
                }
            }
        }));
    }

    for (auto& th : threadsToRun) {
        th.join();
    }
}
