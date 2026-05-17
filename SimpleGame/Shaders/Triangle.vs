#version 330

uniform float u_Time;

in vec3 a_Position;
in float a_Mass;
in vec2 a_Vel;
in float a_RV;
in float a_RV1;
in float a_RV2;
in vec2 a_Tex;
in vec3 a_RGB;

out float v_Grey;
out vec3 v_Color;
out vec2 v_Tex;

const float c_PI = 3.141592;
const vec2 c_G = vec2(0, -9.8);

// 1. 랜덤 값을 생성하는 함수 (GLSL에서 자주 쓰이는 의사 난수 공식)
float random(float seed) {
    return fract(sin(seed) * 43758.5453123);
}

void Sin2(){
	float t = mod(u_Time*10.0,1.0);
	vec4 newPosition;
	//newPosition=vec4(a_Position,1);
	newPosition.x = a_Position.x - 1 + t*2;
	newPosition.y = a_Position.y + 0.5 * sin(t*4*3.141592);
	newPosition.z = a_Position.z;
	gl_Position = newPosition;
}
void Circle(){
	vec4 newPosition;
    
    float radius = 1.0;
    float t = mod(u_Time*10.0,1.0);
    
    newPosition.x = a_Position.x + cos(t*4*3.141592) * radius;
    newPosition.y = a_Position.y + sin(t*4*3.141592) * radius;
    
    newPosition.z = a_Position.z;
    newPosition.w = 1.0; 
    
    gl_Position = newPosition;
}

// 2. 심장 박동(심전도) 모양을 그려주는 함수
float getECG(float t) {
    float f = fract(t); // 0.0 ~ 1.0 사이로 반복 (1주기)
    
    // 심전도의 각 파동(P-Q-R-S-T)을 exp(지수) 함수로 뾰족하게 구현
    float p_wave = exp(-pow((f - 0.3) * 15.0, 2.0)) * 0.1;   // 살짝 올라감
    float q_dip  = exp(-pow((f - 0.45) * 40.0, 2.0)) * -0.2; // 살짝 내려감
    float r_peak = exp(-pow((f - 0.5) * 30.0, 2.0)) * 0.8;   // 크게 치솟음 (심장 뜀)
    float s_dip  = exp(-pow((f - 0.55) * 40.0, 2.0)) * -0.3; // 깊게 내려감
    float t_wave = exp(-pow((f - 0.7) * 12.0, 2.0)) * 0.15;  // 마지막에 살짝 올라감
    
    return p_wave + q_dip + r_peak + s_dip + t_wave;
}

void mains()
{
    // 4초마다 새로운 상황이 나타나도록 설정
    float interval = 4.0;
    float currentPhase = floor(u_Time / interval);
    
    // 이번 주기의 랜덤 상태 결정 (0, 1, 2 중 하나)
    float randVal = random(currentPhase);
    int state = int(floor(randVal * 3.0)); 
    
    // x축: 병원 모니터처럼 왼쪽에서 오른쪽으로 계속 스윕(이동)
    float x_sweep = mod(u_Time * 0.8, 2.0) - 1.0; 
    
    float y_pos = 0.0;
    
    // 3가지 심장 상태 분기
    if (state == 0) {
        // 상태 1: 정상 심박수 (일반적인 속도의 박동)
        y_pos = getECG(u_Time * 2.5);
    } 
    else if (state == 1) {
        // 상태 2: 빈맥 / 빠른 심박수 (맥박이 2.5배 빠르게 뜀)
        y_pos = getECG(u_Time * 4.5);
    } 
    else {
        // 상태 3: 심정지 (플랫라인, 삐------)
        y_pos = 0.0; 
    }
    
    vec4 newPosition;
    
    // 계산된 X(진행)와 Y(심장박동)를 더해줍니다.
    newPosition.x = a_Position.x + x_sweep;
    newPosition.y = a_Position.y + y_pos;
    newPosition.z = a_Position.z;
    newPosition.w = 1.0;
    
    gl_Position = newPosition;
}

// One-parameter pseudo-random function
float pseudoRandom(float x) {
    return fract(sin(x) * 43758.5453123);
}

void Falling()
{
    float newTime = u_Time - a_RV1;
    if(newTime > 0){
        vec4 newPos;

        float lifeTime = (a_RV2 + 0.5f) * 0.2;
        float t = mod(newTime, lifeTime);
        float scale = pseudoRandom(a_RV1) * ((lifeTime - t)/lifeTime);
        float tt = t*t;
        float vx = a_Vel.x / 10;
        float vy = a_Vel.y / 10;
        float radius = 1.0f;
        float initPosX = (a_Position.x * scale) + sin(a_RV*c_PI*2) * radius;
        float initPosY = (a_Position.y * scale) + cos(a_RV*c_PI*2) * radius;

        newPos.x = initPosX + (vx*t) + (c_G.x*tt*0.5);
        newPos.y = initPosY + (vy*t) + (c_G.y*tt*0.5);
        newPos.z = 0;
        newPos.w = 1;

        gl_Position = newPos;
    }
    else{
        gl_Position = vec4(10000, 0, 0, 1);
    }

    v_Grey = 1.f;
}

void Thrust(){
    float newTime = u_Time - a_RV1 * 5.0;
    if(newTime > 0)
    {
    	float t = mod(newTime, 1.0);
        float ampScale = t*0.5;
        float amp = 2 * (a_RV-0.5) * ampScale;
        float period = a_RV2;
        float sizeScale = t*2;
	    vec4 newPosition;

	    newPosition.x = a_Position.x*sizeScale - 1 + t * 2;
	    newPosition.y = a_Position.y*sizeScale + amp * sin(t*period*c_PI*2);
	    newPosition.z = a_Position.z;
        newPosition.w = 1;
	    gl_Position = newPosition;
        v_Grey = 1 - t;
    }
    else
    {
        gl_Position = vec4(10000, 0, 0, 1);
    }
   
}

void Shape()
{
    float lifeTime = 0.5 + 5.0 * a_RV;
    float startTime = a_RV1 * 5.0;

    float newTime = u_Time - startTime;
    if(newTime > 0)
    {
        float t = fract(newTime/lifeTime) * lifeTime;
        float tt = t*t;

        float newX = a_Position.x + (a_Vel.x * t) * 0.1;
        float newY = a_Position.y + (a_Vel.y * t) * 0.1;
        gl_Position = vec4(newX, newY, 0, 1);
        v_Grey = 1 - fract(newTime/lifeTime);
    }
    else
    {
        gl_Position = vec4(-10000, 0, 0, 1);
        v_Grey = 1;
    }
    
    v_Color = a_RGB;
    v_Tex = a_Tex;
}

void main()
{
    Shape();
}
