const int ledPin = 26;
const int buttonPin = 14;

bool ledState = LOW;

int previousReading = HIGH;
int stableButtonState = HIGH;

unsigned long lastDebounceTime = 0;
const unsigned long debounceDelay = 50;

void setup() {
    pinMode(26, OUTPUT);
    pinMode(14, INPUT_PULLUP);
    digitalWrite(ledPin, ledState);
    Serial.begin(115200);
}

void loop() {
    int reading = digitalRead(buttonPin);
    unsigned long now = millis();
    if (reading != previousReading) {
        lastDebounceTime = now;
    }
    if (now - lastDebounceTime >= debounceDelay) {
        if (reading != stableButtonState) {
          stableButtonState = reading;
              if (stableButtonState == LOW) {
                  ledState = !ledState;
                  digitalWrite(ledPin, ledState);
                  Serial.println("pressed");
              }
        }
    }
    previousReading = reading;
}
