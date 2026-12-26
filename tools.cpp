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

void loadImage(Picture& picture){
    ifstream filein("input.bmp",ios::in|ios::binary);  //same as lab 10
    if(!filein){
        cout<<"input.bmp could not be opened"<<endl;
        return;
    }
    char header[54];
    filein.read(header,54);
    if(filein.gcount()<54||header[0]!='B'||header[1]!='M'||header[28]!=24){
        cout<<"Not a 24-bit BMP file"<<endl;
        return;
    }
    int width=*((int*)&header[18]);
    int height=*((int*)&header[22]);
    int start=*((int*)&header[10]);
    if(width<1||width>1000||height<1||height>1000){
        cout<<"Image must be at most 1000 x 1000"<<endl;
        return;
    }
    picture.W=width;
    picture.H=height;
    int padding=0;
    if((width*3)%4!=0){
        padding=4-((width*3)%4);
    }
    filein.ignore(start-54);            // skip anything between header and pixels
    int row=height-1;                   // file starts with the bottom row
    while(row>=0){
        int column=0;
        while(column<width){
            char colours[3];            // blue, green, red
            filein.read(colours,3);
            setPixel(picture,column,row,(unsigned char)colours[2],(unsigned char)colours[1],(unsigned char)colours[0]);
            column+=1;
        }
        filein.ignore(padding);
        row-=1;
    }
}
void grey(Picture& picture){
    int row=0;
    while(row<picture.H){
        int column=0;
        while(column<picture.W){
            int average=(picture.pic[row][column][0]+picture.pic[row][column][1]+picture.pic[row][column][2])/3;
            setPixel(picture,column,row,average,average,average);
            column+=1;
        }
        row+=1;
    }
}

void red(Picture& picture){
    int row=0;
    while(row<picture.H){
        int column=0;
        while(column<picture.W){
            setPixel(picture,column,row,picture.pic[row][column][0],0,0);
            column+=1;
        }
        row+=1;
    }
}
void tint(Picture& picture){
    int row=0;
    while(row<picture.H){
        int column=0;
        while(column<picture.W){
            int value=picture.pic[row][column][0]+80;   // 0 is red here
            if(value>255){
                value=255;
            }
            picture.pic[row][column][0]=value;
            column+=1;
        }
        row+=1;
    }
}
void mirror(Picture& picture){
    int row=0;
    while(row<picture.H){
        int column=0;
        while(column<picture.W/2){
            int other=picture.W-1-column;
            int colour=0;
            while(colour<3){
                int saved=picture.pic[row][column][colour];
                picture.pic[row][column][colour]=picture.pic[row][other][colour];
                picture.pic[row][other][colour]=saved;
                colour+=1;
            }
            column+=1;
        }
        row+=1;
    }
}
void border(Picture& picture,int thickness,int redAmount,int greenAmount,int blueAmount){
    int row=0;
    while(row<picture.H){
        int column=0;
        while(column<picture.W){        // colour only pixels near an edge
            if(row<thickness||row>=picture.H-thickness||column<thickness||column>=picture.W-thickness){
                setPixel(picture,column,row,redAmount,greenAmount,blueAmount);
            }
            column+=1;
        }
        row+=1;
    }
}

void frame(Picture& picture,int gap,int thickness,int redAmount,int greenAmount,int blueAmount){
    int i=gap;                          // rectangles inside each other
    while(i<gap+thickness){
        rectangle(picture,i,i,picture.W-1-i,picture.H-1-i,redAmount,greenAmount,blueAmount);
        i+=1;
    }
}

void crop(Picture& picture,int x1,int y1,int x2,int y2){
    int width=x2-x1+1;
    int height=y2-y1+1;
    if(x1<0||y1<0||x2>=picture.W||y2>=picture.H||width<100||height<100){
        return;
    }
    int row=0;
    while(row<height){
        int column=0;
        while(column<width){            // move the kept part to the top-left
            int colour=0;
            while(colour<3){
                picture.pic[row][column][colour]=picture.pic[row+y1][column+x1][colour];
                colour+=1;
            }
            column+=1;
        }
        row+=1;
    }
    picture.W=width;
    picture.H=height;
}

