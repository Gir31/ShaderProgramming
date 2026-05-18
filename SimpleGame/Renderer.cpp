#include "stdafx.h"
#include "Renderer.h"
#include "LoadPng.h"
#include <assert.h>
#include "Windows.h"

Renderer::Renderer(int windowSizeX, int windowSizeY)
{
	Initialize(windowSizeX, windowSizeY);
}


Renderer::~Renderer()
{
}

void Renderer::Initialize(int windowSizeX, int windowSizeY)
{
	srand(time(NULL));
	//Set window size
	m_WindowSizeX = windowSizeX;
	m_WindowSizeY = windowSizeY;

	//Load shaders
	m_SolidRectShader = CompileShaders("./Shaders/SolidRect.vs", "./Shaders/SolidRect.fs");
	m_TriangleShader = CompileShaders("./Shaders/Triangle.vs", "./Shaders/Triangle.fs");
	m_FSShader = CompileShaders("./Shaders/Prac.vs", "./Shaders/Prac.fs");
	m_DummyShader = CompileShaders("./Shaders/Dummy.vs", "./Shaders/Dummy.fs");

	//Load Textures
	m_RgbTexture = CreatePngTexture("./textures/rgb.png", GL_NEAREST);
	m_NumsTexture = CreatePngTexture("./textures/numbers.png", GL_NEAREST);
	for (int i = 0; i < 10; ++i)
	{
		std::string path = "./textures/" + std::to_string(i) + ".png";
		m_NumTexture[i] = CreatePngTexture((char*)path.c_str(), GL_NEAREST);
	}

	//Create VBOs
	//CreateVertexBufferObjects();
	//CreateVBO();
	//GenParticles(1000);
	GenDummyMesh(32, 32);

	/*if (m_SolidRectShader > 0 && m_VBORect > 0)
	{
		m_Initialized = true;
	}*/

	//Fill Rain drop Info
	int index = 0;
	for (int i = 0; i < RainCnt; ++i)
	{
		float x		= (float)rand() / (float)RAND_MAX;
		float y		= (float)rand() / (float)RAND_MAX;
		float sTime = 5.f * (float)rand() / (float)RAND_MAX;
		float lTime = 0.5f * (float)rand() / (float)RAND_MAX;

		m_RainInfo[index] = x;		index++;
		m_RainInfo[index] = y;		index++;
		m_RainInfo[index] = sTime;	index++;
		m_RainInfo[index] = lTime;	index++;
	}
}

GLuint Renderer::CreatePngTexture(char* filePath, GLuint samplingMethod)
{
	//Load Png
	std::vector<unsigned char> image;

	unsigned width, height;
	unsigned error = lodepng::decode(image, width, height, filePath);

	if (error != 0)
	{
		std::cout << "PNG image loading failed:" << filePath << std::endl;
		assert(0);
	}

	GLuint temp;

	glGenTextures(1, &temp);
	glBindTexture(GL_TEXTURE_2D, temp);
	glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0, GL_RGBA,
		GL_UNSIGNED_BYTE, &image[0]);

	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, samplingMethod);
	glTexParameterf(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, samplingMethod);

	return temp;
}

bool Renderer::IsInitialized()
{
	return m_Initialized;
}

void Renderer::CreateVertexBufferObjects()
{
	float rect[]
		=
	{
		-1.f / m_WindowSizeX, -1.f / m_WindowSizeY, 0.f, -1.f / m_WindowSizeX, 1.f / m_WindowSizeY, 0.f, 1.f / m_WindowSizeX, 1.f / m_WindowSizeY, 0.f, //Triangle1
		-1.f / m_WindowSizeX, -1.f / m_WindowSizeY, 0.f,  1.f / m_WindowSizeX, 1.f / m_WindowSizeY, 0.f, 1.f / m_WindowSizeX, -1.f / m_WindowSizeY, 0.f, //Triangle2
	};

	glGenBuffers(1, &m_VBORect);
	glBindBuffer(GL_ARRAY_BUFFER, m_VBORect);
	glBufferData(GL_ARRAY_BUFFER, sizeof(rect), rect, GL_STATIC_DRAW);
	//추가00

	float centerX = 0;
	float centerY = 0;
	float vx = 1;
	float vy = 1;
	float size = 0.1;
	float mass = 1;

	float triangle[]
		=
	{
		centerX - size / 2,centerY - size / 2,0, mass, vx, vy,
		centerX + size / 2,centerY - size / 2,0, mass, vx, vy,
		centerX + size / 2,centerY + size / 2,0, mass, vx, vy,

		centerX - size / 2,centerY - size / 2,0, mass, vx, vy,
		centerX + size / 2,centerY + size / 2,0, mass, vx, vy,
		centerX - size / 2,centerY + size / 2,0, mass, vx, vy,
	};
	glGenBuffers(1, &m_TriangleVBO);
	glBindBuffer(GL_ARRAY_BUFFER, m_TriangleVBO);
	glBufferData(GL_ARRAY_BUFFER, sizeof(triangle), triangle, GL_STATIC_DRAW);
}

