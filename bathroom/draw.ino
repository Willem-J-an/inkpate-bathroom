Inkplate display;

void setCursor(int16_t x, int16_t y, uint8_t s) {
  display.setCursor(x, y);
  display.setTextSize(s);
}
void screenOut(int16_t x, int16_t y, uint8_t s, int num) {
  setCursor(x, y, s);
  display.print(num);
}
void screenOut(int16_t x, int16_t y, uint8_t s, const char text[]) {
  setCursor(x, y, s);
  display.print(text);
}

void drawTable(Payload *payload, char* time) {
  display.begin();
  display.clearDisplay();
  display.setTextColor(1);

  display.drawRect(2, 2, 208, 70, 1);

  // First row
  screenOut(8, 6, 1, "Humidity");
  screenOut(60, 6, 2, payload->humidity);
  display.print("%");

  screenOut(110, 6, 1, "Temperature");
  screenOut(174, 6, 2, payload->temp);
  display.print("C");

  display.drawLine(4, 23, 206, 23, 1);

  // Second row
  screenOut(8, 27, 1, "Boiler");
  screenOut(8, 37, 1, "current");
  screenOut(60, 27, 2, payload->current);
  display.print("C");

  screenOut(110, 27, 1, "Boiler");
  screenOut(110, 37, 1, "target");
  screenOut(174, 27, 2, payload->target);
  display.print("C");

  display.drawLine(4, 46, 206, 46, 1);

  // Third row
  screenOut(8, 50, 1, "Boiler");
  screenOut(8, 60, 1, "power");
  screenOut(60, 50, 2, payload->power);

  screenOut(110, 50, 1, "Updated");
  screenOut(174, 50, 1, time);

  // bottom
  screenOut(8, 76, 1, "Mode");
  screenOut(60, 80, 2, payload->mode);

  // Column separator line
  display.drawLine(105, 4, 105, 72, 1);

  display.display();
}

void drawError (const char msg[]) {
  screenOut(2,2, 2, msg);
}
