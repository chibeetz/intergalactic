#include <Audio.h>
#include <Wire.h>
#include <SPI.h>
#include <SD.h>
#include <SerialFlash.h>
#include <StevesAwesomeButton.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include "sinewave.h"
#include "square.h"
#include "pulse.h"
#include "sample_hold.h"
#include "triangle.h"
#include "sawtooth.h"

#define SCREEN_WIDTH 128  // OLED display width, in pixels
#define SCREEN_HEIGHT 64  // OLED display height, in pixels

#define OLED_RESET -1        // Reset pin # (or -1 if sharing Arduino reset pin)
#define SCREEN_ADDRESS 0x3C  ///< See datasheet for Address; 0x3D for 128x64, 0x3C for 128x32
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire1, OLED_RESET);
Adafruit_SSD1306 display2(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

// GUItool: begin automatically generated code
AudioInputI2S i2s2;             //xy=279,423
AudioInputUSB usb2;             //xy=283,449
AudioSynthWaveform waveform1;   //xy=395,485
AudioMixer4 mixer6;             //xy=408,436
AudioSynthWaveform waveform2;   //xy=541,522
AudioMixer4 mixer2;             //xy=546,456
AudioEffectMultiply multiply1;  //xy=688,517
AudioMixer4 mixer5;             //xy=838,482
AudioAnalyzePeak peak1;         //xy=851,561
AudioFilterBiquad biquad2;      //xy=1036,467
AudioMixer4 mixer1;             //xy=1278,494
AudioEffectDelay delay1;        //xy=1321,273
AudioMixer4 mixer3;             //xy=1473,712
AudioFilterBiquad biquad3;      //xy=1522,228
AudioFilterBiquad biquad1;      //xy=1681,228
AudioMixer4 mixer4;             //xy=1722,436
AudioOutputUSB usb1;            //xy=1897,377
AudioOutputI2S i2s1;            //xy=1898,434
AudioConnection patchCord1(i2s2, 0, mixer6, 0);
AudioConnection patchCord2(i2s2, 1, mixer6, 1);
AudioConnection patchCord3(usb2, 0, mixer6, 2);
AudioConnection patchCord4(usb2, 1, mixer6, 3);
AudioConnection patchCord5(waveform1, 0, mixer2, 2);
AudioConnection patchCord6(mixer6, 0, mixer2, 0);
AudioConnection patchCord7(mixer6, 0, mixer2, 1);
AudioConnection patchCord8(waveform2, 0, multiply1, 1);
AudioConnection patchCord9(mixer2, 0, multiply1, 0);
AudioConnection patchCord10(mixer2, 0, mixer5, 0);
AudioConnection patchCord11(mixer2, 0, mixer4, 3);
AudioConnection patchCord12(mixer2, 0, peak1, 0);
AudioConnection patchCord13(multiply1, 0, mixer5, 1);
AudioConnection patchCord14(mixer5, biquad2);
AudioConnection patchCord15(mixer5, 0, mixer1, 2);
AudioConnection patchCord16(mixer5, 0, mixer1, 3);
AudioConnection patchCord17(biquad2, 0, mixer1, 0);
AudioConnection patchCord18(biquad2, 0, mixer1, 1);
AudioConnection patchCord19(mixer1, 0, mixer3, 0);
AudioConnection patchCord20(mixer1, 0, mixer4, 1);
AudioConnection patchCord21(delay1, 0, biquad3, 0);
AudioConnection patchCord22(mixer3, delay1);
AudioConnection patchCord23(biquad3, biquad1);
AudioConnection patchCord24(biquad1, 0, mixer3, 1);
AudioConnection patchCord25(biquad1, 0, mixer4, 0);
AudioConnection patchCord26(biquad1, 0, mixer4, 2);
AudioConnection patchCord27(mixer4, 0, usb1, 0);
AudioConnection patchCord28(mixer4, 0, usb1, 1);
AudioConnection patchCord29(mixer4, 0, i2s1, 0);
AudioConnection patchCord30(mixer4, 0, i2s1, 1);
AudioControlSGTL5000 sgtl5000_1;  //xy=976,343
// GUItool: end automatically generated code

/* PIN DECLARATIONS
 * Each pin needs their own address for where they live on Teensy
 */
int ledPin = A8;

int mixPin = A11;

int lpfPin = A12;
int lpf_val = 0;

int delayPin = A13;

int wav2Pin = A16;
int ringModcarrier = 0;

int wav1Pin = A17;
int ringModwav1 = 0;

/* BUTTON DECLARATIONS
 * Location and description of every button used
 */
StevesAwesomeButton button1(30, 0, INPUT_PULLUP);  // Toggle Low-pass filter
StevesAwesomeButton button2(31, 1, INPUT_PULLUP);  // Toggle delay
StevesAwesomeButton button3(32, 2, INPUT_PULLUP);  // Toggle bypass
StevesAwesomeButton button4(33, 3, INPUT_PULLUP);  // Toggle waveform 2
StevesAwesomeButton button5(34, 4, INPUT_PULLUP);  // Toggle waveform 1
StevesAwesomeButton button6(35, 5, INPUT_PULLUP);  // Toggle user input

StevesAwesomeButton* buttons[6] = { &button1, &button2, &button3, &button4, &button5, &button6 };
int totalButtons = 6;

// User State Logic initialization
int userIN = -1;
int ledON = -1;

// Conditional declarations
bool lpfON = false;
bool delayON = false;
bool bypassON = false;

// Waveform 1 array initialization 
short waveforms1[] = {
  WAVEFORM_SINE,
  WAVEFORM_TRIANGLE,
  WAVEFORM_SAWTOOTH,
  WAVEFORM_SQUARE,
  WAVEFORM_PULSE,
  WAVEFORM_SAMPLE_HOLD
};

const char* waveformNames1[] = {
  "Sine", "Triangle", "Sawtooth", "Square", "Pulse", "Sample & Hold"
};

const int NUM_WAVEFORMS1 = sizeof(waveforms1) / sizeof(waveforms1[0]);
int currentIdx_w1 = 0;

// Waveform 2 array initialization
short waveforms2[] = {
  WAVEFORM_SINE,
  WAVEFORM_TRIANGLE,
  WAVEFORM_SAWTOOTH,
  WAVEFORM_SQUARE,
  WAVEFORM_PULSE,
  WAVEFORM_SAMPLE_HOLD
};

const char* waveformNames2[] = {
  "Sine", "Triangle", "Sawtooth", "Square", "Pulse", "Sample & Hold"
};

const int NUM_WAVEFORMS2 = sizeof(waveforms2) / sizeof(waveforms2[0]);
int currentIdx_w2 = 0;

// Delay settings initialization 
const float BASE_DELAY_MS = 250.0;  // Center delay time (ms)
const float FEEDBACK_GAIN = 0.55;   // Echo repeat decay (0.0 to 0.95)

void setup() {
  AudioMemory(300);
  Serial.begin(9600);
  sgtl5000_1.enable();
  sgtl5000_1.volume(0.5);

  // SSD1306_SWITCHCAPVCC = generate display voltage from 3.3V internally
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    Serial.println(F("SSD1306 allocation failed"));
    for (;;)
      ;  // Don't proceed, loop forever
  }
  if (!display2.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {  //can't call SCREEN_ADDRESS, just name the address you want to assign
    Serial.println(F("SSD1306 allocation failed"));
    for (;;)
      ;  // Don't proceed, loop forever
  }
  Wire1.setClock(1000000);
  Wire.setClock(1000000);

  for (int i = 0; i < totalButtons; i++) {
    buttons[i]->pressHandler(onButtonPress);
  }



  biquad1.setLowpass(0, 2500, 0.707);
  biquad2.setLowpass(0, 2200, 0.707);  // filtering before wave multiplication
  biquad3.setHighpass(0, 180, 0.707);  // filtering before wave multiplication

  // use pinMode for Digital Pins

  waveform1.begin(waveforms1[currentIdx_w1]);
  waveform1.frequency(110);
  waveform1.amplitude(0.5);

  waveform2.begin(waveforms2[currentIdx_w2]);
  waveform2.frequency(90);
  waveform2.amplitude(0.5);

  Serial.print("Initial Carrier: ");
  Serial.println(waveformNames2[currentIdx_w2]);


  mixer1.gain(0, 0.0);
  mixer1.gain(1, 0.0);
  mixer1.gain(2, 1.0);
  mixer1.gain(3, 1.0);

  mixer2.gain(0, 0.0);
  mixer2.gain(1, 0.0);
  mixer2.gain(2, 0.0);

  mixer3.gain(0, 1.0);
  mixer3.gain(1, 1.0);

  mixer4.gain(0, 0.0);
  mixer4.gain(1, 1.0);
  mixer4.gain(2, 0.0);

  mixer5.gain(0, 0.3);
  mixer5.gain(1, 0.7);

  mixer6.gain(0, 0);
  mixer6.gain(1, 0);
  mixer6.gain(2, 0);
  mixer6.gain(3, 0);



  delay1.delay(0, BASE_DELAY_MS);

  pinMode(ledPin, OUTPUT);

  updateDisplay(0.0f);
  updateDisplay_pic();
}

void loop() {

  for (int i = 0; i < totalButtons; i++) {
    buttons[i]->process();
  }

  static float envVal = 0.0f;
  if (peak1.available()) {
    float newPeak = peak1.read();
    if (newPeak > envVal) {
      envVal = newPeak;
    } else {
      envVal = (envVal * 0.85f) + (newPeak * 0.15f);
    }
  }


  processGravityDrift(envVal);
  updateAudioRouting();

  // Smooth pot logic
  static unsigned long lastPotMs = 0;
  if (millis() - lastPotMs >= 5) {
    lastPotMs = millis();

    lpf_val = analogRead(lpfPin);
    float baseCutoff = map(lpf_val, 0, 1023, 350, 3200);
    float dynamicCutoff = constrain(baseCutoff + (envVal * (4200.0f - baseCutoff) * 0.75f), 350.0f, 4200.0f);
    biquad2.setBandpass(0, dynamicCutoff, 3.2f);

    ringModcarrier = analogRead(wav2Pin);
    waveform2.frequency(map(ringModcarrier, 0, 1023, 20, 2400));

    ringModwav1 = analogRead(wav1Pin);
    waveform1.frequency(map(ringModwav1, 0, 1023, 20, 2400));
  }

  updateDisplay(envVal);
  updateDisplay_pic();
}

void processGravityDrift(float peak1) {
  int raw = analogRead(delayPin);

  /* creating a deadzone threshold near the bottom of the knob. help curtail analog noise/drift for my LFO wobbles. 
   * shifts the floor, scale 0.0 to 1.0
   * subtract deadzone from the maximum ADC reading: 1023 - 40 = 983
   */
  float knob = 0.0f;
  if (raw < 40) {
    knob = 0.0f;
  } else {
    knob = (raw - 40) / 983.0f;
  }

  float shaped = knob * knob;  // creating an exponential curve

  float lfoRateHz = 0.2f + (knob * 3.3f);  // 0.2 Hz to 3.5 Hz
  float modDepthMs = shaped * 5.0f;        // 0.0 ms to 5.0 ms

  // lfo phase continuous snapshots
  static float lfoPhase = 0.0f;
  static unsigned long lastMicros = micros();
  unsigned long now = micros();
  float dt = (now - lastMicros) * 1e-6f;  // dt = delta time
  lastMicros = now;

  // advance and wrap the phase snapshots [wave progression]
  lfoPhase += lfoRateHz * dt;
  if (lfoPhase >= 1.0f) lfoPhase -= 1.0f;
  float lfoValue = sinf(lfoPhase * 2.0f * M_PI);

  float duckingFactor = 1.0f - constrain(peak1 * 0.4f, 0.0f, 0.4f);
  float activeDepth = modDepthMs * duckingFactor;

  float targetDelayMs = BASE_DELAY_MS + (lfoValue * activeDepth);

  static float smoothedDelayMs = BASE_DELAY_MS;
  smoothedDelayMs += (targetDelayMs - smoothedDelayMs) * 0.15f;

  delay1.delay(0, smoothedDelayMs);
}

void updateAudioRouting() {
  static unsigned long lastUpdateMicros = 0;
  unsigned long now = micros();
  if (now - lastUpdateMicros < 2000) return;
  lastUpdateMicros = now;

  // Dry/Wet knob
  float mix = analogRead(mixPin) / 1023.0f;
  float targetDry = 1.0f - mix;
  float targetWet = mix * 1.6f;

  /* input
   * feednback 
   * delay
   * effects
   * bypass
   */
  float tMix3_in = 0.0f;
  float tMix3_fb = 0.0f;
  float tMix4_dly = 0.0f;
  float tMix4_fx = 0.0f;
  float tMix4_byp = 0.0f;

  if (bypassON == true) {
    // Pedal is bypassed: clean signal only, mute all effects
    tMix3_in = 0.0f;
    tMix3_fb = 0.0f;
    tMix4_dly = 0.0f;
    tMix4_fx = 0.0f;
    tMix4_byp = 1.0f;
  } else if (delayON == true) {
    // Pedal is active AND delay is turned on
    tMix3_in = 0.8f;
    tMix3_fb = FEEDBACK_GAIN;
    tMix4_dly = 0.75f;
    tMix4_fx = 1.0f;
    tMix4_byp = 0.0f;
  } else {
    // Pedal is active, delay is turned off (Ring Mod + Filter only)
    tMix3_in = 0.0f;
    tMix3_fb = 0.0f;
    tMix4_dly = 0.0f;
    tMix4_fx = 1.0f;
    tMix4_byp = 0.0f;
  }
  // smooth transitions for easy listenin
  // c == current memory
  static float cDry = 1.0f, cWet = 0.0f;
  static float cMix3_in = 0.0f, cMix3_fb = 0.0f;
  static float cMix4_dly = 0.0f, cMix4_fx = 1.0f, cMix4_byp = 0.0f;

  // generating a slew limiter for volume fades between button presses
  const float slew = 0.12f;
  cDry += (targetDry - cDry) * slew;
  cWet += (targetWet - cWet) * slew;
  cMix3_in += (tMix3_in - cMix3_in) * slew;
  cMix3_fb += (tMix3_fb - cMix3_fb) * slew;
  cMix4_dly += (tMix4_dly - cMix4_dly) * slew;
  cMix4_fx += (tMix4_fx - cMix4_fx) * slew;
  cMix4_byp += (tMix4_byp - cMix4_byp) * slew;

  // Ring Mod Dry/Wet blend
  mixer5.gain(0, cDry);
  mixer5.gain(1, cWet);

  // Delay send & feedback
  mixer3.gain(0, cMix3_in);
  mixer3.gain(1, cMix3_fb);

  // Master Output (Delay + Processed FX + Bypass)
  mixer4.gain(0, cMix4_dly);
  mixer4.gain(1, cMix4_fx);
  mixer4.gain(2, 0.0f);
  mixer4.gain(3, cMix4_byp);
}

void onButtonPress(int _buttonNum) {

  if (_buttonNum == 0) {
    lpfON = !lpfON;
    if (lpfON == true) {
      Serial.println("LPF on");
      mixer1.gain(0, 1.0);
      mixer1.gain(1, 1.0);
      mixer1.gain(2, 0.0);  // turn dry channel off
      mixer1.gain(3, 0.0);  // turn dry channel off

    } else if (lpfON == false) {
      Serial.println("LPF off");
      mixer1.gain(0, 0.0);
      mixer1.gain(1, 0.0);
      mixer1.gain(2, 1.0);  // turn dry channel on
      mixer1.gain(3, 1.0);  // turn dry channel on
    }
  }

  if (_buttonNum == 5) {
    userIN = (userIN + 1) % 4;  // 4 stages of input
    ledON = (ledON + 1) % 4;    // 4 stages of brightness
    if (userIN == 0) {
      Serial.println("dig osc on");
      mixer2.gain(0, 0);
      mixer2.gain(1, 0);
      mixer2.gain(2, 0.5);  // turn osclliator channel on
      mixer6.gain(0, 0);
      mixer6.gain(1, 0);
      mixer6.gain(2, 0);
      mixer6.gain(3, 0);
    } else if (userIN == 1) {
      Serial.println("usb input on");
      mixer2.gain(0, 0.5);
      mixer2.gain(1, 0.5);
      mixer2.gain(2, 0);
      mixer6.gain(2, 1);
      mixer6.gain(3, 1);

    } else if (userIN == 2) {
      Serial.println("aux input on");
      mixer2.gain(0, 0.5);
      mixer2.gain(1, 0.5);
      mixer6.gain(0, 1);
      mixer6.gain(1, 1);
      mixer6.gain(2, 0);
      mixer6.gain(3, 0);

    } else if (userIN == 3) {
      Serial.println("sys off");
      mixer2.gain(0, 0);
      mixer2.gain(1, 0);
      mixer2.gain(2, 0);
      mixer6.gain(0, 0);
      mixer6.gain(1, 0);
      mixer6.gain(2, 0);
      mixer6.gain(3, 0);
    }

    if (ledON == 0) {
      Serial.println("led low");
      analogWrite(ledPin, 10);
    } else if (ledON == 1) {
      Serial.println("led half");
      analogWrite(ledPin, 40);
    } else if (ledON == 2) {
      Serial.println("led full");
      analogWrite(ledPin, 75);
    } else if (ledON == 3) {
      Serial.println("led/sys off");
      analogWrite(ledPin, LOW);
    }
  }

  if (_buttonNum == 4) {
    currentIdx_w1 = (currentIdx_w1 + 1) % NUM_WAVEFORMS1;
    waveform1.begin(waveforms1[currentIdx_w1]);

    Serial.print("Switched Modulating Waveform1 to: ");
    Serial.println(waveformNames1[currentIdx_w1]);
  }

  if (_buttonNum == 3) {
    currentIdx_w2 = (currentIdx_w2 + 1) % NUM_WAVEFORMS2;
    waveform2.begin(waveforms2[currentIdx_w2]);

    Serial.print("Switched Modulating Waveform2 to: ");
    Serial.println(waveformNames2[currentIdx_w2]);
  }

  if (_buttonNum == 1) {
    delayON = !delayON;
    if (delayON == true) {
      Serial.println("delay on");
    } else if (delayON == false) {
      Serial.println("delay off");
    }
  }

  if (_buttonNum == 2) {
    bypassON = !bypassON;
    if (bypassON == true) {
      Serial.println("bypass on");
    } else if (bypassON == false) {
      Serial.println("bypass off");
    }
  }
}

void updateDisplay(float envVal) {
  static unsigned long lastAnimMs = 0;
  static uint8_t animStep = 0;
  unsigned long now = millis();

  // Throttle refresh rate (~25 fps) so animations are smooth without slowing audio
  if (now - lastAnimMs < 40) return;
  lastAnimMs = now;
  animStep++;

  // Sleep / Off Mode (turns both screens off to match the LED)
  if (userIN == 3) {
    display.ssd1306_command(SSD1306_DISPLAYOFF);
    display2.ssd1306_command(SSD1306_DISPLAYOFF);
    return;
  } else {
    // Wake screens back up
    display.ssd1306_command(SSD1306_DISPLAYON);
    display2.ssd1306_command(SSD1306_DISPLAYON);
  }

  display.clearDisplay();
  display.setTextColor(WHITE);

  // --- TOP SECTION: Input Source & Custom Idle Animation ---
  if (userIN == 0) {
    // Digital Oscillator Mode: Show active Waveform 1 name
    const char* shortNames[] = { "SINE", "TRI", "SAW", "SQR", "PULSE", "S&H" };
    display.setTextSize(2);
    display.setCursor(0, 8);
    display.print(shortNames[currentIdx_w1]);

    // Draw a live procedural mini-waveform on the right (x: 68 to 124, y center: 15)
    int speedStep = animStep * map(ringModwav1, 0, 1023, 1, 5);  // Moves faster as wav1Pin turns up
    int startX = 68;
    int width = 56;
    int midY = 15;
    int amp = 10;

    if (currentIdx_w1 == 0) {
      // SINE: Smooth rolling sine wave
      for (int x = 0; x < width - 1; x++) {
        float phase1 = ((x + speedStep) * 2.0f * M_PI) / 28.0f;
        float phase2 = ((x + 1 + speedStep) * 2.0f * M_PI) / 28.0f;
        int y1 = midY - (int)(sinf(phase1) * amp);
        int y2 = midY - (int)(sinf(phase2) * amp);
        display.drawLine(startX + x, y1, startX + x + 1, y2, WHITE);
      }
    } else if (currentIdx_w1 == 1) {
      // TRIANGLE: Sharp linear peaks and valleys
      for (int x = 0; x < width - 1; x++) {
        int p1 = (x + speedStep) % 28;
        int p2 = (x + 1 + speedStep) % 28;
        int y1 = midY + amp - (abs(p1 - 14) * (amp * 2) / 14);
        int y2 = midY + amp - (abs(p2 - 14) * (amp * 2) / 14);
        display.drawLine(startX + x, y1, startX + x + 1, y2, WHITE);
      }
    } else if (currentIdx_w1 == 2) {
      // SAWTOOTH: Ramps up and drops vertically
      for (int x = 0; x < width - 1; x++) {
        int p1 = (x + speedStep) % 24;
        int p2 = (x + 1 + speedStep) % 24;
        int y1 = (midY + amp) - (p1 * (amp * 2) / 24);
        int y2 = (midY + amp) - (p2 * (amp * 2) / 24);
        display.drawLine(startX + x, y1, startX + x + 1, y2, WHITE);
      }
    } else if (currentIdx_w1 == 3) {
      // SQUARE: 50/50 high/low digital blocks
      for (int x = 0; x < width - 1; x++) {
        int y1 = (((x + speedStep) % 24) < 12) ? (midY - amp) : (midY + amp);
        int y2 = (((x + 1 + speedStep) % 24) < 12) ? (midY - amp) : (midY + amp);
        display.drawLine(startX + x, y1, startX + x + 1, y2, WHITE);
      }
    } else if (currentIdx_w1 == 4) {
      // PULSE: Narrow high spike with wide low gap
      for (int x = 0; x < width - 1; x++) {
        int y1 = (((x + speedStep) % 24) < 5) ? (midY - amp) : (midY + amp);
        int y2 = (((x + 1 + speedStep) % 24) < 5) ? (midY - amp) : (midY + amp);
        display.drawLine(startX + x, y1, startX + x + 1, y2, WHITE);
      }
    } else if (currentIdx_w1 == 5) {
      // SAMPLE & HOLD: Random stepped voltage blocks updating on each frame
      static int steps[7] = { 0, -6, 8, -4, 9, -8, 3 };
      if (animStep % 2 == 0) {
        for (int i = 0; i < 6; i++) steps[i] = steps[i + 1];
        steps[6] = random(-amp, amp + 1);
      }
      for (int i = 0; i < 7; i++) {
        int segX = startX + (i * 8);
        int segY = midY + steps[i];
        display.drawLine(segX, segY, segX + 8, segY, WHITE);
        if (i < 6) {
          display.drawLine(segX + 8, segY, segX + 8, midY + steps[i + 1], WHITE);
        }
      }
    }
  } else if (userIN == 1) {
    // USB Input Mode + Procedural Idle Animation (scrolling data pulses)
    display.setTextSize(2);
    display.setCursor(0, 4);
    display.print("USB IN");

    int audioH = (int)(envVal * 45.0f);
    for (int i = 0; i < 4; i++) {
      int idleH = 3 + ((animStep + i * 3) % 7);
      int barH = constrain(idleH + audioH, 2, 24);
      display.fillRect(88 + (i * 8), 26 - barH, 5, barH, WHITE);
    }
  } else if (userIN == 2) {
    // Aux Input Mode + Procedural Idle Animation (pulsing audio ring/wave)
    display.setTextSize(2);
    display.setCursor(0, 4);
    display.print("AUX IN");

    int audioRadius = (int)(envVal * 22.0f);
    int idleRadius = 3 + (animStep % 4);
    int radius = constrain(idleRadius + audioRadius, 2, 14);
    display.drawCircle(104, 14, radius, WHITE);
    display.fillCircle(104, 14, 2, WHITE);
  }

  // --- DIVIDER LINE ---
  display.drawLine(0, 32, 128, 32, WHITE);

  // --- BOTTOM SECTION: Active Effect Badges (WAH & Delay) ---
  display.setTextSize(2);

  // Delay Badge (Left half)
  if (delayON) {
    display.fillRoundRect(2, 40, 56, 22, 4, WHITE);
    display.setTextColor(BLACK); 
    display.setCursor(12, 44);
    display.print("DLY");
  } else {
    display.drawRoundRect(2, 40, 56, 22, 4, WHITE);
    display.setTextColor(WHITE);
    display.setCursor(12, 44);
    display.print("DLY");
  }

  // WAH Badge (Right half)
  if (lpfON) {
    display.fillRoundRect(68, 40, 56, 22, 4, WHITE);
    display.setTextColor(BLACK); 
    display.setCursor(78, 44);
    display.print("WAH");
  } else {
    display.drawRoundRect(68, 40, 56, 22, 4, WHITE);
    display.setTextColor(WHITE);
    display.setCursor(78, 44);
    display.print("WAH");
  }

  display.display();
}

void updateDisplay_pic() {
  
  unsigned long frameInterval = map(ringModcarrier, 0, 1023, 200, 25);
  display2.setRotation(0);
  display2.setTextSize(3);
  display2.setTextColor(WHITE);
  display2.setCursor(0, 0);
  // display.println(currentIdx_w2);
  if (currentIdx_w2 == 0) {
    // display2.println("FML");
    sinewave_gif(frameInterval);
  }
  if (currentIdx_w2 == 1) {
    triangle_gif(frameInterval);
  }
  if (currentIdx_w2 == 2) {
    sawtooth_gif(frameInterval);
  }
  if (currentIdx_w2 == 3) {
    square_gif(frameInterval);
  }
  if (currentIdx_w2 == 4) {
    pulse_gif(frameInterval);
  }
  if (currentIdx_w2 == 5) {
    sampleHold_gif(frameInterval);
  }
}

void sinewave_gif(unsigned long interval) {
  static uint8_t frameIdx = 0;
  static unsigned long lastMs = 0;
  const uint8_t* frames[] = { frame0, frame1, frame2, frame3, frame4, frame5, frame6, frame7 };
  const uint8_t numFrames = 8;
  if (millis() - lastMs >= interval) {
    lastMs = millis();
    display2.clearDisplay();
    display2.drawBitmap(0, 0, frames[frameIdx], 128, 64, SSD1306_WHITE);
    display2.display();
    frameIdx = (frameIdx + 1) % numFrames;
  }
}

void square_gif(unsigned long interval) {
  static uint8_t frameIdx_s = 0;
  static unsigned long lastMs_s = 0;
  const uint8_t* frames_s[] = { frame0_s, frame1_s, frame2_s, frame3_s, frame4_s, frame5_s, frame6_s, frame7_s, frame8_s, frame9_s };
  const uint8_t numFrames_s = 10;
  if (millis() - lastMs_s >= interval) {
    lastMs_s = millis();
    display2.clearDisplay();
    display2.drawBitmap(0, 0, frames_s[frameIdx_s], 128, 64, SSD1306_WHITE);
    display2.display();
    frameIdx_s = (frameIdx_s + 1) % numFrames_s;
  }
}

void pulse_gif(unsigned long interval) {
  static uint8_t frameIdx_p = 0;
  static unsigned long lastMs_p = 0;
  const uint8_t* frames_p[] = { frame0_p, frame1_p, frame2_p, frame3_p, frame4_p, frame5_p, frame6_p, frame7_p, frame8_p, frame9_p };
  const uint8_t numFrames_p = 10;
  if (millis() - lastMs_p >= interval) {
    lastMs_p = millis();
    display2.clearDisplay();
    display2.drawBitmap(0, 0, frames_p[frameIdx_p], 128, 64, SSD1306_WHITE);
    display2.display();
    frameIdx_p = (frameIdx_p + 1) % numFrames_p;
  }
}

void sampleHold_gif(unsigned long interval) {
  static uint8_t frameIdx_sh = 0;
  static unsigned long lastMs_sh = 0;
  const uint8_t* frames_sh[] = { frame0_sh, frame1_sh, frame2_sh, frame3_sh, frame4_sh, frame5_sh, frame6_sh, frame7_sh, frame8_sh, frame9_sh, frame10_sh, frame11_sh, frame12_sh, frame13_sh, frame14_sh, frame15_sh, frame16_sh, frame17_sh, frame18_sh, frame19_sh };
  const uint8_t numFrames_sh = 20;
  if (millis() - lastMs_sh >= interval) {
    lastMs_sh = millis();
    display2.clearDisplay();
    display2.drawBitmap(0, 0, frames_sh[frameIdx_sh], 128, 64, SSD1306_WHITE);
    display2.display();
    frameIdx_sh = (frameIdx_sh + 1) % numFrames_sh;
  }
}

void triangle_gif(unsigned long interval) {
  static uint8_t frameIdx_tri = 0;
  static unsigned long lastMs_tri = 0;
  const uint8_t* frames_tri[] = { frame0_tri, frame1_tri, frame2_tri, frame3_tri, frame4_tri, frame5_tri, frame6_tri, frame7_tri, frame8_tri, frame9_tri, frame10_tri, frame11_tri, frame12_tri, frame13_tri, frame14_tri, frame15_tri, frame16_tri, frame17_tri, frame18_tri, frame19_tri };
  const uint8_t numFrames_tri = 20;
  if (millis() - lastMs_tri >= interval) {
    lastMs_tri = millis();
    display2.clearDisplay();
    display2.drawBitmap(0, 0, frames_tri[frameIdx_tri], 128, 64, SSD1306_WHITE);
    display2.display();
    frameIdx_tri = (frameIdx_tri + 1) % numFrames_tri;
  }
}

void sawtooth_gif(unsigned long interval) {
  static uint8_t frameIdx_saw = 0;
  static unsigned long lastMs_saw = 0;
  const uint8_t* frames_saw[] = { frame0_saw, frame1_saw, frame2_saw, frame3_saw, frame4_saw, frame5_saw, frame6_saw, frame7_saw, frame8_saw, frame9_saw, frame10_saw, frame11_saw, frame12_saw, frame13_saw, frame14_saw, frame15_saw };
  const uint8_t numFrames_saw = 16;
  if (millis() - lastMs_saw >= interval) {
    lastMs_saw = millis();
    display2.clearDisplay();
    display2.drawBitmap(0, 0, frames_saw[frameIdx_saw], 128, 64, SSD1306_WHITE);
    display2.display();
    frameIdx_saw = (frameIdx_saw + 1) % numFrames_saw;
  }
}