void Renderer::AddShader(GLuint ShaderProgram, const char* pShaderText, GLenum ShaderType)
{
	//쉐이더 오브젝트 생성
	GLuint ShaderObj = glCreateShader(ShaderType);

	if (ShaderObj == 0) {
		fprintf(stderr, "Error creating shader type %d\n", ShaderType);
	}

	const GLchar* p[1];
	p[0] = pShaderText;
	GLint Lengths[1];
	Lengths[0] = strlen(pShaderText);
	//쉐이더 코드를 쉐이더 오브젝트에 할당
	glShaderSource(ShaderObj, 1, p, Lengths);

	//할당된 쉐이더 코드를 컴파일
	glCompileShader(ShaderObj);

	GLint success;
	// ShaderObj 가 성공적으로 컴파일 되었는지 확인
	glGetShaderiv(ShaderObj, GL_COMPILE_STATUS, &success);
	if (!success) {
		GLchar InfoLog[1024];

		//OpenGL 의 shader log 데이터를 가져옴
		glGetShaderInfoLog(ShaderObj, 1024, NULL, InfoLog);
		fprintf(stderr, "Error compiling shader type %d: '%s'\n", ShaderType, InfoLog);
		printf("%s \n", pShaderText);
	}

	// ShaderProgram 에 attach!!
	glAttachShader(ShaderProgram, ShaderObj);
}

bool Renderer::ReadFile(char* filename, std::string *target)
{
	std::ifstream file(filename);
	if (file.fail())
	{
		std::cout << filename << " file loading failed.. \n";
		file.close();
		return false;
	}
	std::string line;
	while (getline(file, line)) {
		target->append(line.c_str());
		target->append("\n");
	}
	return true;
}

GLuint Renderer::CompileShaders(char* filenameVS, char* filenameFS)
{
	GLuint ShaderProgram = glCreateProgram(); //빈 쉐이더 프로그램 생성

	if (ShaderProgram == 0) { //쉐이더 프로그램이 만들어졌는지 확인
		fprintf(stderr, "Error creating shader program\n");
	}

	std::string vs, fs;

	//shader.vs 가 vs 안으로 로딩됨
	if (!ReadFile(filenameVS, &vs)) {
		printf("Error compiling vertex shader\n");
		return -1;
	};

	//shader.fs 가 fs 안으로 로딩됨
	if (!ReadFile(filenameFS, &fs)) {
		printf("Error compiling fragment shader\n");
		return -1;
	};

	// ShaderProgram 에 vs.c_str() 버텍스 쉐이더를 컴파일한 결과를 attach함
	AddShader(ShaderProgram, vs.c_str(), GL_VERTEX_SHADER);

	// ShaderProgram 에 fs.c_str() 프레그먼트 쉐이더를 컴파일한 결과를 attach함
	AddShader(ShaderProgram, fs.c_str(), GL_FRAGMENT_SHADER);

	GLint Success = 0;
	GLchar ErrorLog[1024] = { 0 };

	//Attach 완료된 shaderProgram 을 링킹함
	glLinkProgram(ShaderProgram);

	//링크가 성공했는지 확인
	glGetProgramiv(ShaderProgram, GL_LINK_STATUS, &Success);

	if (Success == 0) {
		// shader program 로그를 받아옴
		glGetProgramInfoLog(ShaderProgram, sizeof(ErrorLog), NULL, ErrorLog);
		std::cout << filenameVS << ", " << filenameFS << " Error linking shader program\n" << ErrorLog;
		return -1;
	}

	glValidateProgram(ShaderProgram);
	glGetProgramiv(ShaderProgram, GL_VALIDATE_STATUS, &Success);
	if (!Success) {
		glGetProgramInfoLog(ShaderProgram, sizeof(ErrorLog), NULL, ErrorLog);
		std::cout << filenameVS << ", " << filenameFS << " Error validating shader program\n" << ErrorLog;
		return -1;
	}

	glUseProgram(ShaderProgram);
	std::cout << filenameVS << ", " << filenameFS << " Shader compiling is done."<<std::endl;

	return ShaderProgram;
}

