#include "Arduino.h"
#include "pitches.h"

#define RED 5
#define GREEN 4
#define BLUE 3
#define YELLOW 2
#define BUZZER 8
#define REDBUTTON A1
#define GREENBUTTON A4
#define BLUEBUTTON A2
#define YELLOWBUTTON A3

const int MAXLEVEL = 10;
int melody[] = {
    NOTE_C5, NOTE_D5, NOTE_E5, NOTE_F5, NOTE_G5, NOTE_A5, NOTE_B5, NOTE_C6};
int duration = 500; // 500 miliseconds
int sequence[MAXLEVEL];
int level = 1;
bool gameStart = false;

void setup()
{
  randomSeed(millis());
  pinMode(REDBUTTON, INPUT_PULLUP);
  pinMode(GREENBUTTON, INPUT_PULLUP);
  pinMode(BLUEBUTTON, INPUT_PULLUP);
  pinMode(YELLOWBUTTON, INPUT_PULLUP);

  pinMode(RED, OUTPUT);
  pinMode(GREEN, OUTPUT);
  pinMode(BLUE, OUTPUT);
  pinMode(YELLOW, OUTPUT);

  digitalWrite(RED, LOW);
  digitalWrite(GREEN, LOW);
  digitalWrite(BLUE, LOW);
  digitalWrite(YELLOW, LOW);
}

bool anyButtonPressed()
{
  return digitalRead(REDBUTTON) == LOW ||
         digitalRead(GREENBUTTON) == LOW ||
         digitalRead(BLUEBUTTON) == LOW ||
         digitalRead(YELLOWBUTTON) == LOW;
}

void generateSequence()
{
  for (int i = 0; i < MAXLEVEL; i++)
  {
    sequence[i] = random(2, 6);
  }
}

void startGame()
{
  if (!gameStart && anyButtonPressed())
  {
    gameStart = true;
    level = 1;
    generateSequence();
    delay(300);
  }
}

void playStep(int color)
{
  switch (color)
  {
  case RED:
    digitalWrite(RED, HIGH);
    tone(BUZZER, NOTE_C5, duration);
    delay(duration);
    digitalWrite(RED, LOW);
    break;

  case GREEN:
    digitalWrite(GREEN, HIGH);
    tone(BUZZER, NOTE_D5, duration);
    delay(duration);
    digitalWrite(GREEN, LOW);
    break;

  case BLUE:
    digitalWrite(BLUE, HIGH);
    tone(BUZZER, NOTE_E5, duration);
    delay(duration);
    digitalWrite(BLUE, LOW);
    break;

  case YELLOW:
    digitalWrite(YELLOW, HIGH);
    tone(BUZZER, NOTE_F5, duration);
    delay(duration);
    digitalWrite(YELLOW, LOW);
    break;
  }
  delay(200);
}

void wrongSequence()
{
  tone(BUZZER, NOTE_DS3, 1000);
  delay(1000);
  noTone(BUZZER);

  level = 1;
  gameStart = false;
}

void rightSequence()
{
  tone(BUZZER, NOTE_G5, 300);
  delay(300);
  noTone(BUZZER);

  level++;
  delay(500);
}

void showSequence()
{
  for (int i = 0; i < level; i++)
  {
    playStep(sequence[i]);
  }
}

int waitForButton()
{
  while (true)
  {
    if (digitalRead(REDBUTTON) == LOW)
    {
      delay(200);
      return RED;
    }
    else if (digitalRead(GREENBUTTON) == LOW)
    {
      delay(200);
      return GREEN;
    }
    if (digitalRead(BLUEBUTTON) == LOW)
    {
      delay(200);
      return BLUE;
    }
    if (digitalRead(YELLOWBUTTON) == LOW)
    {
      delay(200);
      return YELLOW;
    }
  }
}

bool getUserSequence()
{
  for (int i = 0; i < level; i++)
  {
    int input = waitForButton();
    playStep(input);

    if (input != sequence[i])
    {
      return false;
    }
  }
  return true;
}

void loop()
{
  startGame();

  if (gameStart)
  {
    showSequence();
    if (getUserSequence())
    {
      rightSequence();
    }
    else
    {
      wrongSequence();
    }

    if (level > MAXLEVEL)
    {
      gameStart = false;
    }
  }
}
