#pragma once
#include"piece.h"
class fruit {
private:
	vector<glm::vec3> m_vertex;
	vector<glm::vec3> m_route;
	vector<glm::vec2> m_amount; //변화량
	glm::vec3 m_center[1];
	glm::vec3 color[1];
	glm::vec3 Intersection_point[2]; //교차점 저장 변수
	GLuint m_vao;
	GLuint m_vbo;
	GLuint m_VBOvertex;
	GLuint m_VBOcolor;
	int m_RandNum = 0;
	int F_num = 0;
	int P_num = 0; //점의 개수 저장하는 맴버 변수
	int Node_num = 0; //교점의 개수
	int m_N = 0;
	int Node = 0;
public:
	bool remove = { false };
	//월드 좌표 변환
	glm::mat4 Sx = glm::mat4(1.0f); //축소/확대 행렬
	glm::mat4 Rz = glm::mat4(1.0f); //회전 행렬
	glm::mat4 Tx = glm::mat4(1.0f); //이동 행렬
	glm::mat4 revolve = glm::mat4(1.0f); //공전 행렬
	glm::mat4 TR = glm::mat4(1.0f); //맵 및 축들 복합 행렬
	fruit() {

	}
	fruit(GLuint& shaderProgramID) {
		P_num = Point_num; //점의 개수 저장
		m_RandNum = Dis(dre);
		switch (ranRorL) {
		case 0://왼쪽
			//왼쪽에서 나올경우
			switch (m_RandNum) {
			case 0: //삼각형
				for (int i = 0; i < 3; i++) {
					m_vertex.emplace_back();
				}
				//초기 삼각형 위치
				m_vertex[0].x = -1.0f;
				m_vertex[0].y = 1.0f;
				m_vertex[0].z = 0.0f;

				m_vertex[1].x = -1.15f;
				m_vertex[1].y = 0.75f;
				m_vertex[1].z = 0.0f;

				m_vertex[2].x = -0.85f;
				m_vertex[2].y = 0.75f;
				m_vertex[2].z = 0.0f;
				//중앙점
				m_center[0].x = -1.0f;
				m_center[0].y = 0.8f;
				m_center[0].z = 0.0f;

				break;
			case 1: //사각형
				for (int i = 0; i < 4; i++) {
					m_vertex.emplace_back();
				}
				//초기 사각형 위치
				m_vertex[0].x = -1.1f;
				m_vertex[0].y = 0.95f;
				m_vertex[0].z = 0.0f;

				m_vertex[1].x = -1.2f;
				m_vertex[1].y = 0.65f;
				m_vertex[1].z = 0.0f;

				m_vertex[2].x = -0.9f;
				m_vertex[2].y = 0.65f;
				m_vertex[2].z = 0.0f;

				m_vertex[3].x = -0.8f;
				m_vertex[3].y = 0.95f;
				m_vertex[3].z = 0.0f;
				//중앙점
				m_center[0].x = -1.0f;
				m_center[0].y = 0.8f;
				m_center[0].z = 0.0f;
				break;
			case 2: //오각형
				for (int i = 0; i < 5; i++) {
					m_vertex.emplace_back();
				}
				//초기 사각형 위치
				m_vertex[0].x = -1.0f;
				m_vertex[0].y = 1.0f;
				m_vertex[0].z = 0.0f;

				m_vertex[1].x = -1.15f;
				m_vertex[1].y = 0.85f;
				m_vertex[1].z = 0.0f;

				m_vertex[2].x = -1.09f;
				m_vertex[2].y = 0.7f;
				m_vertex[2].z = 0.0f;

				m_vertex[3].x = -0.91f;
				m_vertex[3].y = 0.7f;
				m_vertex[3].z = 0.0f;

				m_vertex[4].x = -0.85f;
				m_vertex[4].y = 0.85f;
				m_vertex[4].z = 0.0f;
				//중앙점
				m_center[0].x = -1.0f;
				m_center[0].y = 0.8f;
				m_center[0].z = 0.0f;
				break;
			}
			break;
		case 1: //오른쪽
			//왼쪽에서 나올경우
			switch (m_RandNum) {
			case 0: //삼각형
				for (int i = 0; i < 3; i++) {
					m_vertex.emplace_back();
				}
				//초기 삼각형 위치
				m_vertex[0].x = 1.0f;
				m_vertex[0].y = 1.0f;
				m_vertex[0].z = 0.0f;

				m_vertex[1].x = 0.85f;
				m_vertex[1].y = 0.75f;
				m_vertex[1].z = 0.0f;

				m_vertex[2].x = 1.15f;
				m_vertex[2].y = 0.75f;
				m_vertex[2].z = 0.0f;
				//중앙점
				m_center[0].x = 1.0f;
				m_center[0].y = 0.8f;
				m_center[0].z = 0.0f;
				break;
			case 1: //사각형
				for (int i = 0; i < 4; i++) {
					m_vertex.emplace_back();
				}
				//초기 사각형 위치
				m_vertex[0].x = 0.8f;
				m_vertex[0].y = 0.95f;
				m_vertex[0].z = 0.0f;

				m_vertex[1].x = 0.9f;
				m_vertex[1].y = 0.65f;
				m_vertex[1].z = 0.0f;

				m_vertex[2].x = 1.2f;
				m_vertex[2].y = 0.65f;
				m_vertex[2].z = 0.0f;

				m_vertex[3].x = 1.1f;
				m_vertex[3].y = 0.95f;
				m_vertex[3].z = 0.0f;
				//중앙점
				m_center[0].x = 1.0f;
				m_center[0].y = 0.8f;
				m_center[0].z = 0.0f;
				break;
			case 2: //오각형
				for (int i = 0; i < 5; i++) {
					m_vertex.emplace_back();
				}
				//초기 사각형 위치
				m_vertex[0].x = 1.0f;
				m_vertex[0].y = 1.0f;
				m_vertex[0].z = 0.0f;

				m_vertex[1].x = 0.85f;
				m_vertex[1].y = 0.85f;
				m_vertex[1].z = 0.0f;

				m_vertex[2].x = 0.91f;
				m_vertex[2].y = 0.7f;
				m_vertex[2].z = 0.0f;

				m_vertex[3].x = 1.09f;
				m_vertex[3].y = 0.7f;
				m_vertex[3].z = 0.0f;

				m_vertex[4].x = 1.15f;
				m_vertex[4].y = 0.85f;
				m_vertex[4].z = 0.0f;
				//중앙점
				m_center[0].x = 1.0f;
				m_center[0].y = 0.8f;
				m_center[0].z = 0.0f;
				break;
			}
			break;
		}
		//각 객체만에 경로 변화량을 각각의 객체 맴버 변수의 저장
		for (int i = 0; i < P_num; i++) {
			m_amount.emplace_back();
			m_amount[i].x = amount[i].x;
			m_amount[i].y = amount[i].y;
		}
		amount.clear();
		color[0].r = pos(dre);
		color[0].g = pos(dre);
		color[0].b = pos(dre);
		setVAO(shaderProgramID);
	}
	void setVAO(GLuint& shaderProgramID) {
		glGenVertexArrays(1, &m_vao); //vao 객체 생성, params(갯수, GLuint*)//n개를 받아도 생성되게하려고
		glBindVertexArray(m_vao); //바인딩할거라고 알려주기
		//vbo객체 생성
		glGenBuffers(1, &m_VBOvertex);
		//이런 vbo를 쓸거에요(좌표용)
		glBindBuffer(GL_ARRAY_BUFFER, m_VBOvertex);
		//이런 점 데이터를 올릴거에요
		glBufferData(GL_ARRAY_BUFFER, sizeof(glm::vec3) * m_vertex.size(), &m_vertex[0], GL_STATIC_DRAW);
		int positionAttrib = glGetAttribLocation(shaderProgramID, "vPos");
		glEnableVertexAttribArray(positionAttrib);
		glVertexAttribPointer(positionAttrib, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), 0);
	}
	void Draw(GLuint& shaderProgramID) {
		int vColorLocation = glGetUniformLocation(shaderProgramID, "Vcolor");
		unsigned int modelLocation;
		modelLocation = glGetUniformLocation(shaderProgramID, "modelTransform");
		glBindVertexArray(m_vao);
		glUniform3f(vColorLocation, color[0].r, color[0].g, color[0].b);
		TR = revolve * Tx * Rz * Sx; //스자이공부
		glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(TR));
		//도형그리기
		switch (m_RandNum) {
		case 0: //삼각형
			if (W == 0) {
				glDrawArrays(GL_TRIANGLE_FAN, 0, 3);
			}
			else if(W == 1) {
				glDrawArrays(GL_LINE_LOOP, 0, 3);
			}
			break;
		case 1: //사각형
			if (W == 0) {
				glDrawArrays(GL_TRIANGLE_FAN, 0, 4);
			}
			else if (W == 1) {
				glDrawArrays(GL_LINE_LOOP, 0, 4);
			}
			break;
		case 2: //오각형
			if (W == 0) {
				glDrawArrays(GL_TRIANGLE_FAN, 0, 5);
			}
			else if (W == 1) {
				glDrawArrays(GL_LINE_LOOP, 0, 5);
			}
			break;
		}
	}
	void FruitMove(GLuint& shaderProgramID) {
		if (P_num > F_num) {
			switch (m_RandNum) {
			case 0:
				m_vertex[0].x += m_amount[F_num].x;
				m_vertex[0].y += m_amount[F_num].y;

				m_vertex[1].x += m_amount[F_num].x;
				m_vertex[1].y += m_amount[F_num].y;

				m_vertex[2].x += m_amount[F_num].x;
				m_vertex[2].y += m_amount[F_num].y;
				//중앙점
				m_center[0].x += m_amount[F_num].x;
				m_center[0].y += m_amount[F_num].y;
				break;
			case 1:
				m_vertex[0].x += m_amount[F_num].x;
				m_vertex[0].y += m_amount[F_num].y;

				m_vertex[1].x += m_amount[F_num].x;
				m_vertex[1].y += m_amount[F_num].y;

				m_vertex[2].x += m_amount[F_num].x;
				m_vertex[2].y += m_amount[F_num].y;

				m_vertex[3].x += m_amount[F_num].x;
				m_vertex[3].y += m_amount[F_num].y;
				//중앙점
				m_center[0].x += m_amount[F_num].x;
				m_center[0].y += m_amount[F_num].y;
				break;
			case 2:
				m_vertex[0].x += m_amount[F_num].x;
				m_vertex[0].y += m_amount[F_num].y;

				m_vertex[1].x += m_amount[F_num].x;
				m_vertex[1].y += m_amount[F_num].y;

				m_vertex[2].x += m_amount[F_num].x;
				m_vertex[2].y += m_amount[F_num].y;

				m_vertex[3].x += m_amount[F_num].x;
				m_vertex[3].y += m_amount[F_num].y;

				m_vertex[4].x += m_amount[F_num].x;
				m_vertex[4].y += m_amount[F_num].y;
				//중앙점
				m_center[0].x += m_amount[F_num].x;
				m_center[0].y += m_amount[F_num].y;
				break;
			}
		}
		else if(P_num <= F_num){ //바닥에 닿으면 없애기
			remove = true;
		}
		if (BasketVertex[0].x < m_center[0].x+0.15f && BasketVertex[3].x > m_center[0].x - 0.15f && BasketVertex[0].y > m_center[0].y - 0.1f) { //바스켓이랑 도형이 닿을경우
			remove = true;
		}
		F_num++;
		setVAO(shaderProgramID);
	}
	void FruitSlice(GLuint& shaderProgramID) { //도형과 슬라이스 선분의 교점 개수를 찾고 교점의 좌표 구하기
		for (int i = 0; i < m_vertex.size(); i++) { //도형의 변 개수만큼 돌리기
			standard.emplace_back(m_vertex[i]);
			m_N++;
			if (i == (m_vertex.size() - 1)) { //마지막 점과 이을 경우
				//교점 찾기
				equation(Save_slice_vertex[0].x, Save_slice_vertex[0].y, Save_slice_vertex[1].x, Save_slice_vertex[1].y, m_vertex[i].x, m_vertex[i].y, m_vertex[0].x, m_vertex[0].y);
			}
			else { //마지막 선분이 아닌 다른 선분들과 닿을경우
				equation(Save_slice_vertex[0].x, Save_slice_vertex[0].y, Save_slice_vertex[1].x, Save_slice_vertex[1].y, m_vertex[i].x, m_vertex[i].y, m_vertex[i + 1].x, m_vertex[i + 1].y);
			}
		}
		if (Node_num == 2) {
			cout << "교점 2개 생성" << endl;
			cout << m_N << endl;
		}
		if (Node_num == 2) {
			//조각생성
			sample_center.x = m_center[0].x;
			sample_center.y = m_center[0].y;
			sample_center.z = m_center[0].z;
			P_ranRorL = 1;
			P_Route.emplace_back(shaderProgramID); //왼쪽으로 가는 첫번째 루트
			Piece.emplace_back(shaderProgramID);
			piece_num = 1;
			P_ranRorL = 2;
			P_Route.emplace_back(shaderProgramID); //오른쪽으로 가는 두번째 루트
			Piece.emplace_back(shaderProgramID);
			piece_num = 0;
			remove = true;
		}
		m_N = 0;
		standard.clear();
	}
	void equation(float x1, float y1, float x2, float y2, float x3, float y3, float x4, float y4) { //방정식 구하기
		float temp = 0.0f;

		float minx = 0.0f;
		float miny = 0.0f;
		float maxX = 0.0f;
		float maxY = 0.0f;

		float minx1 = 0.0f;
		float miny1 = 0.0f;
		float maxX1 = 0.0f;
		float maxY1 = 0.0f;
		if (x2 < x1) {
			minx = x2;
			maxX = x1;
		}
		else {
			minx = x1;
			maxX = x2;
		}
		if (y2 < y1) {
			miny = y2;
			maxY = y1;
		}
		else {
			miny = y1;
			maxY = y2;
		}
		if (x4 < x3) {
			minx1 = x4;
			maxX1 = x3;
		}
		else {
			minx1 = x3;
			maxX1 = x4;
		}
		if (y4 < y3) {
			miny1 = y4;
			maxY1 = y3;
		}
		else {
			miny1 = y3;
			maxY1 = y4;
		}
		float S_incline = (y2 - y1) / (x2 - x1);
		float M_incline = (y4 - y3) / (x4 - x3);
		//상수
		float S_Constant = 0.0f;
		float M_Constant = 0.0f;
		//디폴트값
		float S_default = 0.0f;
		float M_default = 0.0f;
		//최종 교점의 값
		float S_resultX = 0.0f;
		float S_resultY = 0.0f;
		if (x1 == x2) {
			S_default = x1;
		}
		else {
			S_Constant = y1 - S_incline * x1;
		}
		if (x3 == x4) {
			M_default = x3;
		}
		else {
			M_Constant = y3 - M_incline * x3;
		}
		if (x1 == x2 && x3 == x4) {
			return;
		}
		//y축에 평행한 경우 도형 혹은 슬라이스 변이
		if (x1 == x2) {
			S_resultX = S_default;
			S_resultY = S_incline * S_resultX + S_Constant;
		}
		else if (x3 == x4) {
			S_resultX = M_default;
			S_resultY = M_incline * S_resultX + M_Constant;
		}
		else { //기울기가 있는 경우
			S_resultX = (M_Constant - S_Constant) / (S_incline - M_incline);
			S_resultY = M_incline * S_resultX + M_Constant;
		}

		if ((minx <= S_resultX && S_resultX <= maxX)) { //슬라이스 영역내 판정
			if ((miny < S_resultY && S_resultY < maxY)) {
				if (minx1 < S_resultX && S_resultX < maxX1) { //도형의 선분 영역 판정
					if (miny1 < S_resultY && S_resultY < maxY1) {
						standard.emplace_back(S_resultX, S_resultY, 0);
						index_num[Node_num] = m_N;//그 교점의 인덱스 번호 삽입
						Node_num++;//교점 개수
						m_N++;
						cout << S_resultX << endl;
						cout << S_resultY << endl;
					}
					else if (abs(S_resultY - miny1) < MIN_DIFF_FLT || abs(S_resultY - maxY1) < MIN_DIFF_FLT) {
						standard.emplace_back(S_resultX, S_resultY, 0);
						index_num[Node_num] = m_N;//그 교점의 인덱스 번호 삽입
						Node_num++;//교점 개수
						m_N++;
						cout << S_resultX << endl;
						cout << S_resultY << endl;
					}
				}
				else if (abs(S_resultX - minx1) < MIN_DIFF_FLT || abs(S_resultX - maxX1) < MIN_DIFF_FLT) {
					if (miny1 < S_resultY && S_resultY < maxY1) {
						standard.emplace_back(S_resultX, S_resultY, 0);
						index_num[Node_num] = m_N;//그 교점의 인덱스 번호 삽입
						Node_num++;//교점 개수
						m_N++;
						cout << S_resultX << endl;
						cout << S_resultY << endl;
					}
					else if (abs(S_resultY - miny1) < MIN_DIFF_FLT || abs(S_resultY - maxY1) < MIN_DIFF_FLT) {
						standard.emplace_back(S_resultX, S_resultY, 0);
						index_num[Node_num] = m_N;//그 교점의 인덱스 번호 삽입
						Node_num++;//교점 개수
						m_N++;
						cout << S_resultX << endl;
						cout << S_resultY << endl;
					}
				}
			}
		}
	}
};
vector<fruit> Fruit;