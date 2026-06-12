#pragma once
#include"basket.h"
class slice {
private:
public:
	glm::vec3 vertex[2];
	glm::vec3 color[1];
	GLuint m_vao;
	GLuint m_ebo;
	GLuint m_VBOvertex;
	GLuint m_VBOcolor;
	//월드 좌표 변환
	glm::mat4 Sx = glm::mat4(1.0f); //축소/확대 행렬
	glm::mat4 Rz = glm::mat4(1.0f); //회전 행렬
	glm::mat4 Tx = glm::mat4(1.0f); //이동 행렬
	glm::mat4 revolve = glm::mat4(1.0f); //공전 행렬
	glm::mat4 TR = glm::mat4(1.0f); //맵 및 축들 복합 행렬
	void setVAO(GLuint& shaderProgramID) {
		glGenVertexArrays(1, &m_vao); //vao 객체 생성, params(갯수, GLuint*)//n개를 받아도 생성되게하려고
		glBindVertexArray(m_vao); //바인딩할거라고 알려주기
		//vbo객체 생성
		glGenBuffers(1, &m_VBOvertex);
		//이런 vbo를 쓸거에요(좌표용)
		glBindBuffer(GL_ARRAY_BUFFER, m_VBOvertex);
		//이런 점 데이터를 올릴거에요
		glBufferData(GL_ARRAY_BUFFER, sizeof(float) * 6, vertex, GL_STATIC_DRAW);
		int positionAttrib = glGetAttribLocation(shaderProgramID, "vPos");
		glEnableVertexAttribArray(positionAttrib);
		glVertexAttribPointer(positionAttrib, 3, GL_FLOAT, GL_FALSE, 3 * sizeof(float), 0);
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
		glLineWidth(2.0f);
		glDrawArrays(GL_LINE_STRIP, 0, 2);
	}
	void Madeline(float x, float y, GLuint& shaderProgramID) {
		vertex[0].x = x;
		vertex[0].y = y;
		vertex[0].z = 0.0f;

		color[0].r = 1.0f;
		color[0].g = 0.0f;
		color[0].b = 0.0f;
	}	
	void Drawline(float x, float y, GLuint& shaderProgramID) {
		vertex[1].x = x;
		vertex[1].y = y;
		vertex[1].z = 0.0f;
		setVAO(shaderProgramID);
	}
	void LineReset(GLuint& shaderProgramID) {
		vertex[0].x = 0.0f;
		vertex[0].y = 0.0f;
		vertex[0].z = 0.0f;
					  
		vertex[1].x = 0.0f;
		vertex[1].y = 0.0f;
		vertex[1].z = 0.0f;
		setVAO(shaderProgramID);
	}
};

