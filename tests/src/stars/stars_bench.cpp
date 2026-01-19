//
// Created by Louis Douglas on 17/04/2024.
//

#ifndef STARS_BENCH_H
#include <benchmark/benchmark.h>
//#include "src/stars/octree.h"
#include "src/stars/main.hpp"
#include <iostream>
#include<unistd.h>


#define STARS_BENCH_H

static void BM_FrustumCulling(benchmark::State& state) {
    // Perform setup
    for (auto _ : state) {

        state.PauseTiming();
        std::string filename = "/Users/douglas/FalProjects/COMP203/COMP203_Assignment/src/stars/processed_objects.csv";
        std::vector<CartesianObject> cartesianObjects;
        int amountOfStars = state.range(0);
        int i = 0;
        for (const auto& object : parseProcessedCSV(filename)) {
            if (i > amountOfStars) {
                break;
            }
            i++;
            cartesianObjects.push_back(object);
        }


        Camera camera{};
        camera.pos = glm::vec3(0.0f, 0.0f, 3.0f); // Camera is at (0,0,3) in world space
        camera.target = glm::vec3(0.0f, 0.0f, 0.0f); // Looking at the origin
        camera.up = glm::vec3(0.0f, 1.0f, 0.0f); // Head is up (set to 0,-1,0 to look upside-down)

        std::vector<std::vector<glm::vec4>> planes;
        for (int i = 0; i < 600; i++) {
            camera.target.z = i % 360;
            planes.push_back(getPlanes(camera));
        }

        std::map<std::string, glm::vec3> visibleObjects;
        state.ResumeTiming();

        for (const std::vector<glm::vec4>& plane : planes) {
            getVisibleObjects(cartesianObjects, plane, visibleObjects);
        }

        state.PauseTiming();
        for (const auto& object : visibleObjects) {
            std::cout << "Point (" << object.first << ") is visible." << std::endl;
        }
        state.ResumeTiming();

        benchmark::ClobberMemory();
    }

    // For big O
    state.SetComplexityN(state.range(0));
}

static void BM_FrustumCullingMultithreading(benchmark::State& state) {
    // Perform setup
    for (auto _ : state) {
        state.PauseTiming();
        std::string filename = "/Users/douglas/FalProjects/COMP203/COMP203_Assignment/src/stars/processed_objects.csv";
        std::vector<CartesianObject> cartesianObjects;
        int amountOfStars = state.range(0);
        int i = 0;
        for (const auto& object : parseProcessedCSV(filename)) {
            if (i > amountOfStars) {
                break;
            }
            i++;
            cartesianObjects.push_back(object);
        }

        Camera camera{};
        camera.pos = glm::vec3(0.0f, 0.0f, 3.0f); // Cameras location
        camera.target = glm::vec3(0.0f, 0.0f, 0.0f); // Camera looking at target
        camera.up = glm::vec3(0.0f, 1.0f, 0.0f); // Cameras rotation (set to 0,-1,0 to look upside-down)

        std::vector<std::vector<glm::vec4>> planes;
        for (int i = 0; i < 600; i++) {
            camera.target.z = i % 360;
            planes.push_back(getPlanes(camera));
        }

        std::map<std::string, glm::vec3> visibleObjects;
        state.ResumeTiming();

        getVisibleObjectsMultithreaded(cartesianObjects, std::move(planes), visibleObjects);

        state.PauseTiming();
        for (const auto& object : visibleObjects) {
            std::cout << "Point (" << object.first << ") is visible." << std::endl;
        }
        state.ResumeTiming();
        benchmark::ClobberMemory();
    }

    // For big O
    state.SetComplexityN(state.range(0));
}



