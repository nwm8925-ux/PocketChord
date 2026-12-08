#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

Adafruit_SSD1306 display(128, 64, &Wire, -1);
int displayReady = 0;
int displayChanged = 1;

int buttonPins[15] = {41, 40, 39, 38, 37, 36, 35, 34, 33, 32, 31, 30, 27, 28, 29};
int buttonState[15];
int lastButtonState[15];

// Sets default C maj triad on power up
int tonic = 0;
int scaleMode = 0;
int keyboardMode = 0;
int chordTones = 3;

// Sets up the button pins and OLED so the first refresh has a starting point.
void setup() {

  for (int i = 0; i < 15; i++) {
    pinMode(buttonPins[i], INPUT_PULLUP);
  }
  delay(5);
  for (int i = 0; i < 15; i++) {
    buttonState[i] = digitalRead(buttonPins[i]);
    lastButtonState[i] = buttonState[i];
  }

  displayReady = display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  updateScreen();
}

// Reads the buttons, checks settings, plays notes, and updates the screen (aka the bulk of the code).
void loop() {

  checkButtons();
  checkChordSelect();
  checkKeySelect();
  checkScaleSelect();

  checkKeyboardMode();
  updateScreen();
  delay(5);
}

// Takes new pin readings and saves the old ones to catch presses and releases.
// Also stops playing notes when KEY or MODE is pressed.
void checkButtons() {
  for (int i = 0; i < 15; i++) {
    lastButtonState[i] = buttonState[i];
    buttonState[i] = digitalRead(buttonPins[i]);
  }
  if (lastButtonState[12] == HIGH and buttonState[12] == LOW) {
    stopAllNotes();
  }
  if (lastButtonState[13] == HIGH and buttonState[13] == LOW) {
    stopAllNotes();
  }
}

// Uses the button readings to pick a key while KEY is held.
void checkKeySelect() {
  if (buttonState[12] == LOW and buttonState[13] == HIGH) {
    if (lastButtonState[0] == HIGH and buttonState[0] == LOW) {
      selectKey(0);
    } else if (lastButtonState[1] == HIGH and buttonState[1] == LOW) {
      selectKey(1);
    } else if (lastButtonState[2] == HIGH and buttonState[2] == LOW) {
      selectKey(2);
    } else if (lastButtonState[3] == HIGH and buttonState[3] == LOW) {
      selectKey(3);
    } else if (lastButtonState[4] == HIGH and buttonState[4] == LOW) {
      selectKey(4);
    } else if (lastButtonState[5] == HIGH and buttonState[5] == LOW) {
      selectKey(5);
    } else if (lastButtonState[6] == HIGH and buttonState[6] == LOW) {
      selectKey(6);
    } else if (lastButtonState[7] == HIGH and buttonState[7] == LOW) {
      selectKey(7);
    } else if (lastButtonState[8] == HIGH and buttonState[8] == LOW) {
      selectKey(8);
    } else if (lastButtonState[9] == HIGH and buttonState[9] == LOW) {
      selectKey(9);
    } else if (lastButtonState[10] == HIGH and buttonState[10] == LOW) {
      selectKey(10);
    } else if (lastButtonState[11] == HIGH and buttonState[11] == LOW) {
      selectKey(11);
    }
  }
}

// Takes a key number (C = 0 through B = 11) and saves it for playing and display.
void selectKey(int key) {
  tonic = key;
  displayChanged = 1;
}

// Reads C or C# while MODE is held and sets major or minor.
void checkScaleSelect() {
  if (buttonState[13] == LOW and buttonState[12] == HIGH) {
    if (lastButtonState[0] == HIGH and buttonState[0] == LOW) {
      scaleMode = 0;
      displayChanged = 1;
    } else if (lastButtonState[1] == HIGH and buttonState[1] == LOW) {
      scaleMode = 1;
      displayChanged = 1;
    }
  }
}

