/************* TGTWidgets Library Usage Overview ***************
class TGTScreen in TGTWidgets.h file is the 'Screen' Widget-Container and new-widget factory for all Widgets.
Therefore; It's interface contains all supported widget-types and accessable functions
Widgets themselves should never be directly created/accessed (breaks navigation ability).
Any Widget that needs outside value updates/set needs a Widget-Handler Unique-ID# assigned [WH] for access identity.

1. Navigation.  
- Send a Button Press signal to TGTScreen obj (e.g. OnScreen) by a NAVKEY (#defined in TGT6KeypadDefs.h)
- Every sent NAVKEY gets a returned key { NavKey = OnScreen->OnScreenNavigate(yButton); }
- If TGTScreen or TGTWidget uses the sent NAVKEY; it returns NAVKEYNONE
- Else; it returns NAVKEY un-touched for upper-level (i.e. Screen-to-Screen) navigation
- NAVSETVAL (0xEE) is returned when UI sets a new value.  see below.

2. LIVE value updates via gotValue().
- Assign a value at any-time through { gotValue(ScreenUID, Widget-Handlers-UID, value); }.
- Widgets will update the value at any time while the screen is on the display.
- Widgets are created once; their values are updated independently at runtime.

3. UI interactive widget value setting
- A UI completed SET value returns(NavKey) special value NAVSETVAL (0xEE) to trigger application.
- Use below functions to assign newly UI-SET value to a variable identified by the Widget's [WH]andleUID().
- uint16_t SelectedWHandleUID(); // [WH]Widget-Handle of newly SET, will determine the variable to set to reflect the change
- char*    SelectedWchValue();   // char* value of newly SET CharVal widget
- uint16_t SelectedWValue();     // Value of newly SET NumVal widget
*/
#include <Adafruit_ST7735.h>
#include <OneSlot9pt7b.h>

#include "DigKeyPadBD241S.h"
// Class KeyPad, uses hard-coded interupts; thus hard-coded assigned Pins
// All Button-Keys are INPUT_PULLUP,ActiveLOW pulled-up in Constructor on D2=Left, D3=Down, D10=Right, D11=Up, D12=Set, D13=Get (D13 needs 2.2Kohm Pull-Up due to onboard LED)

#include "TGTWidgets.h"

// Debug defines for TGTDB
#define DB_ERROR  1
#define DB_ENTER  1
#define DB_INFO   1
// Debug Flags and Section Active Flags
#define DBUI      1 // User-Interface
#define DBHW      1 // Hardware
#define DBDB      1 // Database
#define DBL       1 // Link
#define DBH       1 // Helper
#define DBS       1 // System

#define SCRHANDLE_TESTMENU 0x0001

// Tode Edit Widget Handles
#define WHTITLE         0x0A00
#define WHNODENAME      0xDA02    // D for Widget
#define WHSECNET        0xDA03
#define WHRADIOID       0xDA04
#define WHNETID         0xDA05
#define WHRFADDR        0xDA06
#define WHRFFREQ        0xDA07
#define WHSIGNED        0xDA08
#define WHFLAGS         0xDA09

#define NAMECHARARR     10
char chName[NAMECHARARR] = "new";

Adafruit_ST7735 oDSP(/*cs*/6,/*dc*/7,/*rst*/5);             // TFT Display driver (cs, dc(rs)(cd), rst)
KeyPad*         ButtonCapture = nullptr;                    // Keypad Button Capture
TGTScreen*      OnScreen = nullptr;
uint8_t NavKey = 0;
Adafruit_GFX& GFX = oDSP;                         // Base class pointer
uint64_t bitFlagLimit = 0x0000FFFFFFFCFFFF;
//uint64_t bitFlagLimit = 0;

