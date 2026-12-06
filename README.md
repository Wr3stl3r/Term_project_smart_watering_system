# Smart Watering System

CS2810 Microcontroller Term Project

Team Members: Kyle Taylor, Erich Mundt, Sandro Martinez

An Arduino Microcontroller reads from a moisture sensor and will automatically run a small water pump when soil in a potted plant gets too dry. Built so our house plants stop dying when we forget to water them.

------- How It Works ----------

- The sensor is read once per second. Each reading is the average of 10 samples, converted to a moisture percentage (0 = dry, 100 = wet).
- When moisture is 30% or below, the pump turns on.
- The pump turns off when moisture reaches 45% or above, or after 10 seconds, whichever comes first. The 10-second limit is a safety backup in case the sensor misreads and we start drowning the plant.
- After watering, the system waits 10 minutes before it can water again. This gives the water time to soak in so the sensor doesn't read a pooled-water value.
- The microcontroller will try to water upon being started the first time if the soil is not moist according to the moisture sensor
 Files

| ________File_____________ | ________________Purpose_______________ |
|---------------------------|----------------------------------------|
| smart_watering_system.ino | Main program (the full watering system) |
| moisture_sensor_calibration.ino | Test sketch for finding your sensor's dry and wet values |
| pump_test.ino | Test sketch for checking the pump and relay work |

 -----------Hardware------------------------

- Arduino Microcontroller
- Capacitive moisture sensor 
- Relay module (we used a 4-channel module, 5V coil)
- DIANN Mini Submersible Water Pump, 12V DC, 4.8W (draws about 0.3 A)
- Tub of water and tubing (8x10 mm) to carry water to the plant
- Pot with soil and plant
- Breadboard and jumper wires
- 12V power source for the pump: (e.g. Milwaukee M12 battery / wall adapter)
- USB cable for the Nano

-------- Wiring ------------

| From | To |
|------|----|
| Moisture Sensor VCC | 5V Breadboard  |
| Sensor GND | GND on Breadboard |
| Sensor analog out | A0 pin on the Arduino |
| Relay VCC | 5V on breadboard |
| Relay GND | GND on breadboard |
| Relay IN1 | D7 pin on Arduino |
| 12V supply (+) | Relay COM |
| Relay NO | Pump (+) |
| Pump (-) | 12V supply (-) |
| Arduino 5v pin | 5v on Breadboard |
| GND pin on Arduino | GND on Breadboard |

> The pump runs on its own 12V supply and is switched by the relay. Never power the pump from the Nano's pins. <

----------------Setup and Running-----------------------------

1. Install the [Arduino IDE](https://www.arduino.cc/en/software).
2. Wire everything as shown above.
3. Connect the Nano to your computer with USB.
4. In the Arduino IDE, select Tools > Board > Arduino Nano, then pick the correct Processor (e.g ATmega328P / ATmega328P or (Old Bootloader)) and Port.
5. Test the pump (optional but recommended): open the pump test sketch, upload it, and confirm the pump turns on.
6. Calibrate the sensor: open the calibration sketch and upload it. Open the Serial Monitor at 9600 baud. Note the reading with the sensor in dry air or dry soil (this is Dry) and with it in a glass of water or fully wet soil (this is Wet).
7. Open the main sketch and update these values near the top of the file:
   - Dry and Wet with your calibration readings (ours were 550 and 203)
   - PumpON and PumpOFF to match your relay. Some relay modules are active high and others are active low. If the pump         runs when it should be off, swap the two values.
8. Upload the main sketch to the Nano.
9. Open the Serial Monitor at 9600 baud to watch the moisture percentage and pump status print once per second.
10. Place the sensor in the plant's soil, put the pump's tubing over the plant, and put the pump in the water tub. Make sure the tub has water in it.

------------ Settings You Can Change -------------------

These are constants at the top of the main sketch:

| Setting | Default | Meaning |
|---------|---------|---------|
| START | 30 | Start watering at or below this moisture % |
| STOP | 45 | Stop watering at or above this moisture % |
| PumpRuntime | 10000 | Maximum pump run time in milliseconds |
| WaitTime | 600000 | Wait time between waterings in milliseconds |
| ReadInterval | 1000 | How often the sensor is checked in milliseconds |

--------------- Troubleshooting ------------------------

- Pump runs when it should be off, or never runs: your relay is likely the opposite type. Swap PumpON and PumpOFF.
- Moisture percentage looks wrong: redo the calibration and update Dry and Wet.
- Pump does nothing: make sure the pump's 12V supply is connected and the tub has water.

------------ Credits ------------------

Based on the "Soil Knows Best" smart irrigation project from Arduino Project Hub:
https://projecthub.arduino.cc/danieldsouza21/soil-knows-best-build-a-smart-irrigation-system-with-arduino-uno-45ee6f 
