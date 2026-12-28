#include "TGTWidgets.h"
#include "TGTDB.h"
#include <string.h>

const uint16_t MultiplierDEC[4] = {1, 10, 100, 1000};
const uint16_t MultiplierHEX[4] = {1, 16, 256, 4096};
//---------------------------------------------------------------------------------------------------------------------
TGTWidget::TGTWidget(byte _SelectNum,  Adafruit_GFX* _GFX,  uint8_t _PosX,  uint8_t _PosY,  bool _Settable,  uint16_t _WHandleUID)
: SelectNum(_SelectNum), GFX(_GFX), PosX(_PosX), PosY(_PosY), Settable(_Settable), WHandleUID(_WHandleUID) {}

int     TGTWidget::Value()                          { return 0; }
bool    TGTWidget::Value(int _Value)                { return false; }
char*   TGTWidget::chValue()                        { return nullptr; }
bool    TGTWidget::chValue(char* _Value)            { return false; }
bool    TGTWidget::chValue(const char* _Value)      { return false; } 
bool    TGTWidget::Selected()                       { return bSelected; }
void    TGTWidget::Selected(bool _Selected)         { if (_Selected != bSelected) {bSelected = _Selected;Display();} }
void    TGTWidget::Display(bool _BlankVal)          {  }
uint8_t TGTWidget::WidgetNavigate(uint8_t _Button)  { return _Button; }
//---------------------------------------------------------------------------------------------------------------------
WFLabel::WFLabel(uint8_t _SelectNum,  Adafruit_GFX* _GFX,  uint8_t _PosX,  uint8_t _PosY,  const __FlashStringHelper* _Label,  uint16_t _WHandleUID)
:TGTWidget(_SelectNum, _GFX, _PosX, _PosY, false, _WHandleUID), Label(_Label) {  }

void WFLabel::Display(bool _BlankVal) {
  GFX->setCursor(PosX, PosY);
  if (bSelected) {GFX->setTextColor(UI_SELCHAR_COLOR);} else {GFX->setTextColor(UI_STDCHAR_COLOR);}
  if (Label!=nullptr) GFX->print(Label);
}
//---------------------------------------------------------------------------------------------------------------------
WChLabel::WChLabel(uint8_t _SelectNum,  Adafruit_GFX* _GFX,  uint8_t _PosX,  uint8_t _PosY, int _charSize,  const char* _Label,  uint16_t _WHandleUID)
:TGTWidget(_SelectNum, _GFX, _PosX, _PosY, false, _WHandleUID), charSize(_charSize) {
  Label = new char[charSize + 1];
  if(Label != nullptr && _Label != nullptr) { strncpy(Label, _Label, charSize); Label[charSize] = '\0'; }
}
WChLabel::~WChLabel() { delete[] Label; }

void WChLabel::Display(bool _BlankVal) {
  GFX->setCursor(PosX, PosY);
  if(bSelected) { GFX->setTextColor(UI_SELCHAR_COLOR); }
  else { GFX->setTextColor(UI_STDCHAR_COLOR); }
  if(Label != nullptr) GFX->print(Label);
}
//---------------------------------------------------------------------------------------------------------------------
WCharVal::WCharVal(uint8_t _SelectNum,  Adafruit_GFX* _GFX,  uint8_t _PosX,  uint8_t _PosY,  int _charSize,  bool _Settable,  uint16_t _WHandleUID)
:TGTWidget(_SelectNum, _GFX, _PosX, _PosY, _Settable, _WHandleUID), charSize(_charSize) {}

bool WCharVal::chValue(char* _Value) { if(EditMode) return false; Valchar = _Value; Display(); return true; }

// Preserve the original const-char overload behavior; the widget stores one shared buffer pointer.
bool  WCharVal::chValue(const char* _Value) { if(EditMode) return false; Valchar = const_cast<char*>(_Value); Display(); return true; }
char* WCharVal::chValue() { return Valchar; }

void WCharVal::Display(bool _BlankVal) {
  GFX->fillRect(PosX, PosY-FONT_Y+4, FONT_X*charSize, FONT_Y-2, (EditMode) ? UIKB_NAMEEDIT_BGCOLOR : UI_FILLSCR_COLOR );
  GFX->setCursor(PosX, PosY);
  if(EditMode) {
    GFX->fillRect(PosX, PosY-FONT_Y+4, FONT_X*charSize, FONT_Y-2, UIKB_NAMEEDIT_BGCOLOR);
    GFX->fillRect(PosX+(EditPos*FONT_X),PosY-FONT_Y+4, FONT_X, FONT_Y-2, ST77XX_YELLOW); // Highlight Edit Pos
    GFX->setTextColor(ST77XX_BLACK);
  } else if (bSelected) {
    GFX->setTextColor(UI_SELCHAR_COLOR);
  } else {GFX->setTextColor(UI_STDCHAR_COLOR);}
  if (Valchar!=nullptr) {GFX->print(Valchar);} else {GFX->print(F("nullptr"));}
}

