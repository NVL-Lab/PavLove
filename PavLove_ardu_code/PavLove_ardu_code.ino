const int valvePin = 9;
const int ledPin = 11;

unsigned long openTime = 115;

bool abortProtocol = false;

void setup() {

    pinMode(valvePin, OUTPUT);
    pinMode(ledPin, OUTPUT);
    pinMode(LED_BUILTIN, OUTPUT);
    digitalWrite(valvePin, LOW);
    digitalWrite(LED_BUILTIN, LOW);
    digitalWrite(ledPin, LOW);
    Serial.begin(115200);
    delay(200);
}

void open(unsigned long duration) {
  digitalWrite(LED_BUILTIN, HIGH); //this is to troubleshoot the valve. it turns the led on and off for opening time
  digitalWrite(valvePin, HIGH);
  unsigned long startTime = millis();

  while (millis() - startTime < duration) {
    // checking if the protocol needs a stop
    if (Serial.available() > 0) {
      char c = Serial.read();
      if (c == 'x') {   
        abortProtocol = true;
        break;
      }
    }
  }
  digitalWrite(LED_BUILTIN, LOW);
  digitalWrite(valvePin, LOW);
}

void light(unsigned long time) {
  digitalWrite(ledPin, HIGH);
  unsigned long startTime = millis();

  while (millis() - startTime < time) {
    // checking if the protocol needs a stop
    if (Serial.available() > 0) {
      char c = Serial.read();
      if (c == 'x') {   
        abortProtocol = true;
        break;
      }
    }
  }
  digitalWrite(ledPin, LOW);
}

void loop() {
  // put your main code here, to run repeatedly:
    if (Serial.available() > 0) {

        char c = Serial.read();

        // protocol flash
        if (c == 'f') {
          light(150);
        }
        // protocol 1
        else if (c == '1') {
            open(openTime);
        }
        // protocol 2
        else if (c == '2') {
            open(2000000);
        }
        // protocol 3
        else if (c == '3') {
            abortProtocol = false; // reset abort at the start
            for (int i = 0; i < 300; i++) {
                if (abortProtocol) break;   // stop if aborted
                open(openTime);

        unsigned long waitUntil = millis() + 200;
        while (millis() < waitUntil) {
            if (Serial.available() > 0) {
                char d = Serial.read();
                if (d == 'x') {   // abort signal
                    abortProtocol = true;
                    break;       // break the while loop
                }
            }
        }
        if (abortProtocol) break;     // break the for loop if aborted
    }
}
    else if (c == 'x') {
      abortProtocol = true;
        }
    }
} 