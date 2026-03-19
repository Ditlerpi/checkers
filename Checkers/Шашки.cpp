#include <math.h>
#include <string.h>
#include <stdio.h>
#include "graphics.h"
int a[8][8]; //матрица со значениями, соответствующими типу шашки
int color = 1;//цвет текцщего хода
const int SIZESQ = 50;//размер ячейки
void initpole() {
    for (int i=0; i<8; i++) //инициализация матрицы, содержащей значения: 1, 0, -1
      for (int j=0; j<8; j++) {
         if (j<3 && (i+j)%2!=0) {
            a[i][j] = 1;
         }
         else if (j>4 && (i+j)%2!=0) {
            a[i][j] = -1;
         }
         else a[i][j]=0;
      }
}
void drawpole() { //отрисовка поля по значению матрицы
   setbkcolor(256256256);
   clearviewport();
   int kb=0, kch=0;
   setcolor(WHITE);
   for (int i=0; i<8; i++)
      for (int j=0; j<8; j++) {
         setfillstyle(SOLID_FILL, (i+j)%2?BLACK:WHITE);//отрисовка ячеек
         bar(i*SIZESQ, j*SIZESQ, (i+1)*SIZESQ, (j+1)*SIZESQ);
          if (a[i][j]==1) { //белая пешка
             kb++;
            setfillstyle(SOLID_FILL, WHITE);
            fillellipse(i*SIZESQ+25, j*SIZESQ+25, 19, 19);
         }
         else if (a[i][j]==-1) { //черная пешка
            kch++;
            setcolor(WHITE);
            circle(i*SIZESQ+25, j*SIZESQ+25, 19);
         }
         else if (a[i][j]==2) { //белая дамка
            kb++;
            setfillstyle(SOLID_FILL, WHITE);
            fillellipse(i*SIZESQ+25, j*SIZESQ+25, 19, 19);
            setfillstyle(SOLID_FILL, BLACK);
            fillellipse(i*SIZESQ+25, j*SIZESQ+25, 6, 6);
         }
         else if (a[i][j]==-2) { //черная дамка
            kch++;
            setfillstyle(SOLID_FILL, BLACK);
            fillellipse(i*SIZESQ+25, j*SIZESQ+25, 19, 19);
            setfillstyle(SOLID_FILL, WHITE);
            fillellipse(i*SIZESQ+25, j*SIZESQ+25, 6, 6);
         }
         else if (a[i][j] == 3) {//шашка, которую срубили
            setfillstyle(SOLID_FILL, LIGHTGRAY);
            fillellipse(i*SIZESQ+25, j*SIZESQ+25, 19, 19);
         }
      }
   if(kb==0 || kch==0){//проверка на выигрыш
       setfillstyle(SOLID_FILL, WHITE);
       outtextxy(420, 140, "Победил игрок:"); //окно, показывающее победителя
       setfillstyle(SOLID_FILL, kb==0?BLACK:WHITE);//цвет победителя
       bar(450, 160, 490, 180);
   }
   outtextxy(430, 80, "Ходит игрок:"); //окно, показывающее цвет хода
   setfillstyle(SOLID_FILL, color==1?WHITE:BLACK);//первый ход белых
   bar(450, 100, 490, 120);
   setcolor(RED);
   rectangle(440, 250, 500, 280);//кнопка выход
   setcolor(WHITE);
   outtextxy(449, 258, "Выход"); 
   swapbuffers();
}

