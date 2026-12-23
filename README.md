IoT-Based Smart Motion Monitoring System Using Arduino UNO R4 WiFi

1. Project Overview

The Smart Motion Monitoring System is an IoT-based project developed using the Arduino UNO R4 WiFi.

The system uses a PIR (Passive Infrared) motion sensor to detect human movement. When motion is detected, an LED automatically turns ON. When no motion is detected, the LED turns OFF.

The Arduino UNO R4 WiFi connects to a Wi-Fi hotspot and hosts a local web dashboard. The dashboard displays the motion status, LED status, Wi-Fi connection status, data link status, and Arduino IP address.

2. Objectives

- Detect human motion using a PIR sensor.
- Control an LED automatically based on motion detection.
- Establish Wi-Fi communication using Arduino UNO R4 WiFi.
- Create a local web-based monitoring dashboard.
- Implement automatic Wi-Fi reconnection.
- Monitor connection availability and restore dashboard data after reconnection.

3. Hardware Components

- Arduino UNO R4 WiFi
- PIR Motion Sensor
- LED
- 220Ω Resistor
- Breadboard
- Jumper Wires
- USB Cable
- Wi-Fi Hotspot (Samsung Galaxy F06 5G)

4. Software Requirements

- Arduino IDE 2.3.10
- WiFiS3 Library (Arduino UNO R4 WiFi)
- Google Chrome or another web browser

5. Circuit Connections

Component| Arduino Connection
PIR VCC| 5V
PIR GND| GND
PIR OUT| Digital Pin D2
LED Positive| Digital Pin D9 through 220Ω resistor
LED Negative| GND

6. Working Principle

1. The PIR sensor continuously monitors its surroundings for motion.
2. When motion is detected, the Arduino reads a HIGH signal.
3. The LED connected to D9 turns ON.
4. When no motion is detected, the Arduino reads a LOW signal and turns the LED OFF.
5. The Arduino connects to the Wi-Fi hotspot.
6. The Arduino runs a local web server.
7. The web dashboard retrieves sensor and connection information from the Arduino through the "/data" endpoint.
8. The dashboard automatically refreshes the displayed information.
9. If Wi-Fi connectivity is interrupted, the Arduino periodically attempts to reconnect.
10. When the laptop reconnects to the same hotspot, the dashboard automatically resumes receiving data.

7. Dashboard Features

The web dashboard displays:

- Arduino Wi-Fi Status: Shows whether the Arduino is reachable and reports its Wi-Fi connection status.
- Dashboard Data Link: Shows whether the browser can retrieve live data from the Arduino.
- Motion Status: Displays Motion Detected or No Motion.
- LED Status: Displays ON or OFF.
- Arduino IP Address: Displays the current IP address reported by the Arduino.

The dashboard automatically requests updated information every 1.5 seconds.

8. Wi-Fi Reconnection

The system includes an automatic Wi-Fi reconnection mechanism.

When the hotspot connection is interrupted, the Arduino detects the disconnection and periodically attempts to reconnect.

After successful reconnection, the Arduino reports its current IP address and restarts the web server.

The laptop and Arduino must be connected to the same local Wi-Fi network to access the dashboard.

An internet connection is not required for local dashboard communication.

If the laptop loses its Wi-Fi connection, the dashboard displays a connection error. Once the laptop reconnects to the same hotspot, the dashboard automatically resumes data retrieval.

9. How to Run the Project

1. Connect the PIR sensor and LED according to the circuit connections.
2. Open "Smart_Motion_Monitoring.ino" in Arduino IDE.
3. Enter the Wi-Fi hotspot name and password in the code.
4. Select Arduino UNO R4 WiFi as the board.
5. Select the correct COM port.
6. Upload the program.
7. Open Serial Monitor at 9600 baud.
8. Note the Arduino IP address displayed in Serial Monitor.
9. Connect the laptop to the same Wi-Fi hotspot.
10. Open a web browser and enter the Arduino IP address.
11. Observe the live motion and LED status on the dashboard.

Security Note: Do not upload your actual Wi-Fi password to a public GitHub repository. Use a placeholder in the published code and enter your credentials locally.

10. Expected Output

- When no motion is detected, the LED remains OFF.
- When motion is detected, the LED turns ON.
- The dashboard displays the current motion and LED states.
- The dashboard displays Wi-Fi and data-link availability.
- The system attempts to restore Wi-Fi connectivity after an interruption.
- The dashboard resumes receiving live data after network connectivity is restored.

11. Project Conclusion

This project demonstrates a basic IoT communication system using the Arduino UNO R4 WiFi.

It combines sensor-based motion detection, automatic LED control, Wi-Fi connectivity, a local web server, and a browser-based monitoring dashboard.

The project provides practical experience in embedded systems, sensor interfacing, Wi-Fi communication, web-based monitoring, and network reconnection handling.

12. Author

B.Tech Electronics and Communication Engineering Student

Project: Embedded Systems and IoT Internship – Project 4
