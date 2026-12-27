#include "round/panel.h"

#include "config.h"

namespace {
Arduino_DataBus* bus = new Arduino_ESP32QSPI(PIN_LCD_CS, PIN_LCD_SCLK, PIN_LCD_D0, PIN_LCD_D1,
                                             PIN_LCD_D2, PIN_LCD_D3);
Arduino_CO5300* panel =
    new Arduino_CO5300(bus, PIN_LCD_RST, 0, SCREEN_W, SCREEN_H, 6, 0, 0, 0);
Arduino_Canvas* canvas =
    new Arduino_Canvas(SCREEN_W, SCREEN_H, panel, 0, 0, ROTATE_180 ? 2 : 0);
}  // namespace

Canvas* panelBegin() { return canvas->begin() ? canvas : nullptr; }

void panelFlush() { canvas->flush(); }

void panelBrightness(uint8_t level) { panel->setBrightness(level); }