int proverkaxod(int i, int j, int i1, int j1) {  //проверка, можно ли сходить на указанную шашку
   if (!(i1>=0 && i1<8 && j1>=0 && j1<8))return 0;//проверка на выход за границы поля
   if(a[i][j]==a[i1][j1])return 0;//нельзя сходить на эту же клетку
   if (a[i1][j1]!=0)return 0;//в выбранной клетке для хода лежит  шашка
   if (color == 1 &&((j1-j==1 && i1-i==1) || (j1-j==1 && i1-i==-1)))return 1; //простой ход белой шашкой
   if (color == -1 &&((j1-j==-1 && i1-i==1) || (j1-j==-1 && i1-i==-1)))return 1;//простой ход черной шашкой
   if (abs(j-j1)==2 && abs(i-i1)==2 && (a[(i1+i)/2][(j1+j)/2]==-color || a[(i1+i)/2][(j1+j)/2]==-color*2))return 2;//можно срубить шашку соперника
   if (abs(a[i][j])!=2)return 0;//проверка является ли дамкой
   if (abs(i1-i)!=abs(j1-j))return 0;//выбрана клетка не по диагонали
   int n =abs(i1-i);
   int ki = (i1-i)/n, kj = (j1-j)/n;
   int c = 0;
   for (int k=1; k<n; k++) {
      if (a[i+ki*k][j+kj*k]==0)continue;
      if (a[i+ki*k][j+kj*k]==-color || a[i+ki*k][j+kj*k]==-color*2) c++;//есть ли на пути у дамки другие шашки
      else return 0;
   }
   if (c>1)return 0;
   if (c == 0) return 1;//простой ход дамкой
   return 2;//можно срубить шашку соперника
}
int provSimple(int i, int j){//проверка на возможность простого хода
    if (a[i][j]==color) {//для пешки
      if (a[i][j]==1 && (proverkaxod(i, j, i+1, j+1)==1 ||  proverkaxod(i, j, i-1, j+1)==1))return 1;//можно сделать простой ход белой пешкой
      else if(a[i][j]==-1 && (proverkaxod(i, j, i+1, j-1)==1 || proverkaxod(i, j, i-1, j-1)==1))return 1;//можно сделать простой ход черной пешкой
      else return 0;
   }
   for (int k = 2; k<8; k++) {//для дамки
      if (proverkaxod(i, j, i+k, j+k)==1 || proverkaxod(i, j, i-k, j+k)==1 || proverkaxod(i, j, i+k, j-k)==1 || proverkaxod(i, j, i-k, j-k)==1)return 1;//можно срубить еще одну шашку
   }
   return 0;
   }
int povt(int i, int j) {//проверка на возможность срубить еще одну шашку 
   if (a[i][j]==color) {//для пешки
      if (proverkaxod(i, j, i+2, j+2)==2 || proverkaxod(i, j, i-2, j+2)==2 || proverkaxod(i, j, i+2, j-2)==2 || proverkaxod(i, j, i-2, j-2)==2)return 1;//можно срубить еще одну шашку
      else return 0;
   }
   for (int k = 2; k<8; k++) {//для дамки
      if (proverkaxod(i, j, i+k, j+k)==2 || proverkaxod(i, j, i-k, j+k)==2 || proverkaxod(i, j, i+k, j-k)==2 || proverkaxod(i, j, i-k, j-k)==2)return 1;//можно срубить еще одну шашку
   }
   return 0;
}
int proverka(int i, int j, int k) { //проверка на возможность хода данной шашкой
   if(a[i][j]==0){//выбрана пустая клетка
      setactivepage(getvisualpage());
      setcolor(RED); 
      setlinestyle(SOLID_LINE, 0, 3);
      rectangle(i*SIZESQ, j*SIZESQ, (i+1)*SIZESQ, (j+1)*SIZESQ);
      setlinestyle(SOLID_LINE, 0, 1);
      setactivepage(1-getvisualpage());
      delay(400);
      return 0;
   }
    else if ( (a[i][j] == color || a[i][j]==color*2) && ((k==1 && povt(i, j))  ||  (k==0 && provSimple(i, j)==1))){//выбрана верная шашка нужного цвета
      setactivepage(getvisualpage());
      setcolor(GREEN);
      setlinestyle(SOLID_LINE, 0, 3);
      circle(i*SIZESQ+25, j*SIZESQ+25, 20);
      setlinestyle(SOLID_LINE, 0, 1);
      setactivepage(1-getvisualpage());
      return 1;
   }
   else  if(k!=povt(i, j) || (a[i][j] != color || a[i][j]!=color*2) || provSimple(i, j)==0){//выбрана шашка соперника для хода, либо выбрана заблокированная шашка, либо есть возможность рубить
      setactivepage(getvisualpage());
      setcolor(RED); 
      setlinestyle(SOLID_LINE, 0, 3);
      circle(i*SIZESQ+25, j*SIZESQ+25, 20);
      setlinestyle(SOLID_LINE, 0, 1);
      setactivepage(1-getvisualpage());
      delay(400);
      return 0;
   } 
  else 
   return 0;
}
void prev(int i1, int j1) {//проверка на возможность становления пешки  -  дамкой
   if (j1==7 && color == 1) 
      a[i1][j1]=2;
   else if (color == -1 && j1==0)
      a[i1][j1]=-2;
}
void xodsim(int i, int j, int i1, int j1) { //простой ход
   a[i1][j1]=a[i][j];
   a[i][j]=0;
   prev(i1,j1);//проверка на возможность стать дамкой
}
void xodem(int i, int j, int i1, int j1) { //рубка
   a[i1][j1]=a[i][j];
   a[i][j]=0;
   int n =abs(i1-i);
   int ki = (i1-i)/n, kj = (j1-j)/n;
   for (int k=1; k<n; k++) {
      if (a[i+ki*k][j+kj*k]!=0)
         a[i+ki*k][j+kj*k]=3;
   }
   prev(i1, j1);//проверка на возможность стать дамкой
}

