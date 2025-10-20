
//Pin number for the button.
//Pin number for the LED.
const uint8_t BTN_PIN = 2;
const uint8_t LED_PIN = 13;

//Variable to store the previous state of the button and LED.
uint8_t buttonPrevState = LOW;
uint8_t ledState = LOW;

//Set up the function.
void setup()
{
  //Set the button pin as an input.
  pinMode(BTN_PIN, INPUT_PULLUP);
  //Set the LED pin as an output
  pinMode(LED_PIN, OUTPUT);
  //Begin serial communication with the computer at 9600 baud rate.
  Serial.begin(9600);
}

void loop()
{
  // Read the current state.
  uint8_t buttonState = digitalRead(BTN_PIN);
  
  //Print the button state, buttonPrevState, ledState to the serial monitor.
  Serial.print(buttonState);
  Serial.print(buttonPrevState);
  Serial.print(ledState);
  Serial.println("");
  
  
  //Check if the button state is different from the previous button state.
  if(buttonState != buttonPrevState)
  {
    ledState = !ledState;
    digitalWrite(LED_PIN, ledState);
  }
  
  buttonPrevState = buttonState;
    
  //to avoid rapid toggling of the LED.
  delay(500);
}