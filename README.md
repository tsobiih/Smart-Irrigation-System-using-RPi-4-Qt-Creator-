# Smart Irrigation System 🌿

An automated, IoT-based irrigation system using Raspberry Pi to monitor environmental conditions and optimize water usage.

## 🚀 Raspberry Pi Setup (Server-side)

### 1. Prerequisites

Ensure you have the **pigpio** library installed for hardware control:

```bash
sudo apt update
sudo apt install pigpio
sudo pigpiod  # Start the pigpio daemon

```

### 2. Build Instructions (C++ Server)

The server code uses **CMake** for build management. Follow these steps:

1. Navigate to the `pi-server` directory.
2. Create and enter a build folder:
```bash
mkdir build && cd build

```


3. Generate build files and compile:
```bash
cmake ..
make -j4

```


4. Run the server:
```bash
# Run the output files or make a bash script to run them at once
sudo ./serverf
sudo ./soilf
sudo ./motorf
sudo ./rainf
sudo ./dhtf

```



---

## 💻 Desktop Application (Qt Client-side)

The desktop interface is built using the **Qt Framework** for real-time visualization and manual control.

* 
**Setup:** Open the `.pro` file in **Qt Creator** on your Windows machine.


* 
**Manual Overrides:** Users can manually control the pump and adjust its speed through the interface.


* **Communication:** Update the Raspberry Pi's IP address in the client code to match your device's IP.

---

## 🔌 Hardware & Circuit Design

Hardware logic is verified through simulation and follows standard pinout references.

* **Wiring:** Detailed pin descriptions and connections are available in the **Proteus** project file in the `circuit-design` branch.
* **Reference:** All GPIO mapping is based on [Pinout.xyz].
* **Sensors Integrated:**
* 
**DHT Sensor:** For Ambient Temperature & Humidity.


* 
**Soil Moisture Sensor:** To detect volumetric water content.


* 
**Rain Sensor:** To immediately stop watering when rain starts.


* 
**Submersible Pump:** Controlled via GPIO pins of the Raspberry Pi.





---

## 📁 Branch Organization

* 
`pi-server`: C++ source code for data collection and pump logic.


* 
`desktop-client`: Qt application source files for the dashboard.


* `circuit-design`: Proteus simulation files and wiring documentation.

Would you like me to help you add the specific GPIO pin numbers to the hardware section?
