# Autonomous Multi-Sensor Environmental Survey Rover
**Project category:** Robotics, Embedded Systems, Environmental Science\
**Platform:** Arduino Uno\
**Project tagline:** Explore. Measure. Understand.

------------------------------------------------------------------------

## 1. Project overview

Autonomous Multi-Sensor Environmental Survey Rover is an Arduino-based mobile rover designed to explore a small
test environment, detect and avoid obstacles, recognize colour-coded
checkpoints, collect basic environmental readings, and communicate
information to an operator.

The project combines four capabilities:

1.  **Mobile navigation:** two DC motors controlled by an L298N motor
    driver.
2.  **Environmental sensing:** temperature, humidity, and
    threshold-based light detection.
3.  **Colour recognition:** a TCS3200 sensor reads the colour of a
    surface or marker.
4.  **Communication and feedback:** an HC-05 Bluetooth module connects
    the rover to a phone, while an I2C LCD displays information locally.

The intended science-fair application is a **mobile environmental survey
rover**. A miniature test area can be divided into marked zones.
The rover travels through the area, recognizes a checkpoint, stops to
take readings, and displays or transmits a zone report.

The rover is a prototype for demonstrating mobile sensing and
inspection. It is not a certified agricultural, industrial, rescue, or
environmental measurement instrument.

## 2. Problem and motivation

Environmental conditions can vary from one part of an area to another.
In a greenhouse, classroom, storage room, or other controlled
environment, a person may need to visit several locations to compare
temperature, humidity, and light conditions.

The rover demonstrates one way to automate part of that inspection
process. Instead of carrying a stationary sensor from place to place, a
mobile platform can travel between selected checkpoints and report
measurements.

The science-fair experiment focuses on three questions:

-   Can a small rover navigate a simple test environment while detecting
    obstacles?
-   Can it recognize marked checkpoints and collect environmental
    readings at those locations?
-   Can it communicate the readings clearly enough for an operator to
    compare the zones?

## 3. Project objectives

-   Build a mobile rover using an Arduino Uno and two DC motors.
-   Control forward, reverse, turning, pivoting, and speed.
-   Detect obstacles using an ultrasonic distance sensor.
-   Use a servo to scan the area in front of the rover.
-   Measure air temperature and relative humidity with a DHT11.
-   Detect whether light is above or below a manually adjusted threshold
    using the LDR module's digital output.
-   Read surface colours using the TCS3200 colour sensor.
-   Support Bluetooth remote control and sensor telemetry.
-   Display useful readings on an I2C LCD.
-   Demonstrate a repeatable multi-zone environmental survey.

## 4. Hardware and components

  ------------------------------------------------------------------------
  Component                                 Quantity Role
  --------------------- ---------------------------- ---------------------
  Arduino Uno                                      1 Main controller

  L298N motor driver                               1 Controls the two DC
                                                     motors

  DC geared motors and                             2 Rover movement
  wheels                                             

  Ultrasonic distance                              1 Measures distance to
  sensor                                             objects ahead

  Servo motor                                      1 Rotates the
                                                     ultrasonic sensor for
                                                     scanning

  DHT11 module                                     1 Measures air
                                                     temperature and
                                                     relative humidity

  TCS3200 colour sensor                            1 Reads colour-filter
                                                     output from a surface

  LDR light-sensor                                 1 Digital bright/dark
  module                                             threshold detection

  HC-05 Bluetooth                                  1 Wireless serial
  module                                             communication

  I2C LCD                                          1 Local display of
                                                     readings and status

  Battery pack                                     1 Motor power source

  USB power bank and                               1 Arduino power during
  cable                                              the described setup

  Breadboard and jumper                    As needed Connections and power
  wires                                              distribution

  1 kΩ resistors                    3, or equivalent HC-05 RX voltage
                                                     divider

  Chassis and mounting                     As needed Holds the rover
  hardware                                           components
  ------------------------------------------------------------------------

**Important identification note:** The colour sensor is identified as a
TCS3200. The separate light sensor is an LDR module with a digital
output (DO). They perform different jobs: the TCS3200 identifies colour;
the LDR module detects whether light crosses its adjustable threshold.

## 5. System architecture

