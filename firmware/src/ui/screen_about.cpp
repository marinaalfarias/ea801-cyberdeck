#include "screen_about.h"
#include "drivers/display.h"
#include <Adafruit_GFX.h>
#include <Adafruit_ST7735.h>

void screen_about_draw() {
    Adafruit_ST7735& tft = display_get();

    tft.fillScreen(0x958F);
    tft.setTextColor(ST77XX_BLACK);
    tft.setTextSize(2);
    tft.setCursor(10, 15);
    tft.print("Sobre");

    tft.setTextSize(1);
    tft.setCursor(5, 50);
    tft.print("Projeto EA801");
    tft.setCursor(5, 70);
    tft.print("Tamagotchi");
    tft.setCursor(5, 90);
    tft.print("Mariana e Marina");
    tft.setCursor(5, 135);
    tft.print("Meio: Menu");
}
