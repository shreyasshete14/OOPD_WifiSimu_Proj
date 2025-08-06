# WiFi Communication Simulation Project

## Project Overview
This project simulates WiFi communication technologies (WiFi 4, WiFi 5, and WiFi 6) to analyze network performance under different user scenarios. The simulation explores the characteristics of CSMA/CA, MU-MIMO, and OFDMA technologies.

## Features
- Simulation of three WiFi communication technologies
- Performance metrics calculation
- Flexible user count scenarios (1, 10, and 100 users)
- Template-based implementation
- Comprehensive error handling

## Requirements
- C++ Compiler (C++17 or later)
- CMake (optional, but recommended)
- Standard C++ libraries

## Build Instructions

### Using Makefile
```bash
# Clone the repository
git clone <your-repository-url>
cd wifi-simulation-project

# Compile the project
make

# Compile debug version
make debug

# Run the simulation
./wifi_simulation
```

### Manual Compilation
```bash
# Compile with g++
g++ -std=c++17 -O3 wifi_simulation.cpp -o wifi_simulation

# Run the simulation
./wifi_simulation
```

## Simulation Scenarios
The simulation runs for three different user count scenarios:
1. Single user (1 user)
2. Small network (10 users)
3. Large network (100 users)

For each scenario, the simulation calculates:
- Normalized Throughput
- Average Latency
- Maximum Latency

## Technologies Simulated
1. WiFi 4 (CSMA/CA)
   - Traditional single-channel communication
   - Collision avoidance mechanism

2. WiFi 5 (MU-MIMO)
   - Multi-user Multiple Input Multiple Output
   - Parallel transmission capabilities

3. WiFi 6 (OFDMA)
   - Orthogonal Frequency Division Multiple Access
   - Channel subdivision for parallel communication

## Code Structure
- `Packet`: Represents network packets
- `PerformanceMetrics`: Tracks and computes performance metrics
- `WiFiAccessPoint`: Base class for different WiFi technologies
- `CSMA_CA_AccessPoint`: WiFi 4 implementation
- `MU_MIMO_AccessPoint`: WiFi 5 implementation
- `OFDMA_AccessPoint`: WiFi 6 implementation
- `SimulationRunner`: Orchestrates the entire simulation

## Configuration Parameters
- Bandwidth: 20 MHz
- Modulation: 256-QAM
- Coding Rate: 5/6
- Packet Size: 1 KB

## Error Handling
The simulation includes comprehensive error handling with custom exceptions:
- `WiFiSimulationException`
- `InvalidConfigurationException`

## Performance Considerations
- Template-based implementation allows type flexibility
- Efficient memory management
- Minimal runtime overhead

## Limitations
- Simplified network model
- Assumes ideal channel conditions
- Ignores some real-world complexities

## Future Improvements
- More detailed channel modeling
- Support for additional WiFi technologies
- Enhanced statistical analysis
- Graphical result visualization


## Acknowledgments
Course: Object-Oriented Programming and Design
Semester: Monsoon 2024