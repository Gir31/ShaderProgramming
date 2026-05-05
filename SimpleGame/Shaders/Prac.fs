#version 330

layout(location=0) out vec4 FragColor;

in vec2 v_Tex;
uniform float u_Time;
uniform sampler2D u_RGBTex;
uniform sampler2D u_CurrNumTex;
uniform sampler2D u_NumsTex;
uniform int u_InputNum;
uniform vec4 u_Points[1000];

uniform vec4 u_Color;


const float c_PI = 3.141592;
// const vec4 c_Points[2] = {vec4(0.5, 0.5, 0, 0.5), vec4(0.5, 0.7, 0.5, 1)};

void simple()
{
	if(v_Tex.x > 0.5)
	{
		FragColor = vec4(1);
	}
	else
	{
		FragColor = vec4(0);
	}
}

void Line()
{
	float trans = c_PI / 2;
	float periodX = (v_Tex.y * 2 * c_PI - trans) * 5;
	float periodY = (v_Tex.x * 2 * c_PI - trans) * 5;
	float valueX = pow(abs(sin(periodX)), 16);
	float valueY = pow(abs(sin(periodY)), 16);

	FragColor = vec4(max(valueX, valueY));
}

void Circle()
{
	vec2 center = vec2(0.5, 0.5);
	vec2 currPos = v_Tex;
	
	float d = distance(center, currPos);
	float width = 0.01;
	float radius = 0.5;

	if(d > radius - width && d < radius)
		FragColor = vec4(1);
	else
		FragColor = vec4(0);
}

void Circles()
{
	vec2 center = vec2(0.5, 0.5);
	vec2 currPos = v_Tex;
	float count = 5;

	//float time = mod(u_Time, 1);
	
	float d = distance(center, currPos);
	
	float grey = pow(abs(sin(d * 4 * c_PI * count - u_Time)), 4);

	FragColor = vec4(grey);
}

void RainDrop()
{
    float accum = 0;
    for(int i =0; i < 1000; ++i)
    {
        float sTime = u_Points[i].z;
        float lTime = u_Points[i].w;
        float newTime = u_Time - sTime;
        if(newTime > 0)
        {
            float t = fract(newTime/lTime); // 0 ~ 1
            float oneMinus = 1 - t; // 1 ~ 0
            t = t*lTime;
	        vec2 center = u_Points[i].xy;
	        vec2 currPos = v_Tex;
	        float count = 5;
            float range = t/5;

	        float d = distance(center, currPos);
            float fade = 10 * clamp(range - d, 0, 1);
	
	        float grey = pow(
                sin(d * 4 * c_PI * count - u_Time * 10),
                8);

            accum += grey * fade * oneMinus;
        }
    }

	FragColor = vec4(accum);
}

void JuliaSet()
{
	// 1. 좌표 정규화 및 확대/축소
    // 중심을 기준으로 프랙탈이 잘 보이도록 좌표를 조정합니다.
    vec2 c = v_Tex * 1.5;
    
    // 2. 시간에 따라 변하는 복소수 파라미터 (프랙탈의 모양을 결정)
    // 이 값이 변함에 따라 무늬가 계속 움직이게 됩니다.
    vec2 p = vec2(sin(u_Time * 0.5) * 0.4, cos(u_Time * 0.3) * 0.4);
    
    float iter = 0.0;
    const float max_iter = 64.0; // 반복 횟수 (높을수록 정교해짐)
    
    // 3. 줄리아 집합 반복 계산 (z = z^2 + p)
    vec2 z = c;
    for(float i = 0.0; i < max_iter; i++) {
        // 복소수 제곱: (x+yi)^2 = (x^2 - y^2) + (2xy)i
        float x = (z.x * z.x - z.y * z.y) + p.x;
        float y = (2.0 * z.x * z.y) + p.y;
        
        z = vec2(x, y);
        
        // 원점에서 거리가 2.0을 넘어가면 발산한 것으로 간주
        if(length(z) > 2.0) break;
        iter++;
    }
    
    // 4. 색상 입히기 (반복 횟수에 따른 그라데이션)
    float f = iter / max_iter;
    
    // 사이키델릭한 색상을 위해 삼각함수 활용
    vec3 color;
    color.r = sin(f * 10.0 + u_Time) * 0.5 + 0.5;
    color.g = sin(f * 15.0 + u_Time * 1.2) * 0.5 + 0.5;
    color.b = sin(f * 20.0 + u_Time * 0.8) * 0.5 + 0.5;
    
    // 안쪽(발산하지 않는 부분)은 검은색 처리
    if (iter == max_iter) color = vec3(0.0);

    FragColor = vec4(color, 1.0);
}