The Arduino Uno is the central controller. It reads sensor signals,
decides how the rover should respond, controls the motor driver and
servo, and exchanges information over Bluetooth.

``` text
                 +----------------------+
                 |      Arduino Uno     |
                 |   Main controller   |
                 +----------+-----------+
                            |
       +--------------------+--------------------+
       |                    |                    |
       v                    v                    v
+--------------+    +--------------+     +---------------+
| Navigation   |    | Environment  |     | Identification |
|              |    |              |     |               |
| Ultrasonic   |    | DHT11        |     | TCS3200       |
| Sensor       |    | LDR module   |     | Colour sensor |
| Servo        |    |              |     |               |
+--------------+    +--------------+     +---------------+
       |                    |                    |
       +--------------------+--------------------+
                            |
                 +----------+-----------+
                 |                      |
                 v                      v
          +-------------+        +-------------+
          | L298N       |        | Feedback    |
          | Motor driver|        |             |
          |             |        | HC-05       |
          | Left motor  |        | I2C LCD     |
          | Right motor |        |             |
          +-------------+        +-------------+
```

## 6. Circuit connections and pin map

The following is the intended pin assignment supplied for this rover.
Keep the pin assignment consistent with the firmware.

### 6.1 Arduino pin map

  Arduino pin   Connected component         Function
  ------------- --------------------------- -------------------------------------------
  D0            Unused                      Keep free for USB serial upload/debugging
  D1            Unused                      Keep free for USB serial upload/debugging
  D2            Ultrasonic TRIG             Trigger distance measurement
  D3            Ultrasonic ECHO             Receive echo pulse
  D4            DHT11 DATA                  Temperature and humidity data
  D5            L298N ENA                   Left motor speed PWM
  D6            L298N ENB                   Right motor speed PWM
  D7            L298N IN1                   Motor direction control
  D8            L298N IN2                   Motor direction control
  D9            Servo signal                Servo position control
  D10           L298N IN3                   Motor direction control
  D11           L298N IN4                   Motor direction control
  D12           HC-05 TXD                   Arduino software-serial receive
  D13           HC-05 RXD through divider   Arduino software-serial transmit
  A0            TCS3200 S2                  Colour filter selection
  A1            TCS3200 S3                  Colour filter selection
  A2            TCS3200 OUT                 Colour sensor frequency output
  A3            LDR module DO               Digital light-threshold state
  A4            LCD SDA                     I2C data
  A5            LCD SCL                     I2C clock

D0 and D1 are left unused to avoid conflicts with the Uno's USB serial
connection. On the Uno, A0--A3 can also be used as digital pins; here
A0--A2 are used as digital control/input pins for the TCS3200, and A3
reads the LDR's digital output.

### 6.2 Ultrasonic sensor

  Ultrasonic pin   Connection
  ---------------- -----------------
  VCC              5V rail
  GND              Common GND rail
  TRIG             Arduino D2
  ECHO             Arduino D3

The ultrasonic sensor sends a short sound pulse and measures the time
taken for its echo to return. The controller uses that time to estimate
the distance to an object in front of the rover.

### 6.3 Servo motor

  Servo wire                 Connection
  -------------------------- ------------------------------
  Brown or black             GND
  Red                        Suitable regulated 5V supply
  Orange, yellow, or white   Arduino D9

The servo physically turns the ultrasonic sensor left and right. This
allows the rover to compare distances in different directions.

**Power note:** A servo can draw more current than an Arduino I/O pin or
board regulator should supply. Use a suitable regulated 5V supply for
the servo when needed, and connect that supply's ground to Arduino GND.
Do not connect the servo's power wire to D9; D9 is only the signal.

### 6.4 DHT11 temperature and humidity sensor

For a three-pin DHT11 module:

  Module pin   Connection
  ------------ -----------------
  \+ / VCC     5V rail
  \- / GND     Common GND rail
  S / DATA     Arduino D4

If using a bare four-pin DHT11 sensor rather than a three-pin module,
check its pinout and required pull-up resistor. Do not assume the bare
sensor has the same three-pin arrangement.

The DHT11 reports air temperature and relative humidity. It does not
measure soil moisture.

### 6.5 LDR light-sensor module

  LDR module pin   Connection
  ---------------- -----------------
  VCC              5V rail
  GND              Common GND rail
  DO               Arduino A3

