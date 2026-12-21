#pragma once
#include <initializer_list>

// One four-second loop. Coordinates are for the 128x64 monochrome panel.
inline void drawSantaCat(U8G2 &d, uint32_t now) {
  const int t = (now / 75) % 56;
  const int travel = t <= 28 ? t : 56 - t;
  const int x = 84 + travel * (56 - travel) * 31 / 784;
  const int y = 53 - (t < 10 ? t * (10 - t) / 4 : 0);
  const int bob = (t > 8 && t < 30) ? 2 : 0;

  // Crescent, twinkling stars and snow banks.
  d.drawDisc(108, 12, 8);
  d.setDrawColor(0);
  d.drawDisc(111, 9, 7);
  d.setDrawColor(1);
  for (int i = 0; i < 6; ++i) {
    int sx = 6 + i * 22, sy = 6 + (i * 17) % 26;
    int r = (t / 7 + i) % 3;
    d.drawHLine(sx-r, sy, 2*r+1);
    d.drawVLine(sx, sy-r, 2*r+1);
  }
  d.drawHLine(4, 60, 120);
  d.drawHLine(11, 62, 18);
  d.drawHLine(87, 62, 12);

  // Curl the tail over the haunch.
  for (int i = 0; i < 18; ++i) {
    d.drawDisc(25-i, 49-i*i/15, 4);
  }
  d.drawDisc(9 + travel/6, 27, 5);
  d.drawFilledEllipse(35, 45, 21, 13);
  d.drawFilledEllipse(28, 55, 9, 4);
  d.drawFilledEllipse(54, 55, 8, 4);
  const int reach = travel < 5 ? 5-travel : 0;
  for (int i = 0; i <= 10+reach; ++i) d.drawDisc(57+i, 48+i*reach/16, 5);

  // Dark separation under the chin and around the hat.
  d.setDrawColor(0);
  d.drawFilledEllipse(54, 34+bob, 24, 18);
  d.setDrawColor(1);
  d.drawTriangle(33, 31+bob, 35, 12+bob, 51, 25+bob);
  d.drawTriangle(59, 24+bob, 74, 12+bob, 75, 31+bob);
  d.drawFilledEllipse(54, 34+bob, 23, 16);
  d.drawTriangle(39, 18+bob, 60, 2+bob, 69, 19+bob);
  d.drawTriangle(55, 6+bob, 61, 2+bob, 79, 11+bob);
  d.drawDisc(80, 11+bob, 4);
  d.setDrawColor(0);
  d.drawTriangle(43, 17+bob, 60, 5+bob, 66, 17+bob);
  d.drawRBox(37, 16+bob, 34, 8, 4);
  d.setDrawColor(1);
  d.drawRBox(38, 17+bob, 32, 6, 3);
  const int eyeY = 33+bob;
  for (int eye : {46, 65}) {
    int ex = eye + travel/12;
    d.setDrawColor(0);
    if (t == 32 || t == 33) {
      d.drawHLine(ex-3, eyeY, 7);
    } else {
      d.drawFilledEllipse(ex, eyeY, 3, 4);
      d.setDrawColor(1);
      d.drawDisc(ex-1, eyeY-2, 1);
    }
  }
  d.setDrawColor(0);
  d.drawTriangle(54, eyeY+4, 58, eyeY+4, 56, eyeY+6);
  d.drawCircle(54, eyeY+6, 2, U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT);
  d.drawCircle(58, eyeY+6, 2, U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT);
  for (int i : {39, 42, 69, 72}) d.drawLine(i, eyeY+4, i-1, eyeY+6);
  d.setDrawColor(1);

  // Yarn winds and unwinds as the ball rolls.
  d.drawDisc(x, y, 6);
  d.drawLine(x, y+5, 80, 58);
  d.setDrawColor(0);
  for (int i = -2; i <= 2; i += 2) {
    int slope = (x/5)%2 ? 3 : -3;
    d.drawLine(x-3, y+i-slope, x+3, y+i+slope);
  }
  d.setDrawColor(1);
}
