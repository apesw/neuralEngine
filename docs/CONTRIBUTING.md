# Contribution rules

1. add your name to docs/contributors.md
2. Keep all existing variable names, if possible.
3. New variables can be made using snakeCase and classes with SnakeCase.
4. If you add a completely new file / functionality, mark that in the docs/contributors.md eg. The first one is for small notes, the latter is for multiline notes.
5. Be kind and take it easy, this project should never become too important to any person.
There's no rush to get finished.
6. If some library is not yet ready for deployment, add a comment on the CMakeLists.txt file that would add it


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