The module's blue potentiometer adjusts the light threshold. The digital
output indicates which side of that threshold the current light level is
on.

The exact HIGH/LOW meaning can vary by module and comparator
arrangement. Test the module in bright and dark conditions and record
the actual polarity before assigning labels such as `LIGHT OK` and
`LIGHT LOW`.

The DO pin does **not** provide a continuous light-intensity
measurement.

**Optional analogue measurement:** If a separate bare LDR and a 10 kΩ
resistor are available, a voltage divider can be connected to an
analogue input. One common arrangement is 5V → LDR → analogue input → 10
kΩ resistor → GND. This produces an analogue reading that varies with
light, but the relationship must be calibrated and depends on the LDR
and circuit arrangement. This optional circuit is different from simply
connecting the module's DO pin.

### 6.6 TCS3200 colour sensor

  -----------------------------------------------------------------------
  TCS3200 pin                         Connection
  ----------------------------------- -----------------------------------
  VCC                                 5V rail

  GND                                 Common GND rail

  OE                                  GND rail

  S0                                  5V rail

  S1                                  GND rail

  S2                                  Arduino A0

  S3                                  Arduino A1

  OUT                                 Arduino A2

  LED, if present                     Follow the module's specification;
                                      commonly 5V for onboard
                                      illumination
  -----------------------------------------------------------------------

With S0 HIGH and S1 LOW, the output-frequency scaling is set to 20%. OE
is active LOW, so connecting it to GND enables the output.

The S2/S3 combinations select the photodiode filter:

  S2     S3     Filter
  ------ ------ -------------------
  LOW    LOW    Red
  LOW    HIGH   Blue
  HIGH   LOW    Clear / no filter
  HIGH   HIGH   Green

The sensor produces a frequency output. Firmware measures that output
for each filter and uses calibrated readings to distinguish colours. The
readings depend on lighting, distance, surface finish, and sensor
alignment. Calibrate using the same working distance and lighting
expected during the demonstration.

### 6.7 HC-05 Bluetooth module

  HC-05 pin   Connection
  ----------- ---------------------------------------------
  VCC         5V rail, if supported by the breakout board
  GND         Common GND rail
  TXD         Arduino D12
  RXD         Arduino D13 through a voltage divider
  EN / KEY    Leave unconnected for normal data mode
  STATE       Leave unconnected unless needed

The HC-05 TXD signal connects directly to Arduino D12. The HC-05 RXD
input should not receive a 5V Arduino signal directly. Use a voltage
divider.

Example divider using a 1 kΩ series resistor and a 2 kΩ resistor to
ground:

``` text
Arduino D13 ----[1 kΩ]----+---- HC-05 RXD
                          |
                        [2 kΩ]
                          |
                         GND
```

The junction voltage is approximately one-third lower than the Arduino's
5V output, giving about 3.3V at the HC-05 RXD input. Confirm the
breakout board's specifications before wiring.

### 6.8 I2C LCD

  LCD pin   Connection
  --------- -----------------
  GND       Common GND rail
  VCC       5V rail
  SDA       Arduino A4
  SCL       Arduino A5

The LCD's I2C address must be discovered or confirmed. Common addresses
include `0x27` and `0x3F`, but the actual address depends on the
backpack. Run an I2C scanner to find the address rather than assuming
one.

## 7. Power distribution and electrical precautions

The described arrangement uses a 4 × AA battery pack for the motor
driver's motor supply and a USB power bank for the Arduino. The exact
power wiring must be checked against the specific L298N module revision
and the ratings of the motors, servo, and supplies.

### 7.1 Motor supply

-   Battery positive connects to the L298N motor-supply input, commonly
    marked `12V` or `Vs`.
-   Battery negative connects to L298N GND.
-   The battery voltage is the motor supply voltage; the `12V` label is
    a terminal name and does not mean the board must always be supplied
    with 12V.
-   Four alkaline AA cells are nominally about 6V when fresh, but their
    voltage changes during use. Confirm that the motors and L298N module
    can operate appropriately at the available voltage.

### 7.2 L298N 5V logic supply

The 5V-EN jumper controls the onboard 5V regulator on many L298N
modules. Its correct position depends on the board design and
motor-supply voltage.

