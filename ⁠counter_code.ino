//  1st 7-SEG DISPLAY (Tens) 
int dataPin2 = 4;
int clockPin2 = 2;
int latchPin2 = 3;

//  2nd 7-SEG DISPLAY (Units) 
int dataPin1 = 8;
int clockPin1 = 9;
int latchPin1 = 10;

//  BUTTONS 
int incButton = 6;
int decButton = 7;

int count = 0;

// Debounce
unsigned long lastPressTime = 0;
int debounceDelay = 400;

// Segment patterns
byte digits[10] = 
{
  B01111110, // 0
  B00001100, // 1
  B10110110, // 2
  B10011110, // 3
  B11001100, // 4
  B11011010, // 5
  B11111010, // 6
  B00001110, // 7
  B11111110, // 8
  B11011110  // 9
};

void setup() 
{
  pinMode(dataPin1, OUTPUT);
  pinMode(clockPin1, OUTPUT);
  pinMode(latchPin1, OUTPUT);
  pinMode(dataPin2, OUTPUT);
  pinMode(clockPin2, OUTPUT);
  pinMode(latchPin2, OUTPUT);
  pinMode(incButton, INPUT_PULLUP);
  pinMode(decButton, INPUT_PULLUP);
}

void loop() 
{
  //  BUTTON HANDLING 
  if (millis() - lastPressTime > debounceDelay) 
  {
    if (digitalRead(incButton) == LOW) 
    {
      count++;
      if (count > 99)   // if count goes to 99+
      {
        count = 0;   // wrap 99+ to 0
      }  
      lastPressTime = millis();
    }

    if (digitalRead(decButton) == LOW) 
    {
      count--;
      if (count < 0)  // if count goes to -ive
      {
        count = 0;   // wrap -ive to 0
      }
      lastPressTime = millis();
    }
  }

  int tens = count / 10;
  int units = count % 10;

  displayDigit(dataPin1, clockPin1, latchPin1, digits[units]);
  displayDigit(dataPin2, clockPin2, latchPin2, digits[tens]);
}

// DISPLAY FUNCTION 
void displayDigit(int dataPin, int clockPin, int latchPin, byte val) 
{
  digitalWrite(latchPin, LOW);
  shiftOut(dataPin, clockPin, MSBFIRST, val);
  digitalWrite(latchPin, HIGH);
}
