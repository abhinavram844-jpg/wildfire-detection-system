# 🔥 Wildfire Detection System

A multidisciplinary early-warning system that combines **computer vision, machine learning, environmental sensors, and embedded systems** to detect potential wildfires and alert authorities.

<p align="center">
  <img src="media/lcd_readings.jpg" width="520" alt="Sensor module showing live temperature, humidity and gas readings on an LCD">
</p>

The system has three parts:

| Part | What it does | Status |
|---|---|---|
| 🧠 **AI smoke detection** | A fine-tuned ResNet-18 classifies camera images as **smoke** or **no smoke** | ✅ **96.3% test accuracy** |
| 🌡️ **Environmental sensors** | An Arduino reads temperature, humidity (DHT-22) and smoke/gas levels (MQ-2) and shows them on an LCD | ✅ Built and working |
| 📲 **SMS alerts** | Sends a text message alert through Twilio | ✅ Working as a module |

---

## 🔭 System Architecture

```text
Environmental Sensors (DHT-22, MQ-2)
        ↓
      Arduino UNO ──→ LCD display
        ↓
   Raspberry Pi
      ↙       ↘
Sensor Data   Camera
                 ↓
       AI Smoke Detection (ResNet-18)
                 ↓
            Alert System
                 ↓
         SMS Alert (Twilio)
```

---

## 🧠 Machine Learning Model

The project uses **transfer learning** with a ResNet-18 convolutional neural network pretrained on ImageNet, adapted for binary classification: **smoke** vs **no_smoke**.

- The final fully connected layer is replaced with a 2-class output
- Most of the pretrained network is **frozen**; only the last convolutional block (`layer4`) and the new classification layer are fine-tuned
- Adam optimizer with a smaller learning rate for `layer4` (0.0001) than for the new final layer (0.001)
- Images are resized to 224 × 224
- The dataset is split **80% train / 10% validation / 10% test**, so the test set is never seen during training

### Dataset