For the intended external-5V logic arrangement, the 5V-EN jumper is
removed and a regulated 5V source is connected to the module's 5V logic
input. The exact module documentation must confirm that the 5V terminal
is an input when the jumper is removed.

Do not connect two 5V outputs together. In particular, do not connect
the Arduino 5V output to an L298N 5V terminal that is currently
configured as a regulator output. Verify the board's jumper and
regulator arrangement before powering it.

### 7.3 Common ground

The Arduino, L298N, sensor modules, Bluetooth module, LCD, and any
separate regulated servo supply must share a common ground reference for
their signal connections to work correctly.

### 7.4 Servo and motor current

Motors and servos can draw large startup or stall currents. Avoid
powering them from the Arduino 5V pin. Use appropriately rated supplies
and wiring. Keep motor power wiring secure and avoid short circuits.

### 7.5 Safe power-up procedure

1.  Disconnect all power sources before changing wiring.
2.  Check polarity and every connection against the module labels.
3.  Confirm the L298N regulator jumper configuration.
4.  Check for accidental connections between 5V and GND.
5.  Raise the rover so its wheels are clear of the table for the first
    motor test.
6.  Power the logic and motor systems using the verified supply
    arrangement.
7.  Stop immediately if a component becomes unusually hot, smells burnt,
    or behaves unexpectedly.
8.  Do not leave the rover running unattended.

## 8. Rover operating modes

The project is designed around five demonstration modes. These are
intended firmware behaviours; they should be described as completed
features only after they have been implemented and tested.

### Mode 1: Autonomous Explorer

The rover moves forward while monitoring the ultrasonic sensor. If an
obstacle is detected within a configured distance:

1.  Stop the motors.
2.  Rotate the servo to scan one side.
3.  Measure the distance.
4.  Rotate the servo to scan the other side.
5.  Compare the available distances.
6.  Turn toward the clearer direction.
7.  Continue only when the path is sufficiently clear.

If neither direction is clear, the rover should stop or perform a
controlled recovery routine. The scan angles, obstacle threshold, motor
speeds, and timing must be calibrated for the actual chassis.

### Mode 2: Colour Mission

The TCS3200 reads the surface colour at a checkpoint. A simple
demonstration mission can assign actions to three calibrated marker
colours:

  Marker   Demonstration action
  -------- ------------------------------
  Red      Stop and take a zone reading
  Green    Continue forward
  Blue     Turn at the checkpoint

The colour sensor should be positioned close to the marker and shielded
from large changes in ambient light where possible. The colour
thresholds must be calibrated with the actual paper or marker materials.

Colour recognition is not the same as full visual understanding. The
rover identifies a small set of calibrated surface colours.

### Mode 3: Environmental Zone Survey

At a checkpoint, the rover stops and records:

-   Zone identifier, such as A, B, or C.
-   Temperature from the DHT11.
-   Relative humidity from the DHT11.
-   Light status from the LDR digital output.
-   Colour marker result from the TCS3200.

The readings are displayed on the LCD and can be sent to a phone through
Bluetooth.

### Mode 4: Bluetooth Manual Control

An operator sends commands from a paired phone. The rover can support:

-   Forward
-   Backward
-   Left
-   Right
-   Pivot or rotate
-   Stop
-   Speed adjustment
-   Switch to autonomous mode
-   Request sensor readings

The command characters or message format must be defined consistently in
the firmware and phone interface. The rover should stop if it receives
an invalid command or loses control communication for longer than the
chosen safety timeout.

### Mode 5: Survey Summary

After visiting its planned checkpoints, the rover compares the stored
readings and reports simple results, for example:

-   Highest measured temperature: Zone B.
-   Highest measured humidity: Zone C.
-   Low-light condition detected: Zone A.

The summary must be based on actual stored measurements. The DHT11's
resolution and accuracy are limited, so small differences should not be
presented as meaningful scientific conclusions without repeated
measurements.

## 9. Colour-coded demonstration environment

A miniature greenhouse or research area can be built using cardboard,
foam board, or another safe model-making material.

Suggested layout:

