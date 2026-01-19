//
// Created by Louis Douglas on 29/04/2024.
//

#ifndef SRC_STARS_OCTREE_H
#define SRC_STARS_OCTREE_H
#include <glm/glm.hpp>
#include <vector>
#include <iostream>
#include <map>


struct CartesianObject;

class Octree {

public:
    // Axis-Aligned Bounding Boxes
    struct AABB {
        glm::vec3 min; // Minimum corner of the box
        glm::vec3 max; // Maximum corner of the box
    };

    struct OctreeNode {
        AABB boundingBox; // Bounding box of the node
        std::vector<CartesianObject> points; // Points contained in the node
        OctreeNode* children[8] = {nullptr}; // Pointers to children nodes
    };
};

Octree::AABB computeBoundingBoxForPoints(const std::vector<CartesianObject>& points);
void buildOctreeRecursive(Octree::OctreeNode* node, const std::vector<CartesianObject>& points, int maxPointsPerNode);
Octree::OctreeNode* buildOctree(const std::vector<CartesianObject>& points, const Octree::AABB& boundingBox, int maxPointsPerNode);
Octree::OctreeNode* createOctreeNode(const Octree::AABB& boundingBox);
Octree::AABB computeChildBoundingBox(const Octree::AABB& parentBox, int childIndex);
bool isPointInBoundingBox(const CartesianObject& point, const Octree::AABB& boundingBox);

void traverseOctree(Octree::OctreeNode* node,
                    const std::vector<glm::vec4>& planes,
                    int depth,
                    std::map<std::string, glm::vec3>& visibleObjects);
void printOctree(Octree::OctreeNode* node, int depth);


#endif //SRC_STARS_OCTREE_H
