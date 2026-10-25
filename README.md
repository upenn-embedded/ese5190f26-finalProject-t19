# Final Project

**Team Number:**

**Team Name:**

| Team Member Name | Email Address       |
|------------------|---------------------|
| [Name 1] Juan Ricardo        | [Email 1]  juanvazg@engineering.upenn.edu |
| [Name 2] Xicheng Wang        | [Email 2]  wangxc6@engineering.upenn.edu  |
| [Name 3] Eric Yao            | [Email 3]  yaoe@engineering.upenn.edu     |

**GitHub Repository URL:**

**GitHub Pages Website URL:** [for final submission]*

## Final Project Proposal

### 1. Abstract
We will develop a medical device that will interpret a patient’s condition by analyzing the patient's ECG in realtime, as well as the patient’s temperature. The interpretation of ECG diagrams is one of the hardest diagnosis situations in medicine, due to the diversity of ECG signals that a body can produce. Thus, we will develop a UI assisted with a OpenAI API to provide a framework medical experts could use to get second opinions on their original interpretations of the patient’s symptoms. We intend to test our device by running controlled simulated “healthy” and “diseased” ECG waves and determining whether or not our medical device can obtain reasonable predictions in different cases.

### 2. Motivation
Have you ever been tired of looking at the same old doctor every time you get sick? Maybe you have a child who is scared of that same doctor. Introducing EVE, the medical assistant of the future! Introduction aside, the motivation from this project comes from the opportunity of fostering AI in a medical context, to provide patients with a more personalized diagnosis. This is where the idea of EVE comes from. Normally, a doctor has the responsibility of interpreting ECG readings to understand what is happening with a patient. However, people make mistakes. A study found out that approximately 371,000 medical errors result in deaths, and 424,000 lead to permanent disability yearly in the US (Newman-Toker et al., 2024). Utilizing AI as a second opinion tool for experts might help decrease the number of medical errors in the field and could save lives. Therefore, we decided to contribute into the AI-assisted diagnosis field by introducing EVE. Thus, the goal of our device is to measure distances and appearances of waves in ECG monitors as well as temperature to make an attempt to give a diagnosis that could be used as a second opinion by a medical expert.

2.1 Some Biological Background:

ECG signals are measurements of the total extracellular change in voltage during a heart contraction. The components of the ECG can be seen below. The P wave represents atrial depolarization (contraction) while the QRS Complex represents ventricular depolarization (contraction). The T wave represents ventricular repolarization (relaxation). A periodic rhythm of these waves in the shown order represent normal heart behavior. Often, however, heart diseases might disturb the periodic rhythm of the heart, making the ECG monitor produce a different wave/period pattern (arrhythmia). Our device will measure the interval between waves and period to try to predict whether the patient shows healthy heart behavior. If the patient does not have correct behavior, our device will try to predict what disease the patient might have.

<img width="924" height="768" alt="image" src="https://github.com/user-attachments/assets/c274d7b8-baf3-4c9e-b1c4-682ea66cc7f8" />

Figure 1: Components of the ECG Wave


### 3. System Block Diagram
<img width="1692" height="1274" alt="image" src="https://github.com/user-attachments/assets/4ca8aeff-b9e5-41ae-a503-1220bdb1e203" />


### 4. Design Sketches
<img width="1154" height="576" alt="image" src="https://github.com/user-attachments/assets/6f453dcd-35ce-4340-b517-0d405ecdbe3f" />
Figure 2: Concept sketch: the AD3 supplies test waveforms, EVE processes them, and the computer shows the UI and the AI explanation.

### 5. Software Requirements Specification (SRS)

**5.1 Definitions, Abbreviations**

ADC — analog-to-digital converter; ECG — electrocardiogram; BPM — beats per minute; I2C — two-wire serial bus; UART — asynchronous serial interface; GUI — graphical user interface; R–R interval — time between adjacent R-wave peaks.

**5.2 Functionality**

