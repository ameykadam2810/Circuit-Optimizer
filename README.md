# Digital Circuit Simulator (C++)

A command-line Digital Circuit Simulator built using **C++**, Object-Oriented Programming, and Graph Algorithms.

The project allows users to construct custom digital circuits by selecting logic gates, defining their inputs, and establishing connections between gates. The simulator automatically determines the evaluation order and computes the final circuit outputs.

This project was developed to explore the application of modern C++ concepts, software design principles, and graph algorithms in a practical system.

## Features

- **Multiple Logic Gates:** Supports fundamental logic gates such as AND, OR, NOT, XOR, and XNOR.
- **Object-Oriented Architecture:** Uses abstraction, inheritance, and runtime polymorphism to represent different gate behaviours.
- **User-Defined Circuits:** Allows users to specify the number and types of gates.
- **Gate Connections:** Supports connections between gates, allowing the output of one gate to serve as the input of another.
- **Automatic Circuit Evaluation:** Determines the order of gate evaluation based on circuit dependencies.
- **Cycle Detection:** Identifies invalid cyclic dependencies in the circuit.
- **Input Validation:** Handles invalid gate connections and other input-related errors.
- **Dynamic Memory Management:** Uses smart pointers to manage gate objects.

## Technical Concepts

| Concept | Application |
|---|---|
| OOP | Gate architecture and circuit management |
| Abstract Classes | Common interface for logic gates |
| Runtime Polymorphism | Gate-specific evaluation |
| `std::unique_ptr` | Dynamic memory ownership |
| STL Containers | Vectors and queues |
| Graph Representation | Gate connections |
| Kahn's Algorithm | Topological sorting and cycle detection |
| Exception Handling | Handling invalid circuit configurations |

## Architecture

The project is organised around two primary responsibilities:

### 1. Gate Hierarchy
- An abstract base class `Gate` defines the common evaluation interface.
- Derived classes implement individual logic gate operations.
- Runtime polymorphism allows different gate types to be managed through a common interface.

### 2. Circuit Management
- The `Circuit` class manages gate objects and their connections.
- Gate dependencies are represented using a directed graph.
- Topological sorting determines a valid evaluation sequence.
- Cyclic dependencies are detected before circuit evaluation.

## How It Works

1. The user specifies the number of gates.
2. Gate types and their input requirements are provided.
3. Connections between gates are defined.
4. The simulator validates the circuit structure.
5. A topological ordering is determined.
6. Gates are evaluated in dependency order.
7. The resulting outputs are displayed.

## Technologies Used

- **Language:** C++
- **Compiler:** GCC
- **Standard Library:** STL (`vector`, `queue`, `memory`, etc.)
- **Development Environment:** Visual Studio Code

## Getting Started

### Prerequisites

- A C++ compiler supporting C++17 or later.
- GCC or an equivalent compiler.

### Compilation

```bash
g++ -std=c++17 -Wall -Wextra -pedantic main.cpp -o circuit_optimizer
```

### Execution

On Windows:

```bash
circuit_optimizer.exe
```

On Linux:

```bash
./circuit_optimizer
```

## Learning Outcomes

Through this project, I explored:

- Designing extensible class hierarchies.
- Applying abstraction and polymorphism.
- Managing dynamic memory using modern C++.
- Modelling real-world dependencies using directed graphs.
- Applying topological sorting and cycle detection.
- Building an interactive program with input validation.
- Translating software requirements into modular implementations.

## Future Improvements

- Support for more complex circuit configurations.
- Improved circuit visualisation.
- Additional validation and automated test coverage.
- Modularisation into separate header and implementation files.

## Project Status

**Under testing and refinement.**

This project is an ongoing learning exercise focused on strengthening my C++ programming and software design skills.
