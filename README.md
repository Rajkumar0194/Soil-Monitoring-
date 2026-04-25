---

🌱 Smart Soil Monitoring System (IoT-Based)

📌 Overview

This project presents a real-time **Smart Soil Monitoring System** designed to improve agricultural decision-making using IoT technology. The system collects environmental and soil parameters using multiple sensors, processes the data through microcontrollers, and displays the results both locally and on a web dashboard while also storing them in a cloud database.

The solution combines **Arduino UNO** for sensor data acquisition and **ESP32** for internet connectivity, enabling seamless integration with a **Firebase Realtime Database** and a **web-based dashboard**.

---

🎯 Objectives

* Monitor soil and environmental conditions in real-time
* Provide nutrient-level insights (NPK) for better fertilizer usage
* Enable remote access to data through a web dashboard
* Store sensor data in the cloud for future analysis
* Assist farmers with intelligent recommendations

---

⚙️ System Architecture

The system is divided into two main parts:

🔹 Arduino UNO (Sensor Unit)

* Reads data from multiple sensors
* Displays values on a 16×2 LCD
* Sends formatted data to ESP32 via serial communication

🔹 ESP32 (IoT Unit)

* Receives sensor data from Arduino
* Uploads data to Firebase
* Hosts a real-time web dashboard
* Handles multi-core processing for efficiency

---

🧪 Sensors Used

| Sensor               | Purpose                                      |
| -------------------- | -------------------------------------------- |
| DHT22                | Measures temperature and humidity            |
| Soil Moisture Sensor | Detects water content in soil                |
| NPK Sensor (Modbus)  | Measures nitrogen, phosphorus, potassium     |
| Color Sensor         | Identifies soil color                        |
| Relay Module         | Controls water pump                          |
| Buzzer               | Alerts for soil conditions and cloud updates |

---

🔁 Data Flow

1. Sensors collect data
2. Arduino processes and displays locally
3. Data is sent to ESP32 via serial communication
4. ESP32 uploads data to Firebase
5. Web dashboard fetches and displays real-time values

---

☁️ Firebase Database Structure

```id="fbstructure"
dht/
  temperature
  humidity

soil/
  moisture
  color

npk/
  nitrogen
  phosphorus
  potassium
```

---

🌐 Web Dashboard Features

* Real-time sensor updates
* Gauge charts for temperature, humidity, and moisture
* Bar graph for NPK values
* Dynamic color display for detected soil type
* AI-based fertilizer recommendation
* Clean and responsive UI

---

🧠 Smart Features

✔ AI Fertilizer Recommendation

Based on NPK values:

* Low Nitrogen → Suggest nitrogen fertilizer
* Low Phosphorus → Suggest phosphate fertilizer
* Low Potassium → Suggest potash fertilizer
* Balanced soil → Mark as healthy

✔ Alert System

* Buzzer sounds when soil is dry
* Notification when data is uploaded to cloud

---

🚀 Technologies Used

* Arduino IDE
* ESP32 (Dual Core Processing)
* Firebase Realtime Database
* Async Web Server
* Chart.js for dashboard visualization
* Embedded C / C++

---

📊 Key Highlights

* Dual microcontroller architecture
* Non-blocking, real-time processing
* Cloud-connected IoT system
* Professional web dashboard
* Modular and scalable design

---

📈 Applications

* Smart farming
* Precision agriculture
* Soil health monitoring
* Agricultural research
* IoT-based environmental monitoring

---

🔮 Future Enhancements

* Mobile app integration
* Machine learning-based recommendations
* Weather data integration
* Automated irrigation system
* GPS-based soil mapping

---

👨‍💻 Author

*Rajkumar Myaka*
Electrical & Electronics Engineering

---

📜 License

This project is for academic and research purposes.

---

