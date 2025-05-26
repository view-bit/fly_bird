#include <graphics.h>
#include <math.h>
#include<stdlib.h>
#include<conio.h>
#include<stdio.h>
#include<time.h>
PIMAGE bk_img=newimage();
PIMAGE start_img=newimage(),starty_img=newimage();
PIMAGE over_img=newimage(),overy_img=newimage();
PIMAGE bird_img[4];
int cnt=0;
PIMAGE rup_img=newimage(),rupy_img=newimage(),rdown_img=newimage(),rdowny_img=newimage();
void OverGame();
int count;
int ball_x,ball_y,ball_r;//球坐标
int v_speed,v_g;//球速
int  b_k;//空格上升
int rect1_x,rect1_y,rect2_x,rect2_y;//柱坐标
int rect1_v,rect2_v;//柱速度
int width=540,height=608;
void Init(){
	bird_img[0]=newimage();
	bird_img[1]=newimage();
	bird_img[2]=newimage();
	bird_img[3]=newimage();
	initgraph( width, height,INIT_RENDERMANUAL );
	setfillcolor(WHITE);
	getimage(start_img,"./picture/start.bmp");
	getimage(starty_img,"./picture/starty.bmp");
	getimage(bk_img,"./picture/bk.bmp");
	getimage(over_img,"./picture/end.bmp");
	getimage(overy_img,"./picture/endy.bmp");
	getimage(bird_img[0],"./picture/bird1.bmp");
	getimage(bird_img[1],"./picture/bird2.bmp");
	getimage(bird_img[2],"./picture/bird1.bmp");
	getimage(bird_img[3],"./picture/bird0.bmp");
	getimage(rup_img,"./picture/up.bmp");
	getimage(rupy_img,"./picture/upy.bmp");
	getimage(rdown_img,"./picture/down.bmp");
	getimage(rdowny_img,"./picture/downy.bmp");
	while(1){
	cleardevice();
	putimage(0,0,bk_img);
	putimage(90,140,starty_img,SRCAND);
	putimage(90,140,start_img,SRCPAINT);
	char t[40]="点击空格开始游戏";
	settextcolor(RED);
	setfont(20,10,"宋体");
	setbkmode(TRANSPARENT);
	outtextxy(170,320,t);
	 int op=getch(); 
	if(op==' '){
		setfont(20,10,"宋体");
		for(int i=3;i>0;i--){
			char n[1];
			setbkmode(TRANSPARENT);
			cleardevice();
			putimage(0,0,bk_img);
			putimage(90,140,starty_img,SRCAND);
			putimage(90,140,start_img,SRCPAINT);
			sprintf(n,"         %d !!!!             ",i);
			outtextxy(170,320,n);
			Sleep(1000);
		}
			cleardevice();
			char m[20]="游戏开始!!!!!!!";
			outtextxy(240,320,m);
			break;
		//TODO
	}
	}
    count=0;
	ball_x=100;
	ball_y=0;
	ball_r=30;
	v_speed=0;
	v_g=1;
	b_k=-5;
	rect1_x=abs(rand()%200)+width;
	rect1_y=abs(rand()%100)+height-300;
	rect1_v=abs(rand()%4)-5;//下柱子
	rect2_x=abs(rand()%200)+width;
	rect2_y=-abs(rand()%240+150)+100;       
	rect2_v=abs(rand()%4)-5;//上柱子
	srand(time(NULL));
}
int judge(){
	if(ball_x+ball_r>rect1_x&&ball_x-ball_r<rect1_x+65&&ball_y+ball_r>rect1_y&&ball_y-ball_r<rect1_y+height-300){
		return 1;
	}
	if(ball_x+ball_r>rect2_x&&ball_x+ball_r<rect2_x+65&&ball_y+ball_r>rect2_y&&ball_y-ball_r<rect2_y+400){
		return 1;
		//TODO
	}
	return 0;
}
void Draw(){
	cnt++;
	putimage(0,0,bk_img);
	char t[40];
	sprintf(t,"当前积分:%d",count);
	settextcolor(RED);
	setfont(20,10,"宋体");
	setbkmode(TRANSPARENT);
	outtextxy(4,0,t);
	fillcircle(ball_x,ball_y,ball_r,bird_img[0]);
	setfillcolor(TRANSPARENT);
	ball_y=ball_y+v_speed;
	v_speed+=v_g;
	if(keystate(key_space)){
		ball_y+=b_k;
		if(ball_y<=0){
			ball_y=0;
		}
		v_speed=0;
		v_g=1;
	}
	if(ball_y>640){
		if(ball_y>640){
			ball_y=640;
		}
		v_speed=-v_speed*0.9;
	}//下限
	if(ball_y<0){
		if(ball_y<=0){
			ball_y=0;
		}
		v_speed=-v_speed*0.9;
	}//上限
	rect1_x+=rect1_v;//画鸟
	switch (cnt/15) {
	case 0:
		putimage_transparent(NULL,bird_img[0],ball_x-27,ball_y-27,BLACK);
		//TODO
		break;
	case 1:
		putimage_transparent(NULL,bird_img[1],ball_x-27,ball_y-27,BLACK);
		break;
	case 2:
		putimage_transparent(NULL,bird_img[2],ball_x-27,ball_y-27,BLACK);
		break;
	case 3:
		putimage_transparent(NULL,bird_img[3],ball_x-27,ball_y-27,BLACK);
		break;
	}
	fillrect(rect1_x,rect1_y,rect1_x+65,rect1_y+height/2);
	if(rect1_x<=0){
		rect1_x=abs(rand()%200)+width;
		rect1_y=abs(rand()%100)+height-260;
		rect1_v=abs(rand()%4)-5;
		count++;
	}//下柱
	putimage(rect1_x,rect1_y,rupy_img);
	putimage(rect1_x,rect1_y,rup_img);
	rect2_x+=rect2_v;
	fillrect(rect2_x,rect2_y,rect2_x+65,rect2_y+400);
	if(rect2_x<=0){
		rect2_x=abs(rand()%200)+width;
		rect2_y=-abs(rand()%240+150);
		rect2_v=abs(rand()%4)-5;
		
		count++;//  
	}//上柱
	putimage(rect2_x,rect2_y,rdowny_img);
	putimage(rect2_x,rect2_y,rdown_img); 
	cnt=cnt%60;
	if(judge()){
		OverGame();  
		//TODO
	}
}
	void OverGame() {
		// 游戏结束逻辑
		char t[40];
		putimage(150,210,overy_img,SRCAND);
		putimage(150,210,over_img,SRCPAINT);
		sprintf(t,"游戏结束，按任意键退出，您的分数:%d",count);
		settextcolor(RED);		
		setfont(20, 10, "宋体");
		setbkmode(TRANSPARENT);
		outtextxy(100, 320, t);
		getch(); // 等待按键
		closegraph(); // 关闭图形界面
		exit(0); // 退出程序
	}
int main()
{ 
	Init();
	while (is_run()) {
		cleardevice();
		Draw();
		delay_fps(60);
		if (kbhit()) { // 检测是否有按键
			if (getch() == ' ') { // 如果按下空格键
				ball_y += b_k;
				if (ball_y <= 0) {
					ball_y = 0;
				}
				v_speed = 0;
				v_g = 1;
			}
		}
	}
    return 0;
}
