# Final Project

**Team Number: T19**

**Team Name: The Resistance**

| Team Member Name | Email Address                  |
| ---------------- | ------------------------------ |
| Juan Ricardo     | juanvazg@engineering.upenn.edu |
| Xicheng Wang     | wangxc6@engineering.upenn.edu  |
| Eric Yao         | yaoe@engineering.upenn.edu     |

**GitHub Repository URL: [https://github.com/upenn-embedded/ese5190f26-finalProject-t19]()**

**GitHub Pages Website URL:** https://upenn-embedded.github.io/ese5190f26-finalProject-t19/

## Final Project Proposal

### 1. Abstract

We will develop a medical device that will interpret a patient’s condition by analyzing the patient's ECG in realtime, as well as the patient’s temperature. The interpretation of ECG diagrams is one of the hardest diagnosis situations in medicine, due to the diversity of ECG signals that a body can produce. Thus, we will develop a UI assisted with a OpenAI API to provide a framework medical experts could use to get second opinions on their original interpretations of the patient’s symptoms. We intend to test our device by running controlled simulated “healthy” and “diseased” ECG waves and determining whether or not our medical device can obtain reasonable predictions in different cases.

### 2. Motivation

Have you ever been tired of looking at the same old doctor every time you get sick? Maybe you have a child who is scared of that same doctor. Introducing EVE, the medical assistant of the future! Introduction aside, the motivation from this project comes from the opportunity of fostering AI in a medical context, to provide patients with a more personalized diagnosis. This is where the idea of EVE comes from. Normally, a doctor has the responsibility of interpreting ECG readings to understand what is happening with a patient. However, people make mistakes. A study found out that approximately 371,000 medical errors result in deaths, and 424,000 lead to permanent disability yearly in the US (Newman-Toker et al., 2024). Utilizing AI as a second opinion tool for experts might help decrease the number of medical errors in the field and could save lives. Therefore, we decided to contribute into the AI-assisted diagnosis field by introducing EVE. Thus, the goal of our device is to measure distances and appearances of waves in ECG monitors as well as temperature to make an attempt to give a diagnosis that could be used as a second opinion by a medical expert.

**2.1 Some Biological Background:**

ECG signals are measurements of the total extracellular change in voltage during a heart contraction. The components of the ECG can be seen below. The P wave represents atrial depolarization (contraction) while the QRS Complex represents ventricular depolarization (contraction). The T wave represents ventricular repolarization (relaxation). A periodic rhythm of these waves in the shown order represent normal heart behavior. Often, however, heart diseases might disturb the periodic rhythm of the heart, making the ECG monitor produce a different wave/period pattern (arrhythmia). Our device will measure the interval between waves and period to try to predict whether the patient shows healthy heart behavior. If the patient does not have correct behavior, our device will try to predict what disease the patient might have.

![1792970112485](image/README/1792970112485.png)

Figure 1: Components of the ECG Wave

### 3. System Block Diagram

![1792970151482](image/README/1792970151482.png)

Figure 2: EVE's System Block Diagram

### 4. Design Sketches

![1792970172471](image/README/1792970172471.png)

Figure 3: EVE's First Design Sketch

### 5. Software Requirements Specification (SRS)

**5.1 Definitions, Abbreviations**

ADC — analog-to-digital converter; ECG — electrocardiogram; BPM — beats per minute; I2C — two-wire serial bus; UART — asynchronous serial interface; GUI — graphical user interface; R–R interval — time between adjacent R-wave peaks.

**5.2 Functionality**

| ID     | Requirement                                                                                                                                                                                                               | Validation                                                                                                                                           |
| ------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------- |
| SRS-01 | The firmware shall sample the ECG analog input at a rate of at least 250 samples/s using timer-controlled ADC sampling.                                                                                                   | Apply a known test waveform, measure sampling intervals using a debug GPIO and oscilloscope, and verify the recorded sample count.                   |
| SRS-02 | For stable periodic simulated ECG inputs at 60, 90, and 120 BPM, the firmware shall estimate heart rate with an error of no more than ±5 BPM within 10 seconds of waveform stabilization.                                | Run the three AD3 presets, compare calculated BPM values with the known generator settings and record measurement errors.                            |
| SRS-03 | The firmware shall acquire temperature measurements from the TMP119 sensor via I2C and update temperature readings and ECG status on the LCD at least once every 5 seconds while the corresponding functions are enabled. | Monitor I2C transactions and LCD updates, verify displayed readings and update intervals using known sensor values and timestamps.                   |
| SRS-04 | The firmware shall continuously transmit ECG samples to the computer via UART at a rate of at least 250 samples/s, without sample loss during a 60-second test.                                                           | Capture UART data for 60 seconds, verify sample counts, data integrity, and continuity using sample sequence numbers.                                |
| SRS-05 | The computer UI shall display key ECG measurements, including heart rate (BPM), R–R intervals, temperature, and device status, updating the displayed values within 2 seconds of receiving new data.                     | Transmit known test measurements through UART and verify that the UI correctly displays the received values and updates them within 2 seconds.       |
| SRS-06 | The computer application shall support recording, storing, retrieving, and replaying complete ECG test sessions, including measurement data and associated timestamps.                                                    | Record a simulated ECG test session, save and reload the data, and verify that the retrieved measurements and timestamps match the original records. |

### 6. Hardware Requirements Specification (HRS)

**6.1 Definitions, Abbreviations**

MCU — microcontroller; GPIO — general-purpose input/output; HRS — hardware requirements specification; SRS — software requirements specification; GND — electrical ground.

**6.2 Functionality**

| ID     | Requirement                                                                                                                        | Validation                                                                                                                                                  |
| ------ | ---------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | The system shall accept a controlled analog ECG signal on ATmega328PB PC0/ADC0 without exceeding the configured ADC voltage range. | Probe AD3 signal with an oscilloscope and measure max/min voltage at the ADC pin before connection and during tests.                                        |
| HRS-02 | The system shall integrate an Adafruit TMP119 digital temperature sensor connected to the MCU I2C bus.                             | Read sensor ID / temperature register and capture successful I2C transactions.                                                                              |
| HRS-03 | The system shall include a 20 x 4 character LCD driven by an I2C/SPI backpack configured for I2C operation.                        | Verify four-line display output and I2C transactions while the temperature sensor is connected.                                                             |
| HRS-04 | The system shall convert ECG signal into a format readable for the microcontroller.                                                | An AD3 oscilloscope will be used to make sure the processed ECG signal has a proper DC level shifting as well as a proper gain for reliable ADC conversion. |
| HRS-05 | The hardware shall support an MCU-to-computer UART connection for sending measurement data.                                        | Perform a serial-loop or host-receive test and confirm data arrives without framing errors.                                                                 |
| HRS-06 | All connected devices shall receive supply and logic levels compatible with their respective board specifications.                 | Measure powered rails and I2C-high levels; compare against exact component datasheets before full integration.                                              |
|        |                                                                                                                                    |                                                                                                                                                             |

### 7. Bill of Materials (BOM)

| Part Role         | Part Description                                             | Manufacturer         | Part Number (MPN)               | Interface to MCU | MCU Pins Assigned          | Distributor |              Cost |
| ----------------- | ------------------------------------------------------------ | -------------------- | ------------------------------- | ---------------- | -------------------------- | ----------- | ----------------: |
| Miscellaneous     | LED Illuminated Pushbutton – 30mm Square                    | Adafruit Industries  | 491                             | GPIO             | PD2 / PCINT18              | Adafruit    |             $3.95 |
| Sensor (Input)    | Adafruit TMP119                                              | Adafruit Industries  | 6482                            | I2C              | PC4 / SDA0, PC5 / SCL0     | Adafruit    |            $14.95 |
| Actuator (Output) | Standard LCD 20×4 + extras – white on blue                 | Adafruit Industries  | 198                             | Via backpack     | N/A                        | Adafruit    |            $17.95 |
| Actuator (Output) | I2C / SPI Character LCD Backpack – STEMMA QT / Qwiic        | Adafruit Industries  | 292                             | I2C              | PC4 / SDA0, PC5 / SCL0     | Adafruit    |             $9.95 |
| Sensor (Input)    | SparkFun Single Lead Heart Rate Monitor                      | SparkFun Electronics | SEN-12650                       | ADC              | PC0 / ADC0                 | SparkFun    |            $24.41 |
| Actuator (Output) | Piezo Buzzer – PS1240                                       | Adafruit Industries  | 160 (PS1240)                    | PWM              | PD6 / OC0A                 | Adafruit    |             $1.50 |
| Miscellaneous     | 3.3V 250mA Linear Voltage Regulator – L4931-3.3 TO-92       | STMicroelectronics   | L4931-3.3 TO-92 (exact MPN TBD) | N/A              | Power rails and common GND | Adafruit    |             $1.50 |
| Miscellaneous     | USB Li-Ion Power Bank with 2 × 5V Outputs @ 2.1A – 5000mAh | Adafruit Industries  | 4288                            | N/A              | Power rails and common GND | Adafruit    |            $26.95 |
| Miscellaneous     | USB Micro-B Breakout Board                                   | Adafruit Industries  | 1833                            | N/A              | Power rails and common GND | Adafruit    |             $1.95 |
| Miscellaneous     | 5V 2A Switching Power Supply with USB-A Connector            | Adafruit Industries  | 1994                            | N/A              | Power rails and common GND | Adafruit    |             $7.95 |
| Miscellaneous     | USB Type A Plug Breakout Cable with Female Jumpers           | Adafruit Industries  | 4448                            | N/A              | Power rails and common GND | Adafruit    |             $1.95 |
| **Total**   |                                                              |                      |                                 |                  |                            |             | **$113.01** |

Link to BOM: [https://docs.google.com/spreadsheets/d/1BbHm1Kun8nMexX4GmCkZQAzDGPrkK6J9y0EmwmMm7-M/edit?usp=sharing]()

### 8. Final Demo Goals

We will demonstrate our design by following these general steps:
Power on EVE, and show the LCD initialization, LED status, and explain what the LCD is displaying
We will connect the AD3 signal generator, inject a known 60, 90, and/or 120 BPM ECG waveform. Demonstrate timer-controlled ECG sampling and show the calculated heart rate and R-R interval, comparing them against known generator values.
Change the generator to a second known waveform or abnormal simulation to show that EVE tracks the changed signal and changes the measured features/values.
Demonstrate the pushdown buttons (temperature and ECG measurement) and show changes on the LCD
Show EVE transmitting ECG samples and measurements over UART in the computer UI. Demonstrate that the UI displays the heart rate, R-R interval, temperature, and device status, and demonstrate recording and replaying a simulated ECG test session. If implemented, present optional AI assisted explanation.
Present validation evidence for the system hardware and software requirements, including ECG sampling rate, BPM and R-R accuracy, UART data continuity, I2C communication, button operation, and appropriate supply/logic levels using recorded data, oscilloscope measurements, and logic analyzer captures.

### 9. Sprint Planning

| Milestone                                                  | Goals                                                                                                                                                                                  | Completion Criteria                                                                                                                                              |
| ---------------------------------------------------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | ---------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Parts & Architecture Review**                      | Finalize BOM, power requirements, pin assignments, timer/ADC configuration, and major hardware connections. Get all needed components.                                                 | Major components are available and usable. Pin allocation, power plan, and overall system architecture are finalized.                                            |
| **Sprint 1 (Nov 13): Subsystem Bring-Up**            | Implement timer-controlled ADC acquisition from the AD3 signal generator. Bring up the TMP119 and LCD over I²C, and implement the ECG/temperature pushbuttons and status LED.         | ECG signals can be sampled successfully, and all components (temperature sensor, LCD, buttons, LED) function independently.                                      |
| **Sprint 2 (Nov 20): MVP, Processing & Integration** | Implement R-peak detection, heart-rate and R-R interval calculations, UART streaming, and a basic computer UI. Integrate the individual hardware and firmware subsystems.              | EVE can acquire a simulated ECG waveform, calculate relevant measurements, display local information, and transmit data to the computer as an integrated system. |
| **Final Integration**                                | Complete session recording/replay functionality, refine the UI, complete the enclosure, and implement AI-assisted explanation if time permits.                                         | All major hardware and software features operate together reliably.                                                                                              |
| **Final Validation & Demo Prep**                     | Validate remaining SRS and HRS requirements using known ECG inputs, oscilloscope/logic analyzer measurements, UART recordings, and repeated user-input tests. Practice the final demo. | Required validation evidence is collected, and the complete demo can be performed reliably from beginning to end.                                                |

Note that we would like to include electrode usage on our device, but for time and safety constrains we might only use the AD3 waveform generator for this project with the permission of the professor.

Distribution:

| Member                 | Primary ownership                                                                                                                                                                                                                                                                                                         |
| ---------------------- | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| **Juan Ricardo** | **Embedded design (lead):** firmware architecture and integration, Timer1/ADC sampling, ring buffer, filtering, R-peak detection, R–R/BPM, rhythm flags, buzzer alarm; circuit wiring and power rails; AD8232 bring-up (Phase 2).                                                                                  |
| **Xicheng Wang** | **Software development and AI:** Spring Boot backend (serial reader, packet parsing, session storage and replay, OpenAI API integration) and React web UI (live waveform, measurements, plain-language explanations). **Embedded design (part):** USART driver and UART packet protocol on the firmware side. |
| **Eric**         | **Enclosure modeling:** CAD model, laser cutting / 3D printing and final assembly. **Embedded design (part):** TWI (I2C) driver, TMP119 and LCD drivers, button interrupts and debounce.                                                                                                                      |

**This is the end of the Project Proposal section. The remaining sections will be filled out based on the milestone schedule.**

## Sprint Review #1

### 1. Last week's progress

#### Completed Tasks

Xicheng (Richard):

This week, I completed SRS-01 and HRS-01. Specifically, since the required components had not yet arrived, I used a waveform generator to generate a simulated cardiac waveform. By continuously adjusting the frequency, peak-to-peak amplitude, and offset of the simulated ECG waveform and observing the corresponding measurements on the oscilloscope, I identified suitable ECG waveform parameters for reliable measurement (1 V peak-to-peak amplitude and 1.5 V offset). These results provide a useful reference for filtering and amplification after I receive the actual ECG sensor. In addition, by configuring the ADC-related registers, I achieved an analog signal sampling rate of at least 250 samples per second.

Besides these achievements, I also partially completed other SRS and HRS requirements. First, I partially completed SRS-07. I developed a full-stack web application, including a frontend, backend, and database. The frontend uses Vite and React, the backend is built with Spring Boot, and the database currently uses H2 (which will later be migrated to PostgreSQL). This web application is designed to display and analyze data transmitted from the ATmega328PB to the computer via UART. I also plan to deploy the application on AWS or Google Cloud Run in the later stages of the project. Second, I partially completed SRS-06. I have successfully transmitted ADC sampling data to the computer via UART at the required rate, although data integrity still needs to be quantitatively verified.

Eric:

This week, I designed a press-fit enclosure for EVE, which uses interlocking tabs and slots to assemble panels without screws or adhesives. The enclosure is designed to be laser-cut from MDF wood, with cutouts for the LCD and control buttons. I used parametric modeling so that dimensions, panel sizes, and cutout locations can be easily adjusted as the project's hardware requirements evolve. The enclosrue was designed using autodesk onshape.

Ricardo:

In terms of hardware, not much progress has been made as the parts had not yet arrived. However, it was attempted to generate reading of the ECG in BIOPAC sensors in the BE labs.

Interrupts were implemented to switch between modes for the project. A brief demo of the device and the modes was simulated with LED animations. Code was attached to the github.

#### Proof of Work

Xicheng (Richard):

Below, I will demonstrate the frontend and backend programs, database, and prototype of the web application that I developed.

First, here is the backend program:

![BE](image/README/Backend.png)

Next, here is the frontend program:

![FE](image/README/Frontend.png)

Then, here is the database console:

![DB](image/README/Database.png)

Finally, here is the fully functional full-stack web application:

![WebAPP](<image/README/Web Application V1.png>)

Next, I will present my results in simulated ECG signal generation and transmission rate measurement. Detailed analysis and validation will be provided in the following sections.

![SEG](<image/README/Simulated ECG Generation.jpeg>)

![SR](<image/README/Sampling rate.jpeg>)

Eric:

Here is the engineering drawing for the enclosure design.
![alt text](image/enclosure_v1.png)

#### SRS Validation

Xicheng (Richard):

For SRS-01: The oscilloscope image below shows that the ATmega328PB performs UART transmissions at a rate of 250 times per second (corresponding to a square-wave frequency of 125 Hz).

![SR](<image/README/Sampling rate.jpeg>)

Why does a frequency of 125 Hz on the oscilloscope indicate a transmission rate of 250 times per second? First, the oscilloscope is connected to the PB5 pin of the ATmega328PB. In our firmware, PB5 toggles its logic level every time the ATmega328PB transmits data to the web application via UART. Therefore, each complete cycle of the square wave corresponds to two UART transmissions, meaning that the UART transmission rate is twice the measured square-wave frequency. Consequently, when the oscilloscope displays a frequency of 125 Hz on PB5, it indicates that the ATmega328PB is transmitting data via UART at a rate of 250 transmissions per second.

#### HRS Validation

Xicheng (Richard):

For HRS-01: The oscilloscope image below clearly shows that the ECG waveform has been appropriately scaled to a measurable voltage range.

![SEG](<image/README/Simulated ECG Generation.jpeg>)

As shown in the image, the simulated ECG waveform has a maximum voltage of approximately 2.23 V and a minimum voltage of approximately 1.21 V. This voltage range allows the ATmega328PB to receive the ECG signal properly. In addition, with a peak-to-peak amplitude of approximately 1 V, the waveform provides a suitable basis for accurately measuring ECG signal features in future development.

#### Challenges and Findings

Xicheng (Richard):

Although I encountered many difficulties throughout the week, most of them were resolved through continuous debugging and consulting technical documentation. Therefore, I will focus on what I consider the most significant challenge of this week: determining the appropriate data format for UART communication between the ATmega328PB and the web application.

First, the 328PB has to send the ECG samples it collects to the web application so the page can draw the waveform and compute heart rate in real time. However, UART only delivers an unbounded stream of bytes. The receiver cannot tell where one group of data starts or ends, each 10-bit ADC reading needs two bytes, and the occasional lost or corrupted byte has to be detectable. I therefore designed a binary frame format.

Timer1 triggers the ADC at 250 Hz, and every 10 samples are packed into one frame. The payload holds the global index of the first sample (4 bytes), the sample count (1 byte), and the 10 readings (2 bytes each, little-endian). A 1-byte frame type and a 1-byte sequence number go in front, and a CRC-16/CCITT-FALSE checksum of everything is appended. The result is then COBS-encoded to remove every 0x00 byte, and a single 0x00 is added as the end-of-frame delimiter before the frame is sent at 38400 baud.

The browser reverses these steps. It splits the stream at 0x00, decodes COBS, verifies the CRC and discards any frame that fails, and uses the sample indices to detect missing data, so the link resynchronizes automatically after a corrupted frame. Each frame carries a fixed overhead of 11 bytes beyond the samples, so the whole stream needs only about 775 B/s, roughly 20% of the line capacity. Sending one sample per frame would take about 85%, which is why samples are batched in groups of 10.

Eric:

Design process went smoothly. More redesigning will be required as we begin working with physical components, and designing our circuitry layout with the ordered parts.

Ricardo:

There were no issues with the button implementation.

### 2. Current state of project

#### Current Progress

Our project has made initial progress in ECG signal acquisition, data communication, software development, and enclosure design. We have successfully generated simulated ECG waveforms within the ADC's acceptable voltage range and implemented timer-controlled ADC sampling at a target rate of 250 samples per second. We have also established UART communication between the ATmega328PB and the computer.

On the software side, we have developed an initial full-stack web application using React, Spring Boot, and H2. The application provides a foundation for ECG waveform visualization, data analysis, and future session management. In addition, we have completed the first version of the enclosure design using Onshape.

Overall, we have established the initial foundation of the system, although several important functions still require implementation and validation.

#### Integration Status

We have achieved preliminary integration between the ATmega328PB and the computer through UART communication. The web application has also been developed to support ECG data visualization and processing.

However, the complete system has not yet been fully integrated. The temperature sensor, LCD, control buttons, and other hardware components still need to be connected and tested. Further integration will also be required to ensure reliable communication between the embedded system, backend, frontend, and database.

#### Hardware Status

Since some of the required components had not yet arrived, we used a waveform generator and oscilloscope to simulate and evaluate ECG signals. The ATmega328PB is currently capable of sampling analog signals and transmitting data through UART.

The first version of the enclosure has also been designed, but physical fabrication and assembly have not yet been completed. Once the remaining components arrive, we will proceed with hardware integration and testing.

#### Remaining Issues

Several tasks remain before we can achieve a fully functional MVP. First, we need to verify the ADC sampling rate and UART data integrity more thoroughly, especially under continuous operation. We also need to complete the integration of the temperature sensor, LCD, and control buttons.

On the software side, further development is required for reliable ECG signal processing, heart rate calculation, R–R interval measurement, and data recording and replay. Finally, we need to integrate and test all subsystems together to ensure that the complete system operates reliably.

### 3. Next week's plan

| Task                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                                 | Assigned Member | Estimated Time | Definition of Done                                                                                                                                                                                                                                                                                                                     |
| ---------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | --------------- | -------------- | -------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Next week, I will focus on signal conditioning to ensure that the ECG signal from the BIOPAC is compatible with the ATmega328PB ADC. I will investigate amplification, attenuation, and DC level shifting to adjust the signal's amplitude and voltage range (0–5 V). I will also verify the BIOPAC output characteristics and electrical isolation requirements before connecting it to the microcontroller.                                                                                                                                     | Ricardo         | 16 Hours       | The ATmega should receive a clean ECG wave signal that is compatible with its ADC voltage range.                                                                                                                                                                                                                                       |
| Next week, I will focus on implementing and validating UART data transmission in MPLABX. After receiving the ADC samples from the signal aquisition system, I will write embedded C code to organize and transmit data according to the agreed frame format and transmit it through the UART. I will initially test transmission using simulated ADC values before integrating Ricardo's actual recordings. I will also coordinate with Richard to ensure the transmitted data can be corectly received and interpreted by the computer application. | Eric            | 10 Hours       | ADC samples are successfully formatted and transmitted from the ATmega328PB to the computer via UART. Transmission is tested using simulated ADC values, and the received data is verified for accuracy and correct formatting.                                                                                                        |
| Richard will program the LCD display using SPI communication with the ATmega. This will involve configuring the SPI registers, transmitting commands and data to the LCD, and developing functions to display the patient's heart rate in beats per minute (BPM). Additionally, Richard will implement a display interface that indicates whether the ECG suggests a normal heart rhythm or a possible arrhythmia, specifying its type when detectable.                                                                                              | Richard         | 10 Hours       | The LCD successfully communicates with the ATmega328PB through SPI and continuously displays the patient's heart rate in BPM and the detected heart rhythm classification. The display correctly updates when new ECG data is received and distinguishes between normal rhythm, possible arrhythmias, and signals that cannot be read. |

## Sprint Review #2

### 1. Last Week's Progress

#### Completed Tasks

Ricardo:

\*\*During this week, I built the following signal conditioning circuit. The purpose of this circuit is to shift signal received from BIOPAC to 2.5V and amplify it with a gain of 101. R1 and R2 create a voltage reference of 2.5V. C2 stabilizes the reference voltage and OA1 acts as a buffer for the reference voltage. C1 and R3 act as a high pass filter and remove DC components of BIOPAC ECG signals. R3 then biases the ECG signal around 2.5V instead of 0V. OA2, R4 and R5 finally amplify the signal with a gain of 101.

Doing Circuit Analysis, the voltage of original signal (Vin) becomes:

Vout = Vref + 101Vin

\*\*

![1795153997139](image/README/1795153997139.png)

**Xicheng (Richard):**

This week, I completed the implementation of SRS-02 through SRS-06. Overall, I designed a complete UART communication protocol between the ATmega328PB and the web application, including the specific data frame structure. The data frames contain ADC sampling results (ECG voltage), frame type fields, and CRC checksums, based on the concepts I learned in ESE 5070.

Upon receiving a data frame, the web application identifies the frame type using its frame type field and verifies its integrity using the CRC mechanism. In addition, after receiving ECG data from the ATmega328PB, the web application displays measurements such as body temperature and heart rate while reconstructing and plotting the ECG waveform in real time.

The web application also supports recording ECG signals over a period of time and storing the recorded ECG data in a database for subsequent retrieval and playback.

The detailed validation procedures for SRS-02 through SRS-06 are provided in the following sections.

**Eric:**

Tweaked the box CAD design to allow for push fitting with current components (used exact LCD dimensions). Adjusted/added exact dimensions of USB and sensor holes. Had to adjust design due to removal of buttons. Added buzzer sound slits. Currently implementing kerf etching to allow for more curved design.

Currently redesigning enclosure to allow for allow for a living hinge where; front panel is flat rigid panel, containing display and opening slits for buzzer; left and right sides are rigid MDF profiles defining the enclosure shape; bottom is rigid panel supporting microcontroller and all other components; rear contains living hinge through kerfing allowing compliance with MDF wood.

Reference image:

![alt text](image/reference.png)

**Ricardo:**

#### Proof of Work

**Xicheng (Richard):**

The following images show our full-stack web application and LCD display:

![HP](image/README/Homepage.png)

![RP](image/README/Recordingpage.png)

![LCD](image/README/LCD.jpeg)

**Eric:**

Enclosure redesign:
![alt text](image/enclosure_v2.png)

enclosure v3 planning:

![alt text](image/dxf_file.png)

![alt text](<image/sprint2etch (1).png>)

![alt text](image/ex.design.png)

**Ricardo:**

\*\*Here you can see an image of the figure. The shifter/amplificator takes one minute to work as the capacitors need to charge.

\*\*

![1795154033926](image/README/1795154033926.png)

#### SRS Validation

**Xicheng (Richard):**

This week, I was responsible for validating the software requirements. Specifically, I completed the validation of all five remaining software requirements, from SRS-02 through SRS-06.

**SRS-02 Validation:**

To validate SRS-02, I used a waveform generator to produce standard simulated ECG signals at 60, 90, and 120 BPM as analog inputs to the ATmega328PB ADC. By observing the real-time heart rate displayed in the web application and comparing it with the waveform generator settings, we confirmed that the observed heart rate error was 0 BPM for all three tested heart rates.

The following two images show the validation results for the 60 BPM ECG signal:

![60down](image/README/60down.jpeg)

![60up](image/README/60up.png)

The following two images show the validation results for the 90 BPM ECG signal:

![90down](image/README/90down.jpeg)

![90up](image/README/90up.png)

The following two images show the validation results for the 120 BPM ECG signal:

![120down](image/README/120down.jpeg)

![120up](image/README/120up.png)

**SRS-03 Validation:**

By observing the temperature update intervals on both the LCD and the web application, we confirmed that the temperature readings were updated once every second on both interfaces. This update interval is shorter than the required maximum interval of 5 seconds.

**SRS-04 Validation:**

First, I configured the ADC conversion rate in the firmware to 250 samples per second. Each conversion result is transmitted immediately after the corresponding ADC conversion is completed.

By continuously monitoring the packet loss rate and corrupted frame rate displayed in the web application over an extended period, we observed that both remained at zero. This indicates that no transmission errors or sample losses were detected during the observation period, supporting the expected UART transmission rate of 250 samples per second.

As shown in the following image, both the packet loss rate and corrupted frame rate remained at zero:

![loss](image/README/SRS04.png)

**SRS-05 Validation:**

As demonstrated by the web application interfaces presented in previous sections, after several rounds of refinement and layout adjustments, the web application now displays all the expected measurements and updates the displayed data within 2 seconds.

![HP](image/README/Homepage.png)

**SRS-06 Validation:**

The following image demonstrates the implementation of the ECG recording and storage functionality:

![RP](image/README/Recordingpage.png)

By selecting any of the saved recordings, users can access the corresponding recording details and available operations, as shown below:

![Details](image/README/Details.png)

#### HRS Validation

**Ricardo:**

HRS-04

The AD3’s Oscilloscope was used to verify that the circuit correctly amplified and shifted the ECG wave. Two channels were used. The first one showed the original signal, centered at zero and with a maximum amplitude of around 10 mV. The second channel showed the signal once it crossed the circuit. A maximum amplitude of 1 volt was seen and the signal was centered around 2.5V.

![1795214759694](image/README/1795214759694.png)

#### Challenges and Findings

**Xicheng (Richard):**

The biggest challenge was designing a suitable communication protocol between the ATmega328PB and the web front end. The board sends several kinds of data frames, and each kind carries a different physical meaning and serves a different purpose downstream. I therefore needed a single frame format that could represent all of these data types and provide reliable error detection.

Building on frame components from ESE 5070, such as the CRC, the final frame structure is as follows. Each frame on the wire is the COBS encoding of a type byte, a sequence number, a payload and a CRC, followed by a single 0x00 byte. The type byte identifies one of four frame types. A SAMPLES frame (0x01) carries ten ADC samples and the index of the first one. A BEAT frame (0x02) carries the R-peak position, the R–R interval, the heart rate and the rhythm flags. A TEMP frame (0x03) carries the temperature. A STATUS frame (0x04) carries the protocol version, status bits, sample rate and firmware version. The sequence number is one byte shared by all frames, which lets the host detect lost frames. The payload length is fixed by the frame type, and all multi-byte integers are stored in little-endian order. The last two bytes are a CRC-16/CCITT-FALSE checksum (polynomial 0x1021, initial value 0xFFFF) computed over the type, sequence number and payload, and any frame that fails the check is discarded.

So that the receiver can find frame boundaries at any moment, each frame is COBS-encoded, which removes every 0x00 from its body, and a single 0x00 then marks the end of the frame. If the port is opened mid-frame or a frame is corrupted, only that one frame is lost. In addition, every sample carries an index that counts up from power-on, with each index corresponding to 4 ms. This index is the system’s only time base, and it lets the host count lost samples exactly. The firmware, the web app and the protocol document are checked against the same set of test vectors, which guarantees that both ends agree byte for byte.

**Eric:** Found many issues with the design using ONSHAPE, has trouble working with the curved design. Shouldn't be a problem with actually implementing, since the curved wood starts out as a flat slab, and is able to curve due to the laser cutting design, but will just help with initial visualization/computer design validation.

**Ricardo:Next week, I will try to find a way of obtaining BIOPAC lab software on my computer by the time of the demo such that we can use the insulator on demo day in Detkin. I will also work on fixing some of our standards for hardware. Finally, I will work on slides for the MVP demo.**

\*\*The only challenge I found is that I needed to replace R3 with a smaller resistance value, as for some reason some high values for R3 tended to decrease the reference value used for the shifting. I could not find the cause of this, so I just replaced R3 with the resistance value of 44k Ohms. To keep my frequency filtration low enough to not affect ECG signal components I increase the capacitance value of the filter capacitor to 220 uF.

\*\*

### 2. Current State of Project

#### Current Progress

Overall, the project is progressing as expected. Through shifting and scaling the original ECG signal, we have conditioned the signal to fit within the 0–5 V ADC input range of the ATmega328PB.

Digital signal processing (DSP) is then applied to the ECG signal to extract the corresponding heart rate and other ECG-related parameters, which are displayed on the LCD. In addition, the measurement data is transmitted via UART to our full-stack web application. The integrated AI functionality can use these data to provide detailed analysis and explanations.

At this stage, the project meets the expected requirements for the MVP demo. All six SRS requirements and a portion of the HRS requirements have been validated.

Meanwhile, after two weeks of CAD enclosure design and refinement, we expect to achieve a well-integrated final product.

#### Integration Status

The integration of the signal processing, software, and hardware modules has been completed. The enclosure is still under development.

#### Hardware Status

All required hardware components have been integrated onto the breadboard and connected to the ATmega328PB.

#### Remaining Issues

The full-stack web application has not yet been deployed to a cloud platform such as AWS or Google Cloud Run. Cloud deployment will be a major focus of our future work.

### 3. Next week's plan

| Task                                                                                                                                                                                                                                                                                                                                            | Assigned Member | Estimated Time | Definition of Done                                                                                                                            |
| ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- | --------------- | -------------- | --------------------------------------------------------------------------------------------------------------------------------------------- |
| Next week, I will try to find a way of obtaining BIOPAC lab software on my computer by the time of the demo such that we can use the insulator on demo day in Detkin. I will also work on fixing some of our standards for hardware. Finally, I will work on slides for the MVP demo. I will also help Eric validate most of our HRS next week. | Ricardo         | 8 Hours        | The BIOPAC software should be able to run on my computer during the demonstration.                                                            |
| Eric will be in charge of validating must HRS now that most of device is completed. He will also work on the encolsure of the device.                                                                                                                                                                                                           | Eric            | 8 Hours        | The final enclosure of the device will successfully contain all components of device (excluding EVE).                                         |
| 1. Implement user login functionality 2. Deploy the frontend, backend and database on AWS or Google Cloud Run                                                                                                                                                                                                                                   | Richard         | 8 Hours        | At least different users can log into different account and see their recorded sessions, an AWS/Google Cloud Run deployment is a future plan. |

## MVP Demo

### 1. Demonstration Summary

Ricardo: For our demo, everything went according to plan. Both the real time heartbeat analysis as well as the simulation of an arrythmia showed very promising results. There were no notable issues in device performance during the demo. Here is the updated block diagram for our device:

![1795648428906](image/README/1795648428906.png)

The main hardware component was a signal conditioning circuit. The purpose of this circuit is to shift signal received from BIOPAC to 2.5V and amplify it with a gain of 101. R1 and R2 create a voltage reference of 2.5V. C2 stabilizes the reference voltage and OA1 acts as a buffer for the reference voltage. C1 and R3 act as a high pass filter and remove DC components of BIOPAC ECG signals. R3 then biases the ECG signal around 2.5V instead of 0V. OA2, R4 and R5 finally amplify the signal with a gain of 101.
Doing Circuit Analysis, the voltage of original signal (Vin) becomes:
Vout = Vref + 101Vin
Image of the Circuit Schematic in github repository:
image\README\1795153997139.png

The other hardware components were the breadboards connected to the ATmega328pb, LCD screen and buzzer. The signal conditioning circuitry was directly connected to this circuit as seen in the images of the open enclosure in our gallery.

Eric: Showed the completed HRS, and physical laser cutting of the enclosure. Outward facing components like the LCD display fit snug into the enclosure.

![alt text](image/mvpdemoenclosure.png)

Xicheng Wang: After Ricardo demonstrated the hardware amplification and offset circuit he built to our AM, I demonstrated the system's performance at both the firmware and software levels. Specifically, I demonstrated two data paths in our system.

The first data path goes from the temperature sensor and ECG sensor to the hardware circuit. I demonstrated the LCD, which can display the user's real-time ECG waveform and body temperature, and showed that the buzzer produces a brief sound with each heartbeat.

The second data path goes from the temperature sensor and ECG sensor to the PC web application frontend. I demonstrated our well-designed web application frontend, including its organized display layout and Liquid Glass theme. Regarding the specific web application features, I demonstrated 30-second ECG and temperature recording, recording playback, recording export, and AI-powered automatic analysis with follow-up questions.

Our full-stack web application is now integrated with ChatGPT 6 Luna, allowing users to freely communicate with AI to analyze variability in their ECG signals and receive professional advice. As we promised in our original proposal and presentation, we plan to switch to the more intelligent ChatGPT 6.2 Astra for our final demonstration. We can already integrate Astra, but due to its expensive API pricing, we are temporarily using Luna instead.

After demonstrating these features, I explained the firmware code I had written to our AM in detail. I mentioned that our MPLAB firmware is at least 4–5 times more complex than the code in Lab 4 and at least 7–8 times more complex than the code in Lab 3. This is because, in addition to meeting the minimum firmware requirements, I also considered the following important aspects: Shim Layer Design, SRAM Memory Usage Optimization, Race Condition Prevention, and Communication Frame Structure Design.

**Shim Layer Design:** As Professor Nick mentioned in class, we should not put all our code and functions into a single `main.c` file. Instead, we should distribute functions across different source files according to their hardware components and functionality, and connect them through `.h` header files. Therefore, the different functions and components of this project are distributed across more than a dozen `.c` and `.h` files. This makes future changes to functionality, as well as the addition or replacement of hardware components, much more convenient.

**SRAM Memory Usage Optimization:** At first, I did not understand why Professor Nick taught us about the various memory structures of the ATmega328PB. It was not until I designed such a complex project that I finally understood his intention: poor memory allocation can lead to unstable program execution!

The programs in our previous Labs were relatively simple. Neither the Flash memory used to store program code nor the SRAM used to store static variables, the Stack, and the Heap was heavily utilized. Therefore, freely using SRAM without carefully considering its limitations did not seem to be a problem at the time.

However, the firmware of the EVE project is much more complex. Dozens of global and static variables are distributed across different files, occupying a considerable amount of the `.bss` and `.data` sections in SRAM. Since the ATmega328PB has only 2 KiB of SRAM, this leaves less space for the Stack when the `main` function calls other functions through multiple levels, potentially causing a Stack Overflow.

Therefore, by removing unnecessary global and static variables and reducing the reserved memory for static variables, such as the lengths of arrays and the maximum size of individual array elements, I eventually managed to keep SRAM usage at approximately 73%. This leaves sufficient space for Stack usage during function calls, as well as for future feature additions and optimizations.

**Race Condition Prevention:** Although the RTOS concepts taught by Professor Nick were not directly applied in this project, I encountered problems similar to those that RTOS is designed to address: finding a way to prevent potential race conditions.

In this project, race conditions may occur in two places.

The first is when the ADC interrupt service routine (`ADC_vect`) writes data into a 64-entry circular sampling buffer consisting of two arrays, `ring_val` and `ring_idx`, while the `main` function continuously reads data from the buffer through polling.

The second is when the `main` function uses `uart_write()` to write an entire data frame into a 256-byte UART transmission ring buffer, while the USART Data Register Empty interrupt retrieves these bytes one by one and writes them into `UDR0`.

In both cases, only the producer moves `head`, while only the consumer moves `tail`. These indices are single-byte `volatile uint8_t` variables, meaning they can be read or written in a single instruction without being interrupted in the middle of the operation.

The producer always writes the data before updating the index, ensuring that the data is already available when the consumer sees it.

For multibyte shared variables such as the 4-byte sampling counter `next_index`, the `main` function uses `ATOMIC_BLOCK` to temporarily disable interrupts while reading the variable, preventing inconsistent values from being read.

**Communication Frame Structure Design:** Inspired by Professor Nick's lectures on NRZ and NRZI, and by combining these concepts with the data frame design knowledge I learned in ESE 5070, I needed to design a communication frame format to handle possible data loss or corruption during communication between the ATmega328PB and the web frontend.

Specifically, the board sends three types of frames unidirectionally to the web application using UART at 38400 baud, with an 8N1 configuration and little-endian byte order:

- **SAMPLES (0x01):** Each frame contains the starting sample index and 10 ADC values. The board sends 25 such frames per second.
- **BEAT (0x02):** A frame is sent whenever a heartbeat is confirmed. It contains the R-peak index, R-R interval, heart rate, and rhythm flags.
- **STATUS (0x04):** A frame is sent once at startup and then once every second. It contains the protocol version, firmware version, and temperature.

The body of each frame consists of a frame type, sequence number, payload, and CRC-16/CCITT-FALSE checksum.

The CRC covers the first three components. After receiving a frame, the web application recalculates the checksum. If the calculated checksum does not match the received checksum, the entire frame is discarded, allowing corrupted data to be detected.

The frame body is then encoded using COBS, which removes all `0x00` bytes from the encoded data. A single `0x00` is appended at the end as the frame delimiter.

As a result, `0x00` appears on the communication line only at the end of a frame. Regardless of which byte the web application starts receiving from, or how many bytes are lost in the middle, it can use the next `0x00` to realign with the frame boundary.

This is similar in principle to how NRZI uses encoding to give signals a recognizable structure.

To detect the loss of entire frames, all frame types share an 8-bit sequence number, `seq`, which increases by one for each transmitted frame. The web application calculates the difference between consecutive sequence numbers modulo 256 to determine whether any frames were lost and how many are missing.

In addition, each SAMPLES frame contains a 32-bit sample index. The web application uses these indices to place every sample at the correct position on the time axis. If samples are lost, clear gaps will remain in the waveform instead of causing subsequent samples to be shifted to incorrect positions.

### 2. Validation Results

#### SRS Validation

Xicheng Wang: I had already completed the validation of all SRS requirements and HRS-01 before the second Sprint Meeting. Therefore, please refer to the corresponding earlier sections of this README for the specific validation details.

#### HRS Validation

Ricardo: In terms of HRS validation, we still need to see whether we have completed HRS-4. However, all other standards have been validated either by Eric or Xicheng (Richard).

Eric:

HRS 02 (I2C communication of the temperature sensor) was validated through the use of an oscilloscope, capturing the I2C communication of the sensor with our microcontroller. Image shown below:

![alt text](image/HRS02_img5.jpg)

HRS 06 (all components operate at expected levels) was completed. The components analyzed included: microcontroller supply, LCD, TMP119 temperature sensor, and TMP119 I2C logic proper logic levels, and buzzer operation.

Microcontroller supply at proper voltage levels (proper levels around 5V):
![alt text](image/HRS06_img1.jpg)

LCD Vin at proper levels (proper levels around 5V):
![alt text](image/HRS06_img2.jpg)

TMP119 temperature sensor voltage levels (proper levels around 5V):
![alt text](image/HRS06_img3.jpg)

TMP119 temperature sensor I2C logic levels readable by microcontroller (above 3.5V):
![alt text](image/HRS06_img4.jpg)![alt text](image/HRS02_img5.jpg)![alt text](image/HRS02_img6.jpg)![alt text](image/HRS02_img7.jpg)

Buzzer triggering has proper period/frequency according to our design (expected 400 us period length, 2.5kHz frequency, and 50ms trigger per heart beat):
![alt text](image/HRS04.jpg)![alt text](image/HRS04_img2.jpg)

### 3. Remaining Work

Ricardo: My tasks for the final demo include downloading and testing the biopac software as well as reducing the size of our signal conditioning system.

Eric: I have to validate the remaining hardware requirement (HRS03), and finalize/improve the enclosure to fit the entire circuitry. I plan to have a multi-compartment enclosure for our design.

Xicheng Wang: The software and firmware components of the project are now approaching completion. Therefore, my future work will mainly focus on two areas.

First, I plan to improve the code comments so that readers can more easily understand the architecture of the project.

In addition, an optional future plan is to implement user login functionality and then deploy the web frontend and backend to AWS or Google Cloud Run. The choice between these two platforms will depend on their pricing and ease of deployment.

Users would then be able to log into their accounts at any time and from anywhere, using any internet-connected device, to view their historical ECG data.

If this project can eventually be mass-produced, one exciting vision is for a personal physician and their patient to share the same account credentials.

The patient would use our system to measure and record their ECG signals for a certain period of time. Afterward, the patient could use the built-in AI to analyze their ECG signals and receive some preliminary suggestions.

The patient would then inform their personal physician that the ECG data collection had been completed. The physician could remotely log into the account to review the patient's historical ECG data and provide a professional analysis.

This project could greatly reduce the cost of collecting ECG signals and make communication between patients and physicians more direct and convenient.

### 4. MVP Demo Slides Link

Ricardo: [docs.google.com/presentation/d/1JztSrjU2VYdUDX84IOOnGWXNUX4F1TLYemVdiSIO22w/edit?usp=sharing](https://docs.google.com/presentation/d/1JztSrjU2VYdUDX84IOOnGWXNUX4F1TLYemVdiSIO22w/edit?usp=sharing)

## Final Report

## Visit Our Project Website!

### **[Click here to explore the EVE Project Website](https://upenn-embedded.github.io/ese5190f26-finalProject-t19/)**

Here is the link: https://upenn-embedded.github.io/ese5190f26-finalProject-t19/

### 1. Video

[![EVE Project Demo](assets/media/demo-poster.jpg)](https://youtu.be/bWDL2Nj9OhQ?si=VqKqYosPZsSxc9R7)

Click the image above or the following link for our demo video: https://www.youtube.com/watch?v=bWDL2Nj9OhQ

### 2. Images

Below is our main representative image of our device: ![alt text](assets/media/hero.jpg)

Below is the front of our device: ![alt text](assets/media/product-front.jpg)

Below is the side of our device: ![alt text](assets/media/product-side.jpg)

Below is the back of our device: ![alt text](assets/media/product-back.jpg)

Below is the interior of our device: ![alt text](assets/media/product-interior.jpg)

Below is our device's web application: ![alt text](assets/media/web-app.jpg)

### 3. Results

#### 3.1 Software Requirements Specification (SRS) Results

| ID     | Description                                                                                                                                                                                | Validation Outcome                                                                                                                                                                                                                                                                                                                                                                                                                                                                                    |
| ------ | ------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------ | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| SRS-01 | The firmware shall sample the ECG analog input at a rate of at least 250 samples/s using timer-controlled ADC sampling.                                                                    | Confirmed, we toggled PD5 after each ADC sampling completion and used an oscilloscope to measure the resulting square wave frequency, which exactly matched the expected sampling rate. The output is saved in `image/README/Sampling rate.jpeg`.                                                                                                                                                                                                                                                   |
| SRS-02 | For stable periodic simulated ECG inputs at 60, 90, and 120 BPM, the firmware shall estimate heart rate with an error of no more than ±5 BPM within 10 seconds of waveform stabilization. | Confirmed, we used a waveform generator to produce simulated ECG signals at several preset heart rates and connected them to our system. By observing the waveforms on both the LCD and the web application, we verified that the displayed heart rates matched the generated signals. The test results are saved in `image/README/60down.jpeg`, `image/README/60up.png`, `image/README/90down.jpeg`, `image/README/90up.png`, `image/README/120down.jpeg`, and `image/README/120up.png`. |
| SRS-04 | The firmware shall continuously transmit ECG samples to the computer via UART at a rate of at least 250 samples/s, without sample loss during a 60-second test.                            | Confirmed, we performed recording and transmission tests in the web application for different durations, including a 60-second test. The results showed no packet loss and no corrupted frames. The test result is saved in `image/README/SRS04.png`.                                                                                                                                                                                                                                               |

#### 3.2 Hardware Requirements Specification (HRS) Results

| ID     | Description                                                                                                           | Validation Outcome                                                                                                                                                                                                                                                                                                                              |
| ------ | --------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------- |
| HRS-02 | The system shall integrate an Adafruit TMP119 digital temperature sensor connected to the MCU I2C bus.                | Confirmed, we read the sensor ID and temperature registers and captured successful I2C transactions to verify communication between the temperature sensor and the MCU. The test results are saved in `image/HRS02_img5.jpg`, `image/HRS02_img6.jpg`, and `image/HRS02_img7.jpg`.                                                         |
| HRS-04 | The system shall convert ECG signal into a format readable for the microcontroller by shifting and amplifying signal. | Confirmed, we used an AD3 oscilloscope to verify that the circuit correctly amplified and shifted the ECG signal. The oscilloscope showed a signal with a maximum amplitude of 1 V, centered around 2.5 V. The conditioned signal was then fed to the ATmega328PB for analysis. The test result is saved in `image/README/1795214759694.png`. |
| HRS-06 | All connected devices shall receive supply and logic levels compatible with their respective board specifications.    | Confirmed, we measured the power supply rails and I2C logic-high voltage levels and compared them against the respective component datasheets before full system integration. The test results are saved in `image/HRS06_img1.jpg`, `image/HRS06_img2.jpg`, `image/HRS06_img3.jpg`, and `image/HRS06_img4.jpg`.                         |

### 4. Conclusion

We learned a bunch while building EVE. We learned how to build signal conditioning circuits, work with real-time medical data, integrate communication protocols, and design data frames. Overall, the process went smoothly, though we ran into plenty of detailed trade-offs and technical puzzles along the way. On the software side, to avoid adding unnecessary complexity with an RTOS, we implemented a ring buffer instead. On the hardware side, we encountered a ground loop issue, which we eventually managed to resolve.

Everything ended up aligning as needed. We were able to obtain the necessary resources from both BIOPAC and the BE Lab to demo our device in real time. We are proud to have developed a functioning integrated system that can help patients with arrhythmia regularly check their cardiac signals without needing to go to a hospital. Through this project, we gained the experience of developing a working product under a strict deadline, making it one of our first project experiences that truly reflects industry standards.

Due to our parts arriving two weeks late—an obstacle we hadn't anticipated—we had to pivot and plan a different strategy for our data collection. Looking back, what we could have done differently is ordering the parts earlier, as well as having more backup plans and alternative options ready.

The next steps for the project include deploying a website on AWS or Google Cloud, building our own isolator so the product can be used independently without BIOPAC, and making the enclosure look cleaner.

## References

[1] D. E. Newman-Toker et al., “Burden of serious harms from diagnostic error in the USA,” BMJ Quality & Safety, vol. 33, no. 2, pp. 109–120, 2024.
[2] J. Pan and W. J. Tompkins, “A real-time QRS detection algorithm,” IEEE Transactions on Biomedical Engineering, vol. BME-32, no. 3, pp. 230–236, 1985.
[3] Microchip Technology, ATmega328PB Data Sheet.
[4] Analog Devices, AD8232 Single-Lead, Heart Rate Monitor Front End Data Sheet.
[5] Texas Instruments, TMP119 High-Accuracy Digital Temperature Sensor Data Sheet.
[6] ESE 5190 F26 Final Project Manual, University of Pennsylvania.
