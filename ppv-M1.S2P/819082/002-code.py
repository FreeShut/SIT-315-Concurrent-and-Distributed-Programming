const uint8_t BTN_PIN = 2;
const uint8_t LED_PIN = 13;

void setup()
{
  pinMode(BTN_PIN, INPUT_PULLUP);
  pinMode(LED_PIN, OUTPUT);
  Serial.begin(9600);
}

void loop()
{
  uint8_t buttonState = digitalRead(BTN_PIN);
  
  // Print the state
  Serial.print(buttonState);
  Serial.print(ledState);
  Serial.println("");
  
  if (buttonState != digitalRead(BTN_PIN))
  {
    digitalWrite(LED_PIN, ledState = !ledState);
  }
    
  delay(500);
}
