// Roll number: BSCS26008
#ifndef TOOLS_H
#define TOOLS_H

#include "picture.h"
void copyPicture(Picture& source,Picture& destination);
void setPixel(Picture& picture,int x,int y,int redAmount,int greenAmount,int blueAmount);
void line(Picture& picture,int x1,int y1,int x2,int y2,int redAmount,int greenAmount,int blueAmount);
void rectangle(Picture& picture,int x1,int y1,int x2,int y2,int redAmount,int greenAmount,int blueAmount);
void triangle(Picture& picture,int x1,int y1,int x2,int y2,int x3,int y3,int redAmount,int greenAmount,int blueAmount);
void circle(Picture& picture,int centreX,int centreY,int radius,int redAmount,int greenAmount,int blueAmount);
#endif