void MandelbrotFractal()
{
    // 1. 텍스처 좌표를 복소 평면 좌표(c)로 변환
    // x: 0~1 -> -2.0 ~ 0.7 (Mandelbrot 본체가 위치한 영역)
    // y: 0~1 -> -1.2 ~ 1.2
    vec2 c;
    c.x = v_Tex.x * 2.7 - 2.0;
    c.y = v_Tex.y * 2.4 - 1.2;

    // 2. 줌 인 효과 (시간에 따라 서서히 확대되도록 설정)
    float zoom = pow(1.2, sin(u_Time * 0.2) * 5.0 + 5.0);
    // 특정 흥미로운 지점으로 줌 (예: -0.743643, 0.131825)
    vec2 target = vec2(-0.743643, 0.131825);
    c = (c - target) / zoom + target;

    // 3. Mandelbrot 반복 계산 (z = z^2 + c)
    vec2 z = vec2(0.0);
    float iter = 0.0;
    const float max_iter = 100.0; // 정밀도 조절
    
    for(float i = 0.0; i < max_iter; i++) {
        // z^2 + c 계산
        float x = (z.x * z.x - z.y * z.y) + c.x;
        float y = (2.0 * z.x * z.y) + c.y;
        
        z = vec2(x, y);
        
        // 발산 조건 확인 (반지름 2.0 초과)
        if(length(z) > 2.0) break;
        iter++;
    }

    // 4. 색상 입히기 (Smooth Coloring 적용)
    vec3 color;
    if (iter == max_iter) {
        // 집합 내부 (검은색)
        color = vec3(0.0);
    } else {
        // 집합 외부: 반복 횟수에 따라 사이키델릭한 색상 부여
        float f = iter / max_iter;
        color.r = 0.5 + 0.5 * cos(3.0 + f * 20.0 + u_Time);
        color.g = 0.5 + 0.5 * cos(4.0 + f * 20.0 + u_Time * 1.1);
        color.b = 0.5 + 0.5 * cos(5.0 + f * 20.0 + u_Time * 1.2);
    }

    FragColor = vec4(color, 1.0);
}

void Flag()
{
    float amp = 0.5;
    float speed = 4;
    float sinInput = v_Tex.x * c_PI * 2 - u_Time * speed;
	float sinValue = v_Tex.x * amp * (((sin(sinInput) + 1) / 2) - 0.5) + 0.5;

      float fWidth = 0.0;
    float width = 0.5 * mix(1, fWidth, v_Tex.x);
    float grey = 0;
    if(v_Tex.y < sinValue + width/2 && (v_Tex.y) > sinValue - width/2)
    {
        grey = 1;
    }
    else{
        grey = 0;
        discard;
    }

    FragColor = vec4(grey);
}

void Flame()
{
    float amp = 0.5;
    float speed = 0.5;
    float newY = 1 - v_Tex.y;
    float sinInput = newY * c_PI * 2 - u_Time * speed;
	float sinValue = newY * amp * (((sin(sinInput) + 1) / 2) - 0.5) + 0.5;

    float fWidth = 0.0;
    float width = 0.5 * mix(fWidth, 1, newY);
    float grey = 0;
    if(v_Tex.x < sinValue + width/2 && (v_Tex.x) > sinValue - width/2)
    {
        grey = 1;
    }
    else{
        grey = 0;
        discard;
    }

    FragColor = vec4(grey);
}

void TextureSampling()
{
    vec4 c0;
    vec4 c1;
    vec4 c2;
    vec4 c3;
    vec4 c4;

    float offsetX = 0.01;

    c0 = texture(u_RGBTex, vec2(v_Tex.x - offsetX * 2, v_Tex.y));
    c1 = texture(u_RGBTex, vec2(v_Tex.x - offsetX * 1, v_Tex.y));
    c2 = texture(u_RGBTex, vec2(v_Tex.x - offsetX * 0, v_Tex.y));
    c3 = texture(u_RGBTex, vec2(v_Tex.x + offsetX * 1, v_Tex.y));
    c4 = texture(u_RGBTex, vec2(v_Tex.x + offsetX * 2, v_Tex.y));

    vec4 sum = c0 + c1 + c2 + c3 + c4;
    sum = sum / 5;

    FragColor = sum;
}

void TextureQ1()
{
   float tx = v_Tex.x;
   float ty = 1 - abs((v_Tex.y * 2) - 1);

   vec2 tex = vec2(tx, ty);
   FragColor = texture(u_RGBTex, tex);
}

void TextureQ2()
{
   float tx = fract(v_Tex.x * 3);
   float ty = v_Tex.y/3;

   float offsetX = 0;
   float offsetY = (2 - floor(v_Tex.x * 3))/3;

   vec2 tex = vec2(offsetX + tx, offsetY + ty);
   FragColor = texture(u_RGBTex, tex);
}

void TextureQ3()
{
   float tx = fract(v_Tex.x * 3);
   float ty = v_Tex.y/3;

   float offsetX = 0;
   float offsetY = floor(v_Tex.x * 3)/3;

   vec2 tex = vec2(offsetX + tx, offsetY + ty);
   FragColor = texture(u_RGBTex, tex);
}

void TextureQ4()
{
   float resolX = 5;
   float resolY = 3;
   float shear = 0.5 * u_Time;

   float offsetX = fract(ceil(v_Tex.y * resolY)*shear); //offset
   float offsetY = 0;

   float tx = fract(v_Tex.x * resolX + offsetX); //range
   float ty = fract(v_Tex.y * resolY + offsetY);

   vec2 newTex = vec2(tx, ty);
   FragColor = texture(u_RGBTex, newTex);
}

void Num()
{
   float tx = v_Tex.x;
   float ty = v_Tex.y;

   float offsetX = 0;
   float offsetY = 0;

   vec2 tex = vec2(offsetX + tx, offsetY + ty);
   FragColor = texture(u_CurrNumTex, tex);
}

void Nums()
{
   float index = float(u_InputNum);

   float tx = v_Tex.x / 5;
   float ty = v_Tex.y / 2;

   float offsetX = fract(index / 5.0);
   float offsetY = fract(floor(index / 5.0)/2.0);

   vec2 tex = vec2(offsetX + tx, offsetY + ty);
   FragColor = texture(u_NumsTex, tex);
}

void main()
{
    Nums();
}