void setup() {
  Serial.begin(115200);
  Serial.println(F("TGTArduinoUI Library Test"));

  oDSP.initR    (INITR_BLACKTAB);                     // Initialize ST7735 of the GFX library
  pinMode       (/*LightPin*/4, OUTPUT);              // Drive TFT Backlight
  digitalWrite  (/*LightPin*/4, /*LightActive*/HIGH); // HIGH
  GFX.setRotation(2);                                 // Tode HW TFT pins sit at bottom (upside-down)
  GFX.setFont(&OneSlot9pt7b);                         // Set the Text Font; it's pxSize is #defined in TGTWidgets.h

  OnScreen = new TGTScreen(GFX,SCRHANDLE_TESTMENU);

  //(0=NotSelectable)Slct#,      Column,          Row,  FLabel/DataType, [WH]Widget-Handler/Access#
  OnScreen->NewWFLabel  (1,TFT_COL_X(0), TFT_ROW_Y(0), F("Test Menu"),WHTITLE);
  OnScreen->NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(1), F("Name:"));
  
  OnScreen->NewWCharVal (2,TFT_COL_X(5), TFT_ROW_Y(1), /*charSize*/NAMECHARARR, /*RW*/true, /*WH*/WHNODENAME); // Remains nullptr, till gotValue() assigns a char*
  OnScreen->gotValue(SCRHANDLE_TESTMENU, WHNODENAME, chName);                          // Assign char* 'chName' to Widget WHNODENAME
  
  OnScreen->NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(2), F("SecNet:"));
  OnScreen->NewWNumVal  (3,TFT_COL_X(7), TFT_ROW_Y(2), TBYTE+THEX+TSETPD, WHSECNET); //DataTypes TBYTE,TUINT,TSINT + THEX,TDEC + Settable? TSETPD(Per-Digit),TSET(inc/dec)
  
  OnScreen->NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(3), F("Radio:"));
  
  uint8_t RadioID = OnScreen->NewEnumListF();
  OnScreen->NewWEnumVal (0,TFT_COL_X(6), TFT_ROW_Y(3), RadioID, false, WHRADIOID); // Settable = false (i.e. Read Only), Use AddEnum() to load it
  OnScreen->AddEnum(RadioID,0,F("NOTGOT"));       // Add Enums
  OnScreen->AddEnum(RadioID,1,F("UNKNOWN"));
  OnScreen->AddEnum(RadioID,2,F("E22400T30D"));
  OnScreen->AddEnum(RadioID,3,F("E22400T33D"));
  OnScreen->AddEnum(RadioID,4,F("E22900T30D"));
  OnScreen->AddEnum(RadioID,5,F("E32433T20D"));
  OnScreen->AddEnum(RadioID,6,F("E32433T30D"));
  OnScreen->AddEnum(RadioID,7,F("E220400T30D"));

  OnScreen->NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(4), F("NetID:"));
  OnScreen->NewWNumVal  (4,TFT_COL_X(6), TFT_ROW_Y(4), TUINT+THEX+TSETPD, WHNETID); // Value Range TUINT+THEX is 0x0000-0xFFFF(the default)

  OnScreen->NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(5), F("RFAddr:"));
  OnScreen->NewWNumVal  (5,TFT_COL_X(7), TFT_ROW_Y(5), TUINT+THEX+TSETPD, WHRFADDR,F("0:FFFF")); // Value Range TUINT+THEX is 0x0000-0xFFFF assigned, un-needed though

  OnScreen->NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(6), F("Freq:"));
  OnScreen->NewWNumVal  (6,TFT_COL_X(7), TFT_ROW_Y(6), TUINT+TDEC+TSETPD, WHRFFREQ,F("850:930")); // Value Range TUINT+TDEC is 850-930Mhz

  OnScreen->NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(7), F("Signed:"));
  OnScreen->NewWNumVal  (7,TFT_COL_X(7), TFT_ROW_Y(7), TSINT+TDEC+TSETPD, WHSIGNED,F("-50:930")); // Value Range TSINT+TDEC is -50 to +930

  OnScreen->NewWFLabel  (0,TFT_COL_X(0), TFT_ROW_Y(8), F("Flags:"));
  OnScreen->NewWNumVal  (8,TFT_COL_X(7), TFT_ROW_Y(8), TBYTE+TDEC+TSETPD, WHFLAGS, bitFlagLimit); // Value Range 0-15 & 18-47 0x0000FFFFFFFCFFFF



  OnScreen->gotValue(SCRHANDLE_TESTMENU, WHRADIOID, 4); // Assign a Value to WHRADIOID

  ButtonCapture = new KeyPad(/*Debounce*/200, /*HoldRepeat*/2000, /*BuzzPin*/0xFF);
  ButtonCapture->StartCapture();

}

void loop() {
  uint8_t yButton = ButtonCapture->Button();

  if(yButton!=NAVKEYNONE) { 
    NavKey = OnScreen->OnScreenNavigate(yButton);
    if(NavKey==NAVSETVAL) {
      uint16_t SetWH = OnScreen->SelectedWHandleUID();
      Serial.print("SetWH=");Serial.println(SetWH,HEX);
      Serial.print("New value=");
      if(SetWH==WHNODENAME)   { Serial.println(OnScreen->SelectedWchValue());   }
      else if(SetWH==WHSIGNED){ Serial.println((int)OnScreen->SelectedWValue());}
      else                    { Serial.println(OnScreen->SelectedWValue());     }
    }
  }
}
