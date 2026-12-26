/* =========================================================================
 *  Project 1 -- Morse Station                   EE/CE 2302, Fall 2026
 *
 *  Starter sketch.  This compiles as it stands and does nothing useful.
 *  Everything you have to write is marked TODO.  Work through the stages
 *  in the order the handout gives them.
 *
 *  Fill in the five constants and the code book from YOUR handout.  Your
 *  book is not the same as anybody else's, and the grader checks against
 *  yours, so copying a Morse table off the web will fail.
 * ========================================================================= */

/* ---- your board ------------------------------------------------------- */
/* Set LED_PIN to the pin your LED is on.  LED_BUILTIN is the one soldered
 * to the board, which works but is small.  An external LED through a
 * resistor is easier to read.
 *
 * BUZZER_PIN: leave it at -1 if you have no buzzer.  The code below drives
 * it like an LED, which is what an "active" buzzer module wants.  If yours
 * is a bare passive element it will click instead of beep -- use tone() on
 * it instead, and say so in your report.                                   */
#define LED_PIN     LED_BUILTIN
#define BUZZER_PIN  -1

/* ---- which stage ------------------------------------------------------ */
/* Uncomment this when you get to stage 4.  It has to live up here, above
 * everything that asks about it -- the preprocessor reads the file from
 * the top down and does not go back.                                      */
 #define STAGE4 

#ifdef STAGE4

extern const unsigned char PACKED[36];

int packedLength(unsigned char b);
char packedElement(unsigned char b, int i);

void printTable();
#endif

/* ---- your station ----------------------------------------------------- */
const char BOARD_NAME[] = "ESP32 S3";
const char NETID[]      = "dal846289";
const char CALLSIGN[]   = "W3IOS";
const int  WPM          = 8;    /* FILL IN: your speed, from the handout  */
const char MESSAGE[]    = "CQ DE W3IOS COMPILER 88 K";

/* ---- your code book --------------------------------------------------- */
/* Copy your table off the handout.  Index 0..25 is A..Z, 26..35 is 0..9.
 * Use only '.' and '-' characters.                                        */
// /*const char *CODE[36] = {
//   /* A */
// ".--", /* B */ ".-", /* C */ "..", /* D */ ".--.", /* E */ "-..",
//   /* F */ "-.", /* G */ "--.", /* H */ "...-", /* I */ "-...", /* J */ "--.-",
//   /* K */ "....", /* L */ ".", /* M */ "..-", /* N */ "--", /* O */ ".-..",
//   /* P */ "-", /* Q */ "..-.", /* R */ "---", /* S */ ".-.", /* T */ "...",
//   /* U */ "-.-.", /* V */ "-..-", /* W */ ".---", /* X */ "--..", /* Y */ "-.-",
//   /* Z */ "-.--",
//   /* 0 */ "----.", /* 1 */ "....-", /* 2 */ "--...", /* 3 */ ".----", /* 4 */ "---..",
//   /* 5 */ "..---", /* 6 */ "-----", /* 7 */ ".....", /* 8 */ "...--", /* 9 */ "-...."
// /*};

/* =========================================================================
 *  Timing
 * ========================================================================= */

/* The length of a dot, in milliseconds.  See the handout for where the
 * 1200 comes from.  Your WPM was chosen so this divides evenly.           */
int unitMs()
{
  return 1200 / WPM;
}

/* ---------------------------------------------------------------------- */
/* STAGE 2 TODO: turn a character into an index into CODE[].
 *
 * 'A'..'Z' -> 0..25,  '0'..'9' -> 26..35.  A space is not a character you
 * look up -- it is a gap, and the sender handles it.  Decide what you want
 * to return for anything else, and be consistent about it.               */
int codeIndex(char c)
{
  (void)c;

  if (c>='A' && c<= 'Z')
    return c -'A';

  if (c>='0' && c<='9')
    return c -'0'+ 26;
  
  return -1;                                  /* TODO */
}

