#version 330

layout(location=0) out vec4 FragColor;

in float V_Grey;

void main()
{
	FragColor = vec4(V_Grey);
}
