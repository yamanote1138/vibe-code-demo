# CLAUDE.md

This file provides guidance to Claude Code (claude.ai/code) when working with code in this repository.

## Project Overview

This is a multi-part live demo for teaching 8th graders:
1. **Arduino** — Write sketches interactively based on student ideas, compile and upload via `arduino-cli`
2. **Web app** (`webapp/`) — Build a Nuxt 3 + Tailwind CSS app live based on student ideas
3. **WiFi Arduino** (`wifi-demo/`) — *Optional, time permitting* — ESP8266 WiFi projects with the Wemos D1 Mini

## Hardware

### SparkFun RedBoard (primary)
- **FQBN:** `arduino:avr:uno`
- **Port:** `/dev/cu.usbserial-DN018L0C`
- Built-in LED on pin 13 (`LED_BUILTIN`)
- Digital pins 2-13, analog pins A0-A5

### Wemos D1 Mini (optional WiFi board)
- **FQBN:** `esp8266:esp8266:d1_mini`
- **Port:** `/dev/cu.usbserial-2214320`
- Built-in LED on GPIO2 (`LED_BUILTIN`, **active LOW** — `LOW` = on, `HIGH` = off)
- Has WiFi (ESP8266) — use `ESP8266WiFi.h` and `ESP8266WebServer.h`
- Digital pins: D0-D8. Analog: A0 (single pin)
- WiFi availability depends on school network — may not be usable

### Available Components
LEDs, resistors, push-buttons, breadboard, jumper wires

## Arduino Commands

Sketches must live in a directory matching the `.ino` filename (Arduino convention).

```bash
# RedBoard — compile and upload
arduino-cli compile --fqbn arduino:avr:uno <sketch-dir> && arduino-cli upload -p /dev/cu.usbserial-DN018L0C --fqbn arduino:avr:uno <sketch-dir>

# Wemos D1 Mini — compile and upload
arduino-cli compile --fqbn esp8266:esp8266:d1_mini <sketch-dir> && arduino-cli upload -p /dev/cu.usbserial-2214320 --fqbn esp8266:esp8266:d1_mini <sketch-dir>

# Serial monitor (either board — use the correct port)
arduino-cli monitor -p <port> --config baudrate=9600
```

## Arduino Sketch Conventions

- Each sketch goes in its own directory: `mysketch/mysketch.ino`
- Use `INPUT_PULLUP` for push-buttons (wire between pin and GND, no external resistor needed)

## Installed Libraries

Servo, Keyboard, ArduinoJson, Ethernet, WebSockets — but for this demo we mostly use built-in Arduino functions.

---

## Web App (webapp/)

Nuxt 3 app with Tailwind CSS. All web app work happens inside `webapp/`.

### Commands

```bash
# Start dev server (hot-reloads on save)
cd webapp && npm run dev

# Build for production
cd webapp && npm run build
```

### Structure

- `webapp/app.vue` — Root component, renders `<NuxtPage />`
- `webapp/pages/` — File-based routing (e.g., `pages/index.vue` → `/`, `pages/about.vue` → `/about`)
- `webapp/components/` — Auto-imported Vue components
- `webapp/public/` — Static assets served at root
- `webapp/server/` — API routes (create `server/api/` for backend endpoints)

### Conventions

- Tailwind classes go directly in templates — no separate CSS files needed
- Components in `components/` are auto-imported by Nuxt (no import statements needed)
- Pages in `pages/` automatically become routes

---

## WiFi Arduino (wifi-demo/)

Optional third section using the Wemos D1 Mini. Only attempt if school WiFi is accessible.

The Wemos can run a tiny web server, so the kids could e.g. control an LED from their phones. Sketch lives in `wifi-demo/wifi-demo.ino`.

WiFi credentials will need to be set at demo time — hardcode them in the sketch (this is a throwaway demo, not production code).

---

## Demo Notes

- This is a live session with students — keep code comments brief and beginner-friendly
- Prefer simple, readable code over clever optimizations
- **Arduino:** compile AND upload immediately so students see results in real time
- **Web app:** the dev server hot-reloads, so changes appear in the browser instantly
- If something fails, fix it quickly — don't over-explain errors