``` text
+------------------------------------------------+
|                                                |
|   [GREEN]             [RED]                    |
|   Zone A              Zone B                   |
|                                                |
|                 +-----------+                  |
|                 |  START    |                  |
|                 |  Autonomous Multi-Sensor Environmental Survey Rover|                  |
|                 +-----------+                  |
|                                                |
|   [BLUE]              [GREEN]                  |
|   Zone C              Return / finish          |
|                                                |
+------------------------------------------------+
```

This is an illustrative layout, not a required physical route.

Suggested zone setup:

  Zone     Marker   Example condition
  -------- -------- -------------------------------
  A        Green    Normal light
  B        Red      Checkpoint requiring a survey
  C        Blue     A different light condition
  Finish   Green    End of route

For a fair experiment, change one environmental condition at a time
where practical. For example, compare a shaded and an illuminated zone
while keeping the rover's sensor position consistent.

Do not use unsafe heating methods or expose the electronics to water. If
demonstrating different temperature or humidity conditions, use ordinary
room conditions or safe, controlled methods and keep the electronics
dry.

## 10. Data collection and reporting

A zone report should contain measured values, not invented or pre-filled
results.

Suggested table:

  ------------------------------------------------------------------------
  Zone         Temperature (°C)         Relative Light status Marker
                                    humidity (%)              
  ------------ ---------------- ---------------- ------------ ------------
  A              To be measured   To be measured OK / LOW     Green

  B              To be measured   To be measured OK / LOW     Red

  C              To be measured   To be measured OK / LOW     Blue
  ------------------------------------------------------------------------

Take multiple readings at each zone if time allows. Record the readings
and compare them. Note the date, approximate time, sensor placement, and
environmental setup so the results can be interpreted fairly.

### Example LCD information layout

The exact layout depends on the LCD size. For a 16 × 2 display,
information may be rotated across screens:

``` text
T: 28C  H: 65%
LIGHT: OK

ZONE: B  RED
DIST: 34 cm

SURVEY COMPLETE
HOTTEST: ZONE B
```

These values are examples only. The rover should display its actual
sensor readings.

### Example Bluetooth report

``` text
AUTONOMOUS MULTI-SENSOR ENVIRONMENTAL SURVEY ROVER REPORT
Zone: B
Temperature: [measured value] C
Humidity: [measured value] %
Light: OK / LOW
Marker: RED
Distance: [measured value] cm
```

## 11. Software design

The Arduino firmware should be organized into separate functions so each
subsystem can be tested independently.

Suggested logical structure:

  -----------------------------------------------------------------------
  Function                            Responsibility
  ----------------------------------- -----------------------------------
  `readDistance()`                    Trigger ultrasonic measurement and
                                      return distance

  `scanDirection()`                   Move servo and measure a direction

  `setMotorSpeed()`                   Set left and right PWM speed

  `moveForward()`                     Drive both motors forward

  `moveBackward()`                    Drive both motors backward

  `turnLeft()` / `turnRight()`        Control turning

  `stopMotors()`                      Stop both motors

  `readTemperatureHumidity()`         Read DHT11 values

  `readLightStatus()`                 Read LDR digital state

  `readColour()`                      Read and classify TCS3200 output

  `readBluetoothCommand()`            Receive phone commands

  `updateLCD()`                       Display current status

  `saveZoneReading()`                 Store a checkpoint's readings

  `generateSurveySummary()`           Compare stored zone readings
  -----------------------------------------------------------------------

### Suggested firmware states

A state-based design makes the rover easier to reason about:

-   `IDLE`: waiting for a start command.
-   `MANUAL`: accepting Bluetooth movement commands.
-   `AUTONOMOUS`: navigating and avoiding obstacles.
-   `CHECKPOINT`: identifying a marker and stopping.
-   `MEASURING`: collecting sensor readings.
-   `REPORTING`: displaying and transmitting a zone report.
-   `COMPLETE`: showing the survey summary.
-   `ERROR`: stopping safely after a sensor or control fault.

The rover should stop its motors during sensor operations that require
it to remain stationary, especially when reading a checkpoint or moving
the servo to scan.

## 12. Calibration and testing plan

Test each subsystem separately before combining them.

### 12.1 Serial motor-driver test