uint8_t WCharVal::WidgetNavigate(uint8_t _Button) {
  if(_Button==NAVKEYSET) {
    if(bSelected && Settable) {  // This Toggles Edit Mode
      if(Valchar==nullptr) { DBUIERROR(("WCharVal::WidgetNavigate Valchar==nullptr\n")) return NAVKEYNONE; }
      if(!EditMode) { EditMode = true; Display(); return NAVKEYNONE; }
      EditMode = false; Display(); return NAVSETVAL;
    }
  }
  if(EditMode) {
    if(_Button==NAVKEYLEFT) { 
      if(EditPos>0) { EditPos--; Display(); }
      else { EditMode=false; Display(); }
      return NAVKEYNONE;
    }
    if(_Button==NAVKEYRIGHT) {
      if(EditPos < charSize - 1) { EditPos++; Display(); }
      return NAVKEYNONE;
    }
    if(_Button==NAVKEYUP) {
      if((Valchar[EditPos] & 0xE0) != 0x20 &&
         (Valchar[EditPos] & 0xE0) != 0x40 &&
         (Valchar[EditPos] & 0xE0) != 0x60 ||
         (Valchar[EditPos] & 0x1F) > 26 ) { Valchar[EditPos] = 0x20; }
      Valchar[EditPos] = (Valchar[EditPos] & 0xE0) | ((Valchar[EditPos] - 1) & 0x1F);
      if((Valchar[EditPos] & 0x1F) == 31) { Valchar[EditPos] -= 5; }
      Display(); return NAVKEYNONE;
    }
    if(_Button==NAVKEYDOWN) {
      if((Valchar[EditPos] & 0xE0) != 0x20 &&
         (Valchar[EditPos] & 0xE0) != 0x40 &&
         (Valchar[EditPos] & 0xE0) != 0x60 ||
         (Valchar[EditPos] & 0x1F) > 26 ) { Valchar[EditPos] = 0x20; }
      Valchar[EditPos] = (Valchar[EditPos] & 0xE0) | ((Valchar[EditPos] + 1) & 0x1F);
      if((Valchar[EditPos] & 0x1F) == 27) { Valchar[EditPos] -= 27; }
      Display(); return NAVKEYNONE;
    }
    if(_Button==NAVKEYGET) { 
      Valchar[EditPos] += (Valchar[EditPos] < 96) ? 32 : -64;
      Display(); return NAVKEYNONE;
    }
  }
  return _Button;
}
//---------------------------------------------------------------------------------------------------------------------
WNumVal::WNumVal(uint8_t _SelectNum, Adafruit_GFX* _GFX, uint8_t _PosX, uint8_t _PosY, uint8_t _VDataType, uint16_t _WHandleUID)
:TGTWidget(_SelectNum, _GFX, _PosX, _PosY, ((_VDataType&TSETMSK)!=TNOSET), _WHandleUID), VDataType(_VDataType) {
  PerDigit = ((VDataType&TSETMSK)==TSETPD);
  VBase = ((VDataType&TBASEMSK)==THEX) ? HEX : DEC;
  VDataType = (VDataType&TTYPEMSK);
  if (!Rng) {
    if     (VDataType==TBYTE) Rng = (VBase==HEX) ? F("0:FF")   : F("0:255");
    else if(VDataType==TUINT) Rng = (VBase==HEX) ? F("0:FFFF") : F("0:65535");
    else if(VDataType==TSINT) Rng = (VBase==HEX) ? F("0:FFFF") : F("-32768:32767");
  }
  maxDigits = MaxDigitsInRng(Rng, VBase);
}
WNumVal::WNumVal(uint8_t _SelectNum, Adafruit_GFX* _GFX, uint8_t _PosX, uint8_t _PosY, uint8_t _VDataType, uint16_t _WHandleUID, uint64_t _bitFlags)
:WNumVal(_SelectNum, _GFX, _PosX, _PosY, (_VDataType & ~0b10000000), _WHandleUID) { 
  //(_VDataType & ~0b10000000) TSET support only, no TSETPD with bitFlags
  bitFlags = _bitFlags; bitFlagsSet = true;
  maxDigits = 2; uiValue = BITFLAGNONE64;
}
WNumVal::WNumVal(uint8_t _SelectNum, Adafruit_GFX* _GFX, uint8_t _PosX, uint8_t _PosY, uint8_t _VDataType, uint16_t _WHandleUID, const __FlashStringHelper* _Rng)
:WNumVal(_SelectNum, _GFX, _PosX, _PosY, _VDataType, _WHandleUID) {
  if(_Rng) {
    Rng = _Rng;
    maxDigits = MaxDigitsInRng(Rng, VBase);
  }
}

int WNumVal::Value() { return (int16_t)uiValue; }

bool WNumVal::Value(int _Value) {
  if (EditMode) return false;
  if (bitFlagsSet && (_Value < 0 || _Value >= 64 || !bitRead(bitFlags, _Value))) return false;
  if (!bitFlagsSet && !IsValidRng((int16_t)_Value, Rng, VBase)) return false;
  if (_Value == uiValue) return true;
  uiValue = (uint16_t)_Value;
  Display();
  return true;
}

