#include <iostream>
using namespace std;
#include <graphics.h>
#include <fstream>
#include <cmath>

class Point{
	double x, y, z;
	public:
	Point(){
		x=0, y=0, z=0;
	}
	Point(double x, double y, double z){
		this->x = x;
		this->y = y;
		this->z = z;
		
	}
	
	void set_x(double x){
		this->x = x;
	}
	
	void set_y(double y){
		this->y = y;
	}
	
	void set_z(double z){
		this->z = z;
	}
	
	double get_x(){
		return this->x;
	}

	double get_y(){
		return this->y;
	}
	
	double get_z(){
		return this->z;
	}
		
};

class Vertex{
	public:
	Point *wC, vC;
	int x, y;
	int num;
	Vertex(Point *p, int num){
		this->wC = p;
		this->num = num;

	}
	
	Vertex *next;
	void setViewCoord(Point vP){
		vC.set_x((-sin(vP.get_y())*wC->get_x()) + (cos(vP.get_y())*wC->get_y())); 
		vC.set_y((sin(vP.get_z())*cos(vP.get_y())*wC->get_x()) + (cos(vP.get_z())*sin(vP.get_y())*wC->get_y())+(sin(vP.get_z())*wC->get_z()));
		vC.set_z((-sin(vP.get_z())*cos(vP.get_y())*wC->get_x())+(-sin(vP.get_y())*sin(vP.get_z())*wC->get_y())+(-cos(vP.get_z())*wC->get_z())+vP.get_x());  
		x=((vP.get_x() / (2*vC.get_z())) * vC.get_x())+500;
		y=((vP.get_x()/(2*vC.get_z())) * vC.get_y())+500;
	}
};

class Edge{
	public:
		Vertex *sV;
		Vertex *fV;
	
	Edge(){
	}
	
	void drawEdge(Point vP){
		sV->setViewCoord(vP);
		fV->setViewCoord(vP);
		line(sV->x, sV->y, fV->x, fV->y);
	}
	
	Edge *next;
};

class Surface {
	Vertex*	vlist=NULL;
	Edge* elist= NULL;
	Point *p=NULL;
	Vertex* tmp = NULL;
	Edge *etmp= NULL;
	Point viewPoint;
	
	public:
		Surface(){
		}
		void setviewpoint(double rho, double the, double phi){
			viewPoint.set_x(rho);
			viewPoint.set_y(the);
			viewPoint.set_z(phi);
		}
		
		void load(){
		int i, n, m;
		double xx, yy, zz, n1, n2;
		
		ifstream InputFile("data.txt");
		InputFile>>n;
		for(int i=0; i<n; i++){
			InputFile>>xx>>yy>>zz;
			p = new Point(100*xx, 100*yy, 100*zz);
			tmp= new Vertex(p, i);
			if(vlist==NULL){
				vlist = tmp;
			}else{
				tmp->next=vlist;
				vlist=tmp;
			}
		}
		
		
		InputFile>>m;
		for(int i=0; i<m; i++){
			InputFile>>n1 >> n2;
			etmp= new Edge();
			etmp->next = NULL;
			tmp = vlist;
			etmp->sV=NULL;
			while((etmp->sV==NULL || etmp->fV==NULL) && tmp!=NULL){
				if(tmp->num==n1){
					etmp->sV=tmp;
					tmp=tmp->next;
				}else if(tmp->num==n2){
					etmp->fV=tmp;
					tmp=tmp->next;
				}else{
					tmp=tmp->next;
				}
				
			}
			
			if(elist == NULL){
				elist = etmp;
			} else{
				etmp->next = elist;
				elist = etmp;
			}			
		}

	}
	
	void drawSurface(){

		Edge *tmp= elist;
		while(tmp!=NULL){
				tmp->drawEdge(viewPoint);
				tmp=tmp->next;
		}
	}	
};


int main(){
	int gddriver=DETECT, gmode, errorcode;
	initgraph(&gddriver, &gmode,(char*) "");
	initwindow(1366, 768);
	double P1=0.3;
	double P2=0.5;
	
	
	Surface sl;
	sl.load();
	
	
	for(int i=1; i<100; i++){
	
	sl.setviewpoint(5000000, P1, P2); // Point of observation
	sl.drawSurface();
	P1 = P1+0.5;
	P2 = P2+0.2;
	delay(500);
	cleardevice();
	}
	
	getch();
	return 0;
}