/* ---------------------------------------------------------------------- */
/* STAGE 2 TODO: the total transmission time of MESSAGE, in milliseconds.
 *
 * Walk the message and add up units: dot 1, dash 3, gap inside a character
 * 1, gap between characters 3, gap between words 7.  No gap after the last
 * element.  Then multiply by unitMs().
 *
 * Compute this.  Do not measure it with millis() -- that gives you what
 * your program did, not what it should have done, and the whole point is
 * to compare the two.                                                     */
unsigned long totalTimeMs()
{
  unsigned long totalUnits = 0;
  for (int i = 0; MESSAGE[i] !='\0'; i++) {
    if(MESSAGE[i] == ' '){
      continue;
    }
    int index = codeIndex(MESSAGE[i]);

    if(index <0){
      return 0;
    }

    unsigned char packed = PACKED[index];
    int length = packedLength(packed);

    for(int j = 0; j < length; j++){

      char element = packedElement(packed,j);

      if(element =='.'){
        totalUnits +=1;
      }
      else if(element=='-'){
        totalUnits +=3;
      }

      if(j < length-1){
        totalUnits +=1;
      }
    }

    if(MESSAGE[i+1]==' '){
      totalUnits +=7;
    }
    else if(MESSAGE[i+1] !='\0'){
      totalUnits +=3;
    }

  }
  return totalUnits *unitMs();                                   /* TODO */
}

/* =========================================================================
 *  Output
 * ========================================================================= */

/* ---------------------------------------------------------------------- */
/* STAGE 2 TODO: print the encoded message on one line.
 *
 *   one space between characters
 *   space slash space between words
 *   no trailing space
 *
 * The caller has already printed "ENC " and will print the newline.      */
void printEnc()
{
  for (int i =0; MESSAGE[i] !='\0'; i++){
  if(MESSAGE[i] == ' '){
    Serial.print(" / ");
    continue;
  }
   int index = codeIndex(MESSAGE[i]);
   if(index >= 0){
    unsigned char packed = PACKED[index];
    int length = packedLength(packed);

    for(int j = 0; j <length; j++){
      Serial.print(packedElement(packed,j));
    }
   }

   if(MESSAGE[i+1]!='\0' && MESSAGE[i+1]!=' '){
    Serial.print(" ");
   }
  }
}
/* This is the block the grader reads.  The format is fixed -- do not
 * change the spelling or the order.  You should not need to edit this
 * function at all.                                                        */
void printHeader()
{
  Serial.println(F("MORSE STATION"));

  Serial.print(F("BOARD "));  Serial.println(BOARD_NAME);
  Serial.print(F("NETID "));  Serial.println(NETID);
  Serial.print(F("WPM "));    Serial.println(WPM);
  Serial.print(F("UNIT "));   Serial.println(unitMs());
  Serial.print(F("MSG "));    Serial.println(MESSAGE);

  Serial.print(F("ENC "));    printEnc();  Serial.println();
  Serial.print(F("TIME "));   Serial.println(totalTimeMs());

#ifdef STAGE4
  Serial.print(F("TABLE "));  printTable();  Serial.println();
#endif

  Serial.println(F("END"));
}

/* =========================================================================
 *  The LED
 * ========================================================================= */

void keyOn()
{
  digitalWrite(LED_PIN, HIGH);
#if BUZZER_PIN >= 0
  digitalWrite(BUZZER_PIN, HIGH);
#endif
}

void keyOff()
{
  digitalWrite(LED_PIN, LOW);
#if BUZZER_PIN >= 0
  digitalWrite(BUZZER_PIN, LOW);
#endif
}

/* =========================================================================
 *  STAGE 1 and 2 -- the simple sender
 *
 *  This version is allowed to use delay().  Get it working, keep a copy,
 *  and then replace it in stage 3.
 * ========================================================================= */

/* An example, so you can see one element go out.  Stage 1 is this, driven
 * from a code string instead of hard-coded, with the right gaps.          */
/*void sendElementBlocking(char element)
{
  keyOn();
  delay(element == '-' ? 3 * unitMs() : unitMs());
  keyOff();
*}

/* STAGE 1/2 TODO: send one character, then the whole message.
 *
 * Remember the gaps go BETWEEN things, so a character does not end with a
 * gap and the message does not end with one either.                       */