void WNumVal::Display(bool _BlankVal) {
  bool IsValid = IsValidRng((int16_t)uiValue, Rng, VBase);
  
  GFX->setCursor(PosX, PosY);
  uint16_t BkgndClr = EditMode ? (PerDigit ? (IsValid ? UIKB_NAMEEDIT_BGCOLOR : ST77XX_RED) : ST77XX_YELLOW)  : UI_FILLSCR_COLOR;
  GFX->fillRect(PosX, PosY-FONT_Y+4, FONT_X*maxDigits, FONT_Y-2, BkgndClr);

  uint16_t TxtClr = bSelected ? (EditMode ? ST77XX_BLACK : UI_SELCHAR_COLOR) : UI_STDCHAR_COLOR;
  if(PerDigit&&EditMode) { GFX->fillRect(PosX+((maxDigits-1-EditPos)*FONT_X), (PosY-FONT_Y)+4, FONT_X, FONT_Y-2, ST77XX_YELLOW); } // Per-Digit
  GFX->setTextColor(TxtClr);
  
  if(VDataType==TSINT && VBase==DEC) {
    int16_t Value = (int16_t)uiValue;
    GFX->print(Value < 0 ? '-' : '+');
    uint16_t Magnitude = abs(Value);
    uint8_t Digits = 1;
    uint16_t TmpValue = Magnitude;
    while((TmpValue /= 10) > 0) Digits++;
    while(Digits++ < maxDigits-1) GFX->print('0');
    GFX->print(Magnitude);
  } else {
    uint16_t TmpValue = uiValue; uint8_t Digits = 1;
    while((TmpValue /= VBase) > 0) Digits++;
    while(Digits++ < maxDigits) GFX->print('0');
    if(bitFlagsSet && uiValue>BITFLAGNONE64-1){ uiValue=BITFLAGNONE64; GFX->print("NA"); }
    else                                      { GFX->print(uiValue, VBase); }
  }
}

uint8_t WNumVal::WidgetNavigate(uint8_t _Button) {
  if(_Button==NAVKEYSET) {
    if(bSelected && Settable) {  // This Toggles Edit Mode
      if(!EditMode) { EditMode = true; Display(); return NAVKEYNONE; }
      if(!IsValidRng((int16_t)uiValue, Rng, VBase)) return NAVKEYNONE;  // NAVSETVAL only within Rng
      EditMode = false; Display(); return NAVSETVAL;                    // Left-Out/Cancel can still exit
    }
  }
  if(EditMode) {
    if(_Button==NAVKEYLEFT) {
      if(PerDigit && EditPos<(maxDigits-1)) { EditPos++; Display(); return NAVKEYNONE; }
      EditMode=false; Display(); return NAVKEYNONE;
    }
    if(_Button==NAVKEYRIGHT) { 
      if(!PerDigit) return NAVKEYNONE;
      if(EditPos>0) { EditPos--; Display(); return NAVKEYNONE; } 
    }
    if(_Button==NAVKEYUP) {
      if(bitFlagsSet) {
        bool Found = false;
        for(int i=uiValue+1; i<64; i++) { if(bitRead(bitFlags,i)) { uiValue=i; Found=true; break; } }
        if(!Found) { for(int i=0; i<64; i++) { if(bitRead(bitFlags,i)) { uiValue=i; Found=true; break; } } }
        if(!Found) uiValue = BITFLAGNONE64;
      } else if(PerDigit) {
        if(VDataType==TSINT && VBase==DEC && EditPos==maxDigits-1) {
          uiValue = (uint16_t)(-(int16_t)uiValue);
        } else {
          uint16_t Step = (VBase==HEX) ? MultiplierHEX[EditPos] : MultiplierDEC[EditPos];
          if(((uiValue/Step)%VBase)==(VBase-1)) { uiValue -= (uint16_t)((VBase-1)*Step); } else { uiValue += Step; } // Up the digit to VBase top only
        }
      } else {
        uiValue = (uint16_t)NextValInRng((int16_t)uiValue, Rng, VBase);
      }
      Display(); return NAVKEYNONE;
    }
    if(_Button==NAVKEYDOWN) {
      if(bitFlagsSet) {
        bool Found = false;
        for(int i=uiValue-1; i>=0; i--) { if(bitRead(bitFlags,i)) { uiValue=i; Found=true; break; } }
        if(!Found) { for(int i=63; i>=0; i--) { if(bitRead(bitFlags,i)) { uiValue=i; Found=true; break; } } }
        if(!Found) uiValue=BITFLAGNONE64;
      } else if(PerDigit) {
        if(VDataType==TSINT && VBase==DEC && EditPos==maxDigits-1) {
          uiValue = (uint16_t)(-(int16_t)uiValue);
        } else {
          uint16_t Step = (VBase==HEX) ? MultiplierHEX[EditPos] : MultiplierDEC[EditPos];
          if(((uiValue/Step)%VBase)==0) { uiValue += (uint16_t)((VBase-1)*Step); } else { uiValue -= Step; }
        }
      } else {
        uiValue = (uint16_t)PrevValInRng((int16_t)uiValue, Rng, VBase);
      }
      Display(); return NAVKEYNONE;
    }
  }
  return _Button;
}

