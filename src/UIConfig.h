#pragma once

#include <Arduino.h>
/******************************************************************************//**
* @defgroup NAVKEY Navigate() Keypad Constants
* @{
*********************************************************************************/
// 0x[B]-Key Presses
constexpr uint8_t NAVKEYNONE        =0xB0;  //B for Button
constexpr uint8_t NAVKEYUP          =0xB1;
constexpr uint8_t NAVKEYRIGHT       =0xB2;
constexpr uint8_t NAVKEYDOWN        =0xB3;
constexpr uint8_t NAVKEYLEFT        =0xB4;
constexpr uint8_t NAVKEYSET         =0xB5;
constexpr uint8_t NAVKEYGET         =0xB6;
///@}
constexpr uint8_t NAVSETVAL         =0xEE;    // Special NAVKEY returned to set the EditMode values

///@defgroup DVALSCALE Device Value Scaling (via DevAttr)
///@{
#define DSCALE1     0x00  ///< 0b0000 0000 Device Value No-Scaling
#define DSCALE10    0x10  ///< 0b0001 0000 Device Value  by 10
#define DSCALE100   0x20  ///< 0b0010 0000 Device value  by 100
#define DSCALE1000  0x30  ///< 0b0011 0000 Device value  by 1000
#define DSCALEMSK   0x30  ///< Mask DevAttr for Scaling bits
///@}

#define WHNONE           0xFFFF // Defines so UIParams can be Independant of UI includes
#define NSNONE           0xFFFF // NScrIdx not assigned sentinel
#define WHTITLE          0xFFFA // Special Widget Handle for the Screen Title Widget

// Master Defines
#define MAXWIDGETSPERSCR  30
#define MAXENUMS          64
#define MAXENUMLISTS      10

// TGTWidgets configuration (formerly TGTWidgetsConfig.h)
// 1.8in ST7735S TFT is 128x160
#define TFT_WIDTH   128
#define TFT_HEIGHT  160

#define FONT_X      8           // Chosen Font xAdvance per character
#define FONT_Y      16          // Chosen Font yAdvance per line
#define TFT_VAL_X   100         // Left-Align Control Values

#define VALSTS_GETTIMEOUTMS  8000  // How long getting a value is allowed before VALSTS_NOTGOT is set
#define VALSTS_GOTEXPIRESMS  8000  // How long a got value stays 'Live'/Green until VALSTS_EXPIRED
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
// WCV STANDARD (not Selected) with Status
#define WCV_STD_BG      ST77XX_BLACK      // Value Standard Background
#define WCV_STD_TC      ST77XX_SKYBLUE    // Standard Value
#define WCV_STDGET_TC   ST77XX_ORANGE
#define WCV_STDGOT_TC   ST77XX_GREEN
#define WCV_STDEXP_TC   ST77XX_MAGENTA
// WCV SELECTED with Status
#define WCV_SEL_BG      ST77XX_WHITE      // SEL Value Background
#define WCV_SEL_TC      ST77XX_BLUE       // SEL Value Text Color
#define WCV_SELGET_TC   ST77XX_ORANGE
#define WCV_SELGOT_TC   ST77XX_DARKGREEN
#define WCV_SELEXP_TC   ST77XX_MAGENTA
// Edit Mode (EDIT,PD w/BAD)
#define WCV_EDIT_TC     ST77XX_BLACK    // EDIT Text Color
#define WCV_EDIT_BG     ST77XX_YELLOW   // EDIT Background
#define WCV_EDIT_BGBAD  ST77XX_LIGHTRED // EDIT Bad Value Background
#define WCV_EDIT_BGPD   ST77XX_WHITE    // EDIT PER-DIGIT Background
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
///@}