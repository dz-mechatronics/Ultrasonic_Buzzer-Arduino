# Ultrasonic_Buzzer-Arduino
Distance measurement using an ultrasonic sensor with Arduino and buzzer response.
# Ultrasonic Sensor with Buzzer (Arduino)

##  Description
This Arduino project measures distance using an HC-SR04 ultrasonic sensor and provides buzzer feedback.  
The buzzer sound changes dynamically depending on the measured distance:
- **≤ 5 cm:** Continuous alarm (danger zone)  
- **5–50 cm:** Beeping with variable speed (closer = faster beeps)  
- **> 50 cm:** No sound (safe zone)  

##  Components
- Arduino UNO  
- HC-SR04 Ultrasonic Sensor  
- Active Buzzer  
- Jumper wires  
- Breadboard  

How It Works
The ultrasonic sensor sends a pulse and measures the echo time.
Arduino calculates the distance using the formula:
Distance=duration×0.0343/2
The buzzer reacts according to the distance range:
Danger zone: continuous alarm
Warning zone: variable beeping speed
Safe zone: silence

## Circuit Connections
| Component | Arduino Pin |
|-----------|-------------|
| HC-SR04 VCC | 5V |
| HC-SR04 GND | GND |
| HC-SR04 TRIG | 7 |
| HC-SR04 ECHO | 6 |
| Buzzer + | 8 |
| Buzzer - | GND |

## Code

const int trigPin = 7;
const int echoPin = 6;
const int buzzerPin = 8;

long sure;
int mesafe;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  sure = pulseIn(echoPin, HIGH);
  mesafe = sure * 0.0343 / 2;

  if (mesafe > 100 || mesafe <= 0) {
    mesafe = 100;
  }

  Serial.print("Mesafe: ");
  Serial.print(mesafe);
  Serial.println(" cm");

  if (mesafe <= 5) {
    tone(buzzerPin, 1000);
  } else if (mesafe > 5 && mesafe <= 50) {
    int beklemeSuresi = mesafe * 10;
    tone(buzzerPin, 1000);
    delay(50);
    noTone(buzzerPin);
    delay(beklemeSuresi);
  } else {
    noTone(buzzerPin);
    delay(100);
  }
}