// Rng Parser Functions
int16_t WNumVal::ReadRngNum(PGM_P &Rng, uint8_t Base) {
  int16_t Val = 0; int8_t Sign = 1; uint8_t Digit; char c;

  if (Base == DEC && pgm_read_byte(Rng) == '-') { Sign = -1; Rng++; }
  while ((c = pgm_read_byte(Rng))) {
    if (c >= '0' && c <= '9')       { Digit = c - '0'; }
    else if (c >= 'A' && c <= 'F')  { Digit = c - 'A' + 10; }
    else if (c >= 'a' && c <= 'f')  { Digit = c - 'a' + 10; }
    else                            { break; }

    if (Digit >= Base) break;
    if (Base == HEX) { Val = (uint16_t)Val * Base + Digit; }
    else { Val = Val * Base + Digit; }
    Rng++;
  }
  return Base == HEX ? (int16_t)(uint16_t)Val : Val * Sign;
}

uint8_t WNumVal::MaxDigitsInRng(const __FlashStringHelper* _Rng, uint8_t Base) {
  PGM_P Rng = (PGM_P)_Rng; uint8_t Digits = 0, MaxDigits = 0; char c;

  while ((c = pgm_read_byte(Rng++))) {
    if(c == ':' || c == ',') { if (Digits > MaxDigits) MaxDigits = Digits; Digits = 0; }
    else if(c != '-')        { Digits++; }
  }
  if (Digits > MaxDigits) MaxDigits = Digits;
  return MaxDigits + (VDataType==TSINT && Base==DEC ? 1 : 0);
}

int16_t WNumVal::NextValInRng(int16_t currVal, const __FlashStringHelper* _Rng, uint8_t Base) {
  PGM_P Rng = (PGM_P)_Rng; int16_t Min, Max, LastMax = INT16_MIN;

  while (pgm_read_byte(Rng)) {
    Min = ReadRngNum(Rng, Base);
    if (pgm_read_byte(Rng) == ':') { Rng++; Max = ReadRngNum(Rng, Base);}
      else { Max = Min; }
    if (Base == HEX) {
      if ((uint16_t)currVal < (uint16_t)Min) return Min;
      if ((uint16_t)currVal < (uint16_t)Max) return (uint16_t)currVal + 1;
    } else {
      if (currVal < Min) return Min;
      if (currVal < Max) return currVal + 1;
    }
    LastMax = Max;
    if (pgm_read_byte(Rng) == ',') Rng++;
  }
  return LastMax;
}

int16_t WNumVal::PrevValInRng(int16_t currVal, const __FlashStringHelper* _Rng, uint8_t Base) {
  PGM_P Rng = (PGM_P)_Rng; int16_t Min, Max, LastMax = INT16_MIN;

  while (pgm_read_byte(Rng)) {
    Min = ReadRngNum(Rng, Base);

    if (pgm_read_byte(Rng) == ':') {
      Rng++; Max = ReadRngNum(Rng, Base);
    } else {
      Max = Min;
    }
    if (Base == HEX) {
      if ((uint16_t)currVal <= (uint16_t)Min) return LastMax == INT16_MIN ? Min : LastMax;
      if ((uint16_t)currVal <= (uint16_t)Max) return (uint16_t)currVal - 1;
    } else {
      if (currVal <= Min) return LastMax == INT16_MIN ? Min : LastMax;
      if (currVal <= Max) return currVal - 1;
    }
    LastMax = Max;
    if (pgm_read_byte(Rng) == ',') Rng++;
  }
  return LastMax;
}

bool WNumVal::IsValidRng(int16_t currVal, const __FlashStringHelper* _Rng, uint8_t Base) {
  PGM_P Rng = (PGM_P)_Rng; int16_t Min, Max;
  while (pgm_read_byte(Rng)) {
    Min = ReadRngNum(Rng, Base);
    
    if (pgm_read_byte(Rng) == ':')  { 
      Rng++; Max = ReadRngNum(Rng, Base); 
    } else {
      Max = Min; 
    }
    if (Base == HEX) { 
      if ((uint16_t)currVal >= (uint16_t)Min && (uint16_t)currVal <= (uint16_t)Max) return true; 
    } else { 
      if (currVal >= Min && currVal <= Max) return true; 
    }
    if (pgm_read_byte(Rng) == ',') Rng++;
  }
  return false;
}
//---------------------------------------------------------------------------------------------------------------------
WEnumVal::WEnumVal(uint8_t _SelectNum, Adafruit_GFX* _GFX, uint8_t _PosX, uint8_t _PosY, EnumListChar* _pEnumChar, EnumListF* _pEnumF, bool _Settable, uint16_t _WHandleUID)
: TGTWidget(_SelectNum, _GFX, _PosX, _PosY, _Settable, _WHandleUID) {
  pEnumChar = _pEnumChar;
  pEnumF = _pEnumF;
}

int WEnumVal::Value() {
  if (pEnumChar) return pEnumChar->iVal(EnumIdx);
  if (pEnumF)    return pEnumF->iVal(EnumIdx);
  return BNONE;
}
bool WEnumVal::Value(int _Value) {
  if (EditMode) return false;
  for (uint8_t i = 0; i < MAXENUMS; i++) {
    if(pEnumChar && pEnumChar->Label(i)) {
      if (pEnumChar->iVal(i) == _Value) { if (EnumIdx == i) return true; EnumIdx = i; Display(); return true; }
    } else if(pEnumF && pEnumF->Label(i)) {
      if (pEnumF->iVal(i) == _Value) { if (EnumIdx == i) return true; EnumIdx = i; Display(); return true; }
    } else { break; }
  }
  EnumIdx = BNONE; Display(); return false;
}