// quarter: 1 = top right, 2 = top left, 3 = bottom left, 4 = bottom right
void arc(Picture& picture,int centreX,int centreY,int radius,int quarter,int redAmount,int greenAmount,int blueAmount){
    int dy=-radius;       // arc is just quarter of a circle
    while(dy<=radius){
        int dx=-radius;
        while(dx<=radius){
            int distance=dx*dx+dy*dy;
            bool onCircle=distance>=radius*radius-radius && distance<=radius*radius+radius;
            bool wanted=(quarter==1 && dx>=0 && dy<=0) || (quarter==2 && dx<=0 && dy<=0)
                      || (quarter==3 && dx<=0 && dy>=0) || (quarter==4 && dx>=0 && dy>=0);
            if(onCircle && wanted){
                setPixel(picture,centreX+dx,centreY+dy,redAmount,greenAmount,blueAmount);
            }
            dx+=1;
        }
        dy+=1;
    }
}

void shape(Picture& picture,int centreX,int centreY,int size,int redAmount,int greenAmount,int blueAmount){ //diamond
    line(picture,centreX,centreY-size,centreX+size,centreY,redAmount,greenAmount,blueAmount);
    line(picture,centreX+size,centreY,centreX,centreY+size,redAmount,greenAmount,blueAmount);
    line(picture,centreX,centreY+size,centreX-size,centreY,redAmount,greenAmount,blueAmount);
    line(picture,centreX-size,centreY,centreX,centreY-size,redAmount,greenAmount,blueAmount);
}

void stretch(Picture& picture){             // double the width
    if(picture.W*2>1000){
        return;
    }
    int row=0;
    while(row<picture.H){
        int column=picture.W*2-1;           // right to left, so nothing is lost
        while(column>=0){
            int colour=0;
            while(colour<3){
                picture.pic[row][column][colour]=picture.pic[row][column/2][colour];
                colour+=1;
            }
            column-=1;
        }
        row+=1;
    }
    picture.W=picture.W*2;
}

void scale(Picture& picture){               // half the size
    if(picture.W/2<100||picture.H/2<100){
        return;
    }
    int row=0;
    while(row<picture.H/2){
        int column=0;
        while(column<picture.W/2){          // keep every second pixel
            int colour=0;
            while(colour<3){
                picture.pic[row][column][colour]=picture.pic[row*2][column*2][colour];
                colour+=1;
            }
            column+=1;
        }
        row+=1;
    }
    picture.W=picture.W/2;
    picture.H=picture.H/2;
}


bool read_number(int& number){
    int digit=0;
    while(digit<=9){
        if(is_key_pressed('0'+digit) && number<1000){
            number=number*10+digit;         // add the digit on the right
            cout<<"Number: "<<number<<endl;
        }
        digit+=1;
    }
    if(is_key_pressed(259)){                // Backspace removes the last digit
        number=number/10;
        cout<<"Number: "<<number<<endl;
    }
    return is_key_pressed(257);             // Enter
}