void troiki(){//удаление с доски всех срубленных шашек
   for(int i = 0; i<8; i++)
      for(int j = 0; j < 8; j++)
             if(a[i][j]==3) a[i][j]=0;
}
int func(){//есть ли шашка своего цвета, которая может срубить шашку противника
  for(int i=0; i<8; i++)
     for(int j=0; j<8; j++)
        if((a[i][j]==color || a[i][j]==color*2)&& povt(i, j))return 1;
      return 0;
   }
void game() {
   initwindow(550, 450, "Шашки", 0, 0, true);
   initpole();//инициализация матрицы и граф окна
   int c = 0, d = 0, f=0;
   int x, y, x1, y1, x2, y2;
   while (1) {
      drawpole();
      f=0;
      if (getch(2) == MOUSE_LCLICK) { //считываем нажатие мышки
         x2=mousex(); y2=mousey();
         x = x2/SIZESQ;
         y = y2/SIZESQ;
         if(x2>=440 && x2<=500 && y2>=250 && y2<=280) {//нажатие на кнопку "выход"
            closegraph(CURRENT_WINDOW);
            return;
         }
         if (!(x>=0 && x<8 && y>=0 && y<8))continue;//проверка на выход за границу поля
         int k = func();//
loop:
         c = proverka(x, y, k);//проверка на возможность хода выбранной шашкой
         if (c==1 && getch(2) == MOUSE_LCLICK) { //если ходить данной шашкой можно
            x1 = mousex()/SIZESQ;
            y1 = mousey()/SIZESQ;

            d = proverkaxod(x, y, x1, y1); //проверка на возможность хода в выбранную клетку
            if (d == 1 && f==0 && k==0) { //простой ход 
               xodsim(x, y, x1, y1);
               color=-color;
            }
            else if (d==2) { //шашка может срубить другую
               xodem(x, y, x1, y1);
               if (povt(x1, y1)) {x=x1; y =y1; f=1;  drawpole(); }
               else { f=0; color=-color;}
            }
            if(f==1) goto loop;
            troiki();//убрать тройки
            
         }
      }

   }
}
void oprog() { //окно о программе
   initwindow(800, 600, "О программе");
   readimagefile("oprog.jpg", 0, 0, getmaxx(), getmaxy());
   while(1){
   if (getch(2) == MOUSE_LCLICK) { //считываем нажатие мышки
         int x = mousex();
         int y = mousey(); 
         if (pow(x-465, 2)+pow(y-515, 2)<=45*45){//нажата кнопка "назад"
            closegraph(CURRENT_WINDOW);
            return;
         }
      }
   }
}
void sprav() { //справка о разработчике
   initwindow(800, 600, "Справка");
   readimagefile("sprav.jpg", 0, 0, getmaxx(), getmaxy());
   while(1)
   if (getch(2) == MOUSE_LCLICK) { //считываем нажатие мышки
         int x = mousex();
         int y = mousey(); 
         if (pow(x-85, 2)+pow(y-540, 2)<=60*60){//нажата кнопка "назад"
            closegraph(CURRENT_WINDOW);
            return;
         }
      }
}

int menu() {
   
      if (getch(2) == MOUSE_LCLICK) {
         int x = mousex();
         int y = mousey();
         if (x>=523 && x<=708){
              if(y>=65 && y<=125)//нажата кнопка "Начать игру"
                 return 1;
              if (y>=168 && y<=225)//нажата кнопка "О программе"
                   return 2;
              if (y>=268 && y<=315)//нажата кнопка "Справка"
                  return 3;
              if (y>358 && y<=405) //нажата кнопка "Выход"
                 return 4;
            }
         else return 0;
}
return 0;
}
void initmenu(){
   initwindow(800, 600, "Меню");
   readimagefile("menu.jpg", 0, 0, getmaxx(), getmaxy());
}
int main() {
   int st = 1;
   do {
      if(st!=0)initmenu();
      st = menu();
      switch (st) {
         case 1:
         closegraph(CURRENT_WINDOW);
         game();
         break;
      case 2:
         closegraph(CURRENT_WINDOW);
         oprog();
         break;
      case 3:
         closegraph(CURRENT_WINDOW);
         sprav();
         break;
      }
   } while (st!=4);
   closegraph();
   return 0;
}