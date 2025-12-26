# Space Tornado - L298 Motor Driver Wiring Diagram

## System Overview

This document describes the wiring for the **DROK L298 Dual H-Bridge Motor Driver** with external 2-pole switches for direction and PWM enable.

```
┌─────────────────────────────────────────────────────────────────────────────────────────────┐
│                         SPACE TORNADO - L298 MOTOR CONTROL SYSTEM                           │
├─────────────────────────────────────────────────────────────────────────────────────────────┤
│                                                                                             │
│  ┌──────────────────┐                                                                       │
│  │   24V / 1000W    │                                                                       │
│  │     BATTERY      │                                                                       │
│  └────────┬─────────┘                                                                       │
│           │                                                                                 │
│     ┌─────┴─────┐          ┌──────────────┐          ┌──────────────┐                      │
│     │  24V BUS  │          │  2-POLE SW   │          │  2-POLE SW   │                      │
│     │           │          │  FWD/REV     │          │  PWM ENABLE  │                      │
│     └─────┬─────┘          └──────┬───────┘          └──────┬───────┘                      │
│           │                       │                         │                              │
│     ┌─────┴─────────────────────────────────────────────────┴─────┐                        │
│     │                    L298 MOTOR DRIVER                         │                        │
│     │    DROK DC Motor Driver (6.5V-27V, 7A, 160W)                │                        │
│     └─────────────────────────────┬───────────────────────────────┘                        │
│                                   │                                                         │
│                             ┌─────┴─────┐                                                   │
│                             │  24V/350W │                                                   │
│                             │   MOTOR   │                                                   │
│                             └───────────┘                                                   │
│                                                                                             │
│     ┌─────────────────┐     ┌─────────────────┐                                            │
│     │     ESP32       │────►│   Fire Output   │────► UI/Relay                              │
│     │   (PWM + I/O)   │◄────│   Fire Input    │◄──── External 5V Button                    │
│     └─────────────────┘     └─────────────────┘                                            │
│                                                                                             │
└─────────────────────────────────────────────────────────────────────────────────────────────┘
```

---

## Pin Assignments (ESP32)

| Function | GPIO | Direction | Notes |
|----------|------|-----------|-------|
| Motor PWM | 25 | OUTPUT | PWM signal to L298 ENA (via enable switch) |
| Fire Input | 35 | INPUT | External 5V button, drops LOW when pressed |
| Fire Output | 33 | OUTPUT | Relay to UI, mirrors fire input state |
| Speed Pot | 34 | INPUT (ADC) | Optional potentiometer for speed control |

---

## L298 Motor Driver Wiring

```
                        ┌─────────────────────────────────────────────────────────┐
                        │        DROK L298 DUAL H-BRIDGE MOTOR DRIVER             │
                        │     DC 6.5V-27V, 7A, 160W with Optocoupler              │
                        ├─────────────────────────────────────────────────────────┤
                        │                                                         │
    POWER INPUT         │   MOTOR OUTPUT        CONTROL INPUT                     │
  ┌───────────────┐     │  ┌────────────┐      ┌─────────────────────────────┐   │
  │ +VCC (24V) ───┼─────┼──│            │      │ IN1 ◄── 2-pole FWD/REV SW ──┼───┤
  │               │     │  │   OUT A    │──►───│ IN2 ◄── 2-pole FWD/REV SW ──┼───┤
  │ GND ──────────┼─────┼──│   (Motor)  │      │                             │   │
  │               │     │  │            │      │ IN3 ◄── 2-pole FWD/REV SW ──┼───┤
  └───────────────┘     │  │   OUT B    │──►───│ IN4 ◄── 2-pole FWD/REV SW ──┼───┤
                        │  │   (Motor)  │      │                             │   │
                        │  └────────────┘      │ ENA ◄── 2-pole PWM Enable ──┼───┤
                        │                      │ ENB ◄── 2-pole PWM Enable ──┼───┤
                        │                      │                             │   │
                        │                      │ +5V ──► Logic Power (opt)   │   │
                        │                      │ GND ──► ESP32 GND           │   │
                        │                      └─────────────────────────────┘   │
                        │                                                         │
                        └─────────────────────────────────────────────────────────┘
```

---

## 2-Pole Switch Wiring

### Forward/Reverse Switch (DPDT)

This switch controls motor direction by swapping IN1/IN2 and IN3/IN4 connections.