The standalone Arduino sketch in [`test/motor_driver_serial_test.ino`](test/motor_driver_serial_test.ino)
uses the L298N pins listed above. Upload it to the Uno, open Serial
Monitor at 9600 baud, and select a line ending. Raise the wheels clear of
the ground for the first test. Enter `HELP` to list commands; use
`SPEED 80` to start at a low PWM value, `MOTOR L FWD` and
`MOTOR R FWD` to test motors separately, and `STOP` to stop both motors.
The speed range is 0--255. Verify the motor supply and common ground
before powering the driver; do not power the motors from the Arduino 5V
pin.

  -----------------------------------------------------------------------
  Test                    Procedure               Expected result
  ----------------------- ----------------------- -----------------------
  Motor direction         Test each motor at low  Direction matches
                          speed with wheels       commands
                          raised                  

  PWM speed               Try several speed       Motor speed changes
                          values                  predictably

  Ultrasonic              Place an object at      Reading changes
                          known distances         plausibly

  Servo                   Command several scan    Sensor turns without
                          angles                  obstruction

  Obstacle avoidance      Place a large obstacle  Rover stops, scans, and
                          in front                selects a clear
                                                  direction

  DHT11                   Compare readings across Plausible temperature
                          ordinary locations      and humidity readings

  LDR                     Test in bright and dark Digital output changes
                          conditions              around the threshold

  TCS3200                 Read red, green, blue,  Calibrated readings
                          white, and black        distinguish test
                          samples                 samples

  Bluetooth               Send movement and stop  Correct action and
                          commands                feedback

  LCD                     Run I2C scanner and     Correct address and
                          display test text       readable output

  Zone survey             Visit marked            Correct zone and
                          checkpoints             readings are stored

  Summary                 Complete a multi-zone   Summary matches stored
                          test                    measurements
  -----------------------------------------------------------------------

### Calibration notes

-   **Ultrasonic:** Check readings at several known distances. Avoid
    relying on readings that fluctuate or fall outside the sensor's
    reliable range.
-   **Servo:** Find safe scan angles that do not hit the chassis or
    strain the wires.
-   **DHT11:** Allow the sensor time to settle after moving between
    zones. Avoid touching or breathing directly onto it during
    measurements.
-   **LDR:** Adjust the potentiometer at the desired threshold and
    verify which digital state corresponds to bright and dark.
-   **TCS3200:** Calibrate each colour under the same illumination,
    distance, and orientation. Use ranges or comparison logic based on
    collected samples rather than assuming universal RGB thresholds.
-   **Motors:** Test at low PWM values first. Battery condition and
    floor friction affect movement.

## 13. Science-fair presentation plan

A clear presentation can follow this sequence:

1.  **Introduce the problem:** Different locations can have different
    environmental conditions, and inspecting each location manually
    takes time.
2.  **Introduce the rover:** Explain that it combines a mobile platform
    with environmental sensors and wireless communication.
3.  **Explain the hardware:** Show the Arduino, motor driver, ultrasonic
    sensor, servo, DHT11, LDR, TCS3200, Bluetooth module, and LCD.
4.  **Demonstrate navigation:** Start the rover and show obstacle
    detection and scanning.
5.  **Demonstrate colour recognition:** Place a coloured checkpoint in
    its path and show the programmed response.
6.  **Demonstrate environmental sensing:** Stop at a zone and display
    temperature, humidity, and light status.
7.  **Show wireless reporting:** Display the same readings on a paired
    phone.
8.  **Present the results:** Compare readings from the zones and explain
    what the data shows.
9.  **Discuss limitations:** Explain the limits of the sensors, the
    controlled demonstration environment, and what would be needed for
    real field deployment.

### Suggested short project presentation

"The Autonomous Multi-Sensor Environmental Survey Rover is an Arduino-based
built around an Arduino Uno. It combines obstacle detection, servo-based
scanning, temperature and humidity measurement, light-threshold
detection, and colour recognition. The rover can operate autonomously or
through Bluetooth remote control. In our demonstration, it travels
between colour-coded checkpoints, collects environmental readings, and
reports the results through an LCD and a smartphone. Our goal is to
demonstrate how mobile robotics can make basic environmental inspection
more organized and repeatable."

## 14. Limitations and future improvements

### Current limitations

