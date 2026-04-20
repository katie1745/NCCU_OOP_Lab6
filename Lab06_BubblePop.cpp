#include "raylib.h"
#include <iostream>

using namespace std;

class Bubble{
public:
	float x;
	float y;
	float radius;
	Color color;
	float speedX;
	float speedY;
	int scoreValue;
	//用來設定每一顆泡泡初始狀態的建構子
	Bubble(float startX,float startY,float r,Color c,int s){
		x=startX;
		y=startY;
		radius=r;
		color=c;
		scoreValue=s;
		//給他一個隨機的初速度，讓它動起來
		speedX=(float)GetRandomValue(-3,3);
		speedY=(float)GetRandomValue(-3,3);
		//如果隨機速度抽到綾，就要指定一個速度給他使他不是零，否則他不會動
		if(speedX==0){speedX=2;}
		if(speedY==0){speedY=2;}

	}//end Bubble(xyrcs)

	void Update(){

		x+=speedX;//座標加上速度
		y+=speedY;

		//碰到左右邊界就反彈（速度變號）
		if(x-radius<=0||x+radius>=800){
			speedX*=-1;
		}
		if(y-radius<=0||y+radius>=450){
			speedY*=-1;
		}
	}//end Update

	void Draw(){
		DrawCircle(x,y,radius,color);
	}//end Draw
	
	//檢查有沒有被戳中的函式
	int CheckClick(Vector2 mousePos){
		//使用Raylib內建數學韓式判斷點是否在園內
		if(CheckCollisionPointCircle(mousePos,{x,y},radius)){
			//被點中後不消失，立刻重置到隨機位置
			x=GetRandomValue(50,750);
			y=GetRandomValue(50,400);
			//回傳這顆球的分數
			return scoreValue;
		}//end if
		return 0;//沒有就回傳零
	}//end CheckClick(Vector2 mousePos
};//end classBubble



int main(){

//初始化視窗
InitWindow(800, 450, "Lab 6 - Bubble Pop Game");
SetTargetFPS(60);

int totalScore=0;

//設定位置大小顏色配分
Bubble bubbles[5]={
	Bubble(100,100,30,RED,10),// 紅球 10 分
	Bubble(300,200,45,GOLD,50),// 金球 50 分
  Bubble(500,150,25,BLUE,20),// 藍球 20 分
  Bubble(700,300,35,GREEN,15),// 綠球 15 分
  Bubble(400,400,20,PURPLE,30)// 紫球 30 分
};//end bubble bubbles
//遊戲主回圈
while(!WindowShouldClose()){
//用回圈教每一顆泡泡更新位置
for(int i=0;i<5;i++){
	bubbles[i].Update();
}//end for
//如果點了滑鼠左鍵，用回圈檢查每一顆泡泡有沒有被點到
if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)){
	Vector2 mPos=GetMousePosition();
	for(int i=0;i<5;i++){
		totalScore+=bubbles[i].CheckClick(mPos);
	}//end for

}//end if
//繪製畫面
BeginDrawing();
ClearBackground(RAYWHITE);
//用回圈畫出每一顆泡泡
for(int i=0;i<5;i++){
	bubbles[i].Draw();
}//end for

//在左上角顯示分數
DrawText(TextFormat("SCORE: %d",totalScore), 10, 10, 20, DARKGRAY);

EndDrawing();

}//end while

CloseWindow();
return 0;
}//end main

