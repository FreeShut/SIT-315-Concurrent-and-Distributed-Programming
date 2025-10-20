#include <avr/io.h>
#include <avr/interrupt.h>

const uint8_t BTN_PIN = 2;
const uint8_t LED_PIN = 13;
const uint8_t SOUND_PIN1 = 7;
const uint8_t SOUND_PIN2 = 8;
const uint8_t MOTION_PIN = 4;

volatile bool soundSensor1Active = false;
volatile bool soundSensor2Active = false;
volatile bool motionSensorActive = false;

volatile uint8_t soundSensor1Counter = 0;
volatile uint8_t soundSensor2Counter = 0;

const int TIMER_INTERVAL_MS = 1000;
const uint16_t TIMER_PRESCALER = 1024;

void setup() {
    pinMode(BTN_PIN, INPUT_PULLUP);
    pinMode(LED_PIN, OUTPUT);
    pinMode(SOUND_PIN1, OUTPUT);
    pinMode(SOUND_PIN2, OUTPUT);
    pinMode(MOTION_PIN, INPUT);
    Serial.begin(9600);

    setupPCINT();
    setupTimer();
}

void setupPCINT() {
    PCICR |= (1 << PCIE2);
    PCMSK2 |= (1 << PCINT18);
    PCMSK2 |= (1 << PCINT20);
}

ISR(PCINT2_vect) {
    if (digitalRead(BTN_PIN) == HIGH) {
        digitalWrite(LED_PIN, HIGH);
        soundSensor1Active = true;
        soundSensor1Counter = 0; // Reset 
        Serial.println("LED activated");
    }
    else if (digitalRead(BTN_PIN) == LOW) {
        digitalWrite(LED_PIN, LOW);
        soundSensor1Active = false;
        Serial.println("LED deactivated");
    }

    if (digitalRead(MOTION_PIN) == HIGH) {
        Serial.println("Motion detected by ISR");
    }
}

void setupTimer() {
    cli();
    TCCR1A = 0;
    TCCR1B = (1 << WGM12) | (1 << CS12) | (1 << CS10);
    OCR1A = (F_CPU / TIMER_PRESCALER) * TIMER_INTERVAL_MS / 1000 - 1;
    TIMSK1 |= (1 << OCIE1A);
    sei();
}

ISR(TIMER1_COMPA_vect) {
    digitalWrite(LED_PIN, !digitalRead(LED_PIN));

    if (soundSensor1Active) {
        digitalWrite(SOUND_PIN1, HIGH);
        soundSensor1Counter++;
        if (soundSensor1Counter >= 3) {
            digitalWrite(SOUND_PIN1, LOW);
            soundSensor1Active = false;
            soundSensor2Active = true;
            soundSensor1Counter = 0;
            Serial.println("Phase 1: Sound Sensor 1 activated for 3 seconds");
        }
    }
    else if (soundSensor2Active) {
        digitalWrite(SOUND_PIN2, HIGH);
        soundSensor2Counter++;
        if (soundSensor2Counter >= 10) {
            digitalWrite(SOUND_PIN2, LOW);
            soundSensor2Active = false;
            motionSensorActive = true;
            soundSensor2Counter = 0;
            Serial.println("Phase 2: Sound Sensor 2 activated for 10 seconds");
        }
    }
    else if (motionSensorActive && digitalRead(MOTION_PIN) == HIGH) {
        Serial.println("Motion detected");
        motionSensorActive = false;
        Serial.println("Phase 2: Motion sensor deactivated");
    }
}

void loop() {
    // Empty loop
}