-   The DHT11 is a basic sensor and is not intended for high-precision
    environmental measurement.
-   The LDR module's digital output only indicates whether light is
    above or below an adjustable threshold.
-   The TCS3200 needs controlled lighting and calibration for dependable
    colour recognition.
-   The ultrasonic sensor only measures objects within its field of view
    and can produce unreliable readings on some surfaces or angles.
-   The rover does not have GPS, a camera, mapping, or precise
    localization.
-   The Arduino Uno has limited memory and processing capacity.
-   The L298N driver is relatively inefficient and can lose voltage as
    heat.
-   A miniature science-fair route is not equivalent to reliable outdoor
    navigation.

### Possible future improvements

-   Add an analogue light measurement circuit or a digital
    light-intensity sensor.
-   Add a soil-moisture sensor if the project is extended to actual
    agricultural soil monitoring.
-   Add data logging to an SD card.
-   Build a richer phone dashboard for live telemetry and survey
    history.
-   Add wheel encoders for more repeatable movement.
-   Add a suitable localization or mapping system for more complex
    environments.
-   Use a more efficient motor driver and a properly engineered power
    system.
-   Add a protective enclosure for outdoor testing.

These are future possibilities, not features claimed to be present in
the current build.

## 15. Safety and responsible use

-   Keep the rover on a stable, clear test surface.
-   Keep fingers, loose clothing, and wires away from moving wheels and
    gears.
-   Do not operate near stairs, roads, animals, or people who are
    unaware of the moving rover.
-   Keep the electronics dry.
-   Use batteries and regulated supplies within the ratings of the
    modules.
-   Disconnect power before rewiring.
-   Do not leave charging batteries or powered electronics unattended.
-   Stop testing if wiring, batteries, or components become unusually
    hot.

## 16. Project summary

The rover demonstrates how a small mobile robot can combine movement,
obstacle detection, environmental sensing, colour recognition, and
wireless communication in one system.

Its science-fair value is not simply that it can move or that it
contains several sensors. Its value is the integration of those parts
into a repeatable inspection process:

**Navigate → Recognize a checkpoint → Measure the environment → Report
the findings → Compare zones.**

The project provides a foundation for exploring mobile robotics,
embedded programming, sensor calibration, data collection, and
environmental monitoring.

------------------------------------------------------------------------

## Appendix A: Final pin reference

  Pin      Assignment
  -------- ----------------------------------
  D0--D1   Unused
  D2       Ultrasonic TRIG
  D3       Ultrasonic ECHO
  D4       DHT11 DATA
  D5       L298N ENA
  D6       L298N ENB
  D7       L298N IN1
  D8       L298N IN2
  D9       Servo signal
  D10      L298N IN3
  D11      L298N IN4
  D12      HC-05 TXD → Arduino RX
  D13      Arduino TX → divider → HC-05 RXD
  A0       TCS3200 S2
  A1       TCS3200 S3
  A2       TCS3200 OUT
  A3       LDR DO
  A4       LCD SDA
  A5       LCD SCL

## Appendix B: Build status checklist

Mark each item only after it has been physically tested.

-   [ ] Chassis and motors mounted securely
-   [ ] Arduino powers on reliably
-   [ ] L298N power arrangement verified for the exact module
-   [ ] Both motors move in the correct directions
-   [ ] PWM speed control works
-   [ ] Ultrasonic distance readings tested
-   [ ] Servo scan tested
-   [ ] Obstacle avoidance tested
-   [ ] DHT11 readings tested
-   [ ] LDR bright/dark polarity verified
-   [ ] TCS3200 calibrated for demonstration markers
-   [ ] HC-05 paired and tested
-   [ ] LCD I2C address discovered and display tested
-   [ ] Manual mode tested
-   [ ] Autonomous mode tested
-   [ ] Colour mission tested
-   [ ] Zone readings stored correctly
-   [ ] Survey summary checked against recorded data
-   [ ] Final demonstration rehearsed

**Documentation note:** The pin map and component list above reflect the
wiring information provided for the project. Verify the exact L298N
board revision, power-supply arrangement, sensor module pin labels, and
actual assembled circuit before applying power. Features described as
operating modes are the intended project behaviour and should only be
presented as completed after they pass the corresponding tests.
