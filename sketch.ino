#define DO_PIN 4  // ESP32's pin GPIO16 connected to DO pin of the MQ2 sensor

void setup() {
  // initialize serial communication
  Serial.begin(115200);
  // initialize the ESP32's pin as an input
  pinMode(DO_PIN, INPUT);

  Serial.println("Warming up the MQ2 sensor");
  delay(2000);  // wait for the MQ2 to warm up
}

void loop() {
  int gasState = digitalRead(DO_PIN);
if (gasState == HIGH)
    Serial.println("The gas is not present");
  else
    Serial.println("The gas is present");

  delay(500);  // wait half a second, so the Serial Monitor is easy to read
}
