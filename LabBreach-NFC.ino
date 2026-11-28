#include <M5Unified.h>
#include <M5UnitUnified.h>
#include <M5UnitUnifiedNFC.h>
#include <Wire.h>
#include <vector>
#include <esp_random.h>
#include <Preferences.h>

using namespace m5::nfc::a;

auto& d = M5.Display;
m5::unit::UnitUnified Units;
m5::unit::UnitNFC unit{};
m5::nfc::NFCLayerA nfc_a{ unit };

M5Canvas canvas(&d);

struct Card {
  String uid;
  String name;
};

Card cards[] = {  // card stuff and ids
  { "E9A764C4", "Aloe" },
  { "0AC616E3", "Honey" },
  { "36B96FBF", "Lemon" },
  { "968A38BD", "Salt" },
  { "46904CBF", "Wax" }
};

bool added[5] = { false, false, false, false, false };
// globals
unsigned long startTime;
int timeLimit = 60000;
bool gameOver = false;
bool won = false;
int step = 0;
int counts[5] = { 0, 0, 0, 0, 0 };
int needed[5] = { 2, 1, 3, 2, 1 };
String popName = "";
unsigned long popTime = 0;
bool started = false;
int setupStep = 0;
unsigned long endTime;
unsigned long winTime = 0;
Preferences prefs;
unsigned long bestTime = 0;
unsigned long wrongTime = 0;

void drawIntro() {  // intro page
  canvas.fillScreen(WHITE);
  canvas.fillCircle(215, 15, 12, RED);
  canvas.fillCircle(228, 28, 8, RED);
  canvas.setTextColor(RED);
  canvas.setTextSize(2);
  canvas.setCursor(35, 8);
  canvas.println("SAVE THE LAB!");
  canvas.setTextSize(1);
  canvas.setTextColor(BLACK);
  canvas.setCursor(10, 40);
  canvas.println("Evil goo is taking over!");
  canvas.setCursor(10, 54);
  canvas.println("Tap the glowing ingredient");
  canvas.setCursor(10, 66);
  canvas.println("the right number of times.");
  canvas.setCursor(10, 82);
  canvas.println("Finish all 5 to make the CURE");
  canvas.setCursor(10, 94);
  canvas.println("before the goo infects the whole lab!");
  canvas.setCursor(10, 110);
  canvas.println("Wrong Card = Goo spreads more");
  canvas.setCursor(10, 124);
  canvas.println("Tap a card to start");
}

void drawItem(int i) {
  int cx = i * 48 + 24;
  if (i == 0) {  // aloe
    canvas.fillRect(cx - 8, 104, 16, 3, 0xB328);
    canvas.fillRect(cx - 7, 107, 14, 6, 0xB328);
    canvas.fillTriangle(cx - 2, 105, cx + 2, 105, cx, 94, GREEN);
    canvas.fillTriangle(cx - 2, 105, cx + 1, 105, cx - 8, 98, GREEN);
    canvas.fillTriangle(cx - 1, 105, cx + 2, 105, cx + 8, 98, GREEN);
  } else if (i == 1) {  /// honeyyy
    canvas.fillRect(cx - 5, 95, 10, 4, YELLOW);
    canvas.fillRect(cx - 7, 99, 14, 13, ORANGE);
    canvas.fillRect(cx - 5, 101, 2, 9, WHITE);
  } else if (i == 2) {  //lemon
    canvas.fillEllipse(cx, 104, 10, 7, YELLOW);
    canvas.fillCircle(cx - 10, 104, 2, YELLOW);
    canvas.fillCircle(cx + 10, 104, 2, YELLOW);
    canvas.fillTriangle(cx - 1, 98, cx + 5, 94, cx + 2, 99, GREEN);
    canvas.fillCircle(cx - 3, 101, 2, WHITE);
  } else if (i == 3) {  // salt
    canvas.fillRect(cx - 4, 95, 8, 4, WHITE);
    canvas.fillCircle(cx - 2, 97, 1, BLACK);
    canvas.fillCircle(cx + 2, 97, 1, BLACK);
    canvas.fillRect(cx - 6, 99, 12, 14, WHITE);
    canvas.drawRect(cx - 6, 99, 12, 14, BLACK);
    canvas.setTextColor(BLACK);
    canvas.setCursor(cx - 2, 103);
    canvas.print("S");
  } else if (i == 4) {  // wax
    canvas.fillRect(cx - 4, 101, 8, 12, WHITE);
    canvas.fillRect(cx + 4, 101, 2, 5, WHITE);
    canvas.drawLine(cx, 101, cx, 98, BLACK);
    canvas.drawCircle(cx, 94, 6, YELLOW);
    canvas.fillTriangle(cx - 3, 98, cx + 3, 98, cx, 90, ORANGE);
    canvas.fillCircle(cx, 95, 2, YELLOW);
  }
}

