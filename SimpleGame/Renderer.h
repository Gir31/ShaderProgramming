#pragma once

#include <string>
#include <cstdlib>
#include <fstream>
#include <iostream>

#include "Dependencies\glew.h"

class Renderer
{
public:
	Renderer(int windowSizeX, int windowSizeY);
	~Renderer();

	bool IsInitialized();
	GLuint CreatePngTexture(char* filePath, GLuint samplingMethod);
	void DrawSolidRect(float x, float y, float z, float size, float r, float g, float b, float a);
	void DrawTriangle();

	void GenParticles(int Num);
	void DrawParticles();

	void CreateVBO();
	void DrawFS();
	void DrawDummy();
private:
	void Initialize(int windowSizeX, int windowSizeY);
	bool ReadFile(char* filename, std::string *target);
	void AddShader(GLuint ShaderProgram, const char* pShaderText, GLenum ShaderType);
	GLuint CompileShaders(char* filenameVS, char* filenameFS);
	void CreateVertexBufferObjects();
	void GetGLPosition(float x, float y, float *newX, float *newY);

	void GenDummyMesh(int rX, int rY);

	bool m_Initialized = false;
	
	unsigned int m_WindowSizeX = 0;
	unsigned int m_WindowSizeY = 0;

	GLuint m_VBORect = 0;
	GLuint m_SolidRectShader = 0;

	GLuint m_TriangleVBO = 0;
	GLuint m_TriangleShader = 0;

	GLuint m_ParticleVBO = 0;
	int m_ParticleVertexCount = 0;

	GLuint m_FSVBO = 0;
	GLuint m_FSShader = 0;

	float m_RainInfo[2000 * 4];
	size_t RainCnt = 1000;

	//Texture
	GLuint m_RgbTexture = 0;
	GLuint m_NumTexture[10];
	GLuint m_NumsTexture = 0;

	//Dummy
	GLuint m_VBODummy = 0;
	GLuint m_VBODummyCount = 0;
	GLuint m_DummyShader = 0;
};

