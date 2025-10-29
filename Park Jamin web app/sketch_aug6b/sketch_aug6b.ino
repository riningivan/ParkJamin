// Parking Sensor for Spot 1
// Uses HC-SR04 Ultrasonic Sensor
// Occupied when <15cm, Free when >=15cm

const int trigPin = 9;    // Trigger pin
const int echoPin = 10;   // Echo pin
const int ledPin = 13;    // Built-in LED (optional)

// Parking spot configuration
const int spotNumber = 1;
const int maxDistance = 200; // Maximum distance to consider (in cm)
const int occupiedThreshold = 15; // NEW THRESHOLD: Occupied if <15cm

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(ledPin, OUTPUT);
  
  Serial.begin(9600);
  while (!Serial) {
    ; // wait for serial port to connect
  }
  
  digitalWrite(ledPin, LOW);
}

void loop() {
  // Measure distance
  long duration, distance;
  
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);
  
  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2; // Convert to cm
  
  // Validate distance reading
  if (distance <= 0 || distance > maxDistance) {
    distance = maxDistance; // Treat as maximum distance if invalid
  }
  
  // Determine status (Occupied if <15cm, Free if >=15cm)
  String status;
  if (distance < occupiedThreshold) {  // Changed to strict <15
    status = "Occupied";
    digitalWrite(ledPin, HIGH); // Turn on LED when occupied
  } else {
    status = "Free";
    digitalWrite(ledPin, LOW); // Turn off LED when free
  }
  
  // Send data to serial port
  Serial.print("Spot");
  Serial.print(spotNumber);
  Serial.print(":");
  Serial.print(status);
  Serial.print(":");
  Serial.print(distance);
  Serial.println(); // End of message
  
  delay(750); // Update every 0.5 seconds
}