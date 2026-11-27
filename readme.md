# Project NeuralEngine

qt application and custom c++ libraries, root folder has build script run_build.

## Licensing

Licensing follows [ GNU genral public license ](https://www.gnu.org/licenses/gpl-3.0.en.html)
which allows the private and commercial use of this software.



## Qt debugging information

You might need to add the following into projects/run settings/Environment (details button) and add a new variable, which will allow for
writing to output, building from qt will not install the libraries, so suggested way to build the project is from the script.
```
QT_ASSUME_STDERR_HAS_CONSOLE=1
```

The build process
```bash
./run_build -c -b -g 
```
The -c is clean, -b is build -g run the graphical interface and using -h gives the other options. Debugging information comes to the terminal if run like this, so the above should not be needed.

```bash
./run_build -h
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