| ID | Requirement | Validation |
|---|---|---|
| SRS-01 | The firmware shall sample the ECG analog input at a rate of at least 250 samples/s using timer-controlled ADC sampling. | Apply a known test waveform, measure sampling intervals using a debug GPIO and oscilloscope, and verify the recorded sample count. |
| SRS-02 | For stable periodic simulated ECG inputs at 60, 90, and 120 BPM, the firmware shall estimate heart rate with an error of no more than ±5 BPM within 10 seconds of waveform stabilization. | Run the three AD3 presets, compare calculated BPM values with the known generator settings and record measurement errors. |
| SRS-03 | The firmware shall detect R-wave peaks and calculate R–R intervals from valid periodic simulated ECG signals, with a measurement error of no more than 20 ms. | Capture reference ECG timing signals and recorded R–R intervals, compare measured intervals against reference values. |
| SRS-04 | The firmware shall acquire temperature measurements from the TMP119 sensor via I2C and update temperature readings and ECG status on the LCD at least once every 5 seconds while the corresponding functions are enabled. | Monitor I2C transactions and LCD updates, verify displayed readings and update intervals using known sensor values and timestamps. |
| SRS-05 | The ECG and temperature control buttons shall independently toggle their respective functions, with exactly one accepted state transition per deliberate button press. | Perform 20 button presses per control and log the resulting state transitions, verify that no unintended additional toggles occur. |
| SRS-06 | The firmware shall continuously transmit ECG samples to the computer via UART at a rate of at least 250 samples/s, without sample loss during a 60-second test. | Capture UART data for 60 seconds, verify sample counts, data integrity, and continuity using sample sequence numbers. |
| SRS-07 | The computer UI shall display key ECG measurements, including heart rate (BPM), R–R intervals, temperature, and device status, updating the displayed values within 2 seconds of receiving new data. | Transmit known test measurements through UART and verify that the UI correctly displays the received values and updates them within 2 seconds. |
| SRS-08 | The computer application shall support recording, storing, retrieving, and replaying complete ECG test sessions, including measurement data and associated timestamps. | Record a simulated ECG test session, save and reload the data, and verify that the retrieved measurements and timestamps match the original records. |
                                                                                |

### 6. Hardware Requirements Specification (HRS)

**6.1 Definitions, Abbreviations**

MCU — microcontroller; GPIO — general-purpose input/output; HRS — hardware requirements specification; SRS — software requirements specification; GND — electrical ground.

**6.2 Functionality**

| ID | Requirement | Validation |
|---|---|---|
| HRS-01 | The system should accept a controlled analog ECG signal on ATmega328PB PC0/ADC0 without exceeding the configured ADC voltage range. | Probe AD3 signal with an oscilloscope and measure max/min voltage at the ADC pin before connection and during tests. |
| HRS-02 | The system should integrate an Adafruit TMP119 digital temperature sensor connected to the MCU I2C bus. | Read sensor ID / temperature register and capture successful I2C transactions. |
| HRS-03 | The system should include a 20 x 4 character LCD driven by an I2C/SPI backpack configured for I2C operation. | Verify four-line display output and I2C transactions while the temperature sensor is connected. |
| HRS-04 | The system should expose two independent pushbutton inputs for ECG recording and temperature reading. | Probe PD2 and PD3 during presses and confirm clean, detectable logic transitions. |
| HRS-05 | The system should include a visually observable status LED driven by an MCU GPIO output. | Toggle PB1 and inspect LED behavior; measure LED current and verify safe drive levels. |
| HRS-06 | The hardware should support an MCU-to-computer UART connection for sending measurement data. | Perform a serial-loop or host-receive test and confirm data arrives without framing errors. |
| HRS-07 | All connected devices should receive supply and logic levels compatible with their respective board specifications. | Measure powered rails and I2C-high levels; compare against exact component datasheets before full integration. |


### 7. Bill of Materials (BOM)


### 8. Final Demo Goals


### 9. Sprint Planning

| Milestone  | Functionality Achieved | Distribution of Work |
| ---------- | ---------------------- | -------------------- |
| Sprint #1  |                        |                      |
| Sprint #2  |                        |                      |
| MVP Demo   |                        |                      |
| Final Demo |                        |                      |

**This is the end of the Project Proposal section. The remaining sections will be filled out based on the milestone schedule.**

## Sprint Review #1

### Last week's progress

### Current state of project

### Next week's plan

## Sprint Review #2

### Last week's progress

### Current state of project

### Next week's plan

## MVP Demo

## Final Report

Don't forget to make the GitHub pages public website!
If you’ve never made a GitHub pages website before, you can follow this webpage (though, substitute your final project repository for the GitHub username one in the quickstart guide):  [https://docs.github.com/en/pages/quickstart](https://docs.github.com/en/pages/quickstart)

### 1. Video

### 2. Images

### 3. Results

#### 3.1 Software Requirements Specification (SRS) Results

| ID     | Description                                                                                               | Validation Outcome                                                                          |
| ------ | --------------------------------------------------------------------------------------------------------- | ------------------------------------------------------------------------------------------- |
| SRS-01 | The IMU 3-axis acceleration will be measured with 16-bit depth every 100 milliseconds +/-10 milliseconds. | Confirmed, logged output from the MCU is saved to "validation" folder in GitHub repository. |

#### 3.2 Hardware Requirements Specification (HRS) Results

| ID     | Description                                                                                                                        | Validation Outcome                                                                                                      |
| ------ | ---------------------------------------------------------------------------------------------------------------------------------- | ----------------------------------------------------------------------------------------------------------------------- |
| HRS-01 | A distance sensor shall be used for obstacle detection. The sensor shall detect obstacles at a maximum distance of at least 10 cm. | Confirmed, sensed obstacles up to 15cm. Video in "validation" folder, shows tape measure and logged output to terminal. |
|        |                                                                                                                                    |                                                                                                                         |

### 4. Conclusion


## References

