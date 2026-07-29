# Build it yourself — the biosensor signal chain (ep. 1)

The video ends on one idea: **physical in → transducer → voltage → ADC → computer number.**
That whole right-hand half is real electronics you can build and run in your browser in 3 minutes.
This folder is that circuit. (The *bio* half — antibody/enzyme/DNA recognition — isn't a circuit,
so it lives in a separate "virtual lab"; every biosensor still ends in the chain below.)

We use a **temperature transducer (NTC thermistor)** as the concrete example — it's the same
"physical → voltage" story as the thermocouple beat in the video, and it actually simulates.

## What maps to what (video → circuit)

| Video beat | Real part here |
|---|---|
| the physical variable | the temperature (slider on the sensor) |
| **transducer** | NTC thermistor module (temp → voltage) |
| voltage | the analog voltage on the sensor's `OUT` pin |
| **ADC** | `analogRead(A0)` on the Arduino → 0–1023 |
| computer gets a number | `Serial.println(celsius)` → Serial Monitor |

## Bill of materials

| # | Part | Note |
|---|---|---|
| 1 | Arduino Uno | any Uno / clone; Wokwi & Tinkercad both have it |
| 1 | NTC thermistor module (10 kΩ, β≈3950) | on Wokwi it's a ready module; on Tinkercad use a **TMP36** instead (see below) |
| — | 3 jumper wires | VCC, GND, signal |

## Wiring

| Sensor pin | Arduino pin |
|---|---|
| `VCC` | `5V` |
| `GND` | `GND` |
| `OUT` | `A0` |

## Run it in Wokwi (free, no install)

1. Go to **https://wokwi.com/projects/new/arduino-uno**.
2. Open the `diagram.json` tab → replace its contents with this folder's [`diagram.json`](diagram.json).
3. Open `sketch.ino` → replace with this folder's [`sketch.ino`](sketch.ino).
4. Press **▶ (play)**. Open the **Serial Monitor** (or the **Serial Plotter** for a live graph).
5. Click the thermistor and drag its **temperature** slider — watch the number track it.

> Tip: "Save" gives you a shareable `wokwi.com/projects/<id>` link. Put that link on-screen in the
> build segment and in the video description so viewers rebuild exactly what you demoed.

## Or in Tinkercad (most beginner-friendly)

Tinkercad has no NTC module, but it has a **TMP36** temperature sensor that tells the same story:

1. New Circuit → drop an **Arduino Uno** + **TMP36**.
2. TMP36 **left pin → 5V**, **middle → A0**, **right → GND**.
3. Code (Text): `int adc = analogRead(A0); float v = adc * 5.0/1024; float tempC = (v - 0.5) * 100;`
   then `Serial.println(tempC);`
4. **Start Simulation**, open Serial Monitor, drag the TMP36 temperature slider.
5. **Share → embed** to get an iframe / link for the companion page.

## Next steps (raise the value)

- **Signal conditioning beat:** add an op-amp non-inverting amp between transducer and ADC → shows
  why real sensors need gain. (Falstad CircuitJS is best for the analog physics.)
- **Real hardware:** the same BOM builds on a breadboard for ~\$5; film the build as the "Build" act.
- **Bio layer:** a custom web sim (drop analyte → binding → current curve) for the recognition half.
