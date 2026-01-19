//
// Created by Louis Douglas on 29/04/2024.
//

#include "src/stars/main.hpp"

// Create bounding box for the entire dataset
Octree::AABB computeBoundingBoxForPoints(const std::vector<CartesianObject>& points) {
    // Initialise the bounding box with the first point
    Octree::AABB boundingBox{};
    boundingBox.min = boundingBox.max = points[0].toVec();

    // Iterate over the remaining points to find the minimum and maximum bounding box corner points
    for (int i = 1; i < points.size(); ++i) {
        const glm::vec3& point = points[i].toVec();
        // Update the minimum corner of the bounding box
        boundingBox.min.x = std::min(boundingBox.min.x, point.x);
        boundingBox.min.y = std::min(boundingBox.min.y, point.y);
        boundingBox.min.z = std::min(boundingBox.min.z, point.z);
        // Update the maximum corner of the bounding box
        boundingBox.max.x = std::max(boundingBox.max.x, point.x);
        boundingBox.max.y = std::max(boundingBox.max.y, point.y);
        boundingBox.max.z = std::max(boundingBox.max.z, point.z);
    }
    return boundingBox;
}

// Recursively build the octree
void buildOctreeRecursive(Octree::OctreeNode* node, const std::vector<CartesianObject>& points, int maxStarsPerNode) {

    // If the current node contains a small number of points, stop subdividing
    if (points.size() <= maxStarsPerNode) {
        // Assign the points to the current node
        node->points = points;
        return;
    }

    // Subdivide the current node into eight child nodes
    for (int i = 0; i < 8; ++i) {
        // Compute the bounding box for the i-th child node
        Octree::AABB childBox = computeChildBoundingBox(node->boundingBox, i);

        // Collect points that belong to the i-th child node
        std::vector<CartesianObject> childPoints;
        for (const auto& point : points) {
            if (isPointInBoundingBox(point, childBox)) {
                childPoints.push_back(point);
            }
        }

        // Create the i-th child node and recursively build its subtree
        node->children[i] = createOctreeNode(childBox);
        buildOctreeRecursive(node->children[i], childPoints, maxStarsPerNode);
    }
}

// Build the octree dynamically based on a set of points
Octree::OctreeNode* buildOctree(const std::vector<CartesianObject>& points, const Octree::AABB& boundingBox, int maxStarsPerNode) {
    // Create the root node with the given bounding box
    Octree::OctreeNode* root = createOctreeNode(boundingBox);

    // Recursively build the octree
    buildOctreeRecursive(root, points, maxStarsPerNode);

    return root;
}

// Create a new octree node
Octree::OctreeNode* createOctreeNode(const Octree::AABB& boundingBox) {
    auto* node = new Octree::OctreeNode;
    node->boundingBox = boundingBox;
    return node;
}

// Compute the bounding box for a child node
Octree::AABB computeChildBoundingBox(const Octree::AABB& parentBox, int childIndex) {
    Octree::AABB childBox{};
    glm::vec3 mid = (parentBox.min + parentBox.max) * 0.5f;
    if (childIndex & 1) {
        childBox.min.x = mid.x;
        childBox.max.x = parentBox.max.x;
    } else {
        childBox.min.x = parentBox.min.x;
        childBox.max.x = mid.x;
    }
    if (childIndex & 2) {
        childBox.min.y = mid.y;
        childBox.max.y = parentBox.max.y;
    } else {
        childBox.min.y = parentBox.min.y;
        childBox.max.y = mid.y;
    }
    if (childIndex & 4) {
        childBox.min.z = mid.z;
        childBox.max.z = parentBox.max.z;
    } else {
        childBox.min.z = parentBox.min.z;
        childBox.max.z = mid.z;
    }
    return childBox;
}

// Check if a point is inside a bounding box
bool isPointInBoundingBox(const CartesianObject& point, const Octree::AABB& boundingBox) {
    return point.x >= boundingBox.min.x && point.x <= boundingBox.max.x &&
           point.y >= boundingBox.min.y && point.y <= boundingBox.max.y &&
           point.z >= boundingBox.min.z && point.z <= boundingBox.max.z;
}

// Traverse the octree to return all visible objects based on the frustum planes
void traverseOctree(Octree::OctreeNode* node,
                    const std::vector<glm::vec4>& frustum,
                    int depth,
                    std::map<std::string, glm::vec3>& visibleObjects) {

    if (node) {
        if (isBoundingBoxInFrustum(node->boundingBox, frustum)) {
            getVisibleObjects(node->points, frustum, visibleObjects);
        }
        // Recursively get visible objects from children
        for (int i = 0; i < 8; ++i) {
            if (node->children[i]) {
                traverseOctree(node->children[i], frustum, depth + 1, visibleObjects);
            }
        }
    }
}

// Print out the octree
void printOctree(Octree::OctreeNode* node, int depth = 0) {
    if (node) {
        // Print information about the current node
        std::cout << "Depth: " << depth << std::endl;
        std::cout << "Bounding Box:" << std::endl;
        std::cout << "   Min: (" << node->boundingBox.min.x << ", " << node->boundingBox.min.y << ", " << node->boundingBox.min.z << ")" << std::endl;
        std::cout << "   Max: (" << node->boundingBox.max.x << ", " << node->boundingBox.max.y << ", " << node->boundingBox.max.z << ")" << std::endl;
        std::cout << "Points: " << node->points.size() << std::endl;

        // Recursively print information about children
        for (int i = 0; i < 8; ++i) {
            if (node->children[i]) {
                printOctree(node->children[i], depth + 1);
            }
        }
    }
}