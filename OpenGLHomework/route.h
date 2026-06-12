#pragma once
#include "slice.h"
class route {
private:
	vector<glm::vec3> m_vertex;
	glm::vec3 color[1];
	GLuint m_vao;
	GLuint m_vbo;
	GLuint m_VBOvertex;
	GLuint m_VBOcolor;
public:
	//월드 좌표 변환
	glm::mat4 Sx = glm::mat4(1.0f); //축소/확대 행렬
	glm::mat4 Rz = glm::mat4(1.0f); //회전 행렬
	glm::mat4 Tx = glm::mat4(1.0f); //이동 행렬
	glm::mat4 revolve = glm::mat4(1.0f); //공전 행렬
	glm::mat4 TR = glm::mat4(1.0f); //맵 및 축들 복합 행렬
	vector<glm::vec2> m_amount; //변화량
	route() {

	}
	route(GLuint& shaderProgramID) {
		ranRorL = dis(dre); //dis(dre)
		m_RouteNum = 0; //생성될때 이전 점개수 초기화
		t = 0.0f;
		switch (ranRorL) {
		case 0://왼쪽
			speed = Spos(dre);
			initX = speed * cos(angle_rad);
			initY = speed * sin(angle_rad);
			//객체마다 전용 경로도 생성 //Fpos(dre) 높이 0.5f ~ 1.0f 사이로 랜덤으로 받음
			while (1) {
				m_vertex.emplace_back();
				m_vertex[m_RouteNum].x = -1.0f + initX * t; //수평방향 x좌표
				m_vertex[m_RouteNum].y = 0.8f + (initY * t) - (0.5 * g * t * t); //수직방향 y좌표
				m_vertex[m_RouteNum].z = 0.0f;
				t += 0.01f; //시간
				if (m_vertex[m_RouteNum].y <= -1.0f) {
					break;
				}
				if (m_RouteNum > 0) { //점이 한개이상 저장되었을경우부터 변화량 저장
					m_amount.emplace_back(); //변화량 저장 백터
					m_amount[m_RouteNum - 1].x = m_vertex[m_RouteNum].x - m_vertex[m_RouteNum - 1].x; //x변화량
					m_amount[m_RouteNum - 1].y = m_vertex[m_RouteNum].y - m_vertex[m_RouteNum - 1].y; //y변화량
				}
				m_RouteNum++;//점 개수 증가
			}
			break;
		case 1://오른쪽
			speed = -Spos(dre);
			initX = speed * cos(angle_rad);
			initY = speed * sin(angle_rad);
			while (1) {
				m_vertex.emplace_back();
				m_vertex[m_RouteNum].x = 1.0f + initX * t;
				m_vertex[m_RouteNum].y = 0.8f + (initY * t) - (0.5 * g * t * t);
				m_vertex[m_RouteNum].z = 0.0f;
				t += 0.01f;
				if (m_vertex[m_RouteNum].y <= -1.0f) {
					break;
				}
				if (m_RouteNum > 0) { //점이 한개이상 저장되었을경우부터 변화량 저장
					m_amount.emplace_back(); //변화량 저장 백터
					m_amount[m_RouteNum - 1].x = m_vertex[m_RouteNum].x - m_vertex[m_RouteNum - 1].x; //x변화량
					m_amount[m_RouteNum - 1].y = m_vertex[m_RouteNum].y - m_vertex[m_RouteNum - 1].y; //y변화량
				}
				m_RouteNum++;
			}
			break;
		}
		Point_num = m_RouteNum - 1; //점개수 저장
		//임시 저장 전역변수에 변화량 저장
		for (int i = 0; i < Point_num; i++) {
			amount.emplace_back();
			amount[i].x = m_amount[i].x;
			amount[i].y = m_amount[i].y;
		}
		color[0].r = pos(dre);
		color[0].g = pos(dre);
		color[0].b = pos(dre);
		setRouteVAO(shaderProgramID);
	}
	void setRouteVAO(GLuint& shaderProgramID) {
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
		//경로 그리기
		glPointSize(5.0f);
		glDrawArrays(GL_POINTS, 0, m_RouteNum - 1);
	}
};
vector<route> Route;
class Piece_route {
private:
	vector<glm::vec3> m_vertex;
	glm::vec3 color[1];
	GLuint m_vao;
	GLuint m_vbo;
	GLuint m_VBOvertex;
	GLuint m_VBOcolor;
public:
	//월드 좌표 변환
	glm::mat4 Sx = glm::mat4(1.0f); //축소/확대 행렬
	glm::mat4 Rz = glm::mat4(1.0f); //회전 행렬
	glm::mat4 Tx = glm::mat4(1.0f); //이동 행렬
	glm::mat4 revolve = glm::mat4(1.0f); //공전 행렬
	glm::mat4 TR = glm::mat4(1.0f); //맵 및 축들 복합 행렬
	vector<glm::vec2> m_amount; //변화량
	Piece_route() {

	}
	Piece_route(GLuint& shaderProgramID) {
		m_RouteNum = 0; //생성될때 이전 점개수 초기화
		t = 0.0f;
		switch (P_ranRorL) {
		case 1://왼쪽
			speed = -0.2;
			initX = speed * cos(angle_rad);
			initY = speed * sin(angle_rad);
			//객체마다 전용 경로도 생성 //Fpos(dre) 높이 0.5f ~ 1.0f 사이로 랜덤으로 받음
			while (1) {
				m_vertex.emplace_back();
				m_vertex[m_RouteNum].x = sample_center.x + initX * t; //수평방향 x좌표
				m_vertex[m_RouteNum].y = sample_center.y + (initY * t) - (0.5 * g * t * t); //수직방향 y좌표
				m_vertex[m_RouteNum].z = 0.0f;
				t += 0.01f; //시간
				if (m_vertex[m_RouteNum].y <= -1.0f) {
					break;
				}
				if (m_RouteNum > 0) { //점이 한개이상 저장되었을경우부터 변화량 저장
					m_amount.emplace_back(); //변화량 저장 백터
					m_amount[m_RouteNum - 1].x = m_vertex[m_RouteNum].x - m_vertex[m_RouteNum - 1].x; //x변화량
					m_amount[m_RouteNum - 1].y = m_vertex[m_RouteNum].y - m_vertex[m_RouteNum - 1].y; //y변화량
				}
				m_RouteNum++;//점 개수 증가
			}
			break;
		case 2://오른쪽
			speed = 0.2;
			initX = speed * cos(angle_rad);
			initY = speed * sin(angle_rad);
			while (1) {
				m_vertex.emplace_back();
				m_vertex[m_RouteNum].x = sample_center.x + initX * t;
				m_vertex[m_RouteNum].y = sample_center.y + (initY * t) - (0.5 * g * t * t);
				m_vertex[m_RouteNum].z = 0.0f;
				t += 0.01f;
				if (m_vertex[m_RouteNum].y <= -1.0f) {
					break;
				}
				if (m_RouteNum > 0) { //점이 한개이상 저장되었을경우부터 변화량 저장
					m_amount.emplace_back(); //변화량 저장 백터
					m_amount[m_RouteNum - 1].x = m_vertex[m_RouteNum].x - m_vertex[m_RouteNum - 1].x; //x변화량
					m_amount[m_RouteNum - 1].y = m_vertex[m_RouteNum].y - m_vertex[m_RouteNum - 1].y; //y변화량
				}
				m_RouteNum++;
			}
			break;
		}
		Point_num = m_RouteNum - 1; //점개수 저장
		//임시 저장 전역변수에 변화량 저장
		for (int i = 0; i < Point_num; i++) {
			P_amount.emplace_back();
			P_amount[i].x = m_amount[i].x;
			P_amount[i].y = m_amount[i].y;
		}
		color[0].r = pos(dre);
		color[0].g = pos(dre);
		color[0].b = pos(dre);
		setRouteVAO(shaderProgramID);
	}
	void setRouteVAO(GLuint& shaderProgramID) {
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
		//경로 그리기
		glPointSize(5.0f);
		glDrawArrays(GL_POINTS, 0, m_RouteNum - 1);
	}
};
vector<Piece_route> P_Route;