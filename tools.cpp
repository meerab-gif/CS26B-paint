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