void Renderer::DrawSolidRect(float x, float y, float z, float size, float r, float g, float b, float a)
{
	float newX, newY;

	GetGLPosition(x, y, &newX, &newY);

	//Program select
	glUseProgram(m_SolidRectShader);

	glUniform4f(glGetUniformLocation(m_SolidRectShader, "u_Trans"), newX, newY, 0, size);
	glUniform4f(glGetUniformLocation(m_SolidRectShader, "u_Color"), r, g, b, a);

	int attribPosition = glGetAttribLocation(m_SolidRectShader, "a_Position");
	glEnableVertexAttribArray(attribPosition);
	glBindBuffer(GL_ARRAY_BUFFER, m_VBORect);
	glVertexAttribPointer(attribPosition, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 3, 0);

	glDrawArrays(GL_TRIANGLES, 0, 6);

	glDisableVertexAttribArray(attribPosition);

	glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

float gTime = 0;

void Renderer::DrawTriangle()
{
	gTime += 0.01;
	//Program select
	glUseProgram(m_TriangleShader);

	int uTime = glGetUniformLocation(m_TriangleShader,"u_Time");

	glUniform1f(uTime, gTime);
	//ID 얻어오는 함수
	int attribPosition = glGetAttribLocation(m_TriangleShader, "a_Position");
	int attribMass = glGetAttribLocation(m_TriangleShader, "a_Mass");
	int attribVel = glGetAttribLocation(m_TriangleShader, "a_Vel");

	glEnableVertexAttribArray(attribPosition);
	glEnableVertexAttribArray(attribMass);
	glEnableVertexAttribArray(attribVel);
	
	glBindBuffer(GL_ARRAY_BUFFER, m_TriangleVBO);
	glVertexAttribPointer(attribPosition, 3, GL_FLOAT, GL_FALSE, sizeof(float) * 6, 0);
	glVertexAttribPointer(attribMass, 1, GL_FLOAT, GL_FALSE, sizeof(float) * 6, (GLvoid*)(sizeof(float) * 3));
	glVertexAttribPointer(attribVel, 2, GL_FLOAT, GL_FALSE, sizeof(float) * 6, (GLvoid*)(sizeof(float) * 4));

	glDrawArrays(GL_TRIANGLES, 0, 6);
}

void Renderer::GetGLPosition(float x, float y, float *newX, float *newY)
{
	*newX = x * 2.f / m_WindowSizeX;
	*newY = y * 2.f / m_WindowSizeY;
}

void Renderer::GenDummyMesh(int rX, int rY)
{
	float basePosX = -0.5f;
	float basePosY = -0.5f;
	float targetPosX = 0.5f;
	float targetPosY = 0.5f;

	int pointCountX = rX;
	int pointCountY = rY;

	float width = targetPosX - basePosX;
	float height = targetPosY - basePosY;

	float* point = new float[pointCountX * pointCountY * 2];
	float* vertices = new float[(pointCountX - 1) * (pointCountY - 1) * 2 * 3 * 3];

	m_VBODummyCount = (pointCountX - 1) * (pointCountY - 1) * 2 * 3;

	//Prepare points
	for (int x = 0; x < pointCountX; x++)
	{
		for (int y = 0; y < pointCountY; y++)
		{
			point[(y * pointCountX + x) * 2 + 0] = basePosX + width * (x / (float)(pointCountX - 1));
			point[(y * pointCountX + x) * 2 + 1] = basePosY + height * (y / (float)(pointCountY - 1));
		}
	}

	//Make triangles
	int vertIndex = 0;
	for (int x = 0; x < pointCountX - 1; x++)
	{
		for (int y = 0; y < pointCountY - 1; y++)
		{
			//Triangle part 1
			vertices[vertIndex] = point[(y * pointCountX + x) * 2 + 0];
			vertIndex++;
			vertices[vertIndex] = point[(y * pointCountX + x) * 2 + 1];
			vertIndex++;
			vertices[vertIndex] = 0.f;
			vertIndex++;
			vertices[vertIndex] = point[((y + 1) * pointCountX + (x + 1)) * 2 + 0];
			vertIndex++;
			vertices[vertIndex] = point[((y + 1) * pointCountX + (x + 1)) * 2 + 1];
			vertIndex++;
			vertices[vertIndex] = 0.f;
			vertIndex++;
			vertices[vertIndex] = point[((y + 1) * pointCountX + x) * 2 + 0];
			vertIndex++;
			vertices[vertIndex] = point[((y + 1) * pointCountX + x) * 2 + 1];
			vertIndex++;
			vertices[vertIndex] = 0.f;
			vertIndex++;

			//Triangle part 2
			vertices[vertIndex] = point[(y * pointCountX + x) * 2 + 0];
			vertIndex++;
			vertices[vertIndex] = point[(y * pointCountX + x) * 2 + 1];
			vertIndex++;
			vertices[vertIndex] = 0.f;
			vertIndex++;
			vertices[vertIndex] = point[(y * pointCountX + (x + 1)) * 2 + 0];
			vertIndex++;
			vertices[vertIndex] = point[(y * pointCountX + (x + 1)) * 2 + 1];
			vertIndex++;
			vertices[vertIndex] = 0.f;
			vertIndex++;
			vertices[vertIndex] = point[((y + 1) * pointCountX + (x + 1)) * 2 + 0];
			vertIndex++;
			vertices[vertIndex] = point[((y + 1) * pointCountX + (x + 1)) * 2 + 1];
			vertIndex++;
			vertices[vertIndex] = 0.f;
			vertIndex++;
		}
	}

	glGenBuffers(1, &m_VBODummy);
	glBindBuffer(GL_ARRAY_BUFFER, m_VBODummy);
	glBufferData(GL_ARRAY_BUFFER, 
		sizeof(float) * (pointCountX - 1) * (pointCountY - 1) * 2 * 3 * 3, 
		vertices, GL_STATIC_DRAW);
}

void Renderer::DrawDummy()
{
	int shader = m_DummyShader;
	glUseProgram(shader);

	int uTime = glGetUniformLocation(shader, "u_Time");
	glUniform1f(uTime, gTime);
	gTime += 0.0016f;

	int attribPos = glGetAttribLocation(shader, "a_Position");
	glEnableVertexAttribArray(attribPos);

	size_t stride = sizeof(float) * 3;

	glBindBuffer(GL_ARRAY_BUFFER, m_VBODummy);
	glVertexAttribPointer(attribPos,
		3, GL_FLOAT, 
		GL_FALSE, 
		stride, (void*)0);

	glDrawArrays(GL_TRIANGLES, 0, m_VBODummyCount);

	glDisableVertexAttribArray(attribPos);
}


void Renderer::GenParticles(int Num)
{
	m_ParticleVertexCount = Num * 6;

	std::vector<float> vertices;
	float size = 0.1f;
	float spread = 1.0f;

	for (int i = 0; i < Num; ++i)
	{
		float vx = -3.0f + static_cast<float>(rand()) / static_cast<float>(RAND_MAX) * 6.0f;
		float vy = -3.0f + static_cast<float>(rand()) / static_cast<float>(RAND_MAX) * 6.0f;

		float mass = 1.0f;

		float RV = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
		float RV1 = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
		float RV2 = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);

		float R = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
		float G = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);
		float B = static_cast<float>(rand()) / static_cast<float>(RAND_MAX);

		float halfSize = size / 2.0f;

		float p[] = {
			-halfSize, -halfSize, 0.0f, mass, vx, vy, RV, RV1, RV2, 0.f, 1.f, R, G, B,
			 halfSize, -halfSize, 0.0f, mass, vx, vy, RV, RV1, RV2, 1.f, 1.f, R, G, B,
			 halfSize,  halfSize, 0.0f, mass, vx, vy, RV, RV1, RV2, 1.f, 0.f, R, G, B,

			-halfSize, -halfSize, 0.0f, mass, vx, vy, RV, RV1, RV2, 0.f, 1.f, R, G, B,
			 halfSize,  halfSize, 0.0f, mass, vx, vy, RV, RV1, RV2, 1.f, 0.f, R, G, B,
			-halfSize,  halfSize, 0.0f, mass, vx, vy, RV, RV1, RV2, 0.f, 0.f, R, G, B,
		};

		for (int j = 0; j < sizeof(p)/sizeof(float); ++j) {
			vertices.push_back(p[j]);
		}
	}

	if (m_ParticleVBO != 0) glDeleteBuffers(1, &m_ParticleVBO);

	glGenBuffers(1, &m_ParticleVBO);
	glBindBuffer(GL_ARRAY_BUFFER, m_ParticleVBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
}

