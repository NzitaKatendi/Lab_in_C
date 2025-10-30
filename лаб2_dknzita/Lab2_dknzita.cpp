#include <stdlib.h>
#include <math.h>
#include <conio.h>
#include <graphics.h>

void myline(int x0,int y0,int x1,int y1,int c) {
int N,M,sx,sy;

putpixel(x0,y0,c);

	if(x1 - x0 >= 0){
		N = (int)(x1 - x0);
	}
		else N = (int)(x0 - x1);
	
	if(y1 - y0 >= 0){
		M = (int)(y1 - y0);
	}
		else M = (int)(y0 - y1);
	
	if(x0 < x1){
		sx = 1;
	}
		else sx = -1;
	
	if(y0 < y1){
		sy = 1;
	}
		else sy = -1;
		
	int error = N - M;
	
	while(x0 != x1 || y0 != y1)
	{
		putpixel(x0, y0, c);
	
		int error2 = error * 2;
		
		if(error2 > -M){
			error -= M;
			x0 += sx;
		}
			
		if(error2 < N){
			error += N;
			y0 += sy;
		}
	}
}

void mycirc(int x0,int y0,int r,int c) {
	
int x = 0;
int y = r;
int P = 1 - 2 * r;
int error = 0;

while(y >= 0) {
	error = 2*(P + y) - 1;
	putpixel(x0 - x, y0 - y, c);
	putpixel(x0 + x, y0 - y, c);
	putpixel(x0 + x, y0 + y, c);
	putpixel(x0 - x, y0 + y, c);
		
	if(P < 0 && error <= 0) {
		x++;
		P += 2 * x + 1;
		continue;
	}
	error = 2 * (P - x) - 1;
	
	if(P > 0 && error > 0) {
		y--;
		P += 1-2*y;
		continue;
	}
		x++;
		P += 2*(x-y);
		y--;
	}
}

void pifagor(int n, int x0, int y0, double a, double fi, double alpha, int c) {
double x1, y1, x2, y2, x3, y3, x4, y4;
double grad = M_PI/180;

x1 = x0 - a * cos(fi * grad);
y1 = y0 - a * sin(fi * grad);
x2 = x1 + a * sin(fi * grad);
y2 = y1 - a * cos(fi * grad);
x3 = x0 + a * sin(fi * grad);
y3 = y0 - a * cos(fi * grad);
x4 = x3 - a * cos(alpha * grad) * cos((fi + alpha) * grad);
y4 = y3 - a * cos(alpha * grad) * sin((fi + alpha) * grad);

myline(x0, y0, x1, y1, c);
myline(x1, y1, x2, y2, c);
myline(x2, y2, x3, y3, c);
myline(x0, y0, x3, y3, c);
if (n > 0) {
myline(x3, y3, x4, y4, c);
myline(x2, y2, x4, y4, c);

pifagor(n - 1, x3, y3, a * cos(alpha * grad), fi + alpha, alpha, c);
pifagor(n - 1, x4, y4, a * sin(alpha * grad), fi + alpha - 90, alpha, c);
}
}

int main()
{

int gddriver = DETECT, gmode, errorcode;

initgraph(&gddriver, &gmode, "");
pifagor(6, 250, 250, 40, 0, 45, 5);

mycirc(400, 350, 100, 7);


getch();
closegraph;
return 0;
}