void WEnumVal::Display(bool _BlankVal) {
  uint8_t MaxChars = 2;

  if(pEnumChar && pEnumChar->MaxChars > MaxChars) MaxChars = pEnumChar->MaxChars;
  else if(pEnumF && pEnumF->MaxChars > MaxChars) MaxChars = pEnumF->MaxChars;
  
  if(_BlankVal) {
    DBUIAINFO((MaxChars),("(MaxChars)WEnumVal::Display(_BlankVal=true)\n"));
    GFX->fillRect(PosX, PosY-FONT_Y+4, FONT_X*MaxChars, FONT_Y-2, UI_FILLSCR_COLOR);
    return;
  }
  
  GFX->fillRect(PosX, PosY-FONT_Y+4, FONT_X*MaxChars, FONT_Y-2,
                (EditMode) ? ST77XX_YELLOW : UI_FILLSCR_COLOR);
  GFX->setCursor(PosX, PosY);
  if (EditMode)       GFX->setTextColor(ST77XX_BLACK);
  else if (bSelected) GFX->setTextColor(UI_SELCHAR_COLOR);
  else                GFX->setTextColor(UI_STDCHAR_COLOR);

  if (pEnumChar && pEnumChar->Label(EnumIdx)) { GFX->print(pEnumChar->Label(EnumIdx)); }
  else if (pEnumF && pEnumF->Label(EnumIdx)) { GFX->print(pEnumF->Label(EnumIdx)); }
  else { GFX->print("?E"); }
}

uint8_t WEnumVal::WidgetNavigate(uint8_t _Button) {
  if (_Button == NAVKEYSET) {
    DBUIINFO(("WEnumVal::NAVKEYSET"))
    if (bSelected && Settable && EnumIdx < MAXENUMS) {
      if (!EditMode) { EditMode = true; Display(); return NAVKEYNONE; }
      EditMode = false; Display(); return NAVSETVAL;
    }
  }
  if (EditMode) {
    DBUIAINFO((EnumIdx),("(EnumIdx)NAVKEYUP Start\n"))
    if(_Button == NAVKEYLEFT) { EditMode = false; Display(); return NAVKEYNONE; }
    if(_Button == NAVKEYUP) {
      if (EnumIdx == BNONE) {EnumIdx = 0;}
      else if (EnumIdx > 0) {EnumIdx--;}
      else {
        while (EnumIdx + 1 < MAXENUMS) {
          if (pEnumChar && !pEnumChar->Label(EnumIdx + 1)) break;
          if (pEnumF && !pEnumF->Label(EnumIdx + 1)) break;
          EnumIdx++;
        }
      }
      DBUIAINFO((EnumIdx),("(EnumIdx)NAVKEYUP Display\n"))
      Display();
    }
    if(_Button == NAVKEYDOWN) {
      DBUIAINFO((EnumIdx),("(EnumIdx)NAVKEYDOWN Start\n"))
      if (EnumIdx == BNONE || EnumIdx + 1 >= MAXENUMS || (pEnumChar && !pEnumChar->Label(EnumIdx + 1)) || (pEnumF && !pEnumF->Label(EnumIdx + 1))) { EnumIdx = 0; }
      else { EnumIdx++; }
      DBUIAINFO((EnumIdx),("(EnumIdx)NAVKEYDOWN Display\n"))
      Display();
    }
    return NAVKEYNONE;
  }
  return _Button;
}
//---------------------------------------------------------------------------------------------------------------------
EnumListChar::EnumListChar() { }
EnumListChar::~EnumListChar() { DelEnums(); }
bool EnumListChar::AddEnum(int _iVal, const char* _Label) {
  if (!_Label) return false;
  for (uint8_t i = 0; i < MAXENUMS; i++) {
    uint8_t Chunk = i / 10;
    uint8_t Idx = i % 10;
    if (!chEnumLbls[Chunk]) chEnumLbls[Chunk] = new char*[10]();
    if (!EnumVal[Chunk]) EnumVal[Chunk] = new int[10]();
    if (!chEnumLbls[Chunk][Idx]) {
      size_t Len = strlen(_Label);
      if (Len > 255) return false;
      chEnumLbls[Chunk][Idx] = new char[Len + 1];
      strcpy(chEnumLbls[Chunk][Idx], _Label);
      EnumVal[Chunk][Idx] = _iVal;
      if (Len > MaxChars) MaxChars = Len;
      return true;
    }
  }
  return false;
}
bool EnumListChar::DelEnums() {
  for (uint8_t i = 0; i < (MAXENUMS + 9) / 10; i++) {
    if (chEnumLbls[i]) {
      for (uint8_t j = 0; j < 10; j++) { delete[] chEnumLbls[i][j]; }
      delete[] chEnumLbls[i];
      chEnumLbls[i] = nullptr;
    }
    delete[] EnumVal[i];
    EnumVal[i] = nullptr;
  }
  MaxChars = 0;
  return true;
}
int EnumListChar::iVal(uint8_t _Idx) const { 
  if (_Idx >= MAXENUMS || !Label(_Idx)) return BNONE;
  return EnumVal[_Idx / 10][_Idx % 10]; 
}
char* EnumListChar::Label(uint8_t _Idx) const { 
  if (_Idx >= MAXENUMS || !chEnumLbls[_Idx / 10]) return nullptr;
  return chEnumLbls[_Idx / 10][_Idx % 10]; 
}
//---------------------------------------------------------------------------------------------------------------------
EnumListF::EnumListF() { }
EnumListF::~EnumListF() { DelEnums(); }
bool EnumListF::AddEnum(int _iVal, const __FlashStringHelper* _Label) {
  if (!_Label) return false;
  size_t Len = strlen_P(reinterpret_cast<PGM_P>(_Label));
  if (Len > 255) return false;
  for (uint8_t i = 0; i < MAXENUMS; i++) {
    uint8_t Chunk = i / 10;
    uint8_t Idx = i % 10;
    if (!FEnum[Chunk]) FEnum[Chunk] = new const __FlashStringHelper*[10]();
    if (!EnumVal[Chunk]) EnumVal[Chunk] = new int[10]();
    if (!FEnum[Chunk][Idx]) {
      FEnum[Chunk][Idx] = _Label;
      EnumVal[Chunk][Idx] = _iVal;
      if (Len > MaxChars) MaxChars = Len;
      return true;
    }
  }
  return false;
}
bool EnumListF::DelEnums() {
  for (uint8_t i = 0; i < (MAXENUMS + 9) / 10; i++) {
    delete[] FEnum[i]; FEnum[i] = nullptr;
    delete[] EnumVal[i]; EnumVal[i] = nullptr;
  }
  MaxChars = 0;
  return true;
}
int EnumListF::iVal(uint8_t _Idx) const {
  if (_Idx >= MAXENUMS || !Label(_Idx)) return BNONE;
  return EnumVal[_Idx / 10][_Idx % 10];
}
const __FlashStringHelper* EnumListF::Label(uint8_t _Idx) const {
  if (_Idx >= MAXENUMS || !FEnum[_Idx / 10]) return nullptr;
  return FEnum[_Idx / 10][_Idx % 10];
}
//---------------------------------------------------------------------------------------------------------------------
TGTScreen::TGTScreen(Adafruit_GFX& _GFX,  uint16_t _NScrIdx) : pGFX(&_GFX), NScrIdx(_NScrIdx) {
  memset(EListUID,BNONE,sizeof(EListUID));
}
TGTScreen::~TGTScreen() {
  for (uint8_t i = 0; i < WIdx; i++) { delete Widget[i]; Widget[i] = nullptr; }
  for (uint8_t i = 0; i < MAXENUMLISTS; i++) { delete EListChar[i]; EListChar[i] = nullptr; delete EListF[i]; EListF[i] = nullptr; }
}

