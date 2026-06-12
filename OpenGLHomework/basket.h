#pragma once
#include"stdafx.h"

class basket {
private:
	float vertexlist[12] = {
	-0.3f, -0.7f, 0.0f,//0
	-0.3f, -0.8f, 0.0f,//1
	0.3f, -0.7f, 0.0f,//2
	0.3f, -0.8f, 0.0f//3
	};
	int index[6] = {
		0,1,2,
		1,3,2
	};
	glm::vec3 color[1];
	GLuint m_vao;
	GLuint m_ebo;
	GLuint m_VBOvertex;
	GLuint m_VBOcolor;
public:
	//월드 좌표 변환
	glm::mat4 Sx = glm::mat4(1.0f); //축소/확대 행렬
	glm::mat4 Rz = glm::mat4(1.0f); //회전 행렬
	glm::mat4 Tx = glm::mat4(1.0f); //이동 행렬
	glm::mat4 revolve = glm::mat4(1.0f); //공전 행렬
	glm::mat4 TR = glm::mat4(1.0f); //맵 및 축들 복합 행렬
	basket() {

	}
	basket(GLuint& shaderProgramID) {
		color[0].r = 1.0f;
		color[0].g = 0.0f;
		color[0].b = 0.0f;
		setEBO(shaderProgramID);
	}
	void setEBO(GLuint& shaderProgramID) {
		glGenVertexArrays(1, &m_vao); //vao 객체 생성, params(갯수, GLuint*)//n개를 받아도 생성되게하려고
		glBindVertexArray(m_vao); //바인딩할거라고 알려주기
		//vbo객체 생성
		glGenBuffers(1, &m_VBOvertex);
		//이런 vbo를 쓸거에요(좌표용)
		glBindBuffer(GL_ARRAY_BUFFER, m_VBOvertex);
		//이런 점 데이터를 올릴거에요
		glBufferData(GL_ARRAY_BUFFER, sizeof(vertexlist), vertexlist, GL_STATIC_DRAW);

		//ebo 이친구가 인덱스번호
		glGenBuffers(1, &m_ebo);
		glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ebo); //--- GL_ELEMENT_ARRAY_BUFFER 버퍼 유형으로 바인딩
		glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(index), index, GL_STATIC_DRAW);

		int positionAttrib = glGetAttribLocation(shaderProgramID, "vPos");
		glVertexAttribPointer(positionAttrib, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), 0);
		glEnableVertexAttribArray(positionAttrib);
	}
	void Draw(GLuint& shaderProgramID) {
		int vColorLocation = glGetUniformLocation(shaderProgramID, "Vcolor");
		unsigned int modelLocation;
		modelLocation = glGetUniformLocation(shaderProgramID, "modelTransform");
		glUniform3f(vColorLocation, color[0].r, color[0].g, color[0].b);
		TR = revolve * Tx * Rz * Sx; //스자이공부
		glUniformMatrix4fv(modelLocation, 1, GL_FALSE, glm::value_ptr(TR));
		glBindVertexArray(m_vao);
		//그리기
		glDrawElements(GL_TRIANGLE_FAN, 6, GL_UNSIGNED_INT, 0);
	}
	void BasketMoveLeft(GLuint& shaderProgramID) {
		for (int i = 0; i < 4; i++) {//실시간 바스켓 위치 저장
			vertexlist[i * 3] += 0.01f;
			BasketVertex[i].x = vertexlist[i * 3];
			BasketVertex[i].y = vertexlist[i * 3 + 1];
			BasketVertex[i].z = vertexlist[i * 3 + 2];
		}
		setEBO(shaderProgramID);
	}
	void BasketMoveRight(GLuint& shaderProgramID) {
		for (int i = 0; i < 4; i++) {//실시간 바스켓 위치 저장
			vertexlist[i * 3] -= 0.01f;
			BasketVertex[i].x = vertexlist[i * 3];
			BasketVertex[i].y = vertexlist[i * 3 + 1];
			BasketVertex[i].z = vertexlist[i * 3 + 2];
		}
		setEBO(shaderProgramID);
	}
};