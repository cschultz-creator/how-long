#include <Adafruit_NeoPixel.h>
#include <Servo.h>

#define PIN 9
#define NUMPIXELS 16

Servo servo1;
Servo servo2;
Servo servo3;

Adafruit_NeoPixel pixels(NUMPIXELS, PIN, NEO_GRB + NEO_KHZ800);

const int trigPin = 12;
const int echoPin = 11;

bool ledsOn = false;

unsigned long detectionStart = 0;
bool timingObject = false;
bool rainbowPlayed = false;

long microsecondsToInches(long microseconds) {
return microseconds / 74 / 2;
}

void rainbowCycle(unsigned long durationMs) {

unsigned long startTime = millis();

while (millis() - startTime < durationMs) {

for (long firstPixelHue = 0; firstPixelHue < 65536 && millis() - startTime < durationMs;firstPixelHue += 256) {

  for (int i = 0; i < pixels.numPixels(); i++) {

    int pixelHue = firstPixelHue + (i * 65536L / pixels.numPixels());
    pixels.setPixelColor(i, pixels.gamma32(pixels.ColorHSV(pixelHue)));

  }

  pixels.show();
  delay(20);
}

}

pixels.fill(pixels.Color(255, 255, 255));
pixels.show();
}

void setup() {

Serial.begin(9600);

pinMode(trigPin, OUTPUT);
pinMode(echoPin, INPUT);

pixels.begin();
pixels.setBrightness(10);
pixels.clear();
pixels.show();

servo1.attach(2);
servo2.attach(3);
servo3.attach(4);

servo1.write(0);
servo2.write(0);
servo3.write(0);
}

void loop() {

long duration;
long inches;

digitalWrite(trigPin, LOW);
delayMicroseconds(5);

digitalWrite(trigPin, HIGH);
delayMicroseconds(10);

digitalWrite(trigPin, LOW);

duration = pulseIn(echoPin, HIGH, 30000);

if (duration == 0) {
delay(100);
return;
}

inches = microsecondsToInches(duration);

Serial.print(inches);
Serial.println(" in");

if (inches < 18) {

if (!ledsOn) {

  pixels.fill(pixels.Color(255, 255, 255));
  pixels.show();

  servo1.write(70);
  delay(50);

  servo2.write(70);
  delay(50);

  servo3.write(70);

  ledsOn = true;
}

if (!timingObject) {
  detectionStart = millis();
  timingObject = true;
}

if (!rainbowPlayed &&
    millis() - detectionStart >= 10000) {

  servo1.detach();
  servo2.detach();
  servo3.detach();

  rainbowCycle(5000);

  servo1.attach(2);
  servo2.attach(3);
  servo3.attach(4);

  servo1.write(70);
  servo2.write(70);
  servo3.write(70);

  rainbowPlayed = true;
}

} else {

if (ledsOn) {

  pixels.clear();
  pixels.show();

  servo1.write(0);
  delay(50);

  servo2.write(0);
  delay(50);

  servo3.write(0);

  ledsOn = false;
}

timingObject = false;
rainbowPlayed = false;

}

delay(100);
}

