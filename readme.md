# View Frustum Optimisation

Built with C++ and CMake

### Description:
This project simulates the data processing of just over 250k stars from the public Gaia DR2 and RAVE DR5 datasets
to be utilised for a digital telescope overlay. The ideal platform for such an artefact is a low power and lightweight 
single board computer, such as a Raspberry Pi 3B+ which has a limited 1GB of memory and 1.4 GHz 4 core central 
processing unit (CPU). Since the telescope is able to rotate in order to view different areas of the sky, the digital 
overlay must be updated in real time to match what the user is seeing. In order to reduce the demand on the limited
capabilities of the Raspberry Pi’s graphics processing unit (GPU), the project will utilise frustum culling to only 
display the stars that are within view of the telescopes view finder.

## Working with this repo
This is the activities for our sessions. It is operating system agnostic and using industry-standard tools,
like cmake.

You will need:
* A C++ compiler (Linux: G++/Clang will both work)
* An IDE/Text editor (vim, visual studio, clion will all work)
* A way to install C++ packages (vspkg, distrubtion repo)
* A way to compile cmake projects (visual studio/cmake cli/clion)

## Building on the cli

```
cmake -S . -B build BUILD_TYPE=Debug
cmake --build build
# executables will be in build and build/testing
```
![alt text](https://github.com/Louis-Douglas/view-frustum-optimisation/blob/main/Poster.png)
