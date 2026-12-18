# Eurobot 2025 robots: steerable-wheel main robot and ESP32 PAMIs

Robots built by our team for **Eurobot 2025** (team leader: Amen Allah Bayoudh): a main robot with stepper-steered wheel modules, controlled by an Arduino Mega and a Jetson Nano, and several small ESP32 robots (PAMIs, the small autonomous robots released near the end of a Eurobot match).

> **What came next.** After Eurobot 2025 we rebuilt the main robot into a bigger autonomous robot: four steerable wheel modules, ROS 2 with LiDAR SLAM (RPLIDAR A1M8) and navigation on the Jetson Nano, developed and tested in Gazebo. That project's code was lost. This repository holds the Eurobot version it grew from: the Mega firmware, the Jetson serial and encoder script, the PAMI firmware and the plank-detection training setup.

## Repository layout

| Path | What it is |
|---|---|
| `main-robot/firmware/scripted_route_v1` | Arduino Mega: steering + drive + encoder odometry, scripted route that turns the wheels to 90° and drives sideways. |
| `main-robot/firmware/scripted_route_v2` | Same hardware, route code refactored around a single helper `f(angle, pwm1, pwm2, dir, mode)`. |
| `main-robot/jetson/serial_bridge.py` | Jetson Nano: wheel encoders on Jetson GPIO, per-wheel speed PID, drive commands to the Mega over USB serial. |
| `pami/superstar` | PAMI that starts on an MQTT message and drives a scripted route by odometry, PID and two line sensors. |
| `pami/groupie_pid_tuning` | PAMI with live PID tuning over Bluetooth serial from a phone. |
| `pami/pami_mqtt_test` | PAMI distance/angle moves computed from wheel geometry, started by MQTT or a button. |
| `pami/start_signal_publisher` | Skeleton of the ESP32 that publishes the start signals. |
| `pami/odometry_test` | Bench test: millimetres → encoder ticks, balanced straight moves, in-place turns. |
| `vision/` | YOLOv8n training setup for detecting the wooden planks of the 2025 game, with two labelled samples. |

## Main robot

```mermaid
flowchart LR
    JET[Jetson Nano<br/>encoders on GPIO 17/27<br/>speed PID] -- "USB serial, 9600 baud<br/>angle, mode, pwm1, pwm2, dir" --> MEGA[Arduino Mega]
    MEGA -- STEP/DIR, M0–M2 = 1/32 --> ST[Stepper drivers<br/>wheel steering 0–90°]
    MEGA -- PWM + DIR --> DC[DC drive motors]
    ENC[Wheel encoders<br/>interrupts 19/20] --> MEGA
```

**Steering.** Each wheel module is steered by a stepper motor. In this Eurobot version the Mega drives two stepper channels with the same step pulses, so the modules steer together; the later ROS 2 robot moved to four modules. The firmware sets the drivers to 1/32 microstepping through the M0–M2 pins (functions for full, 1/2, 1/4, 1/8, 1/16 and 1/32 step are included), clamps the commanded angle to 0–90° and converts it to steps.

**Drive modes** (`mode` in the firmware and in the serial protocol):

| Mode | Wheels | Motion |
|---|---|---|
| 0 | 0° | Straight forward / backward |
| 1 | 90° | Sideways (crab) |
| 2 | 0° | Spin in place |
| 3 | 0° | Arc: one drive motor only, four variants (`direction` 10, 11, 20, 21) |

**Odometry.** Encoder ticks are counted on interrupts. While driving, each PWM is nudged by the tick difference between the two sides (`pwm1 += CR − CL`) so the robot keeps a straight line, and each leg of the route ends at a tick target.

**Jetson side.** `serial_bridge.py` builds commands of the form `angle,mode#pwm1!pwm2?direction\n`, measures wheel speed from encoder pulses (11 pulses/rev, 65 mm wheels) and runs a PID per wheel toward a target speed, stopping after 750 mm. It was a draft: two typos that stopped it from running are fixed in this copy (`import time`, and resetting `CR` instead of an unused `RL`). The Mega-side parser for this protocol is not among the surviving files; the two Mega sketches here run their routes on their own.

## PAMIs (ESP32)

- **Hardware:** ESP32, two 1:30 gear motors with encoders (350 ticks per revolution, 44 mm wheels), IR line sensors, an ultrasonic sensor.
- **Start:** each PAMI subscribes to its own MQTT topic and waits for the start message; `superstar` chooses its last turn from the message content.
- **Motion:** straight moves use `ticks = distance × 350 / (π × 44 mm)`. A PID corrects heading from the encoder difference plus a fixed term when a line sensor sees the edge of the line.
- **Tuning:** `groupie_pid_tuning` receives Kp, Ki and Kd over Bluetooth serial while the robot runs, so gains can be changed without reflashing.
- **Unfinished:** `superstar` has an obstacle check (stop under 30 cm), but the echo is never read with `pulseIn()`, so the check has no effect yet.

Wi-Fi credentials are placeholders (`YOUR_WIFI_SSID`, `YOUR_WIFI_PASSWORD`). The PAMIs use the public `broker.hivemq.com` broker, which is fine for testing but not for a match: use a local broker on your own access point.

## Vision: plank detection

<p align="center">
  <img src="docs/images/plank-label-000827.jpg" width="30%" alt="Labelled plank 1">
  <img src="docs/images/plank-label-001014.jpg" width="30%" alt="Labelled plank 2">
</p>

- 138 photos of the game's wooden planks taken on 26 March 2025, one class (`lou7a`, "plank" in Tunisian Arabic), YOLO-format labels.
- `train.py` fine-tunes YOLOv8n for 100 epochs; `live_detect.py` runs the model on a webcam with a 0.70 confidence threshold; `camera_test.py` checks the camera first.
- Two labelled samples are in `vision/dataset-samples`. The full dataset and the trained weights are not in this repository.
- Lesson learned: the validation folder was a copy of the training folder, so the training metrics from this run say nothing about real accuracy. A held-out split is needed.

## Build

- **Mega and ESP32 sketches:** Arduino IDE with the ESP32 board package; the PAMIs need **PubSubClient** (MQTT). `groupie_pid_tuning` uses the ESP32 `BluetoothSerial` library.
- **Jetson:** `pip install -r main-robot/jetson/requirements.txt`.
- **Vision:** `pip install -r vision/requirements.txt`, put the images in `vision/images/{train,val}` and the labels in `vision/labels/{train,val}`, then `python train.py` from `vision/`.

## Changes made for publication

Apart from the description line at the top of each sketch, the code is as it was, except: Wi-Fi credentials replaced by placeholders; a half-pasted MQTT block removed from `groupie_pid_tuning` (it referenced objects that sketch never defined, so it could not compile); local Windows paths in the vision scripts replaced by relative paths or a `MODEL_PATH` variable; the two typos in `serial_bridge.py` noted above.

## Author

Amen Allah Bayoudh, embedded systems and robotics engineering student (ISI Ariana, Tunisia), team leader.