void drawSetup() {
  canvas.fillScreen(WHITE);
  canvas.setTextColor(BLACK);
  canvas.setTextSize(2);
  canvas.setCursor(10, 20);
  canvas.println("CARD SETUP");
  canvas.setTextSize(1);
  canvas.setCursor(10, 55);
  canvas.print("Tap your ");
  canvas.print(cards[setupStep].name);
  canvas.println(" card");
  canvas.setCursor(10, 75);
  canvas.print("Card: ");
  canvas.print(setupStep);
  canvas.println(" of 5");
  canvas.setCursor(10, 95);
  canvas.println("Any RFID card works!");
}

void drawLab() {
  if (setupStep < 5) {
    drawSetup();
    return;
  }
  if (!started) {
    drawIntro();
    return;
  }
  canvas.fillRect(0, 0, 240, 85, WHITE);
  unsigned long elapsed = millis() - startTime;
  int gooHeight = (elapsed * 85) / timeLimit;
  if (gooHeight > 85) gooHeight = 85;
  if (gooHeight > 4) {
    for (int x = 4; x < 244; x += 13) {
      int r = 7 + (x * 7) % 5;
      int dy = (x * 3) % 5 - 2;
      canvas.fillCircle(x, gooHeight + dy, r, RED);
    }
    int drip1 = 10 + (millis() / 250) % 8;  // gooo
    int drip2 = 14 + (millis() / 350) % 6;
    canvas.fillRect(50, gooHeight, 6, drip1, RED);
    canvas.fillCircle(53, gooHeight + drip1, 4, RED);
    canvas.fillRect(170, gooHeight, 6, drip2, RED);
    canvas.fillCircle(173, gooHeight + drip2, 4, RED);
    canvas.fillCircle(40, gooHeight / 2, 4, 0x8800);
    canvas.fillCircle(120, gooHeight / 3, 3, 0x8800);
    canvas.fillCircle(200, gooHeight / 2, 5, 0x8800);
  }
  canvas.fillRect(0, 0, 240, gooHeight, RED);
  canvas.fillRect(0, 85, 240, 50, 0x6C75);
  for (int i = 0; i < 5; i++) {
    if (i == step) {
      canvas.drawRect(i * 48 + 2, 90, 44, 40, YELLOW);
      canvas.drawRect(i * 48 + 3, 91, 42, 38, YELLOW);
    } else {
      canvas.drawRect(i * 48 + 2, 90, 44, 40, WHITE);
    }
  }
  for (int i = 0; i < 5; i++) {
    drawItem(i);
  }
  canvas.setTextColor(BLACK);
  for (int i = 0; i < 5; i++) {
    if (added[i]) {
      canvas.setTextColor(GREEN);
    } else {
      canvas.setTextColor(WHITE);
    }
    canvas.setCursor(i * 48 + 13, 118);
    canvas.println(cards[i].name);
  }
  bool cureMade = added[0] && added[1] && added[2] && added[3] && added[4];

  int doneCount = 0;
  for (int i = 0; i < 5; i++) {
    if (added[i]) doneCount++;
  }   
  canvas.setTextColor(BLACK);
  canvas.setCursor(5, 10);
  canvas.print("Cure: ");
  canvas.print(doneCount);
  canvas.print("/5");
  int secsLeft = 0;
  if (elapsed < timeLimit) {
    secsLeft = (timeLimit - elapsed) / 1000;
  }
  canvas.setTextColor(BLACK, WHITE);
  canvas.setCursor(205, 10);
  canvas.print(secsLeft);
  canvas.println("s");
  if (step < 5) {
    canvas.setCursor(5, 60);
    canvas.setTextColor(BLACK, WHITE);
    canvas.print("Add: ");
    canvas.print(cards[step].name);
    canvas.print(" ");
    canvas.print(counts[step]);
    canvas.print("/");
    canvas.println(needed[step]);
  }
  if (popName != "" && millis() - popTime < 1000) {
    int popW = popName.length() * 12;
    int popX = 120 - popW / 2;
    canvas.fillRoundRect(popX - 8, 24, popW + 16, 26, 8, BLACK);
    canvas.setTextColor(GREEN);
    canvas.setTextSize(2);
    canvas.setCursor(popX, 30);
    canvas.print(popName);
    canvas.setTextSize(1);
  }
  if (millis() - wrongTime < 300) { // wrong flash    
    canvas.drawRect(0, 0, 240, 135, RED);
    canvas.drawRect(1, 1, 238, 131, RED);
    canvas.drawRect(2, 2, 236, 131, RED);
  }  
  if (gameOver) {
    if (won) {
      canvas.fillScreen(WHITE);
      canvas.drawRect(116, 18, 8, 16, BLACK);
      canvas.drawTriangle(104, 58, 136, 58, 120, 34, BLACK);
      canvas.fillTriangle(110, 56, 130, 56, 120, 42, GREEN);
      canvas.fillCircle(118, 50, 2, WHITE);
      canvas.fillCircle(124, 53, 1, WHITE);
      canvas.fillRect(0, 90, 240, 45, 0x6C75);
      for (int i = 0; i < 5; i++) {
        drawItem(i);
      }
      canvas.setTextColor(BLACK);
      canvas.setTextSize(2);
      canvas.setCursor(36, 64);
      canvas.println("CURE COMPLETE!");
      canvas.setTextSize(1);
      canvas.setCursor(69, 80);
      canvas.println("You saved the Lab!");
      canvas.setCursor(5, 5);
      canvas.print("Time: ");
      canvas.print(winTime / 1000);
      canvas.println("s");
    } else {
      canvas.fillScreen(RED);
      canvas.fillCircle(30, 110, 22, 0x8800);
      canvas.fillCircle(90, 122, 26, 0x8800);
      canvas.fillCircle(160, 112, 20, 0x8800);
      canvas.fillCircle(215, 120, 24, 0x8800);
      canvas.fillCircle(60, 30, 12, 0x8800);
      canvas.fillCircle(200, 25, 10, 0x8800);
      canvas.setTextColor(WHITE);
      canvas.setTextSize(2);
      canvas.setCursor(18, 50);
      canvas.println("IT TOOK OVER!");
      canvas.setTextSize(1);
      canvas.setCursor(18, 72);
      canvas.println("The lab is lost and soon the world...");
    }
  }
}


