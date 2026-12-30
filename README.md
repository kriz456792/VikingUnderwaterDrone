

\# Viking Underwater Drone



A C++ and Qt-based control station for the Viking Underwater Drone, designed for remote operation, controller input processing, and network communication with onboard systems.



\## Features



\- TCP and UDP communication

\- Automatic TCP reconnection

\- SDL3 gamepad integration

\- Automatic controller detection

\- Analog input normalization and deadzone handling

\- Qt-based graphical user interface



\## Development Environment



\- Windows

\- C++17

\- Qt 6.10.1

\- Qt Creator

\- MinGW 64-bit

\- CMake

\- SDL3 3.4.22



\## Network Configuration



| Device | IP Address |

|---|---|

| Control Station | 192.168.137.1 |

| Raspberry Pi | 192.168.137.2 |



| Protocol | Port |

|---|---|

| TCP | 5000 |

| UDP | 5001 |



\## Project Structure



| Component | Responsibility |

|---|---|

| MainWindow | Graphical user interface |

| EthernetManager | TCP and UDP communication |

| ControllerManager | Gamepad detection and input processing |

| ControllerState | Controller input data structure |



\## Build Instructions



1\. Install Qt Creator and Qt 6 with MinGW.

2\. Install the SDL3 development library for MinGW.

3\. Clone this repository.

4\. Open `CMakeLists.txt` in Qt Creator.

5\. Configure `SDL3\_DIR` to point to the directory containing `SDL3Config.cmake`.

6\. Configure, build, and run the project.



\## Project Status



Currently under active development.



