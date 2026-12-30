/******************************************************************************************************************/ /**
 * @file    TGTWidgets.h
 * @brief   AdaFruit UI display widgets and TGTScreen container with button navigation.
 *********************************************************************************************************************/
#pragma once

#include <avr/pgmspace.h>
#include <Adafruit_ST7735.h>
#include "TGT6KeypadDefs.h"

// Master Defines
#define MAXWIDGETSPERSCR  30
#define MAXENUMS          64
#define MAXENUMLISTS      10

#define SINONE            0x8000 //-32,768
#define INONE             0xFFFF
#define BNONE             0xFF

// TGTWidgets configuration (formerly TGTWidgetsConfig.h)
// 1.8in ST7735S TFT is 128x160
#define TFT_WIDTH   128
#define TFT_HEIGHT  160

#define FONT_X      8           // Chosen Font xAdvance per character
#define FONT_Y      16          // Chosen Font yAdvance per line
#define TFT_VAL_X   100         // Left-Align Control Values

#define TFT_ROWS        (TFT_HEIGHT / FONT_Y)
#define TFT_ROW_Y(row)  (((row) + 1) * FONT_Y)  // Position by bottom-left so row 0; actually bottom row 1.
#define TFT_COL_X(col)  (((col) + 0) * FONT_X)
#define CHARSPERROW     (TFT_WIDTH / FONT_X)

#define NAVSETVAL       0xEE      // Reserved. Used in UIBase.h
// Nav Screens Identity
#define NSNONE          0xFFFF    // Reserved. Used in UIBase.h

// Multi-Use Widget Handles
#define WHNONE          0xFFFF  // Reserved. Used in UIBase.h
#define WHTITLE         0xFFFA  // Reserved. Used in Color Scheme

///@defgroup COLORSCHEME Color Scheme
///@{  
#define NSC_BG          ST77XX_BLACK
#define NSC_LINE        ST77XX_DARKGREEN
// WCT = Widget Color Title Label
#define WCT_STD_TC      ST77XX_BLUE
#define WCT_STD_BG      ST77XX_BLACK
#define WCT_SEL_TC      ST77XX_WHITE
#define WCT_SEL_BG      ST77XX_BLUE
// WCL = Widget Color Label (not title)
#define WCL_STD_TC      ST77XX_PEACH
#define WCL_STD_BG      ST77XX_BLACK
#define WCL_SEL_TC      ST77XX_BLACK
#define WCL_SEL_BG      ST77XX_SKYBLUE

// WCV = Widget Color Value (STD/SEL) or with Status
#define WCV_STD_TC      ST77XX_SKYBLUE  // Standard Value
#define WCV_STDGET_TC   ST77XX_ORANGE
#define WCV_STDGOT_TC   ST77XX_GREEN
#define WCV_STDEXP_TC   ST77XX_MAGENTA
#define WCV_STD_BG      ST77XX_BLACK    // Value Standard Background

#define WCV_SEL_TC      ST77XX_BLUE     // SEL Value Text Color
#define WCV_SELGET_TC   ST77XX_ORANGE
#define WCV_SELGOT_TC   ST77XX_DARKGREEN
#define WCV_SELEXP_TC   ST77XX_MAGENTA
#define WCV_SEL_BG      ST77XX_WHITE    // SEL Value Background

// Edit Mode (EDIT,PD w/BAD)
#define WCV_EDIT_TC     ST77XX_BLACK    // EDIT Text Color
#define WCV_EDIT_BG     ST77XX_YELLOW   // EDIT Background
#define WCV_EDIT_BGBAD  ST77XX_LIGHTRED // EDIT Bad Value Background
#define WCV_EDIT_BGPD   ST77XX_WHITE    // EDIT PER-DIGIT Background

///@}
 /* Ada Library ready-made 16-bit ('565') color settings:
 #define ST77XX_BLACK   0x0000
 #define ST77XX_WHITE   0xFFFF
 #define ST77XX_RED     0xF800
 #define ST77XX_GREEN   0x07E0
 #define ST77XX_BLUE    0x001F
 #define ST77XX_CYAN    0x07FF
 #define ST77XX_MAGENTA 0xF81F
 #define ST77XX_YELLOW  0xFFE0
 #define ST77XX_ORANGE  0xFC00
*/
#define ST77XX_PEACH        0xFDD0
#define ST77XX_DARKGREEN    0x03E0
#define ST77XX_LIGHTRED     0xFA80
#define ST77XX_SKYBLUE      0x867D

