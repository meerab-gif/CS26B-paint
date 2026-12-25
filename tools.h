// Roll number: BSCS26008
#ifndef TOOLS_H
#define TOOLS_H

#include "picture.h"
void copyPicture(Picture& source,Picture& destination);
void setPixel(Picture& picture,int x,int y,int redAmount,int greenAmount,int blueAmount);
#endif