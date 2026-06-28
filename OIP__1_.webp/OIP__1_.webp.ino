// LDR sensors in four directions
int ldrTL = A0;   // Top Left
int ldrTR = A1;   // Top Right
int ldrBL = A2;   // Bottom Left
int ldrBR = A3;   // Bottom Right

// Motor X-axis control pins
int xEn  = 5;     // Speed control (PWM)
int xIn1 = 8;     // Direction 1
int xIn2 = 9;     // Direction 2

// Motor Y-axis control pins
int yEn  = 6;     // Speed control (PWM)
int yIn3 = 10;    // Direction 1
int yIn4 = 11;    // Direction 2

// Minimum difference required to move the motors
int threshold = 80;

// Base speed (not used but kept for reference)
int baseSpeed = 150;

void setup()
{
  // Set X-axis pins as output
  pinMode(xEn, OUTPUT);
  pinMode(xIn1, OUTPUT);
  pinMode(xIn2, OUTPUT);

  // Set Y-axis pins as output
  pinMode(yEn, OUTPUT);
  pinMode(yIn3, OUTPUT);
  pinMode(yIn4, OUTPUT);

  // Start serial communication
  Serial.begin(9600);
}

void loop()
{
  // Read LDR sensor values
  int tl = analogRead(ldrTL);
  int tr = analogRead(ldrTR);
  int bl = analogRead(ldrBL);
  int br = analogRead(ldrBR);

  // Calculate light intensity Left vs Right
  int left  = (tl + bl) / 2;
  int right = (tr + br) / 2;

  // Calculate light intensity Top vs Bottom
  int top    = (tl + tr) / 2;
  int bottom = (bl + br) / 2;

  // Control X-axis movement (Left - Right)
  if (abs(left - right) > threshold)
  {
    int diffX = abs(left - right); // Light difference
    int speedX = map(diffX, threshold, 500, 120, 255); // Convert difference to speed

    if (left > right)
    {
      moveXLeft(speedX);   // Move toward the light (left)
    }
    else
    {
      moveXRight(speedX);  // Move toward the light (right)
    }
  }
  else
  {
    stopX();  // No movement needed
  }

  // Control Y-axis movement (Up - Down)
  if (abs(top - bottom) > threshold)
  {
    int diffY = abs(top - bottom); // Light difference
    int speedY = map(diffY, threshold, 500, 120, 255);

    if (top > bottom)
    {
      moveYUp(speedY);   // Move upward toward the light
    }
    else
    {
      moveYDown(speedY); // Move downward toward the light
    }
  }
  else
  {
    stopY();  // No movement needed
  }

  delay(50); // Short delay for stability
}

// X-axis movement functions
void moveXLeft(int speed)
{
  digitalWrite(xIn1, HIGH);
  digitalWrite(xIn2, LOW);
  analogWrite(xEn, speed);
}

void moveXRight(int speed)
{
  digitalWrite(xIn1, LOW);
  digitalWrite(xIn2, HIGH);
  analogWrite(xEn, speed);
}

void stopX()
{
  digitalWrite(xIn1, LOW);
  digitalWrite(xIn2, LOW);
  analogWrite(xEn, 0);
}

// Y-axis movement functions
void moveYUp(int speed)
{
  digitalWrite(yIn3, HIGH);
  digitalWrite(yIn4, LOW);
  analogWrite(yEn, speed);
}

void moveYDown(int speed)
{
  digitalWrite(yIn3, LOW);
  digitalWrite(yIn4, HIGH);
  analogWrite(yEn, speed);
}

void stopY()
{
  digitalWrite(yIn3, LOW)
  digitalWrite(yIn4, LOW);
  analogWrite(yEn, 0);
}
