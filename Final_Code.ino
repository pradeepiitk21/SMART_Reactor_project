#include <Adafruit_AS7341.h>
#include <AccelStepper.h>
// Create an instance of AS7341 and AccelStepper
Adafruit_AS7341 as7341;

// Define stepper motor control pins
#define STEP_PIN 6
#define DIR_PIN 9
AccelStepper stepper(AccelStepper::DRIVER, STEP_PIN, DIR_PIN);

// Define RGB LED control pins
int redPin = 5;
int greenPin = 4;
int bluePin = 3;

// Timing variables for non-blocking sensor reading
unsigned long previousMillis = 0;
const long interval = 10000; // Interval to read sensor (in milliseconds)

void setup() {
  // Initialize RGB LED pins as OUTPUT
  pinMode(redPin, OUTPUT);              
  pinMode(greenPin, OUTPUT);
  pinMode(bluePin, OUTPUT);

  // Set the initial color to white
  setColor(255,255,255); // White Color

  // Set the direction pin as output for stepper motor
  pinMode(DIR_PIN, OUTPUT);  

  // Set the initial direction of rotation
  digitalWrite(DIR_PIN, HIGH); // Set to HIGH for one direction (e.g., clockwise)
  // digitalWrite(DIR_PIN, LOW);  // Uncomment to set to LOW for the opposite direction (e.g., counterclockwise)

  stepper.setMaxSpeed(5000); // Set maximum speed in steps per second
  stepper.setSpeed(5000);    // Set initial speed

  Serial.begin(9600);

  // Wait for communication with the host computer serial monitor
  while (!Serial) {
    delay(1);
  }
  
  // Initialize AS7341 sensor
  if (!as7341.begin()){
    Serial.println("Could not find AS7341");
    while (1) { delay(10); }
  }

  // Configure AS7341 settings
  as7341.setATIME(100);       // Set integration time
  as7341.setASTEP(999);       // Set step size
  as7341.setGain(AS7341_GAIN_256X); // Set gain
}

void loop() {
  // Run the stepper motor in a separate loop
  motorLoop();

  // Periodically read sensor data
  unsigned long currentMillis = millis();
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;
    sensorLoop();
  }
}

void motorLoop() {
  // Run the stepper motor at constant speed
  stepper.runSpeed();
}

void sensorLoop() {
  // Read all channels from AS7341 sensor
  if (!as7341.readAllChannels()){
    Serial.println("Error reading all channels!");
    return;
  }

  // Print out the values for each channel
  Serial.print("F1 415nm : ");
  Serial.println(as7341.getChannel(AS7341_CHANNEL_415nm_F1));
  Serial.print("F2 445nm : ");
  Serial.println(as7341.getChannel(AS7341_CHANNEL_445nm_F2));
  Serial.print("F3 480nm : ");
  Serial.println(as7341.getChannel(AS7341_CHANNEL_480nm_F3));
  Serial.print("F4 515nm : ");
  Serial.println(as7341.getChannel(AS7341_CHANNEL_515nm_F4));
  Serial.print("F5 555nm : ");
  Serial.println(as7341.getChannel(AS7341_CHANNEL_555nm_F5));
  Serial.print("F6 590nm : ");
  Serial.println(as7341.getChannel(AS7341_CHANNEL_590nm_F6));
  Serial.print("F7 630nm : ");
  Serial.println(as7341.getChannel(AS7341_CHANNEL_630nm_F7));
  Serial.print("F8 680nm : ");
  Serial.println(as7341.getChannel(AS7341_CHANNEL_680nm_F8));

  Serial.print("Clear    : ");
  Serial.println(as7341.getChannel(AS7341_CHANNEL_CLEAR));

  Serial.print("Near IR  : ");
  Serial.println(as7341.getChannel(AS7341_CHANNEL_NIR));

  Serial.println("");
}

// Function to set the RGB LED color
void setColor(int redValue, int greenValue, int blueValue) {
  analogWrite(redPin, redValue);
  analogWrite(greenPin, greenValue);
  analogWrite(bluePin, blueValue);
}

