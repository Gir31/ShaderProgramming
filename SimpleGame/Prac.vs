#version 330

uniform float u_Time;

in vec3 a_Position;


void main()
{
    vec4 newPosition;
    newPosition.xy = a_Position.xy;
	newPosition.z = 0;
	newPosition.w= 1;
	gl_Position = newPosition;
}