/*void sendMessageBlocking()
{
 for(int i = 0; MESSAGE[i] !='\0'; i++){
  if(MESSAGE[i]==' '){
    continue;
  }
  int index = codeIndex(MESSAGE[i]);
  const char *pattern = CODE[index];

  for(int j = 0; pattern[j] !='\0';j++){
    sendElementBlocking(pattern[j]);

    if(pattern[j+1]!='\0'){
      delay(unitMs());
    }
  }
  int next = i+1;
  if(MESSAGE[next] !='\0'){
    if(MESSAGE[next]==' '){
      delay(7*unitMs());

      while(MESSAGE[next]==' '){
        next++;
      }
      i = next-1;
    }
    else{delay(3*unitMs());}
  }
 } /* TODO */
/*}

/* =========================================================================
 *  STAGE 3 -- the same thing without delay()
 *
 *  Keep where you are in variables.  Every time loop() runs, ask whether
 *  the current step is over yet; if it is, move to the next one.  Nothing
 *  below this line may call delay().
 * ========================================================================= */

enum SendState { IDLE, ELEMENT_ON, GAP_ELEMENT, GAP_CHAR, GAP_WORD, DONE };

SendState state      = IDLE;
unsigned long stepEndsAt = 0;   /* millis() value when the current step ends */
int charPos    = 0;             /* where we are in MESSAGE                   */
int elementPos = 0;             /* where we are in that character's code     */
/* STAGE 3 TODO: advance the state machine if the current step has ended.
 *
 * Called from loop() as often as possible.  It must return quickly whether
 * or not anything happened.
 *
 * A note on the clock: compare like this
 *
 *     if ((long)(millis() - stepEndsAt) >= 0) { ... }
 *
 * rather than millis() >= stepEndsAt.  Ask yourself what happens to the
 * second version when millis() rolls over, and put the answer in your
 * report for a point of extra credit.                                     */
 void startElement()
{
  int index = codeIndex(MESSAGE[charPos]);
  unsigned char packed  = PACKED[index];

  char element = packedElement(packed, elementPos);

  keyOn();

  if (element == '-') {
    stepEndsAt = millis() + 3 * unitMs();
  }
  else {
    stepEndsAt = millis() + unitMs();
  }

  state = ELEMENT_ON;
}

void sendTick()
{
  if (state == DONE) {
    return;
  }

  // Start transmission
  if (state == IDLE) {
    charPos = 0;
    elementPos = 0;

    if (MESSAGE[charPos] == '\0') {
      state = DONE;
      return;
    }

    startElement();
    return;
  }
if ((long)(millis() - stepEndsAt) >= 0) {
  switch (state)
  {
    case ELEMENT_ON:
    {
      keyOff();

      int index = codeIndex(MESSAGE[charPos]);
      unsigned char packed = PACKED[index];

      if (elementPos + 1 < packedLength(packed)) {
        state = GAP_ELEMENT;
        stepEndsAt = millis() + unitMs();
      }
      else if (MESSAGE[charPos + 1] == ' ') {
        state = GAP_WORD;
        stepEndsAt = millis() + 7 * unitMs();
      }
      else if (MESSAGE[charPos + 1] != '\0') {
        state = GAP_CHAR;
        stepEndsAt = millis() + 3 * unitMs();
      }
      else {
        state = DONE;
      }

      break;
    }

    case GAP_ELEMENT:
    {
      elementPos++;
      startElement();

      break;
    }

    case GAP_CHAR:
    case GAP_WORD:
    {
      bool wordGap = (state == GAP_WORD);

      charPos++;

      if (wordGap) {
        while (MESSAGE[charPos] == ' ') {
          charPos++;
        }
      }

      elementPos = 0;

      if (MESSAGE[charPos] == '\0') {
        state = DONE;
      }
      else {
        startElement();
      }

      break;
    }

    default:
      break;

  } // End of switch
}   // End of if
}   // End of sendTick()
  

