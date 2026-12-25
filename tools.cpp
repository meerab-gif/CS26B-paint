// Roll number: BSCS26008
#include "tools.h"
#include "helper.h"
#include <iostream>
#include <fstream>
using namespace std;

void copyPicture(Picture& source,Picture& destination){
    destination.W=source.W;                       // same width
    destination.H=source.H;                       // same height
    int row=0;                                    
    while(row<source.H){
        int column=0;                           
        while(column<source.W){
            int colour=0;                        
            while(colour<3){
                destination.pic[row][column][colour]=source.pic[row][column][colour];   
                colour+=1;
            }
            column+=1;
        }
        row+=1;
    }
}

void setPixel(Picture& picture,int x,int y,int redAmount,int greenAmount,int blueAmount){
    if(x<0||x>=picture.W||y<0||y>=picture.H){     // outside the picture
        return;                                   
    }
    picture.pic[y][x][0]=redAmount;
    picture.pic[y][x][1]=greenAmount;
    picture.pic[y][x][2]=blueAmount;
}

void line(Picture& picture,int x1,int y1,int x2,int y2,int redAmount,int greenAmount,int blueAmount){
    int dx=x2-x1;
    int dy=y2-y1;
    // steps = the bigger distance, ignoring the minus sign
    int steps=dx;
    if(steps<0){
        steps=-steps;
    }
    if(dy>steps){
        steps=dy;
    }
    if(-dy>steps){
        steps=-dy;
    }
    if(steps==0){                       // both points are the same
        setPixel(picture,x1,y1,redAmount,greenAmount,blueAmount);
        return;
    }
    int i=0;
    while(i<=steps){
        setPixel(picture,x1+dx*i/steps,y1+dy*i/steps,redAmount,greenAmount,blueAmount);
        i+=1;
    }
}

void rectangle(Picture& picture,int x1,int y1,int x2,int y2,int redAmount,int greenAmount,int blueAmount){
    line(picture,x1,y1,x2,y1,redAmount,greenAmount,blueAmount);   // top
    line(picture,x2,y1,x2,y2,redAmount,greenAmount,blueAmount);   // right
    line(picture,x2,y2,x1,y2,redAmount,greenAmount,blueAmount);   // bottom
    line(picture,x1,y2,x1,y1,redAmount,greenAmount,blueAmount);   // left
}

void triangle(Picture& picture,int x1,int y1,int x2,int y2,int x3,int y3,int redAmount,int greenAmount,int blueAmount){
    line(picture,x1,y1,x2,y2,redAmount,greenAmount,blueAmount);
    line(picture,x2,y2,x3,y3,redAmount,greenAmount,blueAmount);
    line(picture,x3,y3,x1,y1,redAmount,greenAmount,blueAmount);
}

void circle(Picture& picture,int centreX,int centreY,int radius,int redAmount,int greenAmount,int blueAmount){
    int dy=-radius;
    while(dy<=radius){
        int dx=-radius;
        while(dx<=radius){
            int distance=dx*dx+dy*dy;   // distance from centre, squared
            if(distance>=radius*radius-radius && distance<=radius*radius+radius){
                setPixel(picture,centreX+dx,centreY+dy,redAmount,greenAmount,blueAmount);
            }
            dx+=1;
        }
        dy+=1;
    }
}