The model was trained on the smoke / no-smoke classification images from the **[AI For Mankind Wildfire Smoke Dataset](https://github.com/aiformankind/wildfire-smoke-dataset)**, which is built from public-domain camera images from **[HPWREN](https://hpwren.ucsd.edu/)** (High Performance Wireless Research and Education Network) in Southern California. About 1,350 images were used, split 80 / 10 / 10 into training, validation and test sets.

Credit to **AI For Mankind** and **HPWREN** for making this data available. AI For Mankind's annotated datasets are shared under [CC BY-NC-SA 4.0](https://creativecommons.org/licenses/by-nc-sa/4.0/). The full dataset is not included in this repository; download it from the link above.

### Sample images

The [`samples/`](samples/) folder has 10 example images (5 `smoke`, 5 `no_smoke`) from one HPWREN camera on Big Black Mountain, captured from 40 minutes before a fire started to 39 minutes after. Zoomed in on where the smoke appears:

<p align="center">
  <img src="media/smoke_timeline.jpg" width="100%" alt="The same camera view before ignition and 5, 17 and 39 minutes after, showing smoke growing">
</p>

Early smoke is faint. At 5 minutes it is barely visible to the human eye, and catching it that early is what makes the detection useful.

### Training pipeline

```text
Image Dataset
      ↓
Dataset Splitting (80 / 10 / 10)
      ↓
Train / Validation / Test Sets
      ↓
Image Preprocessing (Resize → 224×224 → Tensor)
      ↓
Fine-Tuned ResNet-18
      ↓
Model Training (5 epochs)
      ↓
Validation
      ↓
Independent Testing
      ↓
Accuracy + Confusion Matrix
      ↓
False Positive Analysis
```

After testing, the script prints the **confusion matrix** and lists every **false positive** (a no-smoke image predicted as smoke), which makes it easy to see what kinds of images confuse the model.

### 📊 Results

The model was trained twice on the same split to check that results are consistent:

| | Run 1 | Run 2 |
|---|---|---|
| Validation accuracy | 95.5% | 95.5% |
| **Test accuracy** | **94.8%** | **96.3%** |

**Confusion matrix (Run 2, 135 unseen test images):**

| | Predicted `no_smoke` | Predicted `smoke` |
|---|---|---|
| **Actual `no_smoke`** (63) | 60 | 3 |
| **Actual `smoke`** (72) | 2 | 70 |

- **97.2% of smoke images detected** (70 of 72). Missed smoke is the costliest mistake for a wildfire system.
- **3 false alarms** out of 63 smoke-free images.

**False positive analysis.** Two images were flagged as smoke in *both* runs: `1563228503_+01380.jpg` and `1564869219_+00000.jpg`. The number in each file name is the time relative to ignition, and both were taken **at or after the fire started** (+0 s and +23 min), even though they are labeled `no_smoke`. Some of these "mistakes" may be early smoke the model caught, which points to label noise in the dataset rather than model errors.

---

## 🌡️ Environmental Sensor Module

| Component | Purpose |
|---|---|
| Arduino UNO | Reads the sensors |
| DHT-22 | Temperature and humidity |
| MQ-2 | Smoke and combustible gas levels (analog reading) |
| 16×2 LCD | Shows live readings |

Every 2 seconds, the Arduino ([`arduino/sensor_readings/sensor_readings.ino`](arduino/sensor_readings/sensor_readings.ino)) reads all the sensors, shows the values on the LCD, and sends them over USB serial at 9600 baud.

- **LCD top row:** `T:23.80C H:55.40%` (temperature and humidity)
- **LCD bottom row:** `MQ-2: 127` (raw gas reading, 0–1023; higher means more smoke or gas)

High temperature, low humidity and a rising MQ-2 value together point to fire conditions, which complements the camera-based detection.

### Wiring

| Component | Pin | Arduino UNO |
|---|---|---|
| DHT-22 | Data | D2 |
| MQ-2 | Analog out (AO) | A0 |
| LCD | RS | D7 |
| LCD | E | D8 |
| LCD | D4 | D9 |
| LCD | D5 | D10 |
| LCD | D6 | D11 |
| LCD | D7 | D12 |

All sensors and the LCD are powered from the Arduino's 5V and GND.

**Libraries:** DHT sensor library (Adafruit) and LiquidCrystal, both installable from the Arduino IDE Library Manager.

---

## 📸 Photos

<table>
  <tr>
    <td align="center"><img src="media/system_overview.jpg" width="260"><br><sub>The full sensor module running</sub></td>
    <td align="center"><img src="media/wiring_top_view.jpg" width="260"><br><sub>Wiring: Arduino UNO, MQ-2, DHT-22 and LCD</sub></td>
    <td align="center"><img src="media/flame_test.jpg" width="260"><br><sub>Flame test with a lighter</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="media/serial_monitor.jpg" width="260"><br><sub>Live readings in the Arduino Serial Monitor</sub></td>
    <td align="center"><img src="media/sensors_breadboard.jpg" width="260"><br><sub>DHT-22 and MQ-2 on the breadboard</sub></td>
    <td align="center"><img src="media/mq2_first_test.jpg" width="260"><br><sub>First MQ-2 sensor test</sub></td>
  </tr>
  <tr>
    <td align="center"><img src="media/arduino_prototyping.jpg" width="260"><br><sub>Early Arduino prototyping</sub></td>
    <td></td>
    <td></td>
  </tr>
</table>

---

## 📁 Project Structure

```text
wildfire-detection-system/
├── arduino/
│   └── sensor_readings/
│       └── sensor_readings.ino   # Reads DHT-22 + MQ-2, shows values on the LCD and over serial
├── src/
│   ├── split_dataset.py      # Splits the dataset into train / validation / test sets
│   ├── wildfire_train.py     # Trains and evaluates the ResNet-18 model
│   ├── predict.py            # Classifies a single image with a confidence score
│   └── SMS.py                # Sends SMS alerts through Twilio
├── samples/                  # 10 example images from the dataset (smoke / no_smoke)
├── media/                    # Photos used in this README
├── .env.example              # Template for Twilio settings (copy to .env)
├── requirements.txt
└── .gitignore
```

The full dataset and `.env` are not included in the repository. The trained model (`wildfire_model.pth`) is available on the [Releases page](https://github.com/abhinavram844-jpg/wildfire-detection-system/releases).

---

## ▶️ Setup and Usage

**1. Install the requirements**
```bash
pip install -r requirements.txt
```

**2. Prepare the dataset.** Put the images in `data/challenge1/smoke/` and `data/challenge1/no_smoke/`, then split them:
```bash
python3 src/split_dataset.py
```

**3. Train the model.** This prints validation accuracy, test accuracy, the confusion matrix and false positives, and saves `wildfire_model.pth`:
```bash
python3 src/wildfire_train.py
```

**Or skip training:** download the trained model `wildfire_model.pth` (Run 2) from the [Releases page](https://github.com/abhinavram844-jpg/wildfire-detection-system/releases) and put it in the main project folder.

**4. Classify an image**
```bash
python3 src/predict.py path/to/image.jpg
```
It prints the predicted class (`smoke` or `no_smoke`) and a confidence score. You can try it on the sample images, for example:
```bash
python3 src/predict.py samples/smoke/smoke_17min_after.jpg
```

**5. Run the sensor module.** Open `arduino/sensor_readings/sensor_readings.ino` in the Arduino IDE, install the two libraries, upload it to the UNO, and open the Serial Monitor at 9600 baud.

**6. Set up SMS alerts.** Copy `.env.example` to `.env`, fill in your Twilio details, then send a test alert:
```bash
cp .env.example .env
python3 src/SMS.py
```

---

## 🔨 Technologies

Python · PyTorch · Torchvision · ResNet-18 · scikit-learn · Twilio · Arduino (C++) · Raspberry Pi

---

## 🔮 Next Steps

- Run the model on the Raspberry Pi with a live camera feed
- Send the Arduino's sensor readings to the Pi over serial
- Combine camera detection and sensor readings into one decision
- Trigger the SMS alert automatically when fire conditions are detected
