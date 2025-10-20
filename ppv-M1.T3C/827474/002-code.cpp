const uint8_t BTN_PIN = 2;
const uint8_t LED_PIN = 13;
const uint8_t SOUND_INPUT_PIN1 = 3;
const uint8_t SOUND_INPUT_PIN2 = 4;
const uint8_t SOUND_OUTPUT_PIN1 = 7;
const uint8_t SOUND_OUTPUT_PIN2 = 8;

volatile uint8_t buttonState = LOW;
volatile bool soundSensor1Active = false;
volatile bool soundSensor2Active = false;

void setup()
{
    pinMode(BTN_PIN, INPUT_PULLUP);
    pinMode(LED_PIN, OUTPUT);
    pinMode(SOUND_INPUT_PIN1, INPUT_PULLUP);
    pinMode(SOUND_INPUT_PIN2, INPUT_PULLUP);
    pinMode(SOUND_OUTPUT_PIN1, OUTPUT);
    pinMode(SOUND_OUTPUT_PIN2, OUTPUT);
    Serial.begin(9600);

    attachInterrupt(digitalPinToInterrupt(BTN_PIN), buttonInterrupt, CHANGE);
    attachInterrupt(digitalPinToInterrupt(SOUND_INPUT_PIN1), soundInput1, CHANGE);
    attachInterrupt(digitalPinToInterrupt(SOUND_INPUT_PIN2), soundInput2, CHANGE);
}

void loop()
{
    // Empty loop
}

void buttonInterrupt()
{
    buttonState = digitalRead(BTN_PIN);

    if (buttonState == HIGH) {
        delay(50); // Debounce delay

        if (digitalRead(BTN_PIN) == HIGH) {
            soundSensor1Active = true;
            soundSensor2Active = false;

            digitalWrite(LED_PIN, HIGH);
            digitalWrite(SOUND_OUTPUT_PIN1, HIGH);
            Serial.println("Sound Sensor 1 is active");

            delay(3000);

            digitalWrite(SOUND_OUTPUT_PIN1, LOW);
            digitalWrite(LED_PIN, HIGH);
            Serial.println("Sound Sensor 1 turned off");

            soundSensor1Active = false;
        }
    }
    else {
        soundSensor1Active = false;
        soundSensor2Active = true;

        digitalWrite(LED_PIN, LOW);
        digitalWrite(SOUND_OUTPUT_PIN2, HIGH);
        Serial.println("Sound Sensor 2 is active");

        delay(3000);

        digitalWrite(SOUND_OUTPUT_PIN2, LOW);
        digitalWrite(LED_PIN, LOW);
        Serial.println("Sound Sensor 2 turned off");

        soundSensor2Active = false;
    }
}


void soundInput1()
{
    if (digitalRead(SOUND_INPUT_PIN1) == HIGH) {
        soundSensor1Active = true;
        digitalWrite(SOUND_OUTPUT_PIN1, HIGH);
        digitalWrite(LED_PIN, HIGH);
        Serial.println("Sound Sensor 1 Input detected.");
    }
    else {
        soundSensor1Active = false;
        digitalWrite(SOUND_OUTPUT_PIN1, LOW);
        digitalWrite(LED_PIN, LOW);
        Serial.println("Sound Sensor 1 Input lost.");
    }
}

void soundInput2()
{
    if (digitalRead(SOUND_INPUT_PIN2) == HIGH) {
        soundSensor2Active = true;
        digitalWrite(SOUND_OUTPUT_PIN2, HIGH);
        digitalWrite(LED_PIN, HIGH);
        Serial.println("Sound Sensor 2 Input detected.");
    }
    else {
        soundSensor2Active = false;
        digitalWrite(SOUND_OUTPUT_PIN2, LOW);
        digitalWrite(LED_PIN, LOW);
        Serial.println("Sound Sensor 2 Input lost.");
    }
}