// WNumVal DataTypes
#define TTYPEMSK  0b00011000  // Bits 4–3
#define TBYTE     0b00000000  // Byte             0bxxx0 0xxx
#define TUINT     0b00001000  // Unsigned integer 0bxxx0 1xxx
#define TSINT     0b00010000  // Signed integer   0bxxx1 0xxx

#define TBASEMSK  0b00100000  // Bit 5
#define THEX      0b00100000  // Hexadecimal      0bxx1x xxxx
#define TDEC      0b00000000  // Decimal          0bxx0x xxxx

#define TSETMSK   0b11000000  // Bits 7–6
#define TNOSET    0b00000000  // Not settable     0b00xx xxxx
#define TSET      0b01000000  // Settable         0b01xx xxxx
#define TSETPD    0b11000000  // Settable, per digit 0b11xx xxxx

// Widget Value Status
#define VALSTS_NOTGOT    0
#define VALSTS_GOTSTATIC 1
#define VALSTS_GETTING   2
#define VALSTS_GOT       3
#define VALSTS_EXPIRED   4

#define VALSTS_GETTIMEOUTMS  8000  // How long getting a value is allowed before VALSTS_NOTGOT is set
#define VALSTS_GOTEXPIRESMS  8000  // How long a got value stays 'Live'/Green until VALSTS_EXPIRED
//-------------------------------------------------------------------------------------------------
template<typename T, size_t N>
constexpr size_t ArraySize(T (&)[N]) { return N; }

extern const uint16_t MultiplierDEC[4];
extern const uint16_t MultiplierHEX[4];

///@class   TGTWidget
///@brief   Base Class for all Widgets.
///@details
/// Notes about Navigate:
/// - Button Presses should go as far as they can un-touched (i.e. Down to the Widget)
/// - if Key preforms Widget Event then return NAVKEYNONE or a Specific Event Driver.
/// - else the Key will return to OnScreen for OnScreen Events.
/// - therefore; Returned key presses can be used by upper-level navigation.
/// - Note: The general flow will be processed events will return immediately while unused keys drop to a main Return.
/// - In this way the KEY is consumed by the object looking-for/using it.
class TGTWidget {
public:
  TGTWidget(byte _SelectNum, Adafruit_GFX* _GFX, uint8_t _PosX, uint8_t _PosY, bool _Settable, uint16_t _WHandleUID);
  virtual ~TGTWidget() = default;

  uint8_t       SelectNum;
  uint16_t      WHandleUID = 0xFFFF;

  virtual int   Value();                      ///< get Widgets integer value
  virtual bool  Value(int _Value);            ///< set Widgets integer value
  virtual void  gettingValue();               ///< for Expiring Widgets flags beginning of getting the value
  virtual char* chValue();                    ///< get char* of chValue
  virtual bool  chValue(char* _Value);        ///< set char* of chValue
  virtual bool  chValue(const char* _Value);  ///< set const char* of chValue i.e. for Read only
  bool          Selected();                   ///< returns is Widget currently selected
  void          Selected(bool _Selected);     ///< set the Widget as currently selected
  virtual void  Loop();                       ///< for value expired timer

  virtual void    Display(bool _BlankVal=false);  
  virtual uint8_t WidgetNavigate(uint8_t _Button);
  
protected:
  Adafruit_GFX* GFX = nullptr;
  uint8_t       PosX, PosY, EditPos=0;
  bool          Settable = false, EditMode = false, bSelected = false, ValExpires = false;
  uint32_t      ValGetting_ms = 0, ValGot_ms = 0;
  uint8_t       ValStatus = VALSTS_NOTGOT;
};
//--------------------------------------------------------------------------------------------------------------------------------
class WFLabel : public TGTWidget {
public:
  WFLabel(uint8_t _SelectNum, Adafruit_GFX* _GFX, uint8_t _PosX, uint8_t _PosY, const __FlashStringHelper* _Label, uint16_t _WHandleUID = WHNONE );

  void Display(bool _BlankVal=false) override;
  // WidgetNavigate() No Set Mode so Button just returns from TGTWidget

private:
  const __FlashStringHelper* Label;
};
//--------------------------------------------------------------------------------------------------------------------------------
class WChLabel : public TGTWidget {
public:
  WChLabel(uint8_t _SelectNum, Adafruit_GFX* _GFX, uint8_t _PosX, uint8_t _PosY, int _charSize, const char* _Label, uint16_t _WHandleUID = WHNONE);
  ~WChLabel() override;
  