```
                 FORWARD/REVERSE 2-POLE SWITCH (DPDT)
                ┌─────────────────────────────────────┐
                │                                     │
   +5V ─────────┤ COM 1 ○────┬────○ NC1              │
                │            │                        │
   GND ─────────┤ COM 2 ○────┼────○ NC2              │
                │            │                        │
                │         (switch lever)              │
                │            │                        │
   L298 IN1 ◄───┤ NO1  ○────┴────○ NO2 ────► L298 IN2│
                │                                     │
   L298 IN3 ◄───┤ NO3  ○─────────○ NO4 ────► L298 IN4│
                │                                     │
                └─────────────────────────────────────┘

    FORWARD Position:
    - IN1 = HIGH, IN2 = LOW  → Motor spins one direction
    - IN3 = HIGH, IN4 = LOW

    REVERSE Position:
    - IN1 = LOW, IN2 = HIGH  → Motor spins opposite
    - IN3 = LOW, IN4 = HIGH
```

### PWM Enable Switch (DPDT)

This switch connects the ESP32 PWM signal to the L298 ENA/ENB pins.

```
                  PWM ENABLE 2-POLE SWITCH (DPDT)
                ┌─────────────────────────────────────┐
                │                                     │
   ESP32 GPIO25 ┤ COM 1 ○────┬────○ NC1 (disconnected)│
   (PWM out)    │            │                        │
   ESP32 GPIO25 ┤ COM 2 ○────┼────○ NC2 (disconnected)│
   (bridged)    │            │                        │
                │         (switch lever)              │
                │            │                        │
                │ NO1  ○────┴────○ NO2 ────► L298 ENA │
                │                                     │
                │ NO3  ○─────────○ NO4 ────► L298 ENB │
                │                                     │
                └─────────────────────────────────────┘

    ENABLED Position:
    - ESP32 PWM → L298 ENA and ENB
    - Motor speed controlled by PWM duty cycle

    DISABLED Position:
    - ENA/ENB disconnected (floating or pull-down)
    - Motor stops (no enable signal)
```

---

## Fire Trigger Relay System

The fire button is an external 5V button that drops to LOW when pressed.
The ESP32 reads this input and relays it to an output pin for UI/other systems.

```
    ┌──────────────────────────────────────────────────────────────────────────────┐
    │                           FIRE TRIGGER RELAY                                  │
    ├──────────────────────────────────────────────────────────────────────────────┤
    │                                                                              │
    │        EXTERNAL 5V BUTTON                                                    │
    │      ┌───────────────────┐                                                   │
    │      │                   │                                                   │
    │  5V ─┤   ┌───────┐       │                                                   │
    │      │   │ BUTTON│       │     ESP32                                         │
    │      │   │  N.O. │       │   ┌────────────────────┐                          │
    │      │   └───┬───┘       │   │                    │                          │
    │      │       │           │   │  GPIO35 (INPUT) ◄──┼──── Signal (5V/LOW)      │
    │ GND ─┤───────┴───────────┼───┤                    │                          │
    │      │                   │   │  GPIO33 (OUTPUT)───┼────► To UI/Relay         │
    │      └───────────────────┘   │                    │     (mirrors input)      │
    │                              │  GND ──────────────┼──── Common Ground        │
    │                              │                    │                          │
    │                              └────────────────────┘                          │
    │                                                                              │
    │  OPERATION:                                                                  │
    │  - Button released: GPIO35 = HIGH (5V via pull-up), GPIO33 = HIGH            │
    │  - Button pressed:  GPIO35 = LOW  (grounded), GPIO33 = LOW (fire active)    │
    │                                                                              │
    └──────────────────────────────────────────────────────────────────────────────┘
```

