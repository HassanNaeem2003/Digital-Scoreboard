/****************************************************
 * Project: Digital Scoreboard
 * Description: Tracks two player scores with buttons
 * Components:
 * - Arduino Uno
 * - 2 Push Buttons (Player 1 & Player 2)
 * - Push Button (reset)
 * - 16x2 LCD
 ****************************************************/

#include <LiquidCrystal.h>

const int rs = 12, en = 11, d4 = 5, d5 = 4, d6 = 3, d7 = 2;
LiquidCrystal lcd(rs, en, d4, d5, d6, d7);

const int player1Btn = 7;
const int player2Btn = 8;
const int resetBtn = 9;

int score1 = 0;
int score2 = 0;

void setup() {
  Serial.begin(9600);
  lcd.begin(16,2);

  pinMode(player1Btn, INPUT_PULLUP);
  pinMode(player2Btn, INPUT_PULLUP);
  pinMode(resetBtn, INPUT_PULLUP);

  lcd.print("Scoreboard");
  lcd.setCursor(0,1);
  lcd.print("P1:0 P2:0");
}

void loop() {
  // Increment scores
  if(digitalRead(player1Btn) == LOW){
    score1++;
    updateLCD();
    Serial.print("Player 1: "); Serial.println(score1);
    delay(200); // debounce
  }

  if(digitalRead(player2Btn) == LOW){
    score2++;
    updateLCD();
    Serial.print("Player 2: "); Serial.println(score2);
    delay(200);
  }

  // Reset scores
  if(digitalRead(resetBtn) == LOW){
    score1 = 0;
    score2 = 0;
    updateLCD();
    Serial.println("Scores Reset");
    delay(500);
  }
}

void updateLCD(){
  lcd.setCursor(0,0);
  lcd.print("Scoreboard     ");
  lcd.setCursor(0,1);
  lcd.print("P1:");
  lcd.print(score1);
  lcd.print(" P2:");
  lcd.print(score2);
  lcd.print("   ");
}
