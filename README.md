# ESP32 plant monitoring and automatic watering

[Controller sketch](Smart_plant_monitoring.ino)

An ESP32 reads a soil moisture sensor, a DHT11 and a water-level sensor every two seconds. It sends measurements to Blynk and controls a pump through an active-low relay.

## Automatic watering

When the soil reading is below 40% and the raw water-level reading is at least 200, the controller can start a timed watering cycle. It evaluates the following rules in order on each successful sensor update.

| Temperature and relative humidity | Pump duration |
| --- | ---: |
| Above 30 °C and below 40% RH | 30 s |
| Otherwise, above 25 °C and below 50% RH | 20 s |
| All other readings | 10 s |

The sketch maps a raw soil reading of 4095 to 0% and 0 to 100%. These are estimates. Check the mapping and water-level threshold with the installed sensors. The program always reads GPIO 35, so leaving that input disconnected makes the automatic water-level check unreliable.

## Manual override and limitations

- Switching V1 on starts the pump immediately and bypasses both the automatic timer and the low-water check. Switching V1 off stops the pump and releases the override.
- In automatic mode, a raw water-level reading below 200 stops the pump on the next valid update.
- A failed DHT11 reading skips the control update, including the timer and water-level checks. The pump can remain on longer than intended.
- If the soil still reads dry after a cycle, another cycle can start on the next update. There is no soak delay.

## Wiring and Blynk data streams

| Signal | ESP32 pin | Blynk pin | Value |
| --- | --- | --- | --- |
| Humidity | GPIO 14, DHT11 | V0 | % RH |
| Pump command and status | GPIO 26 | V1 | 1 on, 0 off |
| Soil moisture | GPIO 34 | V2 | Estimated % |
| Temperature | GPIO 14, DHT11 | V3 | °C |
| Water level | GPIO 35 | V4 | Raw ADC count |

## Setup

1. Open the sketch in Arduino IDE with the ESP32 board package, Blynk and DHT libraries installed.
2. Create the five Blynk data streams above and configure V1 as a switch.
3. Set the template ID, template name, device token and Wi-Fi credentials in your local copy. Keep credentials out of public commits.
4. Upload the sketch and open Serial Monitor at 115200 baud. Compare the dry and wet readings before selecting thresholds.

## Possible improvements

Apply a maximum runtime and water-level check in both modes, stop the pump on sensor failure and add a delay between watering cycles.