void TGTScreen::ClearScreen() {
  for(uint8_t i=0; i<WIdx; i++) { delete Widget[i]; Widget[i] = nullptr; }
  WIdx = 0; LastSelectNum = 0; pSelected = nullptr;
  pGFX->fillScreen(UI_FILLSCR_COLOR);
  pGFX->drawFastHLine(0, FONT_Y+2, TFT_WIDTH, UI_STDLINE_COLOR);
  ScreenCleared = true;
}
uint16_t  TGTScreen::SelectedWHandleUID() { if(pSelected!=nullptr) return pSelected->WHandleUID; return WHNONE; }
char*     TGTScreen::SelectedWchValue() {   if(pSelected==nullptr) return nullptr; return pSelected->chValue(); }
uint16_t  TGTScreen::SelectedWValue() {     if(pSelected==nullptr) return WHNONE; return pSelected->Value();}

void TGTScreen::WDisplay(uint16_t _WHandleUID, bool _BlankVal) {
  for (int i=0; i<WIdx; i++) { if(Widget[i]->WHandleUID==_WHandleUID) {
    DBUIAAINFO((_WHandleUID,HEX),(_BlankVal),("(_WHandleUID-HEX,_BlankVal)TGTScreen::WDisplay Widget[i]->Display(_BlankVal)\n"))
    Widget[i]->Display(_BlankVal);} 
  }
}
// gotValue
bool TGTScreen::gotValue(uint16_t _NScrIdx,  uint16_t _WHandleUID,  int _Value) {
  if (_NScrIdx!=NScrIdx) return false;
  for (int i=0; i<WIdx; i++) { if(Widget[i]->WHandleUID==_WHandleUID) { Widget[i]->Value(_Value); return true; } } 
  return false;
}
bool TGTScreen::gotValue(uint16_t _NScrIdx,  uint16_t _WHandleUID,  char* _Value) {
  if (_NScrIdx!=NScrIdx) return false;
  for (int i=0; i<WIdx; i++) { if(Widget[i]->WHandleUID==_WHandleUID) { Widget[i]->chValue(_Value); return true; } }
  return false; 
}
bool TGTScreen::gotValue(uint16_t _NScrIdx,  uint16_t _WHandleUID,  const char* _Value) {
  if (_NScrIdx!=NScrIdx) return false;
  for (int i=0; i<WIdx; i++) { if(Widget[i]->WHandleUID==_WHandleUID) { Widget[i]->chValue(_Value); return true; } }
  return false;      
}