// Reads A, A#, or B while both settings buttons are held and sets the chord size.
void checkChordSelect() {
  if (buttonState[12] == LOW and buttonState[13] == LOW) {
    if (lastButtonState[9] == HIGH and buttonState[9] == LOW) {
      chordTones = 3;
      displayChanged = 1;
    }
    else if (lastButtonState[10] == HIGH and buttonState[10] == LOW) {
      chordTones = 4;
      displayChanged = 1;
    }
    else if (lastButtonState[11] == HIGH and buttonState[11] == LOW) {
      chordTones = 5;
      displayChanged = 1;
    }
  }
}

// Uses C2 to change mode, then calls the playing function for that mode.
void checkKeyboardMode() {
  if (buttonState[12] == HIGH and buttonState[13] == HIGH) {
    if (lastButtonState[14] == HIGH and buttonState[14] == LOW) {
      stopAllNotes();
      keyboardMode = keyboardMode + 1;
      if (keyboardMode > 2) {
        keyboardMode = 0; //This just loops back between the 3 modes
      }
      displayChanged = 1;
    }

    if (keyboardMode == 0) {
      chordMode();
    } else if (keyboardMode == 1) {
      inKeyMode();
    } else if (keyboardMode == 2) {
      pianoMode();
    }
  }
}

// Sends a scale note
// Uses the current key and scale, going up an octave for every seven degrees.
void sendScaleNote(int degree, int noteOn) {
  int note = 60 + tonic;
  if (degree >= 14) {
    degree = degree - 14; //basically this is two octives up protection, where if a notes is +2 octives above original, shift it back down to find position within the key signature, then push it back up for midi out
    note = note + 24;
  } else if (degree >= 7) {
    degree = degree - 7;
    note = note + 12;  //basically this is one octive up protection, where if a notes is +2 octives above original, shift it back down to find position within the key signature, then push it back up for midi out
  }

  if (degree == 1) {
    note = note + 2;
  } else if (degree == 2) {
    note = note + 4;
  } else if (degree == 3) {
    note = note + 5;
  } else if (degree == 4) {
    note = note + 7;
  } else if (degree == 5) {
    note = note + 9;
  } else if (degree == 6) {
    note = note + 11;
  }

  if (scaleMode == 1) { 
    if (degree == 2 or degree == 5 or degree == 6) { //Moves major intervals down to natural minor if minor key mode is true
      note = note - 1;
    }
  }

  if (noteOn == 1) {
    usbMIDI.sendNoteOn(note, 100, 1);
  } else {
    usbMIDI.sendNoteOff(note, 0, 1);
  }
}

// Reads presses and releases on the first seven buttons and plays their chords.
void chordMode() {
  if (lastButtonState[0] == HIGH and buttonState[0] == LOW) {
    chordOn(0);
  } else if (lastButtonState[0] == LOW and buttonState[0] == HIGH) {
    chordOff(0);
  }

  if (lastButtonState[1] == HIGH and buttonState[1] == LOW) {
    chordOn(1);
  } else if (lastButtonState[1] == LOW and buttonState[1] == HIGH) {
    chordOff(1);
  }

  if (lastButtonState[2] == HIGH and buttonState[2] == LOW) {
    chordOn(2);
  } else if (lastButtonState[2] == LOW and buttonState[2] == HIGH) {
    chordOff(2);
  }

  if (lastButtonState[3] == HIGH and buttonState[3] == LOW) {
    chordOn(3);
  } else if (lastButtonState[3] == LOW and buttonState[3] == HIGH) {
    chordOff(3);
  }

  if (lastButtonState[4] == HIGH and buttonState[4] == LOW) {
    chordOn(4);
  } else if (lastButtonState[4] == LOW and buttonState[4] == HIGH) {
    chordOff(4);
  }

  if (lastButtonState[5] == HIGH and buttonState[5] == LOW) {
    chordOn(5);
  } else if (lastButtonState[5] == LOW and buttonState[5] == HIGH) {
    chordOff(5);
  }

  if (lastButtonState[6] == HIGH and buttonState[6] == LOW) {
    chordOn(6);
  } else if (lastButtonState[6] == LOW and buttonState[6] == HIGH) {
    chordOff(6);
  }

}

