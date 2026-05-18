#version 330

uniform float u_Time;
in vec3 a_Position;

const float c_PI = 3.141592;

out float v_Grey;

void main()
{
	float value = a_Position.x + 0.5;
	float sinValue = sin((a_Position.x + 0.5) * 2 * c_PI - u_Time);
	float amp = 0.25;

	float newX = a_Position.x + 0;
	float newY = a_Position.y + 
	value * sinValue * amp;

	vec4 newPosition = vec4(newX, newY, 0.0, 1.0);

	v_Grey = (sinValue + 1)/2.0;

	gl_Position = newPosition;
}
