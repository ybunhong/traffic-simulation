# Smart Traffic Light Simulation (C++ & SFML)

A 4-way intersection traffic simulation built in **C++17** and **SFML 2.6** to model realistic vehicle queues, measure traffic flow metrics, and compare **Fixed-Time** vs. **Adaptive** traffic light control strategies.

---

## Features

- **4-Way Crossroad Simulation** — Synchronized North-South and East-West traffic lights (`Green → Yellow → Red`) with safe yellow clearance timing.
- **Car-Following & Queuing** — Vehicles obey stop lines (without freezing inside the intersection) and automatically maintain a safe following distance behind the car ahead.
- **Decoupled Architecture (Model vs. View)** — Core simulation logic (`TrafficLight`, `Vehicle`, `Lane`, `Simulation`) is pure C++ with zero SFML dependencies, allowing fast headless experiments as well as real-time visualization.
- **Live Traffic Metrics** — Logs throughput, average waiting time, cars/min, and per-lane queue lengths (`N/S/E/W`) to the console every 5 seconds and on exit.

---

## Project Structure

```text
traffic-simulation/
├── Makefile
├── README.md
└── src/
    ├── TrafficLight.hpp / .cpp   # Green -> Yellow -> Red timer state machine
    ├── Vehicle.hpp / .cpp        # 1D lane movement, stop-line rule, car-following, waitTime
    ├── Lane.hpp / .cpp           # Vehicle queue (std::vector), safe spawning, exit & pass tracking
    ├── Simulation.hpp / .cpp     # 4-way intersection coordinator & Traffic Metrics aggregation
    └── main.cpp                  # SFML 2.6 real-time renderer (maps 1D lane coords -> 2D screen)
```

### Architecture Overview

```mermaid
flowchart LR
    Main["main.cpp (SFML Renderer)"] -->|reads state & draws| Sim["Simulation (Metrics + 4-Way Controller)"]
    Sim --> Lights["TrafficLight (NS & EW)"]
    Sim --> Lanes["Lane x4 (N, S, E, W)"]
    Lanes --> Vehicles["Vehicle (1D Position & WaitTime)"]
```

---

## Traffic Metrics

| Metric | Description | Calculation |
| --- | --- | --- |
| **Average Waiting Time** | Mean time passed vehicles spent stopped | `totalWaitTime / totalPassed` |
| **Queue Length** | Waiting vehicles per lane (`N/S/E/W`) | Count of vehicles where `isWaiting() == true` |
| **Throughput** | Vehicles exiting the intersection | Count of passed vehicles (`cars/min`) |
| **Total Simulation Time** | Elapsed simulation duration | Accumulated `dt` since start |

---

## Getting Started

### Prerequisites (Ubuntu / Debian)
```bash
sudo apt update
sudo apt install g++ make libsfml-dev
```

### Build & Run
```bash
make run
```

Other useful commands:
```bash
make        # Compile only (outputs ./sim)
./sim       # Run compiled binary
make clean  # Remove compiled binary
```

### Sample Console Output
```text
[t=5.01s] Passed: 2 | Avg Wait: 0.00s | Throughput: 23.95 cars/min | Queues (N/S/E/W): 0/0/1/1
[t=10.02s] Passed: 6 | Avg Wait: 1.84s | Throughput: 35.93 cars/min | Queues (N/S/E/W): 1/1/0/0
```

---

## Roadmap

- [x] **Phase 0:** Scope definition & C++ / SFML 2.6 setup
- [x] **Phase 1:** SFML basics (window, shapes, delta-time animation, stop-line logic)
- [x] **Phase 2:** Simulation core (`TrafficLight`, `Vehicle`, `Lane`, `Simulation`, Traffic Metrics)
- [x] **Phase 3 (Basic):** 4-way SFML visualization connected to simulation core
- [ ] **Phase 3 (Polish):** On-screen HUD metrics + car/road sprites ([Kenney.nl](https://kenney.nl/assets))
- [ ] **Phase 4:** Adaptive traffic light algorithm & Fixed vs. Adaptive benchmark comparison
- [ ] **Phase 5:** Ongoing documentation, diagrams, and experiment results
- [ ] **Phase 6 (Optional):** Arduino physical 1-intersection LED + button prototype
- [ ] **Phase 7:** Final analysis graphs & demo presentation

---

## Assets & Credits

- Planned visual sprites: [Kenney.nl](https://kenney.nl/assets) (CC0 / free game assets)
