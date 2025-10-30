#include <stdlib.h> 
#include <math.h>
#include <conio.h>
#include <graphics.h>

//const int color = 15;

void pifagor(int n, double x0, double y0, double a, double fi, double alpha) {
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

//setcolor(n % color + 1);
line(x0, y0, x1, y1);
line(x1, y1, x2, y2);
line(x2, y2, x3, y3);
line(x0, y0, x3, y3);

if (n > 0) {
	line(x3, y3, x4, y4);
	line(x2, y2, x4, y4);
	pifagor(n - 1, x3, y3, a * cos(alpha * grad), fi + alpha, alpha);
	pifagor(n - 1, x4, y4, a * sin(alpha * grad), fi + alpha - 90, alpha);
}
}
int main()
{

/*
// gm is Graphics mode which is a computer display 
    // mode that generates image using pixels. 
    // DETECT is a macro defined in "graphics.h" header file 

// initgraph initializes the  graphics system by loading a  graphics driver from disk 
*/
int graphdriver = DETECT, gmode, errorcode;

initgraph(&graphdriver, &gmode, "");

pifagor(15, 400, 400, 60, 0, 60);
pifagor(15, 400, 400, 60, 0, 60);

getch();
closegraph;
return 0;
}