void text(Picture& picture,char c,int x,int y){
    if(c=='A'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x+10,y,x+10,y+20,0,0,0);
        line(picture,x,y,x+10,y,0,0,0);
        line(picture,x,y+10,x+10,y+10,0,0,0);
    }
    if(c=='B'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x,y,x+8,y,0,0,0);
        line(picture,x+8,y,x+8,y+10,0,0,0);
        line(picture,x,y+10,x+10,y+10,0,0,0);
        line(picture,x+10,y+10,x+10,y+20,0,0,0);
        line(picture,x,y+20,x+10,y+20,0,0,0);
    }
    if(c=='C'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x,y,x+10,y,0,0,0);
        line(picture,x,y+20,x+10,y+20,0,0,0);
    }
    if(c=='D'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x,y,x+10,y+5,0,0,0);
        line(picture,x+10,y+5,x+10,y+15,0,0,0);
        line(picture,x+10,y+15,x,y+20,0,0,0);
    }
    if(c=='E'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x,y,x+10,y,0,0,0);
        line(picture,x,y+10,x+10,y+10,0,0,0);
        line(picture,x,y+20,x+10,y+20,0,0,0);
    }
    if(c=='F'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x,y,x+10,y,0,0,0);
        line(picture,x,y+10,x+10,y+10,0,0,0);
    }
    if(c=='G'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x,y,x+10,y,0,0,0);
        line(picture,x,y+20,x+10,y+20,0,0,0);
        line(picture,x+10,y+10,x+10,y+20,0,0,0);
        line(picture,x+5,y+10,x+10,y+10,0,0,0);
    }
    if(c=='H'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x+10,y,x+10,y+20,0,0,0);
        line(picture,x,y+10,x+10,y+10,0,0,0);
    }
    if(c=='I'){
        line(picture,x,y,x+10,y,0,0,0);
        line(picture,x+5,y,x+5,y+20,0,0,0);
        line(picture,x,y+20,x+10,y+20,0,0,0);
    }
    if(c=='J'){
        line(picture,x,y,x+10,y,0,0,0);
        line(picture,x+5,y,x+5,y+20,0,0,0);
        line(picture,x,y+20,x+5,y+20,0,0,0);
        line(picture,x,y+15,x,y+20,0,0,0);
    }
    if(c=='K'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x+10,y,x,y+10,0,0,0);
        line(picture,x,y+10,x+10,y+20,0,0,0);
    }
    if(c=='L'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x,y+20,x+10,y+20,0,0,0);
    }
    if(c=='M'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x+10,y,x+10,y+20,0,0,0);
        line(picture,x,y,x+5,y+10,0,0,0);
        line(picture,x+5,y+10,x+10,y,0,0,0);
    }
    if(c=='N'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x+10,y,x+10,y+20,0,0,0);
        line(picture,x,y,x+10,y+20,0,0,0);
    }
    if(c=='O'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x+10,y,x+10,y+20,0,0,0);
        line(picture,x,y,x+10,y,0,0,0);
        line(picture,x,y+20,x+10,y+20,0,0,0);
    }
    if(c=='P'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x,y,x+10,y,0,0,0);
        line(picture,x,y+10,x+10,y+10,0,0,0);
        line(picture,x+10,y,x+10,y+10,0,0,0);
    }
    if(c=='Q'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x+10,y,x+10,y+20,0,0,0);
        line(picture,x,y,x+10,y,0,0,0);
        line(picture,x,y+20,x+10,y+20,0,0,0);
        line(picture,x+5,y+12,x+10,y+20,0,0,0);
    }
    if(c=='R'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x,y,x+10,y,0,0,0);
        line(picture,x,y+10,x+10,y+10,0,0,0);
        line(picture,x+10,y,x+10,y+10,0,0,0);
        line(picture,x,y+10,x+10,y+20,0,0,0);
    }
    if(c=='S'){
        line(picture,x,y,x+10,y,0,0,0);
        line(picture,x,y,x,y+10,0,0,0);
        line(picture,x,y+10,x+10,y+10,0,0,0);
        line(picture,x+10,y+10,x+10,y+20,0,0,0);
        line(picture,x,y+20,x+10,y+20,0,0,0);
    }
    if(c=='T'){
        line(picture,x,y,x+10,y,0,0,0);
        line(picture,x+5,y,x+5,y+20,0,0,0);
    }
    if(c=='U'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x+10,y,x+10,y+20,0,0,0);
        line(picture,x,y+20,x+10,y+20,0,0,0);
    }
    if(c=='V'){
        line(picture,x,y,x+5,y+20,0,0,0);
        line(picture,x+5,y+20,x+10,y,0,0,0);
    }
    if(c=='W'){
        line(picture,x,y,x,y+20,0,0,0);
        line(picture,x+10,y,x+10,y+20,0,0,0);
        line(picture,x,y+20,x+5,y+10,0,0,0);
        line(picture,x+5,y+10,x+10,y+20,0,0,0);
    }
    if(c=='X'){
        line(picture,x,y,x+10,y+20,0,0,0);
        line(picture,x+10,y,x,y+20,0,0,0);
    }
    if(c=='Y'){
        line(picture,x,y,x+5,y+10,0,0,0);
        line(picture,x+10,y,x+5,y+10,0,0,0);
        line(picture,x+5,y+10,x+5,y+20,0,0,0);
    }
    if(c=='Z'){
        line(picture,x,y,x+10,y,0,0,0);
        line(picture,x+10,y,x,y+20,0,0,0);
        line(picture,x,y+20,x+10,y+20,0,0,0);
    }
}