void Renderer::DrawParticles()
{
	if (m_ParticleVBO == 0) return;

	glEnable(GL_BLEND);
	glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

	gTime += 0.005f;

	glUseProgram(m_TriangleShader);
	glUniform1f(glGetUniformLocation(m_TriangleShader, "u_Time"), gTime);

	int attribPos = glGetAttribLocation(m_TriangleShader, "a_Position");
	int attribMass = glGetAttribLocation(m_TriangleShader, "a_Mass");
	int attribVel = glGetAttribLocation(m_TriangleShader, "a_Vel");
	int attribRV = glGetAttribLocation(m_TriangleShader, "a_RV");
	int attribRV1 = glGetAttribLocation(m_TriangleShader, "a_RV1");
	int attribRV2 = glGetAttribLocation(m_TriangleShader, "a_RV2");
	int attribTex = glGetAttribLocation(m_TriangleShader, "a_Tex");
	int attribColor = glGetAttribLocation(m_TriangleShader, "a_RGB");

	glEnableVertexAttribArray(attribPos);
	glEnableVertexAttribArray(attribMass);
	glEnableVertexAttribArray(attribVel);
	glEnableVertexAttribArray(attribRV);
	glEnableVertexAttribArray(attribRV1);
	glEnableVertexAttribArray(attribRV2);
	glEnableVertexAttribArray(attribTex);
	glEnableVertexAttribArray(attribColor);

	glBindBuffer(GL_ARRAY_BUFFER, m_ParticleVBO);

	size_t stride = sizeof(float) * 14;

	glVertexAttribPointer(attribPos, 3, GL_FLOAT, GL_FALSE, stride, (void*)0);
	glVertexAttribPointer(attribMass, 1, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float) * 3));
	glVertexAttribPointer(attribVel, 2, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float) * 4));
	glVertexAttribPointer(attribRV, 1, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float) * 6));
	glVertexAttribPointer(attribRV1, 1, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float) * 7));
	glVertexAttribPointer(attribRV2, 1, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float) * 8));
	glVertexAttribPointer(attribTex, 2, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float) * 9));
	glVertexAttribPointer(attribColor, 3, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(float) * 11));

	glDrawArrays(GL_TRIANGLES, 0, m_ParticleVertexCount);

	glDisableVertexAttribArray(attribPos);
	glDisableVertexAttribArray(attribMass);
	glDisableVertexAttribArray(attribVel);
	glDisableVertexAttribArray(attribRV);
	glDisableVertexAttribArray(attribRV1);
	glDisableVertexAttribArray(attribRV2);
	glDisableVertexAttribArray(attribTex);
	glDisableVertexAttribArray(attribColor);

	glDisable(GL_BLEND);
}

