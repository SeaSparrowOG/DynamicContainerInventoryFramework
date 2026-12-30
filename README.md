# Container Distribution Framework
## Description
SKSE framework for dynamically modifying container inventories based on rules.
## Building
### Requirements:
* CMake
* VCPKG
  * Add the root to an environment variable called `VCPKG_ROOT`.
  * You may also need to add it to your `Path` for the user.
* Visual Studio (with desktop C++ development)
  * Currently using Visual Studio 26 as a generator.
---
### Instructions:
```
git clone https://github.com/SeaSparrowOG/DynamicContainerInventoryFramework
cd DynamicContainerInventoryFramework
git submodule update --init --recursive
cmake --preset test
cmake --build --preset Debug
```
---
### Automatic deployment to MO2:
You can automatically deploy to MO2's mods folder by defining an Environment Variable named SKYRIM_MODS_FOLDER and pointing it to your MO2 mods folder. It will create a new mod with the appropriate name. After that, simply refresh MO2 and enable the mod.
---
### Actions
This repository uses Github's CI to build the 1.6 and 1.7 release builds.