# NeoBirch
A 2D game engine built with C++ and SDL3. The engine uses an Entity Component System to make complex game logic easy to compose, while maximizing performance.

## Features
- Entity collision
- Projectiles
- Keyboard control
### Extended features
- Controller support
- In-game audio
- Pause menu
- Entity health

And other improvements like:
- CMake support
- Conan package management
- Unit tests


## Build Instructions
### Prerequisites
* CMake
* Python >= 3.8

### Building
1. Create and start a virtual environment.
```bash
$ python -m venv venv
$ ./venv/Scripts/activate
```
2. Install conan.
```bash
$ pip install conan
```
3. Navigate to BirchEngine/ and create a build directory
```bash
$ mkdir build
```
4. Build dependencies, create build environment and build.

    1. Download dependencies
    ```bash
    $ conan install . -s build_type=Debug --build=missing --output-folder=build
    ```
    2. Configure cmake and run the build.
    ```bash
    $ cmake --preset conan-default
    ```
    3. Open the generated .sln file or run build with
    ```bash
    $ cmake --build build --preset conan-debug
