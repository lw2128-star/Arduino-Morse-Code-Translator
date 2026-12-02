
// Setting up circuit pins
const int buzzerPin = 8;
const int buttonPin = 2;
// Setting up timing
const int dotDashThreshold = 500;
const int letterGapThreshold = 500;
const int wordGapThreshold = 1500;
// Setting up button debounce
const int debounceDelay = 30;
int buttonState = HIGH;
int lastButtonReading = HIGH;
unsigned long lastDebounceTime = 0;
String currentLetter = ""; // Stores the current letter in Morse code
String morseMessage = ""; // Stores the complete Morse message
String englishMessage = ""; // Stores the translated English message
bool buttonPressed = false; // Tracks whether the button is pressed
bool messageActive = false; // Tracks whether a message has started
// Stores button timing
unsigned long pressStartTime = 0;
unsigned long releaseTime = 0;
void setup() {
  pinMode(buzzerPin, OUTPUT);
  pinMode(buttonPin, INPUT_PULLUP);
  Serial.begin(9600);
  delay(1000);
  Serial.println("Morse Code Translator Ready");
  Serial.println("Short press = Dot");
  Serial.println("Long press = Dash");
  Serial.println("Wait 0.5 seconds between letters");
  Serial.println("Wait 1.5 seconds to start a new word");
  Serial.println("Enter .-.-. to finish your message");
  Serial.println();
}
void loop() {
  // LOW = pressed
  // HIGH = released
  int reading = digitalRead(buttonPin); // Current state of button
  // Check if button reading has changed
  if (reading != lastButtonReading) {
    lastDebounceTime = millis();
  }
  // Wait for button reading to stabilize
  if (millis() - lastDebounceTime > debounceDelay) {
    buttonState = reading;
  }
  lastButtonReading = reading;
  // Detect button press
  if (buttonState == LOW && !buttonPressed) {
    // The button is currently pressed
    // The button was not already pressed
    if (messageActive) {
      // If message has started
      unsigned long gapDuration = millis() - releaseTime; // Calculate how long the button has been released
        // current time - time the button was released = elapsed time
      // WORD GAP
      if (gapDuration >= wordGapThreshold) {
        // Translate and save the previous letter
        morseMessage += currentLetter;
        englishMessage += decodeMorse(currentLetter);
        // Add a word separator
        morseMessage += " / ";
        englishMessage += " ";
        currentLetter = "";
        Serial.println();
        Serial.println("Word gap detected!");
      }
      // LETTER GAP
      else if (gapDuration >= letterGapThreshold) {
        // Translate and save the previous letter
        morseMessage += currentLetter;
        englishMessage += decodeMorse(currentLetter);
        // Add a space between Morse letters
        morseMessage += " ";
        currentLetter = "";
        Serial.println();
        Serial.println("Letter gap detected!");
      }
    }
    // Record that the button is pressed
    buttonPressed = true;
    pressStartTime = millis();
    tone(buzzerPin, 1000); // Turn on piezo
  }
  // Detect button release
  if (buttonState == HIGH && buttonPressed) {
    buttonPressed = false;
    noTone(buzzerPin); // Turn off piezo
    unsigned long pressDuration = millis() - pressStartTime; // Calculate how long button was held
    // Determine dot or dash
    if (pressDuration < dotDashThreshold) {
      currentLetter += ".";
      Serial.print("Dot: ");
      Serial.println(currentLetter);
    }
    else {
      currentLetter += "-";
      Serial.print("Dash: ");
      Serial.println(currentLetter);
    }
    // Record release time
    releaseTime = millis();
    messageActive = true;
    // Check if the end-of-message sequence was entered
    if (currentLetter == ".-.-.") {
      // Add the ending sequence to the Morse message
      morseMessage += currentLetter;
      // Print complete messages
      Serial.println();
      Serial.println("========== MESSAGE COMPLETE ==========");
      Serial.print("Morse code: ");
      Serial.println(morseMessage);
      Serial.print("English translation: ");
      Serial.println(englishMessage);
      Serial.println("End-of-message sequence detected!");
      Serial.println("======================================");
      // Reset everything
      currentLetter = "";
      morseMessage = "";
      englishMessage = "";
      messageActive = false;
      Serial.println();
      Serial.println("Ready for a new message!");
    }
  }
}
// Receives a Morse code sequence and returns the corresponding English character
String decodeMorse(String code) {
  // Letters A-Z
  if (code == ".-") return "A";
  if (code == "-...") return "B";
  if (code == "-.-.") return "C";
  if (code == "-..") return "D";
  if (code == ".") return "E";
  if (code == "..-.") return "F";
  if (code == "--.") return "G";
  if (code == "....") return "H";
  if (code == "..") return "I";
  if (code == ".---") return "J";
  if (code == "-.-") return "K";
  if (code == ".-..") return "L";
  if (code == "--") return "M";
  if (code == "-.") return "N";
  if (code == "---") return "O";
  if (code == ".--.") return "P";
  if (code == "--.-") return "Q";
  if (code == ".-.") return "R";
  if (code == "...") return "S";
  if (code == "-") return "T";
  if (code == "..-") return "U";
  if (code == "...-") return "V";
  if (code == ".--") return "W";
  if (code == "-..-") return "X";
  if (code == "-.--") return "Y";
  if (code == "--..") return "Z";
  // Numbers 0-9
  if (code == "-----") return "0";
  if (code == ".----") return "1";
  if (code == "..---") return "2";
  if (code == "...--") return "3";
  if (code == "....-") return "4";
  if (code == ".....") return "5";
  if (code == "-....") return "6";
  if (code == "--...") return "7";
  if (code == "---..") return "8";
  if (code == "----.") return "9";
  // Punctuation
  if (code == ".-.-.-") return ".";
  if (code == "--..--") return ",";
  if (code == "---...") return ":";
  if (code == "..--..") return "?";
  if (code == ".----.") return "'";
  if (code == "-....-") return "-";
  if (code == "-..-.") return "/";
  if (code == "-.--.") return "(";
  if (code == "-.--.-") return ")";
  if (code == ".-..-.") return "\"";
  if (code == "-...-") return "=";
  if (code == ".-.-.") return "+";
  if (code == ".--.-.") return "@";
  // UNKNOWN MORSE CODE
  // If the sequence is not in our translation table, return the original dots and dashes.
  return code;
}