⚠️ **Note**: GPIO35 is input-only on ESP32 and can tolerate 5V input (it's a 5V-tolerant pin).

---

## Speed Potentiometer (Optional)

If a potentiometer is connected to GPIO34, it controls motor speed (0-100%).
If no potentiometer is detected, the system defaults to maximum speed.

```
    ┌──────────────────────────────────────────────────────────────────────────────┐
    │                        OPTIONAL SPEED POTENTIOMETER                          │
    ├──────────────────────────────────────────────────────────────────────────────┤
    │                                                                              │
    │      POTENTIOMETER (10K recommended)                                         │
    │     ┌─────────────────────────┐                                              │
    │     │                         │                                              │
    │     │    ┌───────────────┐    │      ESP32                                   │
    │     │    │      POT      │    │    ┌────────────────────┐                    │
    │  3.3V ───┤ 1             │    │    │                    │                    │
    │     │    │               │    │    │  GPIO34 (ADC) ◄────┼──── Wiper (pin 2)  │
    │  GND ────┤ 3       2 ────┼────┼────┤                    │                    │
    │     │    │     (wiper)   │    │    │  GND ──────────────┼──── Ground         │
    │     │    └───────────────┘    │    │                    │                    │
    │     │                         │    └────────────────────┘                    │
    │     └─────────────────────────┘                                              │
    │                                                                              │
    │  OPERATION:                                                                  │
    │  - Pot at minimum (CCW): ADC ≈ 0, Speed = 0%                                │
    │  - Pot at maximum (CW):  ADC ≈ 4095, Speed = 100%                           │
    │  - Pot disconnected: ADC < 100, System defaults to MAX speed                │
    │                                                                              │
    └──────────────────────────────────────────────────────────────────────────────┘
```

---

## Complete ESP32 Pin Summary

```
    ┌─────────────────────────────────────────────────────────────────────────────┐
    │                        ESP32 DEVKIT V1 PIN USAGE                            │
    ├─────────────────────────────────────────────────────────────────────────────┤
    │                                                                             │
    │                    ┌──────────────────────┐                                 │
    │                    │      ESP32 DevKit    │                                 │
    │                    │                      │                                 │
    │              VIN ──┤ VIN            GND ├── GND (Common)                   │
    │               3V3──┤ 3V3            D23 ├──                                │
    │                 ──┤ EN             D22 ├──                                 │
    │                 ──┤ VP (GPIO36)    TX0 ├──                                 │
    │                 ──┤ VN (GPIO39)    RX0 ├──                                 │
    │                 ──┤ D34 ◄──────────D21 ├── Speed Pot (ADC input)           │
    │  Fire Input ──────┤ D35 ◄──────────D19 ├──                                 │
    │                 ──┤ D32            D18 ├──                                 │
    │  Fire Output ─────┤ D33 ──────────►D5  ├──                                 │
    │  Motor PWM ───────┤ D25 ──────────►TX2 ├──                                 │
    │                 ──┤ D26            RX2 ├──                                 │
    │                 ──┤ D27            D4  ├──                                 │
    │                 ──┤ D14            D2  ├──                                 │
    │                 ──┤ D12            D15 ├──                                 │
    │                 ──┤ D13            GND ├── GND                             │
    │                    │                      │                                 │
    │                    └──────────────────────┘                                 │
    │                                                                             │
    │  ACTIVE PINS:                                                               │
    │  ├── GPIO25: Motor PWM output → 2-pole switch → L298 ENA/ENB               │
    │  ├── GPIO33: Fire trigger OUTPUT (mirrors input)                           │
    │  ├── GPIO34: Speed potentiometer INPUT (ADC, optional)                     │
    │  └── GPIO35: Fire trigger INPUT (external 5V button)                       │
    │                                                                             │
    └─────────────────────────────────────────────────────────────────────────────┘
```

---

## Bill of Materials

| Component | Quantity | Notes |
|-----------|----------|-------|
| ESP32 DevKit V1 | 1 | Main controller |
| DROK L298 Motor Driver | 1 | DC 6.5V-27V, 7A, 160W with optocoupler |
| DPDT 2-Pole Switch (FWD/REV) | 1 | For direction control |
| DPDT 2-Pole Switch (PWM Enable) | 1 | For PWM enable control |
| 24V/350W Brushed Motor | 1 | With gearbox and 10" wheel |
| 10K Potentiometer | 1 | Optional - for speed control |
| 5V Momentary Button | 1 | External fire trigger |
| 24V Battery | 1 | 1000W capacity |
| 24V→12V Step-Down | 1 | For 12V accessories |
| 12V→5V Step-Down | 1 | For ESP32 power |

---

## Safety Notes

1. **Emergency Stop**: Flip the PWM Enable switch to OFF to immediately stop the motor
2. **No Speed Control**: If pot is disconnected, motor runs at MAX speed when enabled
3. **Fire Button**: 5V tolerant on GPIO35 (input-only pin)
4. **Ground**: Ensure common ground between ESP32, L298, and power supplies

---

*Last Updated: December 26, 2025*