uint8_t TGTScreen::OnScreenNavigate(uint8_t _Button) {
  DBUIAENTER((_Button),("TGTScreen::Navigate(_Button)\n"))
  if(pSelected==nullptr) {DBUIERROR(("TGTScreen::OnScreenNavigate pSelected==nullptr\n")) return _Button;}
  uint8_t NavRtn = pSelected->WidgetNavigate(_Button); // Pass Button to Selected Widget

  if(NavRtn==NAVKEYUP) {
    DBUIINFO(("TGTScreen::OnScreenNavigate NavRtn==NAVKEYUP Prev Widget\n"))
    for (int s=pSelected->SelectNum - 1; s>0; s--) {
      for (int i=0; i<WIdx; i++) {
        if(Widget[i]->SelectNum==s) {
          pSelected->Selected(false); pSelected = Widget[i]; pSelected->Selected(true);
          return NAVKEYNONE;
        }
      }
    } 
  }
  if(NavRtn==NAVKEYDOWN) {
    DBUIINFO(("TGTScreen::OnScreenNavigate NavRtn==NAVKEYDOWN Next Widget\n"))
    for (int s=pSelected->SelectNum + 1; s<=LastSelectNum; s++) {
      for (int i=0; i<WIdx; i++) {
        if(Widget[i]->SelectNum==s) {
          pSelected->Selected(false); pSelected = Widget[i]; pSelected->Selected(true);
          return NAVKEYNONE;
        }
      }
    }     
  }
  return NavRtn;
}
// New Widget
bool TGTScreen::NewWFLabel(uint8_t _SelectNum,  uint8_t _PosX,  uint8_t _PosY, const __FlashStringHelper* _Label, uint16_t _WHandleUID) {
  if(!ScreenCleared) ClearScreen();
  if(WIdx>=MAXWIDGETSPERSCR) return false;
  Widget[WIdx] = new WFLabel(_SelectNum,pGFX,_PosX,_PosY,_Label,_WHandleUID);
  if(!pSelected&&_SelectNum) {pSelected = Widget[WIdx]; pSelected->Selected(true);}
  if(_SelectNum>LastSelectNum) LastSelectNum=_SelectNum;
  Widget[WIdx]->Display(); WIdx++; return true;
}

bool TGTScreen::NewWChLabel(uint8_t _SelectNum,  uint8_t _PosX,  uint8_t _PosY, int _charSize,  char* _Label, uint16_t _WHandleUID) {
  if(!ScreenCleared) ClearScreen();
  if(WIdx>=MAXWIDGETSPERSCR) return false;
  Widget[WIdx] = new WChLabel(_SelectNum,pGFX,_PosX,_PosY,_charSize,_Label,_WHandleUID);
  if(!pSelected&&_SelectNum) {pSelected = Widget[WIdx]; pSelected->Selected(true);}
  if(_SelectNum>LastSelectNum) LastSelectNum=_SelectNum;
  Widget[WIdx]->Display(); WIdx++; return true;
}

bool TGTScreen::NewWNumVal (uint8_t _SelectNum, uint8_t _PosX, uint8_t _PosY, uint8_t _VDataType, uint16_t _WHandleUID=WHNONE) {
  if(!ScreenCleared) ClearScreen();
  if(WIdx>=MAXWIDGETSPERSCR) return false;
  Widget[WIdx] = new WNumVal(_SelectNum,pGFX,_PosX,_PosY,_VDataType,_WHandleUID);
  if(!pSelected&&_SelectNum) {pSelected = Widget[WIdx]; pSelected->Selected(true);}
  if(_SelectNum>LastSelectNum) LastSelectNum=_SelectNum;
  Widget[WIdx]->Display(); WIdx++; return true;
}
bool TGTScreen::NewWNumVal (uint8_t _SelectNum, uint8_t _PosX, uint8_t _PosY, uint8_t _VDataType, uint16_t _WHandleUID, uint64_t _bitFlags) {
  if(!ScreenCleared) ClearScreen();
  if(WIdx>=MAXWIDGETSPERSCR) return false;
  Widget[WIdx] = new WNumVal(_SelectNum,pGFX,_PosX,_PosY,_VDataType,_WHandleUID,_bitFlags);
  if(!pSelected&&_SelectNum) {pSelected = Widget[WIdx]; pSelected->Selected(true);}
  if(_SelectNum>LastSelectNum) LastSelectNum=_SelectNum;
  Widget[WIdx]->Display(); WIdx++; return true;
}
bool TGTScreen::NewWNumVal (uint8_t _SelectNum, uint8_t _PosX, uint8_t _PosY, uint8_t _VDataType, uint16_t _WHandleUID, const __FlashStringHelper* _Rng) {
  if(!ScreenCleared) ClearScreen();
  if(WIdx>=MAXWIDGETSPERSCR) return false;
  Widget[WIdx] = new WNumVal(_SelectNum,pGFX,_PosX,_PosY,_VDataType,_WHandleUID,_Rng);
  if(!pSelected&&_SelectNum) {pSelected = Widget[WIdx]; pSelected->Selected(true);}
  if(_SelectNum>LastSelectNum) LastSelectNum=_SelectNum;
  Widget[WIdx]->Display(); WIdx++; return true;
}

