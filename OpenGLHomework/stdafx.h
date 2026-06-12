#pragma once
#include <iostream>
#include <gl/glew.h> // 필요한 헤더파일 include
#include <gl/freeglut.h>
#include <gl/freeglut_ext.h>
#include <vector>
#include <random>
#include <float.h>
#include "filetobuf.h"
#include <glm/glm/glm.hpp>
#include <glm/glm/ext.hpp>
#include <glm/glm/gtc/matrix_transform.hpp>
#include <cmath>

#pragma comment(lib, "freeglut")
#pragma comment(lib, "glew32")
#pragma comment(lib, "glew32s")

std::random_device rd;
std::default_random_engine dre(rd());
std::uniform_real_distribution<float> pos(0, 1);
std::uniform_int_distribution<int> dis(0, 1);
std::uniform_int_distribution<int> Dis(0, 2);
std::uniform_real_distribution<float> Fpos(0.5, 1); //Y값 시작 범위
std::uniform_real_distribution<float> Spos(0.2, 5.0);

using namespace std;

//포물선 변수
int ranRorL = 0; //왼쪽 오른쪽랜덤 받아주는 변수
int P_ranRorL = 0;
int m_RouteNum = 0;//경로 점의 개수
float g = 9.8f; //중력가속도
float angle = 1.0f; //각도
float angle_rad = angle * 3.14159265358979323846 / 180;	//라디안 변환
float speed = 2.0f;
float initX = speed * cos(angle_rad);
float initY = speed * sin(angle_rad);
float t = 0.0f; //시간
int Point_num = 0; //경로 점에 개수가 몇개인지 저장하는 변수
int W = 0; //와이어로 할건지 솔리드로 할건지 변수
int R = 0; //경로 나타나게 하는 변수
int Fruit_Time_Num = 50; //도형 날라오는거 속도 조절 변수
int piece_num = 0; //조각 번호
int Fruit_num = 0; //화면에 출력되는 총 도형의 개수

vector<glm::vec2> amount; //변화량
vector<glm::vec2> P_amount; //조각별 변화량
vector<glm::vec3> standard;
vector<glm::vec3> Save_Piece_vertex;

glm::vec3 sample_center;
glm::vec3 BasketVertex[4];
glm::vec3 Save_slice_vertex[2];
int index_num[2] = { 0 };
int vec = 0; //도형들이 바스켓 위에 올라가있을때 방향전환

const float MIN_DIFF_FLT = 0.00001f;
//stdafx -> basket -> slice -> Route -> fruit -> main