// Starts a triad, seventh, or ninth chord. 
void chordOn(int degree) {
  sendScaleNote(degree, 1);
  sendScaleNote(degree + 2, 1);
  sendScaleNote(degree + 4, 1);
  if (chordTones > 3) {
    sendScaleNote(degree + 6, 1);
  }
  if (chordTones == 5) {
    sendScaleNote(degree + 8, 1);
  }
}

// Takes the same root degree and sends note-offs so the chord stops on release.
void chordOff(int degree) {
  sendScaleNote(degree, 0);
  sendScaleNote(degree + 2, 0);
  sendScaleNote(degree + 4, 0);
  if (chordTones > 3) {
    sendScaleNote(degree + 6, 0);
  }
  if (chordTones == 5) {
    sendScaleNote(degree + 8, 0);
  }
}

// Reads the first seven buttons and sends a MIDI note per button in the current scale.
void inKeyMode() {
  if (lastButtonState[0] == HIGH and buttonState[0] == LOW) {
    sendScaleNote(0, 1);
  } else if (lastButtonState[0] == LOW and buttonState[0] == HIGH) {
    sendScaleNote(0, 0);
  }

  if (lastButtonState[1] == HIGH and buttonState[1] == LOW) {
    sendScaleNote(1, 1);
  } else if (lastButtonState[1] == LOW and buttonState[1] == HIGH) {
    sendScaleNote(1, 0);
  }

  if (lastButtonState[2] == HIGH and buttonState[2] == LOW) {
    sendScaleNote(2, 1);
  } else if (lastButtonState[2] == LOW and buttonState[2] == HIGH) {
    sendScaleNote(2, 0);
  }

  if (lastButtonState[3] == HIGH and buttonState[3] == LOW) {
    sendScaleNote(3, 1);
  } else if (lastButtonState[3] == LOW and buttonState[3] == HIGH) {
    sendScaleNote(3, 0);
  }

  if (lastButtonState[4] == HIGH and buttonState[4] == LOW) {
    sendScaleNote(4, 1);
  } else if (lastButtonState[4] == LOW and buttonState[4] == HIGH) {
    sendScaleNote(4, 0);
  }

  if (lastButtonState[5] == HIGH and buttonState[5] == LOW) {
    sendScaleNote(5, 1);
  } else if (lastButtonState[5] == LOW and buttonState[5] == HIGH) {
    sendScaleNote(5, 0);
  }

  if (lastButtonState[6] == HIGH and buttonState[6] == LOW) {
    sendScaleNote(6, 1);
  } else if (lastButtonState[6] == LOW and buttonState[6] == HIGH) {
    sendScaleNote(6, 0);
  }

}

