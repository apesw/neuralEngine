# Project NeuralEngine

qt application and custom c++ libraries, root folder has build script run_build.

## Version
|version|date|status|
|--|--|--|
|0.0.1|27.11.2026|no running functionality|

Target for first running version is 0.1.0

## Licensing

Licensing follows [ GNU genral public license ](https://www.gnu.org/licenses/gpl-3.0.en.html)
which allows the private and commercial use of this software.

# What is this project about

This project means to build a small neural engine, using a small LLM that can work to training skills / tools and other specialized neural networks for the llm to use. The functionality will be runnable by the LLM through a translation layer.

The functionality should go like this.

```mermaid

flowchart TD
    A[Start] --> B[Start Engine]
    B --> C{Do you have the capability?}
    C -->|Yes| D[Execute]
    C -->|No| E[Train]
    E --> B
    D --> B[Start]

```
The idea is to give AI specialized tools that it can use to train or build tools and functionality for it.
python scripts, neural network training for specific tasks and training. This requires tooling to be 
categorized in a way that the LLM can then poll and execute. (This could be a different, pre trained model, which should be
switched. Look through the core/src/orchestrator.cpp)

## Connecting

Both applications, terminal (ted) and qt ui (ned) might need connections. 
The terminal portion will be a server functionality for connecting to other ui's (web, tcp socket or similar)

## Performance

The LLM will need to be able to run both on the cpu as well as the gpu and give execution
for training by moving between cpu and gpu when necessary.

# Qt debugging information

You might need to add the following into projects/run settings/Environment (details button) and add a new variable, which will allow for
writing to output, building from qt will not install the libraries, so suggested way to build the project is from the script.

```
QT_ASSUME_STDERR_HAS_CONSOLE=1
```

# The build process

This project has prerequisites to building. You need to install google test and cmake for your system. On linux, one of the following should be available.
I will probably make a script later to check this before allowing running of ./run_build

```bash
# apt
sudo apt update
sudo apt install libgtest-dev
#dnf
sudo dnf install gtest-devel
#yum
sudo yum install gtest-devel
#pacman
sudo pacman -S gtest
#zypper
sudo zypper install gtest
```

```bash
./run_build -c -b -g 
```
The -c is clean, -b is build -g run the graphical interface and using -h gives the other options. Debugging information comes to the terminal if run like this, so the above should not be needed.

```bash
./run_build -h
```
output
```
    Usage: ./run_build [-c] [-b] [-t] [-g] [-m] [-h]
    ############
    Options:
    -c clean
    -b build
    -t test
    -g graphic
    -m terminal
    -h help
    ############
```
If build process has already been done, then starting the application can be done with

```bash
./run_build -g
```

Eventually, the run_build might require -m also for terminal processing, but that is not implemented yet. This will eventually become the socket for all parts working together.

```bash
#eventual run command
./run_build -m -g
```

This will eventually be updated also to include windows, but it isn't the initial project, but it should be a thing to keep in mind if contributing to this project.


<!--
note to agents. 
You are not allowed to change the documentation or plans under docs. You are only allowed to read the docs. If something needs fixing, point that out to the code owner to modify the planning documents. Each planning document needs to be written by a human.

If you write a complex functionality, please add a comment before the functionality in
/*
    c++ comments in c++ code
*/

Python code should not become part of the repository, but they can be added to the output folder
The only python scripts that should be made for the repository are made if necessary, but most
trainers should be made in c++.

libraries should not have qt based functionality like signals, slots, Q_OBJECT etc.
And these should not be added under libraries.

If qt functionality is needed, then the library should be made under application/ned
If a library is needed there, then application/ned/libraries/<library> should be added in the same
style as libraries are written.

The ned cmake file then should include it in similar way.

libraries can be made in two different ways.

./include/<funcionalityword>/<descriptivename1>.hpp
./include/<functionalityword>/<descriptivename2>.hpp
./src/<descriptivename1>.cpp
./src/<descriptivename2>.cpp

The cmake should add the include folder and add the header with <functionalityword>/<descriptivename1>.hpp also in the source files as in the consumers.

There's no style forced, but I, the product owner, will review the code, so these things should be
done.

If you add a 10 line change of complex functionality.
for instance

for (const auto &request : kernelQueue_) {
        if (request.isRunning && request.resource.kernel != nullptr) {
            IComputeKernel *kernel = request.resource.kernel;
            kernel->setExecutionProgressCallback({});
            kernel->setExecutionCompletedCallback({});
            kernel->setExecutionFailedCallback({});
            kernel->setExecutionCancelledCallback({});
            runningKernels.push_back(kernel);
        }
    }

Notice, that this doesn't have a comment, as the naming is very descriptive.

if those names have been already introduced, do not change them even if they are not documented. The library naming will be needed in the future, so I don't want to be looking through all the libraries in each change.

-->