bool TGTScreen::NewWCharVal(uint8_t _SelectNum,  uint8_t _PosX,  uint8_t _PosY, int _charSize,  bool _Settable, uint16_t _WHandleUID) {
  if(!ScreenCleared) ClearScreen();
  if(WIdx>=MAXWIDGETSPERSCR) return false;
  Widget[WIdx] = new WCharVal(_SelectNum, pGFX,_PosX,_PosY,_charSize,_Settable,_WHandleUID);
  if(!pSelected&&_SelectNum) {pSelected = Widget[WIdx]; pSelected->Selected(true);}
  if(_SelectNum>LastSelectNum) LastSelectNum=_SelectNum;
  Widget[WIdx]->Display(); WIdx++; return true;
}

bool TGTScreen::NewWEnumVal(uint8_t _SelectNum, uint8_t _PosX, uint8_t _PosY, uint8_t _EListUID, bool _Settable, uint16_t _WHandleUID) {
  if(!ScreenCleared) ClearScreen(); uint8_t _EListIdx=BNONE; if(_EListUID==BNONE) return false;
  for(uint8_t Lidx=0; Lidx<EListIdx; Lidx++) { if(EListUID[Lidx]==_EListUID) {_EListIdx=Lidx;break;} }
  if(_EListIdx==BNONE || _EListIdx>=MAXENUMLISTS) return false;
  if (!EListChar[_EListIdx] && !EListF[_EListIdx]) return false;
  if(WIdx>=MAXWIDGETSPERSCR) return false;
  Widget[WIdx] = new WEnumVal(_SelectNum, pGFX,_PosX,_PosY,EListChar[_EListIdx],EListF[_EListIdx],_Settable,_WHandleUID);
  if(!pSelected&&_SelectNum) {pSelected = Widget[WIdx]; pSelected->Selected(true);}
  if(_SelectNum>LastSelectNum) LastSelectNum=_SelectNum;
  Widget[WIdx]->Display(); WIdx++; return true;
}
// Enums Lists ---------------------------------
bool TGTScreen::NewEnumListChar(uint8_t _EListUID)  {
  if(_EListUID==BNONE) return false;
  for(uint8_t Lidx=0; Lidx<EListIdx; Lidx++) {if(EListUID[Lidx]==_EListUID) return false;}
  if(EListIdx>=MAXENUMLISTS) return false;
  EListChar[EListIdx] = new EnumListChar(); 
  EListUID[EListIdx] = _EListUID;
  EListIdx++;
  return true;
}
bool TGTScreen::NewEnumListF(uint8_t _EListUID) {
  if(_EListUID==BNONE) return false;
  for(uint8_t Lidx=0; Lidx<EListIdx; Lidx++) {if(EListUID[Lidx]==_EListUID) return false;}
  if(EListIdx>=MAXENUMLISTS) return false;
  EListF[EListIdx] = new EnumListF();
  EListUID[EListIdx] = _EListUID;
  EListIdx++;
  return true;
}
bool TGTScreen::AddEnum(uint8_t _EListUID, int _iVal, const __FlashStringHelper* _Label) {
  uint8_t _EListIdx=BNONE; if(_EListUID==BNONE) return false;
  for(uint8_t Lidx=0; Lidx<EListIdx; Lidx++) { if(EListUID[Lidx]==_EListUID) {_EListIdx=Lidx;break;} }
  if(_EListIdx==BNONE || _EListIdx>=MAXENUMLISTS) return false;
  if(EListF[_EListIdx]!=nullptr) return EListF[_EListIdx]->AddEnum(_iVal, _Label);
  return false;
}   
bool TGTScreen::AddEnum(uint8_t _EListUID, int _iVal, const char* _Label) {
  uint8_t _EListIdx=BNONE; if(_EListUID==BNONE) return false;
  for(uint8_t Lidx=0; Lidx<EListIdx; Lidx++) { if(EListUID[Lidx]==_EListUID) {_EListIdx=Lidx;break;} }
  if(_EListIdx==BNONE || _EListIdx>=MAXENUMLISTS) return false;
  if(EListChar[_EListIdx]!=nullptr) return EListChar[_EListIdx]->AddEnum(_iVal, _Label);
  return false;
}
bool TGTScreen::DelEnums(uint8_t _EListUID) {
  uint8_t _EListIdx=BNONE; if(_EListUID==BNONE) return false;
  for(uint8_t Lidx=0; Lidx<EListIdx; Lidx++) { if(EListUID[Lidx]==_EListUID) {_EListIdx=Lidx;break;} }
  if(_EListIdx==BNONE || _EListIdx>=MAXENUMLISTS) return false;
  if (EListChar[_EListIdx]!=nullptr) return EListChar[_EListIdx]->DelEnums();
  if (EListF[_EListIdx]!=nullptr)    return EListF[_EListIdx]->DelEnums();
  return false;
}