// Reads all twelve buttons and sends MIDI notes 60 through 71.
void pianoMode() {
  if (lastButtonState[0] == HIGH and buttonState[0] == LOW) {
    usbMIDI.sendNoteOn(60, 100, 1);
  } else if (lastButtonState[0] == LOW and buttonState[0] == HIGH) {
    usbMIDI.sendNoteOff(60, 0, 1);
  }

  if (lastButtonState[1] == HIGH and buttonState[1] == LOW) {
    usbMIDI.sendNoteOn(61, 100, 1);
  } else if (lastButtonState[1] == LOW and buttonState[1] == HIGH) {
    usbMIDI.sendNoteOff(61, 0, 1);
  }

  if (lastButtonState[2] == HIGH and buttonState[2] == LOW) {
    usbMIDI.sendNoteOn(62, 100, 1);
  } else if (lastButtonState[2] == LOW and buttonState[2] == HIGH) {
    usbMIDI.sendNoteOff(62, 0, 1);
  }

  if (lastButtonState[3] == HIGH and buttonState[3] == LOW) {
    usbMIDI.sendNoteOn(63, 100, 1);
  } else if (lastButtonState[3] == LOW and buttonState[3] == HIGH) {
    usbMIDI.sendNoteOff(63, 0, 1);
  }

  if (lastButtonState[4] == HIGH and buttonState[4] == LOW) {
    usbMIDI.sendNoteOn(64, 100, 1);
  } else if (lastButtonState[4] == LOW and buttonState[4] == HIGH) {
    usbMIDI.sendNoteOff(64, 0, 1);
  }

  if (lastButtonState[5] == HIGH and buttonState[5] == LOW) {
    usbMIDI.sendNoteOn(65, 100, 1);
  } else if (lastButtonState[5] == LOW and buttonState[5] == HIGH) {
    usbMIDI.sendNoteOff(65, 0, 1);
  }

  if (lastButtonState[6] == HIGH and buttonState[6] == LOW) {
    usbMIDI.sendNoteOn(66, 100, 1);
  } else if (lastButtonState[6] == LOW and buttonState[6] == HIGH) {
    usbMIDI.sendNoteOff(66, 0, 1);
  }

  if (lastButtonState[7] == HIGH and buttonState[7] == LOW) {
    usbMIDI.sendNoteOn(67, 100, 1);
  } else if (lastButtonState[7] == LOW and buttonState[7] == HIGH) {
    usbMIDI.sendNoteOff(67, 0, 1);
  }

  if (lastButtonState[8] == HIGH and buttonState[8] == LOW) {
    usbMIDI.sendNoteOn(68, 100, 1);
  } else if (lastButtonState[8] == LOW and buttonState[8] == HIGH) {
    usbMIDI.sendNoteOff(68, 0, 1);
  }

  if (lastButtonState[9] == HIGH and buttonState[9] == LOW) {
    usbMIDI.sendNoteOn(69, 100, 1);
  } else if (lastButtonState[9] == LOW and buttonState[9] == HIGH) {
    usbMIDI.sendNoteOff(69, 0, 1);
  }

  if (lastButtonState[10] == HIGH and buttonState[10] == LOW) {
    usbMIDI.sendNoteOn(70, 100, 1);
  } else if (lastButtonState[10] == LOW and buttonState[10] == HIGH) {
    usbMIDI.sendNoteOff(70, 0, 1);
  }

  if (lastButtonState[11] == HIGH and buttonState[11] == LOW) {
    usbMIDI.sendNoteOn(71, 100, 1);
  } else if (lastButtonState[11] == LOW and buttonState[11] == HIGH) {
    usbMIDI.sendNoteOff(71, 0, 1);
  }

}

// Sends note-offs on channel 1 so notes stop before the settings change.
void stopAllNotes() {
  for (int i = 0; i < 128; i++) {
    usbMIDI.sendNoteOff(i, 0, 1);
  }
}

// print the key on the OLED
void printKeyName() {
  if (tonic == 0) {
    display.print("C");
  } else if (tonic == 1) {
    display.print("C#");
  } else if (tonic == 2) {
    display.print("D");
  } else if (tonic == 3) {
    display.print("D#");
  } else if (tonic == 4) {
    display.print("E");
  } else if (tonic == 5) {
    display.print("F");
  } else if (tonic == 6) {
    display.print("F#");
  } else if (tonic == 7) {
    display.print("G");
  } else if (tonic == 8) {
    display.print("G#");
  } else if (tonic == 9) {
    display.print("A");
  } else if (tonic == 10) {
    display.print("A#");
  } else if (tonic == 11) {
    display.print("B");
  }
}

// Uses the current settings to redraw the OLED when something changes.
void updateScreen() {
  if (displayReady == 1 and displayChanged == 1) {
    display.clearDisplay();
    display.setTextSize(2);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 0);
    display.print("Key: ");
    printKeyName();

    display.setCursor(0, 16);
    if (scaleMode == 0) {
      display.print("Major");
    } else {
      display.print("Minor");
    }

    display.setCursor(0, 32);
    display.print("Keys: ");
    if (keyboardMode == 0) {
      display.print("C");
    } else if (keyboardMode == 1) {
      display.print("IK");
    } else {
      display.print("P");
    }

    display.setCursor(0, 48);
    display.print("Chord: ");
    if (chordTones == 3) {
      display.print("3");
    } else if (chordTones == 4) {
      display.print("7");
    } else {
      display.print("9");
    }

    display.display();
    displayChanged = 0;
  }
}
