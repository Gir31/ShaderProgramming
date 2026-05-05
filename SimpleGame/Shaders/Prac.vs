#version 330

uniform float u_Time;

in vec3 a_Position;
in vec2 a_Tex;

out vec2 v_Tex;

void main()
{
    vec4 newPosition;
    newPosition.xy = a_Position.xy;
	newPosition.z = 0;
	newPosition.w= 1;
	gl_Position = newPosition;

	v_Tex = a_Tex;
}