  void Display(bool _BlankVal=false) override; 
  // WidgetNavigate() No Set Mode so Button just returns from TGTWidget
  
private:
  char* Label = nullptr;
  int charSize;
};
//--------------------------------------------------------------------------------------------------------------------------------
// In EditMode GET button toggles character sets, Up/Down incr/decr character within the set
// Set 1	0x20–0x3A	Space through ':'   e.g. |sp|!|"|#|$|%|&|'|(|)|*|+|,|-|.|/|0|1|2|3|4|5|6|7|8|9|:|
// Set 2	0x40–0x5A	@ through Z         e.g.  |@|A|B|C|D|E|F|G|H|I|J|K|L|M|N|O|P|Q|R|S|T|U|V|W|X|Y|Z|
// Set 3	0x60–0x7A	` through z         e.g.  |`|a|b|c|d|e|f|g|h|i|j|k|l|m|n|o|p|q|r|s|t|u|v|w|x|y|z|
class WCharVal : public TGTWidget {
public:
  WCharVal(uint8_t _SelectNum, Adafruit_GFX* _GFX, uint8_t _PosX, uint8_t _PosY, int _charSize, bool _Settable = false, uint16_t _WHandleUID = WHNONE);
  bool    chValue(char* _Value) override;
  bool    chValue(const char* _Value) override;
  char*   chValue() override;
  void    Display(bool _BlankVal=false) override;
  uint8_t WidgetNavigate(uint8_t _Button) override;
protected:
  char* Valchar = nullptr;
  int   charSize;
};
//--------------------------------------------------------------------------------------------------------------------------------
class WNumVal : public TGTWidget {
public:
  WNumVal(uint8_t _SelectNum, Adafruit_GFX* _GFX, uint8_t _PosX, uint8_t _PosY, uint8_t _VDataType,
          uint16_t _WHandleUID=WHNONE, bool _ValExpires = false);
  WNumVal(uint8_t _SelectNum, Adafruit_GFX* _GFX, uint8_t _PosX, uint8_t _PosY, uint8_t _VDataType,
          uint16_t _WHandleUID, const __FlashStringHelper* _Rng, bool _ValExpires = false);

  int     Value()                         override;
  bool    Value(int _Value)               override;
  void    gettingValue()                  override;
  void    Display(bool _BlankVal=false)   override;
  uint8_t WidgetNavigate(uint8_t _Button) override;
  void    Loop()                          override;

private:
  uint8_t                     VDataType, VBase, maxDigits=BNONE;
  uint16_t                    uiValue = 0;
  int16_t                     iValueGotInEdit = SINONE;
  bool                        PerDigit = true;
  const __FlashStringHelper*  Rng = nullptr;
  
  // Range Check Functions
  int16_t ReadRngNum(PGM_P &Rng, uint8_t Base);
  int16_t NextValInRng(int16_t currVal, const __FlashStringHelper* _Rng, uint8_t Base);
  int16_t PrevValInRng(int16_t currVal, const __FlashStringHelper* _Rng, uint8_t Base);
  bool    IsValidRng  (int16_t currVal, const __FlashStringHelper* _Rng, uint8_t Base);
  uint8_t MaxDigitsInRng(const __FlashStringHelper* _Rng, uint8_t Base);
};
//-----------------------------------------------------------------------------------------------------------------------------------------
class EnumListChar {
public:
  EnumListChar();
  ~EnumListChar();
  EnumListChar(const EnumListChar&) = delete;
  EnumListChar& operator=(const EnumListChar&) = delete;
  
  uint8_t MaxChars = 0;
  bool AddEnum(int _iVal, const char* _Label);
  bool DelEnums();
  int iVal(uint8_t _Idx) const;
  char* Label(uint8_t _Idx) const;
private:
  int16_t   iValueGotInEdit = SINONE;
  char** chEnumLbls[(MAXENUMS + 9) / 10] = {};
  int* EnumVal[(MAXENUMS + 9) / 10] = {};
};
//-----------------------------------------------------------------------------------------------------------------------------------------
class EnumListF {
public:
  EnumListF();
  ~EnumListF();
  EnumListF(const EnumListF&) = delete;
  EnumListF& operator=(const EnumListF&) = delete;
  
