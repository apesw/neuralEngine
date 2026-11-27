# Contribution rules

1. add your name to docs/contributors.md
2. Keep all existing variable names, if possible.
3. New variables can be made using snakeCase and classes with SnakeCase.
4. If you add a completely new file / functionality, mark that in the docs/contributors.md
5. Be kind and take it easy. There's no rush to get done.
6. If some library is not yet ready for deployment, add a comment on the CMakeLists.txt file that would add it to the project.

There is currently no step 7, but there are tests you can run, when tests have been written for a library or app.
Tests can be run with the following command. The command builds and runs tests and can be specified to run specific tests.
```bash
	./run_build -t
	./run_build -t test_core
```



This is the preferred output. 
```md
## Collaborators

|name|description|files|functionality
|--|--|--|--|
|artopeur|Project owner | All files so far| Most of the functionality is built partly with standard c++ 20, which allows for this changes
|someperson|Project contributor | | Fixing bugs
|--|--|--|--|
```

## Collaborators

|name|description|files|functionality
|--|--|--|--|
|artopeur|Project owner | All files so far| Most of the functionality is built partly with standard c++ 20, which allows for this changes
|someperson|Project contributor | | Fixing bugs
|--|--|--|--|

## Example for number 6

```cmake
cmake_minimum_required(VERSION 4.1)

project(NeuralEngine
	VERSION 0.1.0
	LANGUAGES CXX
)

set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

include(CTest)

option(NEURAL_BUILD_DESKTOP "Build Qt desktop applicaton" ON)
option(NEURAL_BUILD_CLI "Build command line application" ON)
option(NEUAL_BUILD_TRAINERS "Build training executables" OFF)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core)

find_package(GTest REQUIRED)

# Libraries
add_subdirectory(libraries)

# Applications
add_subdirectory(application)

# tests
# add_subdirectory(tests)
```


## AI usage

The use of AI is allowed and encouraged, but please keep the changes quite small, allowing for a human review.