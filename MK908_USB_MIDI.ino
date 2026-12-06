#include <Arduino.h>
#include "USB.h"
#include "USBMIDI.h"

USBMIDI MIDI;

// ========================================
// BROCHES MATRICE MK-908
// ========================================

const uint8_t rowPins[8] = {
  8, 18, 17, 16, 15, 7, 6, 5
};

const uint8_t colPins[8] = {
  14, 13, 12, 11, 10, 9, 46, 3
};


// ========================================
// MAPPING MIDI
// ========================================

const int noteMap[8][8] = {
  { 36, 37, 38, 39, 40, 41, 42, 43 },
  { 44, 45, 46, 47, 48, 49, 50, 51 },
  { 52, 53, 54, 55, 56, 57, 58, 59 },
  { 60, 61, 62, 63, 64, 65, 66, 67 },
  { 68, 69, 70, 71, 72, 73, 74, 75 },
  { 76, 77, 78, 79, 80, 81, 82, 83 },
  { 84, 85, 86, 87, 88, 89, 90, 91 },
  { 92, 93, -1, 94, 95, -1, -1, -1 }
};


// ========================================
// ETAT DES TOUCHES
// ========================================

bool keyState[8][8] = { false };


// ========================================
// SETUP
// ========================================

void setup() {

  Serial.begin(115200);

  // ----------------------------------------
  // Configuration de la matrice
  // ----------------------------------------

  for (int r = 0; r < 8; r++) {
    pinMode(rowPins[r], OUTPUT);
    digitalWrite(rowPins[r], HIGH);
  }

  for (int c = 0; c < 8; c++) {
    pinMode(colPins[c], INPUT_PULLUP);
  }


  // ----------------------------------------
  // Initialisation USB MIDI
  // ----------------------------------------

  USB.begin();

  // Laisse le temps à l'USB de s'initialiser
  delay(3000);

  MIDI.begin();


  // ----------------------------------------
  // Informations série
  // ----------------------------------------

  Serial.println();
  Serial.println("==============================");
  Serial.println(" MK-908 MIDI CONTROLLER");
  Serial.println("==============================");
  Serial.println("USB MIDI initialise");
}


// ========================================
// SCAN DE LA MATRICE
// ========================================

void scanMatrix() {

  for (int r = 0; r < 8; r++) {

    // Toutes les lignes HIGH
    for (int i = 0; i < 8; i++) {
      digitalWrite(rowPins[i], HIGH);
    }

    // Active la ligne actuelle
    digitalWrite(rowPins[r], LOW);

    delayMicroseconds(50);


    // ----------------------------------------
    // Lecture des colonnes
    // ----------------------------------------

    for (int c = 0; c < 8; c++) {

      bool pressed = (digitalRead(colPins[c]) == LOW);


      // Détection d'un changement d'état
      if (pressed != keyState[r][c]) {

        keyState[r][c] = pressed;

        int note = noteMap[r][c];


        // Case non utilisée
        if (note == -1) {
          continue;
        }


        // ------------------------------------
        // NOTE ON
        // ------------------------------------

        if (pressed) {

          MIDI.noteOn(note, 127, 1);

          Serial.print("Note ON : ");
          Serial.println(note);
        }


        // ------------------------------------
        // NOTE OFF
        // ------------------------------------

        else {

          MIDI.noteOff(note, 0, 1);

          Serial.print("Note OFF : ");
          Serial.println(note);
        }
      }
    }
  }


  // ----------------------------------------
  // Remet toutes les lignes HIGH
  // ----------------------------------------

  for (int r = 0; r < 8; r++) {
    digitalWrite(rowPins[r], HIGH);
  }
}


// ========================================
// LOOP
// ========================================

void loop() {

  scanMatrix();

  delay(1);
}