# TGTWidgets

**An Adafruit_GFX-based widget library for embedded displays.**

TGTWidgets provides reusable UI widgets and screen containers for Arduino projects using Adafruit_GFX-compatible displays.

The library separates individual widget behavior from screen-level organization and application logic. Widgets support runtime value updates and user input through indexed handlers, while screen containers manage widget organization, navigation, and rendering.

## Features

- **Adafruit_GFX integration** — Uses an existing Adafruit_GFX-compatible display instance.
- **Reusable widgets** — Common display and input elements built on a shared `TGTWidget` base class.
- **Screen containers** — Organize and manage collections of widgets through `TGTScreen`.
- **Runtime value updates** — Update widget values without rebuilding the screen.
- **Indexed input handling** — Widgets support indexed handlers for user-set values and events.
- **Six-key navigation** — Standardized keypad interface with hierarchical key dispatch.
- **Per-digit numeric editing** — Select and modify individual digits of numeric values.
- **Signed numeric editing** — Supports signed decimal values with a dedicated sign position.
- **Character editing** — Edit character values using three revolving character sets.
- **Runtime widget creation** — Create widgets through screen factory methods.
- **Application-controlled layout** — Screen positioning and application-level navigation remain under developer control.

## Library Structure

| Class | Purpose |
|---|---|
| `TGTWidget` | Base class for individual widgets |
| `TGTScreen` | Screen container and widget manager |
| `WFLabel` | Formatted text label |
| `WChLabel` | Character-based label |
| `WCharVal` | Editable character value widget |
| `WNumVal` | Editable numeric value widget |
| `WEnumVal` | Enumerated value widget |

## Usage

### Configuration

Include `UIConfig.h` in your project.

It provides common configuration definitions used by TGTWidgets, including:

- Display dimensions and font sizing
- Screen identifiers and navigation handles
- Widget handles
- Display and selection colors
- Keypad navigation constants
- Navigation event constants

### Display and Screen Initialization

TGTWidgets uses an existing Adafruit_GFX-compatible display object.

Create a `TGTScreen` using the display instance. The screen retains the display reference and uses it when constructing widgets.

### Creating Widgets

Add widgets to the screen using the available `TGTScreen` factory methods.

For example:

```cpp
OnScreen->NewWFLabel(0, TFT_COL_X(0), TFT_ROW_Y(7), F("Signed:"));

OnScreen->NewWNumVal(
    7,
    TFT_COL_X(7),
    TFT_ROW_Y(7),
    TSINT + TDEC + TSETPD,
    WHSIGNED,
    F("-50:930")
);
```

Widgets are assigned their screen position, selection index, data type, and widget handle.

The screen factory methods use the screen's existing display instance, so the application does not need to pass the graphics pointer with every widget creation call.

### Display and Runtime Updates

Use the screen rendering functions to display the screen.

Widget values can be updated at runtime without rebuilding the screen. The application identifies widgets through their assigned handles and retrieves the selected widget's handle and value when navigation produces a value event.

## Keypad Navigation

TGTWidgets uses a standardized six-key navigation interface defined in `UIConfig.h`.

| Constant | Key |
|---|---|
| `NAVKEYUP` | Up |
| `NAVKEYDOWN` | Down |
| `NAVKEYLEFT` | Left |
| `NAVKEYRIGHT` | Right |
| `NAVKEYSET` | Set |
| `NAVKEYGET` | Get |
| `NAVKEYNONE` | No key / no action |

Pass the corresponding `NAVKEY` constant to the screen navigation handler when a keypad key is pressed.

```cpp
NavKey = OnScreen->OnScreenNavigate(yButton);
```

### Hierarchical Key Dispatch

Key presses are passed through the navigation hierarchy, beginning with the selected widget.

1. The selected widget receives the key first.
2. If the widget handles the key, it processes the associated action.
3. Unhandled keys return to the screen for screen-level navigation.
4. Navigation responses can propagate to higher-level navigation handlers.

This allows widgets to manage their own editing behavior while screens retain control of screen navigation.

### Navigation Events

`UIConfig.h` also defines navigation event constants used to distinguish navigation and value operations from physical keypad input.

| Constant | Event |
|---|---|
| `NAVGETSETVAL` | Get/set value |

Key codes and navigation events use separate value ranges.

## Value Editing

### Numeric Values — WNumVal

Numeric widgets support per-digit editing using the six-key keypad.

Individual digits can be selected and modified independently rather than treating the entire number as a single increment/decrement value.

- **UP/DOWN** — Increment or decrement the selected digit.
- **LEFT/RIGHT** — Move between digit positions.
- **SET** — Enter or submit edit mode.
- **GET** — Available for additional editing operations.

Numeric values support decimal and hexadecimal bases, with configurable value ranges.

#### Signed Decimal Values

Signed decimal values use a dedicated sign position at the leftmost character.

The sign is always displayed as either `+` or `-`, including for positive values.

For example, a signed value with a range of `-50:930` is displayed using four character positions:

```text
-050
+050
+930
```

The sign position is edited independently of the numeric digits.

### Character Values — WCharVal

Character widgets use the same general keypad editing approach.

Character selection operates through three revolving character sets. The GET key toggles between character sets, while UP/DOWN moves through the characters within the selected set.

Each set contains 27 characters. The character values are arranged so that the upper three bits identify the character set and the lower five bits identify the character position.

**Character Set 1 — 0x20–0x3A**

Space through colon:

```text
|sp|!|"|#|$|%|&|'|(|)|*|+|,|-|.|/|0|1|2|3|4|5|6|7|8|9|:
```

**Character Set 2 — 0x40–0x5A**

At sign through uppercase Z:

```text
|@|A|B|C|D|E|F|G|H|I|J|K|L|M|N|O|P|Q|R|S|T|U|V|W|X|Y|Z
```

**Character Set 3 — 0x60–0x7A**

Backtick through lowercase z:

```text
|`|a|b|c|d|e|f|g|h|i|j|k|l|m|n|o|p|q|r|s|t|u|v|w|x|y|z
```

This provides character entry without requiring a full keyboard or a large display interface.

## Dependencies

- [Adafruit GFX Library](https://github.com/adafruit/Adafruit-GFX-Library)
- An Adafruit_GFX-compatible display driver

## Design Philosophy

TGTWidgets provides reusable UI building blocks without imposing a particular application structure or screen-navigation system.

The application determines how screens are arranged, selected, and used. Widgets provide their own display and input behavior, while `TGTScreen` manages the widgets belonging to a screen.

The screen factory provides runtime widget creation and rendering, while keeping application-level layout decisions outside the library.

The result is a lightweight, adaptable interface library designed for embedded applications where memory and resource management matter.

## License

See the repository's license file.
