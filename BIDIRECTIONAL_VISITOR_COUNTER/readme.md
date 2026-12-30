# Bidirectional Visitor Counter with Automatic Room Light & Fan Control and Bluetooth Status (LPC2129)

An energy-saving embedded systems mini project built on the **NXP LPC2129 (ARM7TDMI-S)** 32-bit microcontroller. It uses two IR sensors to track room occupancy, automatically switches the room light and fan ON/OFF to prevent electricity wastage, triggers a capacity alert at 5 persons, and supports wireless monitoring and manual control via an **HC-05 Bluetooth** module.

**Author:** Suriya E  
**IDE / Toolchain:** Keil uVision (Embedded C)  
**Target MCU:** NXP LPC2129 (ARM7, 15 MHz PCLK)

---

## Features

- **Bidirectional Counting:** Dual IR sensors placed outside and inside the door detect **IN** and **OUT** movement and update the count on a **16×2 LCD**.
- **Automatic Appliance Control:** Switches the room light (LED) and fan (DC motor via L293D driver) **ON** when occupancy $\ge 1$, and **OFF** when occupancy reaches $0$.
- **Maximum Capacity Alert:** Enforces a limit of **5 persons**. When reached, the LCD displays `"Room Full"`, a notification is sent over Bluetooth, and an active-low buzzer sounds for 3 seconds.
- **Wireless Bluetooth Control (UART0):** Query occupancy and manually override the fan or light from a smartphone Bluetooth terminal app at **9600 bps**.
- **Interrupt-Driven Reset:** A push-button connected to **EINT0** (`P0.16`) immediately resets the count to `0` and turns off all loads.

---

## Hardware Pin Configuration (LPC2129 Port 0)

| Component | LPC2129 Pin(s) | Peripheral / Mode | Function |
| :--- | :--- | :--- | :--- |
| **HC-05 Bluetooth** | `P0.0` (TXD0), `P0.1` (RXD0) | UART0 (9600 bps, VIC Slot 1) | Wireless status & manual commands |
| **LCD Display (16×2)** | `P0.2–P0.5` (D4–D7), `P0.6` (RS), `P0.7` (E) | GPIO Output (4-bit mode) | Displays title, count & `"Room Full"` alert |
| **IR Sensor 1 (IN)** | `P0.14` | GPIO Input (active-low) | Detects person entering (outside door) |
| **IR Sensor 2 (OUT)** | `P0.15` | GPIO Input (active-low) | Detects person exiting (inside door) |
| **Reset Switch** | `P0.16` | EINT0 (falling-edge, VIC Slot 0) | Resets count to `0` and turns off loads |
| **DC Motor (Fan)** | `P0.18` (via L293D driver) | GPIO Output | Controls room fan ON/OFF |
| **Room Light (LEDs)** | `P0.19` | GPIO Output | Represents room light ON/OFF |
| **Buzzer** | `P0.20` | GPIO Output (active-low) | Sounds for 3 seconds when room is full |

---

## Bluetooth Commands (UART0 @ 9600 bps)

Send commands terminated with CR/LF (`\r` or `\n`) using any Bluetooth Serial Terminal app on your phone:

| Command | Action | Response |
| :--- | :--- | :--- |
| `COUNT` | Reads current room occupancy | `<digit>\r\n` (e.g., `3`) |
| `FAN ON` | Turns DC motor fan ON (`P0.18` HIGH) | `FAN ON\r\n` |
| `FAN OFF` | Turns DC motor fan OFF (`P0.18` LOW) | `FAN OFF\r\n` |
| `LIGHT ON` | Turns room light ON (`P0.19` HIGH) | `LIGHT ON\r\n` |
| `LIGHT OFF` | Turns room light OFF (`P0.19` LOW) | `LIGHT OFF\r\n` |

---

## Project Structure

```text
BIDIRECTIONAL_VISITOR_COUNTER/
├── mini_int.uvproj    # Keil uVision project file
├── Startup.s          # ARM7 startup & PLL/MAM initialization
├── header.h           # Timer 0 delay, 4-bit LCD & UART0 driver functions
├── pc.c               # Main application logic & VIC Interrupt Service Routines
└── mini_int.hex       # Compiled firmware ready to flash
```

---

## How to Build & Run

1. Open `Mini_project_int/mini_int.uvproj` in **Keil uVision**.
2. Verify the target device is set to **NXP LPC2129**.
3. Build the project (`F7`) to generate `mini_int.hex` (approx. 3.2 KB ROM, 1.3 KB RAM).
4. Flash `mini_int.hex` onto the LPC2129 board using **Flash Magic**.
5. Power on the hardware:
   - The LCD will display `"SMART HOUSE"` for 2 seconds, followed by `"People Count: 0"`.
   - Pair your smartphone with the **HC-05** module (default PIN: `1234` or `0000`) and open a Serial Bluetooth Terminal at **9600 baud**.

---

## Future Scope

- Replace HC-05 Bluetooth with **ESP8266 / ESP32 Wi-Fi** for cloud dashboards and remote IoT monitoring.
- Add an **LDR** (ambient light sensor) and **LM35/DHT11** (temperature sensor) for smarter, adaptive energy management.