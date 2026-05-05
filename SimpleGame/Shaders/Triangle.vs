#version 330

uniform float u_Time;

in vec3 a_Position;
in float a_Mass;
in vec2 a_Vel;
in float a_RV;
in float a_RV1;
in float a_RV2;

out float V_Grey;

const float c_PI = 3.141592;
const vec2 c_G = vec2(0, -9.8);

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
// 1. 랜덤 값을 생성하는 함수 (GLSL에서 자주 쓰이는 의사 난수 공식)
float random(float seed) {
    return fract(sin(seed * 12.9898) * 43758.5453123);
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
        V_Grey = 1 - t;
    }
    else
    {
        gl_Position = vec4(10000, 0, 0, 1);
    }
   
}

void RadialFirework()
{
    // 1. 전체 시간 흐름 (mod 없이 영원히 증가, 폭죽 하나당 2.5초 주기)
    float t_raw = u_Time * 0.4;
    float t_loop = mod(t_raw + a_RV, 1.0); // 0.0 ~ 1.0 사이로 무한 루프
    
    // 2. 폭죽의 역할 분담 (a_RV2 < 0.2: 발사체, a_RV2 >= 0.2: 폭발 잔상)
    // 20%의 파티클만 발사체로 사용하고 80%는 나중에 터지는 잔상으로 대기
    bool isLauncher = a_RV2 < 0.2;
    
    // 3. 폭발 높이 및 타이밍 결정
    // a_RV1을 이용해 각 폭죽마다 랜덤한 폭발 높이 부여 (0.3 ~ 0.8)
    float burstHeight = 0.3 + a_RV1 * 0.5;
    
    // 폭발 타이밍 (a_RV를 이용해 미세한 시차 부여)
    float burstTime = 0.5 + a_RV * 0.1;
    
    // 현재 파티클의 진행 상태 판정 (t < burstTime: 상승, t >= burstTime: 폭발)
    bool isBurst = t_loop >= burstTime;
    
    vec2 finalPos;
    float scale = 1.0;

    if (!isBurst) {
        // --- [단계 1: 발사 및 상승 (Launch)] ---
        // 발사체 파티클만 중앙에서 수직 상승
        float rise = smoothstep(0.0, burstTime, t_loop) * burstHeight;
        finalPos = vec2((a_RV1 - 0.5) * 0.2, rise - 0.5); // x축은 중앙 부근, y축은 아래에서 상승
        
        // 상승 중에는 작은 빛 형태 유지
        scale = 0.1 + (isLauncher ? 0.3 : 0.0);
        V_Grey = isLauncher ? 1.0 : 0.0; // 발사체만 밝게 빛남
    } 
    else {
        // --- [단계 2: 방사형 폭발 (Burst)] ---
        // 폭발 후 경과 시간 계산
        float t_after = (t_loop - burstTime) / (1.0 - burstTime);
        
        // a_RV2를 이용해 360도 방사형 각도 계산 (가로 폭 조정)
        float theta = a_RV2 * c_PI * 4.0; // RV2가 0.2~1.0이므로 0.8*4*PI = 약 3.2PI (충분히 360도 커버)
        
        // a_Vel을 기반으로 터지는 폭발 속도 계산 (a_Mass를 이용해 잔상마다 속도 차이)
        float splashSpeed = (1.0 + a_Mass * 2.0);
        float spreadRadius = t_after * splashSpeed;
        
        // 방사형 위치 계산
        finalPos.x = sin(theta) * spreadRadius;
        finalPos.y = cos(theta) * spreadRadius;
        
        // 폭발 위치 합산 (폭발 높이 + x축 오프셋)
        finalPos.x += (a_RV1 - 0.5) * 0.2;
        finalPos.y += burstHeight - 0.5;
        
        // 중력의 영향 (시간이 지날수록 아래로 처짐)
        finalPos.y += c_G.y * t_after * t_after * 0.1;

        // 시간에 따른 소멸 (Fade out)
        // 처음에 밝게 터졌다가 서서히 사라짐 (pow를 써서 끝부분에 가파르게 소멸)
        scale = 1.0 - pow(t_after, 2.0);
        V_Grey = scale; 
    }

    // 최종 좌표 결정
    gl_Position = vec4(finalPos + a_Position.xy * scale * 0.1, 0.0, 1.0);
}

void main()
{
    Thrust();
}