void setup() {
  d.setBrightness(50);
  M5.Speaker.setVolume(120);
  prefs.begin("lab", false);
  bestTime = prefs.getULong("best", 0);
  M5.begin();
  canvas.createSprite(240, 135);
  Wire.end();
  auto pin_num_sda = M5.getPin(m5::pin_name_t::port_a_sda);
  auto pin_num_scl = M5.getPin(m5::pin_name_t::port_a_scl);
  Wire.end();
  Wire.begin(pin_num_sda, pin_num_scl, 400000);
  bool unit_ready = Units.add(unit, Wire) && Units.begin();
  if (!unit_ready) {
    d.fillScreen(RED);
    while (true) {
      delay(10000);
    }
  }
  startTime = millis();
  drawLab();
  d.setTextColor(BLACK);
  d.setCursor(5, 60);
  d.println("Tap A Card");
  canvas.pushSprite(0, 0);
}

void pickNext() {
  do {
    step = random(0, 5);
  } while (added[step]);
}

void loop() {
  M5.update();
  Units.update();
  std::vector<PICC> piccs;
  if (nfc_a.detect(piccs)) {
    for (auto&& u : piccs) {
      if (nfc_a.identify(u)) {
        String tapped = u.uidAsString().c_str();
        if (setupStep < 5) {
          bool alreadyUsed = false;
          for (int j = 0; j < setupStep; j++) {
            if (cards[j].uid == tapped) alreadyUsed = true;
          }
          if (!alreadyUsed) {
            cards[setupStep].uid = tapped;
            setupStep++;
          }
        } else {
          for (int i = 0; i < 5; i++) {
            if (cards[i].uid == tapped) {
              if (!started) {
                started = true;
                startTime = millis();
                randomSeed(esp_random());
                for (int j = 0; j < 5; j++) {
                  needed[j] = random(1, 6);
                }
                step = random(0, 5);
              } else if (i == step) {
                counts[i]++;
                startTime += 1000;
                M5.Speaker.tone(880, 80);
                if (counts[i] >= needed[i]) {
                  added[i] = true;
                  popName = cards[i].name;
                  popTime = millis();
                  M5.Speaker.tone(1046, 100);
                  delay(110);
                  M5.Speaker.tone(1568, 150);
                  bool allDone = added[0] && added[1] && added[2] && added[3] && added[4];
                  if (!allDone) {
                    pickNext();
                  }
                }
              } else if (!added[i]) {
                startTime -= 10000;
                wrongTime = millis();
                M5.Speaker.tone(220, 100);
                delay(130);
                M5.Speaker.tone(220, 120);
              }
            }
          }
        }
      }
    }
    nfc_a.deactivate();
  }

  bool cureMade = added[0] && added[1] && added[2] && added[3] && added[4];
  if (started && !gameOver) {
    if (cureMade) {
      won = true;
      gameOver = true;
      endTime = millis();
      winTime = millis() - startTime;
      if (bestTime == 0 || winTime < bestTime) {
        bestTime = winTime;
        prefs.putULong("best", bestTime);
      }
      M5.Speaker.tone(523, 120);
      delay(130);
      M5.Speaker.tone(659, 120);
      delay(130);
      M5.Speaker.tone(784, 250);
      canvas.setCursor(5, 15);
      canvas.print("Best: ");
      canvas.print("bestTime/ 1000");
      canvas.println("s");
    } else if (millis() - startTime >= timeLimit) {
      gameOver = true;
      endTime = millis();
      M5.Speaker.tone(392, 200);
      delay(210);
      M5.Speaker.tone(330, 200);
      delay(210);
    }
  }
  if (gameOver && millis() - endTime > 5000) {
    for (int i = 0; i < 5; i++) {
      added[i] = false;
      counts[i] = 0;
    }
    step = 0;
    gameOver = false;
    won = false;
    started = false;
    popName = "";
  }
  drawLab();
  canvas.pushSprite(0, 0);
}