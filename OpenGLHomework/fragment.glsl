#version 330 core
in vec3 passColor; 
out vec4 color;
uniform vec3 Vcolor;
void main ()
{
	color = vec4(passColor + Vcolor,1.0); //(마지막 인자는 투명도알파값, 이게 있어야 색출력이 가능함)
}