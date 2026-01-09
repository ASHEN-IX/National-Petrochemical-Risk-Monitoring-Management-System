# National Petrochemical Risk Monitoring System (NPRMS)

## 📌 Overview
[cite_start]The **National Petrochemical Risk Monitoring System** is an IoT ecosystem designed for the large-scale surveillance of industrial sites. [cite_start]Developed for the 2025-2026 initiative, this system provides real-time detection of toxic and explosive gas leaks to minimize intervention delays and enhance national industrial security [cite: 261, 295-299].


## 🚀 Key Features
* [cite_start]**Multi-Gas Surveillance:** Real-time monitoring of H2S (Toxic), CH4 (Explosive), and CO (Asphyxiant) [cite: 312-315].
* [cite_start]**Intelligent Routing:** Features a custom `DISCOVERY` protocol where nodes automatically configure their path to the gateway, ensuring a self-healing network [cite: 453-466].
* [cite_start]**Ultra-Low Power:** Optimized for 5 to 10 years of battery life on a single AA cell[cite: 407, 408].
* [cite_start]**High Scalability:** A single LoRaWAN gateway can support up to 10,000 sensors, allowing new industrial stations to be added without manual reconfiguration [cite: 479-481].
* [cite_start]**Long-Range Coverage:** Utilizing LoRaWAN with CSS modulation for 10-15 km range and deep penetration through heavy metal industrial structures[cite: 365, 368, 369].

## 🛠️ Technical Stack
* [cite_start]**Simulation Tool:** [CupCarbon](http://www.cupcarbon.com/) [cite: 411]
* [cite_start]**Programming Language:** SenScript (for node logic and routing) [cite: 415, 416]
* [cite_start]**Connectivity:** LoRaWAN (Low Power Wide Area Network) [cite: 343, 357]
* [cite_start]**Sensor Technologies:** * **Electrochemical:** For high-precision toxic gas detection (H2S, CO)[cite: 326, 327].
    * [cite_start]**Catalytic (Pellistor):** For explosive gases[cite: 329, 330].
    * [cite_start]**Infrared (IR):** For harsh environmental monitoring[cite: 332, 333].


## 🏗️ System Architecture
1.  [cite_start]**End-Devices:** Sensor stations deployed at strategic hubs (Bizerte, Radès, Gabès) [cite: 336-340].
2.  [cite_start]**Gateways & Backhaul:** Local gateways collect data and relay it through a backhaul network to the central hub[cite: 342, 346, 347].
3.  [cite_start]**Central Server (Tunis):** Centralizes all national data, manages SenScript alert logic, and coordinates emergency services [cite: 350-355].


## 💻 Logic Implementation (SenScript)
The system uses automated scripts for gas detection and network discovery.