/* =========================================================================
 *  STAGE 4 -- one byte per character
 *
 *  bit   7   6   5   4   3   2   1   0
 *      +---+---+---+---+---+---+---+---+
 *      |  length   |      pattern      |
 *      +---+---+---+---+---+---+---+---+
 *         1 .. 5      MSB first, dot = 0, dash = 1
 *
 *  Define STAGE4 at the top of this file to switch the program over to the
 *  packed table.  Your ENC, TIME and the blinking must come out exactly
 *  the same as they did in stage 3.
 * ========================================================================= */

#ifdef STAGE4

/* STAGE 4 TODO: your book again, as 36 bytes, A..Z then 0..9.
 *
 * Work them out by hand or write a throwaway sketch that packs CODE[] and
 * prints the bytes -- either is fine, and the second is faster.  On an AVR
 * put this in flash with PROGMEM if you want to see the RAM go down.      */
const unsigned char PACKED[36] = { 
  /* A */ 0x6C, /* B */ 0x48, /* C */ 0x40, /* D */ 0x8C,
  /* E */ 0x70, /* F */ 0x50, /* G */ 0x78, /* H */ 0x82,
  /* I */ 0x90, /* J */ 0x9A, /* K */ 0x80, /* L */ 0x20,
  /* M */ 0x64, /* N */ 0x58, /* O */ 0x88, /* P */ 0x30,
  /* Q */ 0x84, /* R */ 0x7C, /* S */ 0x68, /* T */ 0x60,
  /* U */ 0x94, /* V */ 0x92, /* W */ 0x8E, /* X */ 0x98,
  /* Y */ 0x74, /* Z */ 0x96,

  /* 0 */ 0xBE, /* 1 */ 0xA1, /* 2 */ 0xB8, /* 3 */ 0xAF,
  /* 4 */ 0xBC, /* 5 */ 0xA7, /* 6 */ 0xBF, /* 7 */ 0xA0,
  /* 8 */ 0xA3, /* 9 */ 0xB0 
  };

/* STAGE 4 TODO: how many elements are in this byte, and what are they?   */
int packedLength(unsigned char b)
{
  return (b >> 5) & 0x07;                                  /* TODO */
}

char packedElement(unsigned char b, int i)
{
  unsigned char pattern = b & 0x1F;

  int bit = (pattern >> (4 - i)) & 1;

  return bit ? '-' : '.';                              /* TODO */
}

/* STAGE 4 TODO: print all 36 bytes, two uppercase hex digits each, single
 * spaces between them, no trailing space.  Watch the bytes below 0x10 --
 * they need the leading zero.                                             */
void printTable()
{
  for (int i = 0; i<36; i++){

    if(PACKED[i]<0x10){
      Serial.print("0");
    }
    Serial.print(PACKED[i], HEX);

    if(i<35){
      Serial.print(" ");
    }
  }
}

#endif /* STAGE4 */

/* =========================================================================
 *  Arduino entry points
 * ========================================================================= */

unsigned long nextTick = 0;
unsigned long tickCount = 0;

void setup()
{
  Serial.begin(115200);
  /* Boards with native USB need a moment before anything printed is seen.
   * Do not wait forever -- the board has to work when it is not plugged
   * into a computer.                                                      */
  unsigned long waitUntil = millis() + 2000;
  while (!Serial && (long)(millis() - waitUntil) < 0) { }

  pinMode(LED_PIN, OUTPUT);
#if BUZZER_PIN >= 0
  pinMode(BUZZER_PIN, OUTPUT);
#endif
  keyOff();


  printHeader();

  nextTick = millis() +1000;
}

void loop()
{
  /* STAGE 3: this is the proof.  While the message is going out, this line
   * still has to appear once a second.  If it drifts or stalls, something
   * in your sender is still blocking.                                     */
  if ((long)(millis() - nextTick) >= 0) {

    nextTick = millis() + 1000;

    Serial.print(F("TICK "));
    Serial.println(++tickCount);
  }

  sendTick();
  
}