static void BM_FrustumCullingOctree(benchmark::State& state) {
    // Perform setup
    for (auto _ : state) {
        state.PauseTiming();
        std::string filename = "/Users/douglas/FalProjects/COMP203/COMP203_Assignment/src/stars/processed_objects.csv";
//        std::vector<CartesianObject> cartesianObjects = parseProcessedCSV(filename);

        std::vector<CartesianObject> cartesianObjects;
        int amountOfStars = state.range(0);
        int i = 0;
        for (const auto& object : parseProcessedCSV(filename)) {
            if (i > amountOfStars) {
                break;
            }
            i++;
            cartesianObjects.push_back(object);
        }

        Camera camera{};
        camera.pos = glm::vec3(0.0f, 0.0f, 3.0f); // Camera is at (0,0,3) in world space
        camera.target = glm::vec3(0.0f, 0.0f, 0.0f); // Looking at the origin
        camera.up = glm::vec3(0.0f, 1.0f, 0.0f); // Head is up (set to 0,-1,0 to look upside-down)

        // Create a bounding box that encompasses all cartesianObjects in the dataset
        Octree::AABB rootBox = computeBoundingBoxForPoints(cartesianObjects);

        // Build the octree dynamically based on the cartesianObjects
        int maxPoints = 512;
        Octree::OctreeNode* octreeRoot = buildOctree(cartesianObjects, rootBox, maxPoints);


        std::vector<std::vector<glm::vec4>> planes;
        for (int i = 0; i < 600; i++) {
            camera.target.z = i % 360;
            planes.push_back(getPlanes(camera));
        }

        std::map<std::string, glm::vec3> visibleObjects;
        state.ResumeTiming();

        for (const std::vector<glm::vec4>& frustum : planes) {
            traverseOctree(std::cref(octreeRoot), frustum, 0, visibleObjects);
        }

        state.PauseTiming();
        for (const auto& object : visibleObjects) {
            std::cout << "Point (" << object.first << ") is visible." << std::endl;
        }
        state.ResumeTiming();


        benchmark::ClobberMemory();
    }

    // For big O
    state.SetComplexityN(state.range(0));
}

// CPU Time
//BENCHMARK(BM_FrustumCulling)->Unit(benchmark::kMillisecond)->RangeMultiplier(2)->Range(1024, 131072)->Complexity(benchmark::oN);
//BENCHMARK(BM_FrustumCullingMultithreading)->Unit(benchmark::kMillisecond)->RangeMultiplier(2)->Range(1024, 131072)->Complexity(benchmark::oN);
//BENCHMARK(BM_FrustumCullingOctree)->Unit(benchmark::kMillisecond)->RangeMultiplier(2)->Range(1024, 131072)->Complexity(benchmark::oN);

// Check for the best number of points per bounding box
//BENCHMARK(BM_FrustumCullingOctree)->Unit(benchmark::kMillisecond)->RangeMultiplier(2)->Range(4, 16384)->Complexity(benchmark::oN);

// Memory checking
//BENCHMARK(BM_FrustumCulling)->Unit(benchmark::kMillisecond)->RangeMultiplier(2)->Range(16384, 131072)->Complexity(benchmark::oN);
//BENCHMARK(BM_FrustumCullingMultithreading)->Unit(benchmark::kMillisecond)->RangeMultiplier(2)->Range(16384, 131072)->Complexity(benchmark::oN);
//BENCHMARK(BM_FrustumCullingOctree)->Unit(benchmark::kMillisecond)->MinTime(0.01)->Args({1024});


//BENCHMARK(BM_FrustumCullingMultithreading)->Unit(benchmark::kMillisecond)->Args({1024})->MinTime(0.01);
//BENCHMARK(BM_FrustumCullingMultithreading)->Unit(benchmark::kMillisecond)->Args({2048})->MinTime(0.01);
//BENCHMARK(BM_FrustumCullingMultithreading)->Unit(benchmark::kMillisecond)->Args({4096})->MinTime(0.01);
//BENCHMARK(BM_FrustumCullingMultithreading)->Unit(benchmark::kMillisecond)->Args({8192})->MinTime(0.01);
//BENCHMARK(BM_FrustumCullingMultithreading)->Unit(benchmark::kMillisecond)->Args({16384})->MinTime(0.01);
//BENCHMARK(BM_FrustumCullingMultithreading)->Unit(benchmark::kMillisecond)->Args({32768})->MinTime(0.01);
//BENCHMARK(BM_FrustumCullingMultithreading)->Unit(benchmark::kMillisecond)->Args({65536})->MinTime(0.01);
//BENCHMARK(BM_FrustumCullingMultithreading)->Unit(benchmark::kMillisecond)->Args({131072})->MinTime(0.01);

// Testing
BENCHMARK(BM_FrustumCulling)->Unit(benchmark::kMillisecond)->Args({32768})->MinTime(0.01);
//BENCHMARK(BM_FrustumCullingMultithreading)->Unit(benchmark::kMillisecond)->Args({8192})->MinTime(0.01);
BENCHMARK(BM_FrustumCullingOctree)->Unit(benchmark::kMillisecond)->Args({32768})->MinTime(0.01);

BENCHMARK_MAIN();

#endif