void Renderer::CreateVBO()
{
	std::vector<float> vertices;
	float size = 2.f;
	float halfSize = size / 2;

	float p[] = {
		-halfSize, -halfSize, 0.0f, 0, 1,
		 halfSize, -halfSize, 0.0f, 1, 1,
		 halfSize,  halfSize, 0.0f, 1, 0,

		-halfSize, -halfSize, 0.0f, 0, 1,
		 halfSize,  halfSize, 0.0f, 1, 0,
		-halfSize,  halfSize, 0.0f, 0, 0,
	};

	for (int j = 0; j < sizeof(p) / sizeof(float); ++j) {
		vertices.push_back(p[j]);
	}

	if (m_FSVBO != 0) glDeleteBuffers(1, &m_FSVBO);

	glGenBuffers(1, &m_FSVBO);
	glBindBuffer(GL_ARRAY_BUFFER, m_FSVBO);
	glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
}

int g_CurrNum = 0;
void Renderer::DrawFS()
{
	if (m_FSVBO == 0) return;

	gTime += 0.005f;

	GLuint shader = m_FSShader;

	glUseProgram(shader);
	glUniform1f(glGetUniformLocation(shader, "u_Time"), gTime);

	int uRGBTexture = glGetUniformLocation(shader, "u_RGBTex");
	glUniform1i(uRGBTexture, 0);
	int uCurrNumTexture = glGetUniformLocation(shader, "u_CurrNumTex");
	glUniform1i(uCurrNumTexture, g_CurrNum + 2);

	g_CurrNum++;
	if (g_CurrNum > 9) g_CurrNum = 0;
	//Sleep(1000);

	int uInputNum = glGetUniformLocation(shader, "u_InputNum");
	glUniform1i(uInputNum, 5);
	int uNumsTexture = glGetUniformLocation(shader, "u_NumsTex");
	glUniform1i(uNumsTexture, 1);

	glActiveTexture(GL_TEXTURE0);
	glBindTexture(GL_TEXTURE_2D, m_RgbTexture);

	glActiveTexture(GL_TEXTURE1);
	glBindTexture(GL_TEXTURE_2D, m_NumsTexture);

	glActiveTexture(GL_TEXTURE2);
	glBindTexture(GL_TEXTURE_2D, m_NumTexture[0]);
	glActiveTexture(GL_TEXTURE3);
	glBindTexture(GL_TEXTURE_2D, m_NumTexture[1]);
	glActiveTexture(GL_TEXTURE4);
	glBindTexture(GL_TEXTURE_2D, m_NumTexture[2]);
	glActiveTexture(GL_TEXTURE5);
	glBindTexture(GL_TEXTURE_2D, m_NumTexture[3]);
	glActiveTexture(GL_TEXTURE6);
	glBindTexture(GL_TEXTURE_2D, m_NumTexture[4]);
	glActiveTexture(GL_TEXTURE7);
	glBindTexture(GL_TEXTURE_2D, m_NumTexture[5]);
	glActiveTexture(GL_TEXTURE8);
	glBindTexture(GL_TEXTURE_2D, m_NumTexture[6]);
	glActiveTexture(GL_TEXTURE9);
	glBindTexture(GL_TEXTURE_2D, m_NumTexture[7]);
	glActiveTexture(GL_TEXTURE10);
	glBindTexture(GL_TEXTURE_2D, m_NumTexture[8]);
	glActiveTexture(GL_TEXTURE11);
	glBindTexture(GL_TEXTURE_2D, m_NumTexture[9]);

	glUniform4fv(glGetUniformLocation(shader, "u_Points"), RainCnt, m_RainInfo);

	int attribPos = glGetAttribLocation(shader, "a_Position");
	int attribTex = glGetAttribLocation(shader, "a_Tex");

	glEnableVertexAttribArray(attribPos);
	glEnableVertexAttribArray(attribTex);

	glBindBuffer(GL_ARRAY_BUFFER, m_FSVBO);

	size_t stride = sizeof(float) * 5;

	glVertexAttribPointer(attribPos, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid*)0);
	glVertexAttribPointer(attribTex, 3, GL_FLOAT, GL_FALSE, stride, (GLvoid*)(sizeof(float)*3));

	glDrawArrays(GL_TRIANGLES, 0, 6);

	glDisableVertexAttribArray(attribPos);
}