  uint8_t MaxChars = 0;
  bool AddEnum(int _iVal, const __FlashStringHelper* _Label);
  bool DelEnums();
  int iVal(uint8_t _Idx) const;
  const __FlashStringHelper* Label(uint8_t _Idx) const;
private:
  const __FlashStringHelper** FEnum[(MAXENUMS + 9) / 10] = {};
  int* EnumVal[(MAXENUMS + 9) / 10] = {};
};
//--------------------------------------------------------------------------------------------------------------------------------
class WEnumVal : public TGTWidget {
public:
WEnumVal(uint8_t _SelectNum, Adafruit_GFX* _GFX, uint8_t _PosX, uint8_t _PosY, EnumListChar* _pEnumChar, EnumListF* _pEnumF, bool _Settable = false, uint16_t _WHandleUID = WHNONE, bool _ValExpires = false);

int     Value()                         override;
bool    Value(int _Value)               override;
void    gettingValue()                  override;
void    Display(bool _BlankVal=false)   override;
uint8_t WidgetNavigate(uint8_t _Button) override; 
void    Loop()                          override;
private:
  EnumListChar* pEnumChar = nullptr;
  EnumListF*    pEnumF = nullptr;
  uint8_t       EnumIdx = 0;
  bool          bEValFound = false;
  int16_t       iValueGotInEdit = SINONE;
};
//-----------------------------------------------------------------------------------------------------------------------------------------
class TGTScreen {
public:
TGTScreen(Adafruit_GFX& _GFX, uint16_t _NScrIdx);
~TGTScreen();

uint16_t NScrIdx = NSNONE;
    
virtual void  Loop();
virtual void  ClearScreen();
virtual void  DisplayScreen() { } // Screen Specific
void          WDisplay(uint16_t _WHandleUID, bool _BlankVal=false);
uint16_t      SelectedWHandleUID();
char*         SelectedWchValue();
uint16_t      SelectedWValue();
virtual bool  gotValue(uint16_t _NScrIdx, uint16_t _WHandleUID, int _Value);
virtual bool  gotValue(uint16_t _NScrIdx, uint16_t _WHandleUID, char* _Value);
virtual bool  gotValue(uint16_t _NScrIdx, uint16_t _WHandleUID, const char* _Value);
virtual void  gettingValue(uint16_t _WHandleUID = INONE);

virtual uint8_t Navigate(uint8_t _Button) { return _Button; } // Screen Specific
uint8_t         OnScreenNavigate(uint8_t _Button);

bool NewWFLabel (uint8_t _SelectNum, uint8_t _PosX, uint8_t _PosY, const __FlashStringHelper* _Label, uint16_t _WHandleUID = WHNONE);
bool NewWChLabel(uint8_t _SelectNum, uint8_t _PosX, uint8_t _PosY, int _charSize, char* _Label, uint16_t _WHandleUID = WHNONE); 
bool NewWNumVal (uint8_t _SelectNum, uint8_t _PosX, uint8_t _PosY, uint8_t _VDataType, uint16_t _WHandleUID=WHNONE, const __FlashStringHelper* _Rng = nullptr, bool _ValExpires = false);
bool NewWCharVal(uint8_t _SelectNum, uint8_t _PosX, uint8_t _PosY, int _charSize, bool _Settable = false, uint16_t _WHandleUID = WHNONE);    

bool NewWEnumVal(uint8_t _SelectNum, uint8_t _PosX, uint8_t _PosY, uint8_t _EListUID, bool _Settable = false, uint16_t _WHandleUID = WHNONE, bool _ValExpires = false);
bool NewEnumListChar(uint8_t _EListUID);
bool NewEnumListF(uint8_t _EListUID);
bool AddEnum  (uint8_t _EListUID, int _iVal, const __FlashStringHelper* _Label);  ///< returns false if not correct datatype, NewEnumListF or NewEnumListChar
bool AddEnum  (uint8_t _EListUID, int _iVal, const char* _Label);                 ///< returns false if not correct datatype, NewEnumListF or NewEnumListChar
bool DelEnums (uint8_t _EListUID);

protected:
    Adafruit_GFX* pGFX = nullptr;
    int LastSelectNum = 0;
    bool ScreenCleared = false, bHasValExpires = false;
    TGTWidget* pSelected = nullptr; 
    TGTWidget* Widget[MAXWIDGETSPERSCR] = {nullptr};
    byte WIdx = 0;
    bool ScreenDisplayed = false;   // Courtesy class variable for trapping DisplayScreen() implements.
    EnumListChar* EListChar[MAXENUMLISTS] = {};
    EnumListF* EListF[MAXENUMLISTS] = {};
    uint8_t EListUID[MAXENUMLISTS]; // Initialized to BNONE in constructor
    byte EListIdx = 0;
};