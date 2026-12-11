# Industrial Cold Room Door Monitoring

## About the Project

This project is about monitoring the temperature, humidity, and door status of an industrial cold room using ESP32.

In factories and warehouses, cold rooms are used to store products that need low temperatures. If the door stays open for too long, the temperature can increase and more energy is needed to keep the room cold.

Our system helps detect these problems and gives a warning when something is wrong.

We created and tested our project using the Wokwi simulator.

## Industrial Problem

One problem in industrial cold storage is that workers may forget to close the door.

When the door stays open, warm air enters the room. This can increase energy consumption and affect the quality of stored products.

Our goal is to create a simple monitoring system that can detect an open door and high temperature.

## Components

We used the following components:

- ESP32 - controls the system
- DHT22 - measures temperature and humidity
- Slide Switch - simulates opening and closing the door
- Red LED - shows a warning
- Buzzer - makes a sound when there is a problem
- 220 Ohm Resistor - protects the LED

## How It Works

The ESP32 reads data from the DHT22 sensor and checks the door status using a switch.

The system has three alarm conditions:

1. If the door stays open for 30 seconds or more, the alarm turns on.
2. If the temperature is higher than 8°C, the alarm turns on.
3. If the temperature sensor returns invalid data, the system shows an error and activates the alarm.

When there is an alarm, the red LED turns on and the buzzer makes a sound.

The temperature, humidity, door status and alarm status are displayed in the Serial Monitor.

## Pin Connections

| Component | ESP32 Pin |
|---|---|
| DHT22 | GPIO 15 |
| Slide Switch | GPIO 18 |
| LED | GPIO 23 |
| Buzzer | GPIO 19 |

## Testing

We tested the system in Wokwi using different temperatures and door conditions.

| Temperature | Door Status | Result |
|---|---|---|
| 4°C | Closed | Normal |
| 10°C | Closed | High temperature warning |
| 4°C | Open for 32 seconds | Door open warning |
| 10°C | Open for 52 seconds | Both warnings |

The tests showed that the system can detect an open door and high temperature.

## Tools

- Wokwi
- ESP32
- Arduino C++
- GitHub

## Wokwi Simulation

We created and tested our project using Wokwi.

You can view the circuit and run the simulation here:

[Open our Wokwi Project](https://wokwi.com/projects/483090161871915009)

## Future Plans

In the next labs, we plan to improve our system by adding MQTT, Modbus, Node-RED, dashboard and cloud connectivity.

This will allow us to monitor the cold room remotely instead of only using the Serial Monitor.

## Conclusion

In this lab, we created a basic monitoring system for an industrial cold room.

The system measures temperature and humidity, detects when the door is open and activates an alarm when needed.

This is the first part of our IIoT project, which we will continue developing during the course.

## AI Use Statement

We used ChatGPT to get help with Wokwi simulation, debug errors and improve the structure of our project documentation.
