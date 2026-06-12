#include"fruit.h"
using namespace std;
GLvoid Mouse(int button, int state, int x, int y);
GLvoid Reshape(int w, int h);
GLvoid Keyboard(unsigned char key, int x, int y);
GLuint make_shaderProgram();
void make_vertexShaders();
void make_fragmentShaders();
void DrawScene();
void Motion(int x, int y);
void TimerFunction(int value);
void TimerFruit(int value);

//--- 필요한 변수 선언
GLint width, height;
GLuint vertexShader; //--- 버텍스 세이더 객체
GLuint fragmentShader; //--- 프래그먼트 세이더 객체
GLuint shaderProgramID;//--- 세이더 프로그램 이름
int BasketTimer = 0;
bool click = { false };
int firstclick = 0;
//객체 및 경로 생성 변수
int Newfruittime = 0;
int FruitORroute = 0;
//객체 생성
basket Basket;
slice Slice;

//--- 메인 함수
void main(int argc, char** argv) //--- 윈도우 출력하고 콜백함수 설정
{
	width = 1000;
	height = 800;
	//--- 윈도우 생성하기
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGBA);
	glutInitWindowPosition(100, 10);
	glutInitWindowSize(width, height);
	glutCreateWindow("SliceFruit");
	//--- GLEW 초기화하기
	glewExperimental = GL_TRUE;
	glewInit();
	//--- 세이더 읽어와서 세이더 프로그램 만들기
	make_vertexShaders(); //--- 버텍스 세이더 만들기
	make_fragmentShaders(); //--- 프래그먼트 세이더 만들기
	shaderProgramID = make_shaderProgram(); //<-- 버택스 세이더와 프래그먼트세이더 합친것을 저장해줌
	//--- 세이더 프로그램 만들기
	glutDisplayFunc(DrawScene); //--- 출력 콜백 함수
	glutReshapeFunc(Reshape);
	glutKeyboardFunc(Keyboard);
	glutMouseFunc(Mouse); //마우스 클릭 이벤트
	glutMotionFunc(Motion); //마우스를 클릭하고 움직일때 이벤트
	glutTimerFunc(50, TimerFunction, 1);
	glutTimerFunc(50, TimerFruit, 1);
	//객체 생성
	Basket = basket::basket(shaderProgramID);
	glutMainLoop();
}
void DrawScene() //--- glutDisplayFunc()함수로 등록한 그리기 콜백 함수
{
	GLfloat rColor, gColor, bColor;
	rColor = gColor = bColor = 1.0;
	glClearColor(rColor, gColor, bColor, 1.0f);
	glClear(GL_COLOR_BUFFER_BIT);
	glUseProgram(shaderProgramID);
	//그려주기
	if (R == 1) {
		for (int i = 0; i < Route.size(); i++) {
			Route[i].Draw(shaderProgramID);
		}
		for (int i = 0; i < P_Route.size(); i++) {
			P_Route[i].Draw(shaderProgramID);
		}
	}
	for (int i = 0; i < Fruit.size(); i++) {
		Fruit[i].Draw(shaderProgramID);
	}
	for (int i = 0; i < Piece.size(); i++) {
		Piece[i].Draw(shaderProgramID);
	}
	Basket.Draw(shaderProgramID);
	Slice.Draw(shaderProgramID);
	glutSwapBuffers();
}
GLvoid Reshape(int w, int h) //--- 콜백 함수: 다시 그리기 콜백 함수
{
	width = w;
	height = h;
	glViewport(0, 0, width, height);
}
//--- 버텍스 세이더 객체 만들기
void make_vertexShaders()
{
	GLchar* vertexSource;
	vertexSource = filetobuf("vertex.glsl"); //--- 버텍스세이더 읽어오기
	//--- 버텍스 세이더 읽어 저장하고 컴파일 하기
	vertexShader = glCreateShader(GL_VERTEX_SHADER);
	glShaderSource(vertexShader, 1, &vertexSource, NULL);
	glCompileShader(vertexShader);
}
//--- 프레그먼트 세이더 객체 만들기
void make_fragmentShaders()
{
	GLchar* fragmentSource;
	fragmentSource = filetobuf("fragment.glsl"); //--- 프래그먼트세이더 읽어오기
	//--- 프래그먼트 세이더 읽어 저장하고 컴파일하기
	fragmentShader = glCreateShader(GL_FRAGMENT_SHADER);
	glShaderSource(fragmentShader, 1, &fragmentSource, NULL);
	glCompileShader(fragmentShader);
}
//--- 세이더 프로그램 만들고 세이더 객체 링크하기
GLuint make_shaderProgram() {
	GLuint shaderID = glCreateProgram(); //--- 세이더 프로그램 만들기
	glAttachShader(shaderID, vertexShader); //--- 세이더 프로그램에 버텍스 세이더 붙이기
	glAttachShader(shaderID, fragmentShader); //--- 세이더 프로그램에 프래그먼트 세이더 붙이기
	glLinkProgram(shaderID); //--- 세이더 프로그램 링크하기
	glDeleteShader(vertexShader); //--- 세이더 프로그램에 링크하여 세이더 객체 자체는 삭제 가능
	glDeleteShader(fragmentShader);
	glUseProgram(shaderID);
	return shaderID;
}
GLvoid Keyboard(unsigned char key, int x, int y) {
	switch (key) {
	case 'w':
		if (W == 0) {
			W = 1;
		}
		else if (W == 1) {
			W = 0;
		}
		break;
	case 'r':
		if (R == 0) {
			R = 1;
		}
		else if (R == 1) {
			R = 0;
		}
		break;
	case '+':
		if (Fruit_Time_Num > 20) {
			Fruit_Time_Num -= 10;
		}
		break;
	case '-':
		if (Fruit_Time_Num < 100) {
			Fruit_Time_Num += 10;
		}
		break;
	case 'q':
		exit(1);
		break;
	}
	glutPostRedisplay();
}
GLvoid Mouse(int button, int state, int x, int y) {
	if (button == GLUT_LEFT_BUTTON) {
		if (state == GLUT_DOWN) { //클릭할경우
			click = true;
			if (firstclick == 0) {
				float X = (float)x / width * 2.0f - 1.0f;
				float Y = (float)-y / height * 2.0f + 1.0f;
				Slice.Madeline(X, Y, shaderProgramID);
				firstclick = 1;
			}
			cout << "눌림" << endl;
		}
		else if (state == GLUT_UP) {//클릭땔경우
			click = false;
			firstclick = 0;
			//마우스를 땔경우 
			Save_slice_vertex[0].x = Slice.vertex[0].x;
			Save_slice_vertex[0].y = Slice.vertex[0].y;
			Save_slice_vertex[0].z = Slice.vertex[0].z;

			Save_slice_vertex[1].x = Slice.vertex[1].x;
			Save_slice_vertex[1].y = Slice.vertex[1].y;
			Save_slice_vertex[1].z = Slice.vertex[1].z;

			Fruit_num = Piece.size();
			//조각과 슬라이스 판정
			for (int i = 0; i < Fruit_num; i++) {
				Piece[i].PieceSlice(shaderProgramID);
				if (Piece[i].Make == true) {
					P_ranRorL = 1;
					P_Route.emplace_back(shaderProgramID); //왼쪽으로 가는 첫번째 루트
					Piece.emplace_back(shaderProgramID);
					piece_num = 1;
					P_ranRorL = 2;
					P_Route.emplace_back(shaderProgramID); //오른쪽으로 가는 두번째 루트
					Piece.emplace_back(shaderProgramID);
					piece_num = 0;
				}
				standard.clear();
			}
			for (int i = 0; i < Piece.size(); i++) {
				if (Piece[i].remove == true) { //y값이 -1.0보다 작아지면
					Piece.erase(Piece.begin() + i);//도형도 지워준다.
					P_Route.erase(P_Route.begin() + i);//루트도 지워준다.
				}
			}
			standard.clear();
			//도형과 슬라이스 판정내기
			for (int i = 0; i < Fruit.size(); i++) {
				Fruit[i].FruitSlice(shaderProgramID);
			}
			for (int i = 0; i < Fruit.size(); i++) {
				if (Fruit[i].remove == true) { //y값이 -1.0보다 작아지면
					Fruit.erase(Fruit.begin() + i);//도형도 지워준다.
					Route.erase(Route.begin() + i);//루트도 지워준다.
				}
			}
			standard.clear();
			Slice.LineReset(shaderProgramID);
			index_num[0] = 0;
			index_num[1] = 0;
		}
	}
	glutPostRedisplay();
}
void Motion(int x, int y) {
	float X = (float)x / width * 2.0f - 1.0f;
	float Y = (float)-y / height * 2.0f + 1.0f;
	if (click == true) {
		Slice.Drawline(X, Y, shaderProgramID);
	}
	glutPostRedisplay();
}
void TimerFunction(int value) {
	//바스켓 움직이기
	if (BasketTimer < 60) {
		Basket.BasketMoveLeft(shaderProgramID);
		vec = 1;
		for (int i = 0; i < Piece.size(); i++) {
			if (Piece[i].Put == true) {
				Piece[i].DownPiece(shaderProgramID);
			}
		}
	}
	else if (BasketTimer < 180 && BasketTimer >= 60) {
		vec = 2;
		Basket.BasketMoveRight(shaderProgramID);
		for (int i = 0; i < Piece.size(); i++) {
			if (Piece[i].Put == true) {
				Piece[i].DownPiece(shaderProgramID);
			}
		}
	}
	else if (BasketTimer < 300 && BasketTimer >= 180) {
		vec = 3;
		Basket.BasketMoveLeft(shaderProgramID);
		for (int i = 0; i < Piece.size(); i++) {
			if (Piece[i].Put == true) {
				Piece[i].DownPiece(shaderProgramID);
			}
		}
	}
	BasketTimer++;
	if (BasketTimer == 300) {
		BasketTimer = 60;
	}
	//도형 및 경로 나타내기
	if (Newfruittime == 20) {
		Route.emplace_back(shaderProgramID);//경로
		Fruit.emplace_back(shaderProgramID);//도형
		Newfruittime = 0;
	}
	Newfruittime++;
	glutTimerFunc(50, TimerFunction, 1);
	glutPostRedisplay();
}
void TimerFruit(int value) {
	//도형 움직이기
	for (int i = 0; i < Fruit.size(); i++) {
		Fruit[i].FruitMove(shaderProgramID);
		if (Fruit[i].remove == true) { //y값이 -1.0보다 작아지면
			Fruit.erase(Fruit.begin() + i);//도형도 지워준다.
			Route.erase(Route.begin() + i);//루트도 지워준다.
		}
	}
	for (int i = 0; i < Piece.size(); i++) {
		Piece[i].DownPiece(shaderProgramID);
		if (Piece[i].remove == true) { //조각의 remove변수가 true가 되면
			Piece.erase(Piece.begin() + i);
			P_Route.erase(P_Route.begin() + i);//루트도 지워준다.
		}
	}
	glutTimerFunc(Fruit_Time_Num, TimerFruit, 1);
	glutPostRedisplay();
}